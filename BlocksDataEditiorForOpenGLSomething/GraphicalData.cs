using System.Collections.Generic;
using System.Numerics;
using System.Text.Json.Serialization;

public class Vertex
{
    [JsonPropertyName("position")]
    public float[] PositionArray { get; set; }

    [JsonPropertyName("tex_coords")]
    public float[] TexCoordsArray { get; set; }

    [JsonIgnore]
    public Vector3 Position => PositionArray != null && PositionArray.Length == 3
        ? new Vector3(PositionArray[0], PositionArray[1], PositionArray[2])
        : Vector3.Zero;

    [JsonIgnore]
    public Vector2 TexCoords => TexCoordsArray != null && TexCoordsArray.Length == 2
        ? new Vector2(TexCoordsArray[0], TexCoordsArray[1])
        : Vector2.Zero;
}

public class Face
{
    [JsonPropertyName("name")]
    public string Name { get; set; }

    [JsonPropertyName("vertices")]
    public List<Vertex> Vertices { get; set; } = new List<Vertex>();

    [JsonPropertyName("indices")]
    public List<int> Indices { get; set; } = new List<int>();
}

public class Geometry
{
    [JsonPropertyName("geometry_type")]
    public string GeometryType { get; set; }

    [JsonPropertyName("faces")]
    public List<Face> Faces { get; set; } = new List<Face>();

    [JsonPropertyName("can_cull_faces")]
    public List<string> CanCullFaces { get; set; } = new List<string>();
}

public class GeometriesData
{
    [JsonPropertyName("geometries")]
    public List<Geometry> Geometries { get; set; } = new List<Geometry>();
}

public class BlockFaceData
{
    [JsonPropertyName("face_name")]
    public string FaceName { get; set; }

    [JsonPropertyName("texture_x")]
    public int TextureX { get; set; }

    [JsonPropertyName("texture_z")]
    public int TextureZ { get; set; }
}

public class BlockData
{
    [JsonPropertyName("block_name")]
    public string BlockName { get; set; } = string.Empty;
    
    [JsonPropertyName("geometry_type")]
    public string GeometryType { get; set; } = string.Empty;
    
    [JsonPropertyName("faces")]
    public List<BlockFaceData> Faces { get; set; } = new List<BlockFaceData>();
    [JsonPropertyName("is_transparent")]
    public bool IsTransparent { get; set; } = false;
    [JsonPropertyName("is_solid")]
    public bool IsSolid { get; set; } = true;
}

public class BlocksData
{
    [JsonPropertyName("blocks")]
    public List<BlockData> Blocks { get; set; } = new List<BlockData>();
}