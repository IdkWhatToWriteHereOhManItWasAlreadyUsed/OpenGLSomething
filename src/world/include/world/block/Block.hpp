#pragma once

#include <cstdint>

#include <vector>
#include <string>
#include <render/Mesh.hpp>

struct Face
{
    std::string name;
    glm::vec3 normal;
    std::vector<Vertex> vertices;
    std::vector<std::uint32_t> indices;
};

struct Geometry
{
    std::string geometry_type;
    std::vector<Face> faces;
    std::vector<std::string> can_cull_faces;
};

struct BlockFaceTexture
{
    std::string face_name;
    int texture_x;
    int texture_z;
};

struct BlockInfo
{
    std::string block_name;
    std::string geometry_type;
    std::vector<BlockFaceTexture> faces;
    bool is_solid;
    bool is_transparent;
};

struct Block
{
    const BlockInfo* blockInfo = nullptr;
    Block() { blockInfo = nullptr; };
    Block(const BlockInfo* info) : blockInfo(info)
    {
    }

    std::string getName() const
    {
        return blockInfo->block_name;
    }
};