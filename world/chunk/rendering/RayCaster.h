#pragma once

#include <string>
#include <glm/glm.hpp>

// Предварительные объявления
class World;
struct BlockInfo;
struct Geometry;
struct Face;

struct RayCastResult {
    bool hit = false;
    glm::ivec3 blockPos;        // Используем ivec3 для позиций блоков!
    glm::ivec3 facePos;         // Используем ivec3 для позиций блоков!
    glm::vec3 normal;           // нормаль грани из BlocksManager
    glm::vec3 hitPoint;         // точка попадания в мире
    float distance;             // расстояние
    std::string faceName;       // имя грани
    const BlockInfo* blockInfo = nullptr; // информация о блоке
};

class RayCaster
{
public:
    static RayCastResult castRay(const glm::vec3& start, const glm::vec3& direction,
        World& world, float maxDistance = 100.0f);

private:
    static bool castRayDDA(const glm::vec3& start, const glm::vec3& direction,
        World& world, float maxDistance, RayCastResult& result);

    static void refineFaceIntersection(const glm::vec3& blockWorldPos,
        const std::string& geometryType,
        const glm::vec3& rayStart,
        const glm::vec3& rayDir,
        RayCastResult& result);

    static void setupDDA(const glm::vec3& start, const glm::vec3& rayDir,
        glm::ivec3& step, glm::vec3& tMax, glm::vec3& tDelta); // step как ivec3!

    static glm::vec3 calculateFaceNormal(const glm::ivec3& current, const glm::ivec3& last); // ivec3!
};