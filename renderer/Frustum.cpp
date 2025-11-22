#include "Frustum.h"

void Frustum::update(const glm::mat4& viewProjectionMatrix) 
{
    extractPlanes(viewProjectionMatrix);
}

bool Frustum::isAABBVisible(const glm::vec3& min, const glm::vec3& max) const 
{
    for (int i = 0; i < COUNT; i++) 
        if (isAABBOutsidePlane(min, max, planes[i]))
            return false;
    return true;
}

bool Frustum::isSphereVisible(const glm::vec3& center, float radius) const 
{
    for (int i = 0; i < COUNT; i++) 
        if (isSphereOutsidePlane(center, radius, planes[i])) 
            return false;
    return true;
}

bool Frustum::isPointVisible(const glm::vec3& point) const 
{
    for (int i = 0; i < COUNT; i++) 
        if (getDistanceToPlane(point, planes[i]) < 0) 
            return false;
    return true;
}

glm::vec4 Frustum::getPlane(Plane plane) const 
{
    return planes[plane];
}

void Frustum::extractPlanes(const glm::mat4& matrix) 
{
    planes[LEFT] = glm::vec4
    (
        matrix[0][3] + matrix[0][0],
        matrix[1][3] + matrix[1][0],
        matrix[2][3] + matrix[2][0],
        matrix[3][3] + matrix[3][0]
    );

    planes[RIGHT] = glm::vec4
    (
        matrix[0][3] - matrix[0][0],
        matrix[1][3] - matrix[1][0],
        matrix[2][3] - matrix[2][0],
        matrix[3][3] - matrix[3][0]
    );

    planes[BOTTOM] = glm::vec4
    (
        matrix[0][3] + matrix[0][1],
        matrix[1][3] + matrix[1][1],
        matrix[2][3] + matrix[2][1],
        matrix[3][3] + matrix[3][1]
    );

    planes[TOP] = glm::vec4
    (
        matrix[0][3] - matrix[0][1],
        matrix[1][3] - matrix[1][1],
        matrix[2][3] - matrix[2][1],
        matrix[3][3] - matrix[3][1]
    );

    planes[NEAR] = glm::vec4
    (
        matrix[0][3] + matrix[0][2],
        matrix[1][3] + matrix[1][2],
        matrix[2][3] + matrix[2][2],
        matrix[3][3] + matrix[3][2]
    );

    planes[FAR] = glm::vec4
    (
        matrix[0][3] - matrix[0][2],
        matrix[1][3] - matrix[1][2],
        matrix[2][3] - matrix[2][2],
        matrix[3][3] - matrix[3][2]
    );

    for (auto& plane : planes) 
        plane = normalizePlane(plane);
}

glm::vec4 Frustum::normalizePlane(const glm::vec4& plane) const 
{
    auto length = glm::length(glm::vec3(plane));
    return plane / length;
}

float Frustum::getDistanceToPlane(const glm::vec3& point, const glm::vec4& plane) const 
{
    return glm::dot(glm::vec3(plane), point) + plane.w;
}

bool Frustum::isAABBOutsidePlane(const glm::vec3& min, const glm::vec3& max, const glm::vec4& plane) const 
{
    glm::vec3 positiveVertex = min;

    if (plane.x >= 0) positiveVertex.x = max.x;
    if (plane.y >= 0) positiveVertex.y = max.y;
    if (plane.z >= 0) positiveVertex.z = max.z;

    return getDistanceToPlane(positiveVertex, plane) < 0;
}

bool Frustum::isSphereOutsidePlane(const glm::vec3& center, float radius, const glm::vec4& plane) const 
{
    return getDistanceToPlane(center, plane) < -radius;
}
