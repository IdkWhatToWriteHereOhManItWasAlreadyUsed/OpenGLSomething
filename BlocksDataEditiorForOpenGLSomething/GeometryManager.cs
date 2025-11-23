using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Text.Json;
using System.Text.Json.Serialization;

public class GeometryManager
{
    public List<Geometry> Geometries { get; private set; } = new List<Geometry>();
    public List<BlockData> Blocks { get; private set; } = new List<BlockData>();

    public void LoadGeometriesFromJson(string filePath)
    {
        try
        {
            var options = new JsonSerializerOptions
            {
                PropertyNamingPolicy = JsonNamingPolicy.CamelCase,
                WriteIndented = true,
                NumberHandling = JsonNumberHandling.AllowReadingFromString
            };

            string json = File.ReadAllText(filePath);
            Console.WriteLine($"Loading geometries from: {filePath}");

            try
            {
                var jsonData = JsonSerializer.Deserialize<GeometriesData>(json, options);
                if (jsonData?.Geometries != null)
                {
                    Geometries = jsonData.Geometries;
                    Console.WriteLine($"Method 1: Loaded {Geometries.Count} geometries");
                }
                else
                {
                    Geometries = JsonSerializer.Deserialize<List<Geometry>>(json, options) ?? new List<Geometry>();
                    Console.WriteLine($"Method 2: Loaded {Geometries.Count} geometries");
                }
            }
            catch (JsonException ex)
            {
                Console.WriteLine($"Deserialization failed: {ex.Message}");
                Geometries = new List<Geometry>();
            }

            ValidateLoadedGeometries();
        }
        catch (Exception ex)
        {
            throw new Exception($"Ошибка загрузки геометрий: {ex.Message}");
        }
    }

    public void LoadBlocksFromJson(string filePath)
    {
        try
        {
            var options = new JsonSerializerOptions
            {
                PropertyNamingPolicy = JsonNamingPolicy.CamelCase,
                WriteIndented = true
            };

            string json = File.ReadAllText(filePath);
            Console.WriteLine($"Loading blocks from: {filePath}");

            var blocksData = JsonSerializer.Deserialize<BlocksData>(json, options);
            Blocks = blocksData?.Blocks ?? new List<BlockData>();

            Console.WriteLine($"Loaded {Blocks.Count} blocks");
            ValidateLoadedBlocks();
        }
        catch (Exception ex)
        {
            throw new Exception($"Ошибка загрузки блоков: {ex.Message}");
        }
    }

    private void ValidateLoadedGeometries()
    {
        Console.WriteLine($"Validating {Geometries.Count} geometries...");

        foreach (var geometry in Geometries)
        {
            Console.WriteLine($"Geometry: {geometry.GeometryType ?? "NULL"}, Faces: {geometry.Faces?.Count ?? 0}");

            if (geometry.Faces != null)
            {
                foreach (var face in geometry.Faces)
                {
                    Console.WriteLine($"  Face: {face.Name ?? "NULL"}, Vertices: {face.Vertices?.Count ?? 0}, Indices: {face.Indices?.Count ?? 0}");

                    if (face.Vertices != null)
                    {
                        foreach (var vertex in face.Vertices)
                        {
                            string posStr = vertex.PositionArray != null ? $"[{string.Join(", ", vertex.PositionArray)}]" : "NULL";
                            string texStr = vertex.TexCoordsArray != null ? $"[{string.Join(", ", vertex.TexCoordsArray)}]" : "NULL";
                            Console.WriteLine($"    Vertex - Position: {posStr}, TexCoords: {texStr}");
                        }
                    }
                }
            }
        }
    }

    private void ValidateLoadedBlocks()
    {
        Console.WriteLine($"Validating {Blocks.Count} blocks...");

        foreach (var block in Blocks)
        {
            Console.WriteLine($"Block: {block.BlockName}, Geometry: {block.GeometryType}, Faces: {block.Faces?.Count ?? 0}");

            if (block.Faces != null)
            {
                foreach (var face in block.Faces)
                {
                    Console.WriteLine($"  Face: {face.FaceName}, Texture: ({face.TextureX}, {face.TextureZ})");
                }
            }
        }
    }

    public BlockData GetBlock(string blockName)
    {
        return Blocks.FirstOrDefault(b => b.BlockName == blockName);
    }

    public Geometry GetGeometryForBlock(string blockName)
    {
        var block = GetBlock(blockName);
        if (block == null) return null;

        return GetGeometry(block.GeometryType);
    }

    public Geometry GetGeometry(string geometryType)
    {
        return Geometries?.FirstOrDefault(g => g.GeometryType == geometryType);
    }

    public Face GetFace(string geometryType, string faceName)
    {
        var geometry = GetGeometry(geometryType);
        return geometry?.Faces?.FirstOrDefault(f => f.Name == faceName);
    }

    public List<string> GetGeometryTypes()
    {
        return Geometries?.Select(g => g.GeometryType).Where(t => !string.IsNullOrEmpty(t)).ToList() ?? new List<string>();
    }

    public List<string> GetBlockNames()
    {
        return Blocks?.Select(b => b.BlockName).Where(t => !string.IsNullOrEmpty(t)).ToList() ?? new List<string>();
    }

    public void SaveBlocksToJson(string filePath)
    {
        try
        {
            var options = new JsonSerializerOptions
            {
                PropertyNamingPolicy = JsonNamingPolicy.CamelCase,
                WriteIndented = true,
                Encoder = System.Text.Encodings.Web.JavaScriptEncoder.UnsafeRelaxedJsonEscaping
            };

            var blocksData = new BlocksData { Blocks = Blocks };
            string json = JsonSerializer.Serialize(blocksData, options);

            File.WriteAllText(filePath, json);
            Console.WriteLine($"Блоки сохранены в: {filePath}");
        }
        catch (Exception ex)
        {
            throw new Exception($"Ошибка сохранения блоков: {ex.Message}");
        }
    }

    public void SaveBlocksToJsonWithBackup(string filePath)
    {
        // Создаем backup если файл уже существует
        if (File.Exists(filePath))
        {
            string backupPath = filePath + ".backup";
            File.Copy(filePath, backupPath, true);
            Console.WriteLine($"Создан backup: {backupPath}");
        }

        SaveBlocksToJson(filePath);
    }
}