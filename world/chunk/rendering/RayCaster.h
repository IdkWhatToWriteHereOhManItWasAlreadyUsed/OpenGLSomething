#pragma once

#include <limits>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <glm/glm.hpp>
#include <world/block/Block.h>
#include "world/World.h"
#include <memory>
#include <vector>

class World;
struct BlockInfo;
struct Geometry;
struct Face;

struct RayCastResult 
{
    bool hit = false;
    glm::ivec3 blockPos;
    glm::ivec3 facePos;
    glm::vec3 normal;
    glm::vec3 hitPoint;
    float distance = 0.0f;
    const BlockInfo* blockInfo = nullptr;
};

class RayCaster
{
private:
    class StepIterator {
    public:
        StepIterator(const glm::vec3& origin, const glm::vec3& direction,
            int gridSizeY, int gridSizeZ, const glm::vec3& gridStep) 
        {

            glm::vec3 gridOrigin = origin / gridStep;

            index.x = static_cast<int>(std::floor(gridOrigin.x));
            index.y = static_cast<int>(std::floor(gridOrigin.y));
            index.z = static_cast<int>(std::floor(gridOrigin.z));

            step.x = (direction.x > 0) ? 1 : (direction.x < 0) ? -1 : 0;
            step.y = (direction.y > 0) ? 1 : (direction.y < 0) ? -1 : 0;
            step.z = (direction.z > 0) ? 1 : (direction.z < 0) ? -1 : 0;

            if (direction.x != 0) {
                float t1 = (std::floor(gridOrigin.x) - gridOrigin.x) / direction.x;
                float t2 = t1 + (1.0f / direction.x);
                tMax.x = std::max(t1, t2);
                tDelta.x = 1.0f / std::abs(direction.x);
            }
            else {
                tMax.x = std::numeric_limits<float>::infinity();
                tDelta.x = std::numeric_limits<float>::infinity();
            }

            if (direction.y != 0) {
                float t1 = (std::floor(gridOrigin.y) - gridOrigin.y) / direction.y;
                float t2 = t1 + (1.0f / direction.y);
                tMax.y = std::max(t1, t2);
                tDelta.y = 1.0f / std::abs(direction.y);
            }
            else {
                tMax.y = std::numeric_limits<float>::infinity();
                tDelta.y = std::numeric_limits<float>::infinity();
            }

            if (direction.z != 0) {
                float t1 = (std::floor(gridOrigin.z) - gridOrigin.z) / direction.z;
                float t2 = t1 + (1.0f / direction.z);
                tMax.z = std::max(t1, t2);
                tDelta.z = 1.0f / std::abs(direction.z);
            }
            else {
                tMax.z = std::numeric_limits<float>::infinity();
                tDelta.z = std::numeric_limits<float>::infinity();
            }

            currentDistance = 0.0f;
            nextDistance = std::min(std::min(tMax.x, tMax.y), tMax.z);
        }

        StepIterator& operator++() {
            if (tMax.x <= tMax.y && tMax.x <= tMax.z) {
                index.x += step.x;
                tMax.x += tDelta.x;
            }
            else if (tMax.y <= tMax.x && tMax.y <= tMax.z) {
                index.y += step.y;
                tMax.y += tDelta.y;
            }
            else {
                index.z += step.z;
                tMax.z += tDelta.z;
            }

            currentDistance = nextDistance;
            nextDistance = std::min(std::min(tMax.x, tMax.y), tMax.z);

            return *this;
        }

        glm::ivec3 getIndex() const { return index; }
        float getCurrentDistance() const { return currentDistance; }
        float getNextDistance() const { return nextDistance; }

    private:
        glm::ivec3 index;
        glm::ivec3 step;
        glm::vec3 tMax;
        glm::vec3 tDelta;
        float currentDistance;
        float nextDistance;
    };

public:
    static RayCastResult castRay(const glm::vec3& start, const glm::vec3& direction,
        World& world, float maxDistance = 32.0f) {

        RayCastResult result;
        glm::vec3 normalizedDir = glm::normalize(direction);

        const glm::vec3 gridStep(1.0f, 1.0f, 1.0f);

        StepIterator it(start, normalizedDir, 1, 1, gridStep);

        while (it.getCurrentDistance() <= maxDistance) {
            glm::ivec3 blockPos = it.getIndex();

            Block* block = world.GetBlock(blockPos.x, blockPos.y, blockPos.z);

            if (block && block->blockInfo->block_name != "air")
            {
                result.hit = true;
                result.blockPos = blockPos;
                result.blockInfo = block->blockInfo;
                result.distance = it.getCurrentDistance();

                result.hitPoint = start + normalizedDir * result.distance;
                determineFaceAndNormal(start, normalizedDir, blockPos, result);

                return result;
            }

            ++it;
        }

        return result;
    }

    static std::vector<RayCastResult> castRayThroughBlocks(const glm::vec3& start, const glm::vec3& direction,
        World& world, float maxDistance = 32.0f) {

        std::vector<RayCastResult> results;
        glm::vec3 normalizedDir = glm::normalize(direction);
        const glm::vec3 gridStep(1.0f, 1.0f, 1.0f);

        StepIterator it(start, normalizedDir, 1, 1, gridStep);

        while (it.getCurrentDistance() <= maxDistance) {
            glm::ivec3 blockPos = it.getIndex();
            Block* block = world.GetBlock(blockPos.x, blockPos.y, blockPos.z);

            RayCastResult result;
            if (block) {
                result.hit = block->blockInfo->is_solid;
                result.blockPos = blockPos;
                result.blockInfo = block->blockInfo;
                result.distance = it.getCurrentDistance();
                result.hitPoint = start + normalizedDir * result.distance;
                determineFaceAndNormal(start, normalizedDir, blockPos, result);

                results.push_back(result);
            }

            ++it;
        }

        return results;
    }

private:
    static void determineFaceAndNormal(const glm::vec3& start, const glm::vec3& direction,
        const glm::ivec3& blockPos, RayCastResult& result) {

        glm::vec3 localHit = result.hitPoint - glm::vec3(blockPos);

        const float epsilon = 0.0001f;

        if (std::abs(localHit.x) < epsilon) {
            result.normal = glm::vec3(-1.0f, 0.0f, 0.0f);
            result.facePos = blockPos + glm::ivec3(-1, 0, 0);
            return;
        }
        else if (std::abs(localHit.x - 1.0f) < epsilon) {
            result.normal = glm::vec3(1.0f, 0.0f, 0.0f);
            result.facePos = blockPos + glm::ivec3(1, 0, 0);
            return;
        }
        else if (std::abs(localHit.y) < epsilon) {
            result.normal = glm::vec3(0.0f, -1.0f, 0.0f);
            result.facePos = blockPos + glm::ivec3(0, -1, 0);
            return;
        }
        else if (std::abs(localHit.y - 1.0f) < epsilon) {
            result.normal = glm::vec3(0.0f, 1.0f, 0.0f);
            result.facePos = blockPos + glm::ivec3(0, 1, 0);
            return;
        }
        else if (std::abs(localHit.z) < epsilon) {
            result.normal = glm::vec3(0.0f, 0.0f, -1.0f);
            result.facePos = blockPos + glm::ivec3(0, 0, -1);
            return;
        }
        else if (std::abs(localHit.z - 1.0f) < epsilon) {
            result.normal = glm::vec3(0.0f, 0.0f, 1.0f);
            result.facePos = blockPos + glm::ivec3(0, 0, 1);
            return;
        }

        determineFaceByDirection(direction, blockPos, result);
    }

    static void determineFaceByDirection(const glm::vec3& direction,
        const glm::ivec3& blockPos, RayCastResult& result) {

        glm::vec3 blockMin = glm::vec3(blockPos);
        glm::vec3 blockMax = glm::vec3(blockPos) + glm::vec3(1.0f);

        glm::vec3 invDir = 1.0f / direction;
        glm::vec3 t1 = (blockMin - result.hitPoint) * invDir;
        glm::vec3 t2 = (blockMax - result.hitPoint) * invDir;

        glm::vec3 tMin = glm::min(t1, t2);
        glm::vec3 tMax = glm::max(t1, t2);

        float tEnter = glm::max(glm::max(tMin.x, tMin.y), tMin.z);

        glm::vec3 intersection = result.hitPoint + direction * tEnter;
        glm::vec3 localIntersection = intersection - glm::vec3(blockPos);

        const float epsilon = 0.001f;

        if (std::abs(localIntersection.x) < epsilon) {
            result.normal = glm::vec3(-1.0f, 0.0f, 0.0f);
            result.facePos = blockPos + glm::ivec3(-1, 0, 0);
        }
        else if (std::abs(localIntersection.x - 1.0f) < epsilon) {
            result.normal = glm::vec3(1.0f, 0.0f, 0.0f);
            result.facePos = blockPos + glm::ivec3(1, 0, 0);
        }
        else if (std::abs(localIntersection.y) < epsilon) {
            result.normal = glm::vec3(0.0f, -1.0f, 0.0f);
            result.facePos = blockPos + glm::ivec3(0, -1, 0);
        }
        else if (std::abs(localIntersection.y - 1.0f) < epsilon) {
            result.normal = glm::vec3(0.0f, 1.0f, 0.0f);
            result.facePos = blockPos + glm::ivec3(0, 1, 0);
        }
        else if (std::abs(localIntersection.z) < epsilon) {
            result.normal = glm::vec3(0.0f, 0.0f, -1.0f);
            result.facePos = blockPos + glm::ivec3(0, 0, -1);
        }
        else if (std::abs(localIntersection.z - 1.0f) < epsilon) {
            result.normal = glm::vec3(0.0f, 0.0f, 1.0f);
            result.facePos = blockPos + glm::ivec3(0, 0, 1);
        }
    }
};