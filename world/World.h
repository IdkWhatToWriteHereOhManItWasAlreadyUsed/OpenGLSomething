#pragma once

#include "../world/chunk/Chunk.h"
#include "../player/Player.h"
#include <unordered_map>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <atomic>
#include <glm/glm.hpp>
#include <memory>
#include <functional>
#include <iostream>

inline int WorldToChunkCoord(float coord) {
    return static_cast<int>(std::floor(coord / 16.0f));
}

inline std::pair<int, int> WorldToChunkCoords(float worldX, float worldZ) {
    return {
        static_cast<int>(std::floor(worldX / 16.0f)),
        static_cast<int>(std::floor(worldZ / 16.0f))
    };
}

struct ChunkPositionHash {
    std::size_t operator()(const std::pair<int, int>& pos) const {
        auto hash1 = std::hash<int>{}(pos.first);
        auto hash2 = std::hash<int>{}(pos.second);
        if (hash1 != hash2) {
            return hash1 ^ (hash2 << 1);
        }
        return hash1;
    }
};

class World {
public:
    World(int renderDistance = 8, int seed = 777) : m_renderDistance(renderDistance), m_seed(seed) {};

    void Initialise(int renderDistance = 8, int seed = 777)
    {
        m_renderDistance = renderDistance;
        m_seed = seed;
      //  std::lock_guard<std::mutex> lock(worldMutex);

        int minX = -renderDistance;
        int maxX = renderDistance;
        int minZ = -renderDistance;
        int maxZ = renderDistance;

        for (int x = minX; x <= maxX; x++) {
            for (int z = minZ; z <= maxZ; z++) {
                auto key = std::make_pair(x, z);
                auto newChunk = std::make_shared<Chunk>(x, z);
                newChunk->Generate(seed);
                loadedChunks[key] = newChunk;
            }
        }

        currentPlayerChunkX = 0;
        currentPlayerChunkZ = 0;
    }

    void updateChunks(int playerChunkX, int playerChunkZ) 
    {
       // Initialise(playerChunkX, m_seed);
       // return;

        if (currentPlayerChunkX == playerChunkX && currentPlayerChunkZ == playerChunkZ)
            return;

        int minX = playerChunkX - m_renderDistance;
        int maxX = playerChunkX + m_renderDistance;
        int minZ = playerChunkZ - m_renderDistance;
        int maxZ = playerChunkZ + m_renderDistance;

        std::vector<std::pair<int, int>> chunksToRemove;
        for (const auto& [key, chunk] : loadedChunks) {
            int chunkX = key.first;
            int chunkZ = key.second;

            if (chunkX < minX || chunkX > maxX || chunkZ < minZ || chunkZ > maxZ) {
                chunksToRemove.emplace_back(chunkX, chunkZ);
            }
        }

        for (const auto& chunkPos : chunksToRemove) {
            loadedChunks.erase(chunkPos);
        }

        int countNewChunks = 0;
        for (int x = minX; x <= maxX; x++) 
        {
            for (int z = minZ; z <= maxZ; z++) 
            {
                auto key = std::make_pair(x, z);
                if (loadedChunks.find(key) == loadedChunks.end()) 
                {
                    auto newChunk = std::make_shared<Chunk>(x, z);                 
                    newChunk->Generate(m_seed);
                    std::lock_guard<std::mutex> lock(worldMutex);
                    loadedChunks[key] = newChunk;
                    countNewChunks++;
                }
            }
        }

        currentPlayerChunkX = playerChunkX;
        currentPlayerChunkZ = playerChunkZ;

        std::cout << "Player at chunk: (" << playerChunkX << ", " << playerChunkZ << ")\n";
        std::cout << "Loaded chunks: " << loadedChunks.size() << "\n";
        std::cout << "Removed chunks: " << chunksToRemove.size() << "\n";
        std::cout << "Added chunks: " << countNewChunks << "\n";
        std::cout << "Square size: " << (2 * m_renderDistance + 1) << "x" << (2 * m_renderDistance + 1) << "\n";
    }

    std::unordered_map<std::pair<int, int>, std::shared_ptr<Chunk>, ChunkPositionHash> 
        getLoadedChunks() const 
    {
        std::lock_guard<std::mutex> lock(worldMutex);
        return loadedChunks;
    }

    std::shared_ptr<Chunk> getChunk(int chunkX, int chunkZ) const {
        std::lock_guard<std::mutex> lock(worldMutex);
        auto it = loadedChunks.find({ chunkX, chunkZ });
        if (it != loadedChunks.end()) {
            return it->second;
        }
        return nullptr;
    }

    std::shared_ptr<Chunk> getChunkAtWorldPos(float worldX, float worldZ) const {
        int chunkX = WorldToChunkCoord(worldX);
        int chunkZ = WorldToChunkCoord(worldZ);
        return getChunk(chunkX, chunkZ);
    }

    void setRenderDistance(int distance) {
        if (distance != m_renderDistance) {
            {
                std::lock_guard<std::mutex> lock(worldMutex);
                m_renderDistance = distance;
            }
            updateChunks(currentPlayerChunkX, currentPlayerChunkZ);
        }
    }

    int getRenderDistance() const {
        std::lock_guard<std::mutex> lock(worldMutex);
        return m_renderDistance;
    }

    std::pair<int, int> getPlayerChunkPosition() const {
        std::lock_guard<std::mutex> lock(worldMutex);
        return { currentPlayerChunkX, currentPlayerChunkZ };
    }

    size_t getLoadedChunksCount() const {
        std::lock_guard<std::mutex> lock(worldMutex);
        return loadedChunks.size();
    }

    bool isChunkInRange(int chunkX, int chunkZ) const {
        std::lock_guard<std::mutex> lock(worldMutex);
        return (chunkX >= currentPlayerChunkX - m_renderDistance &&
            chunkX <= currentPlayerChunkX + m_renderDistance &&
            chunkZ >= currentPlayerChunkZ - m_renderDistance &&
            chunkZ <= currentPlayerChunkZ + m_renderDistance);
    }

private:
    mutable std::mutex worldMutex;
    std::unordered_map<std::pair<int, int>, std::shared_ptr<Chunk>, ChunkPositionHash> loadedChunks ; 
    int m_renderDistance;
    int currentPlayerChunkX = 0;
    int currentPlayerChunkZ = 0;
    int m_seed;
};