#include "MeshMapBuffer.h"
#include <iostream>
#include <basetsd.h>
#include <windows.h>
#include <Psapi.h>
#include <processthreadsapi.h>

#pragma comment(lib, "psapi.lib")

MeshMapBuffer::MeshMapBuffer()
{
    m_meshes.reserve(1000);
    m_pending_writes.reserve(1000);

    m_meshes.resize(3000);
    for (int i = 0; i < 3000; ++i)
        m_indicesToAdd.push(i);
    m_maxIndexToAdd = 3000;
}


GLuint MeshMapBuffer::Write(VertexDataPair&& data)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    GLuint id;
    
    if (!m_indicesToAdd.empty())
    {
        id = m_indicesToAdd.top();
        m_indicesToAdd.pop();
    }
    else
    {
        id = m_maxIndexToAdd++;
    }

    m_pending_writes[id] = std::move(data);
  //  std::cout << "a " << id << '\n';
    return id;
}

void MeshMapBuffer::DeleteAt(GLuint id)
{
    if (!id)
        return;
    std::lock_guard<std::mutex> lock(m_mutex);
    if (id < m_meshes.size() && !m_meshes[id].isDeleted)
    {
        m_indicesToDelete.push(id);
    }
}

void MeshMapBuffer::Clear()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    for (auto& item : m_meshes) 
        if (!item.isDeleted) 
            item.mesh.Delete();

    m_meshes.clear();
    m_pending_writes.clear();
    while (!m_indicesToDelete.empty()) m_indicesToDelete.pop();
    while (!m_indicesToAdd.empty()) m_indicesToAdd.pop();
    m_maxIndexToAdd = 0;
}

SIZE_T getMemoryUsagee() {
    PROCESS_MEMORY_COUNTERS pmc;
    if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
        return pmc.WorkingSetSize / 1024;
    }
    return 0;
}

std::vector<BufferItem>& MeshMapBuffer::Read()
{
    SIZE_T startMemory = getMemoryUsagee();

    std::lock_guard<std::mutex> lock(m_mutex);

    int delCount = 0;
    SIZE_T memoryBeforeDelete = getMemoryUsagee();

    while (!m_indicesToDelete.empty())
    {
        GLuint id = m_indicesToDelete.top();
        m_indicesToDelete.pop();
        if (id < m_meshes.size() && !m_meshes[id].isDeleted)
        {
            m_meshes[id].mesh.Delete();
            m_meshes[id].isDeleted = true;
            m_indicesToAdd.push(id);
            // std::cout << "d " << id << '\n';
            ++delCount;
        }
    }
    SIZE_T memoryAfterDelete = getMemoryUsagee();

    int writeCount = 0;
    SIZE_T memoryBeforeWrite = getMemoryUsagee();

    // Вычисляем общий размер данных для записи
    SIZE_T totalDataSizeKB = 0;
    for (const auto& [id, data] : m_pending_writes)
    {
        SIZE_T verticesSize = data.first.size() * sizeof(Vertex);
        SIZE_T indicesSize = data.second.size() * sizeof(GLuint);
        totalDataSizeKB += (verticesSize + indicesSize) / 1024;
    }

    for (const auto& [id, data] : m_pending_writes)
    {
        if (id >= m_meshes.size())
            m_meshes.resize(id + 1);
        m_meshes[id].mesh.Create();
        m_meshes[id].mesh.SetData(data.first, data.second);
        m_meshes[id].mesh.SetupMesh();
        m_meshes[id].isDeleted = false;
        ++writeCount;
    }
    SIZE_T memoryAfterWrite = getMemoryUsagee();

    m_pending_writes.clear();

    SIZE_T endMemory = getMemoryUsagee();

    // Вычисляем накладные расходы (исключая размер полезных данных)
    SIZE_T memoryDifference = (endMemory - startMemory) - totalDataSizeKB;

    // Выводим только если разница более 10 KB
    /*
    if (memoryDifference > 9 && memoryDifference < 3000) {
        std::cout << "[MeshMapBuffer::Read] Накладные расходы: " << memoryDifference
            << " KB | Удалено: " << delCount << " | Создано: " << writeCount
            << " | Данные: " << totalDataSizeKB << " KB" << std::endl;

        // Детальная информация по этапам
        SIZE_T deletePhaseMem = memoryAfterDelete - memoryBeforeDelete;
        SIZE_T writePhaseMem = memoryAfterWrite - memoryBeforeWrite;

        if (deletePhaseMem > 5) {
            std::cout << "  - Удаление: " << deletePhaseMem << " KB" << std::endl;
        }
        if (writePhaseMem - totalDataSizeKB > 5) {
            std::cout << "  - Создание: " << (writePhaseMem - totalDataSizeKB) << " KB" << std::endl;
        }
    }*/

    return m_meshes;
}
