#include "RayCaster.h"
#include "world/World.h"
#include <cmath>
#include <world/block/BlocksManager.h>
#include <world/block/Block.h>

RayCastResult RayCaster::castRay(const glm::vec3& start, const glm::vec3& direction,
    World& world, float maxDistance) {
    RayCastResult result;

    if (castRayDDA(start, direction, world, maxDistance, result)) {
        if (result.blockInfo) {
            refineFaceIntersection(result.blockPos, result.blockInfo->geometry_type,
                start, direction, result);
        }
    }

    return result;
}

bool RayCaster::castRayDDA(const glm::vec3& start, const glm::vec3& direction,
    World& world, float maxDistance, RayCastResult& result) {

    glm::ivec3 currentBlock = glm::ivec3(glm::floor(start));
    glm::vec3 rayDir = glm::normalize(direction);

    glm::ivec3 step;
    glm::vec3 tMax, tDelta;
    setupDDA(start, rayDir, step, tMax, tDelta);

    glm::ivec3 lastBlock = currentBlock; 
    float distance = 0.0f;

    while (distance < maxDistance) {
        Block block = world.GetBlock(currentBlock.x, currentBlock.y, currentBlock.z);

        try
        {
           // if (currentBlock.y < 0)
            if (block.isSolid()) {
                result.hit = true;
                result.blockPos = currentBlock;
                result.distance = distance;
                result.blockInfo = block.blockInfo;
                result.hitPoint = start + rayDir * distance;

                result.normal = calculateFaceNormal(currentBlock, lastBlock);

                return true;
            }
        }
        catch (...)
        {
            int i = 0;
        }
       

        lastBlock = currentBlock;


        if (tMax.x < tMax.y && tMax.x < tMax.z) {
            currentBlock.x += step.x;
            distance = tMax.x;
            tMax.x += tDelta.x;
        }
        else if (tMax.y < tMax.z) {
            currentBlock.y += step.y;
            distance = tMax.y;
            tMax.y += tDelta.y;
        }
        else {
            currentBlock.z += step.z;
            distance = tMax.z;
            tMax.z += tDelta.z;
        }
    }

    return false;
}

void RayCaster::refineFaceIntersection(const glm::vec3& blockWorldPos,
    const std::string& geometryType,
    const glm::vec3& rayStart,
    const glm::vec3& rayDir,
    RayCastResult& result) {
    const Geometry* geometry = BlocksManager::GetGeometry(geometryType);
    if (!geometry) return;

    float bestDot = -1.0f;
    const Face* bestFace = nullptr;

    for (const auto& face : geometry->faces) {
        float dot = glm::dot(result.normal, face.normal);
        if (dot > bestDot) {
            bestDot = dot;
            bestFace = &face;
        }
    }

    if (bestFace && bestDot > 0.5f) {
        result.normal = bestFace->normal;
        result.faceName = bestFace->name;
        result.facePos = glm::ivec3(result.blockPos) + glm::ivec3(result.normal); 
    }
    else {
        result.facePos = glm::ivec3(result.blockPos) + glm::ivec3(result.normal);
        result.faceName = "unknown";
    }
}

void RayCaster::setupDDA(const glm::vec3& start, const glm::vec3& rayDir,
    glm::ivec3& step, glm::vec3& tMax, glm::vec3& tDelta) {
    step.x = (rayDir.x >= 0) ? 1 : -1;
    step.y = (rayDir.y >= 0) ? 1 : -1;
    step.z = (rayDir.z >= 0) ? 1 : -1;

    glm::vec3 boundary = glm::vec3(
        (step.x > 0) ? ceil(start.x) : floor(start.x),
        (step.y > 0) ? ceil(start.y) : floor(start.y),
        (step.z > 0) ? ceil(start.z) : floor(start.z)
    );

    tMax.x = (rayDir.x != 0) ? (boundary.x - start.x) / rayDir.x : FLT_MAX;
    tMax.y = (rayDir.y != 0) ? (boundary.y - start.y) / rayDir.y : FLT_MAX;
    tMax.z = (rayDir.z != 0) ? (boundary.z - start.z) / rayDir.z : FLT_MAX;

    tDelta = glm::abs(1.0f / rayDir);
}

glm::vec3 RayCaster::calculateFaceNormal(const glm::ivec3& current, const glm::ivec3& last) {
    glm::ivec3 diff = current - last;
    return glm::vec3(diff.x, diff.y, diff.z);
}