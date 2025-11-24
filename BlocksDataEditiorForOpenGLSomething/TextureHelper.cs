using System.Numerics;

namespace BlocksDataEditiorForOpenGLSomething
{
    public static class TextureHelper
    {
        public static List<Vector2> GetBaseFaceUVCoordinates(Face face)
        {
            var baseCoords = new List<Vector2>();

            foreach (var vertex in face.Vertices)
            {
                if (vertex?.TexCoordsArray != null && vertex.TexCoordsArray.Length == 2)
                {
                    var texCoord = new Vector2(vertex.TexCoordsArray[0], vertex.TexCoordsArray[1]);
                    baseCoords.Add(texCoord);
                }
            }

            return baseCoords;
        }

        public static List<Vector2> ApplyBlockOffsetToUVCoords(List<Vector2> baseUVCoords, int textureX, int textureZ)
        {
            var result = new List<Vector2>();

            float tileSize = 1.0f / 16.0f; // 0.0625
            float offsetX = textureX * tileSize;
            float offsetZ = textureZ * tileSize;

            // Находим минимальные и максимальные UV координаты для нормализации
            float minU = baseUVCoords.Min(uv => uv.X);
            float maxU = baseUVCoords.Max(uv => uv.X);
            float minV = baseUVCoords.Min(uv => uv.Y);
            float maxV = baseUVCoords.Max(uv => uv.Y);

            // Вычисляем размер исходного UV прямоугольника
            float widthU = maxU - minU;
            float heightV = maxV - minV;

            foreach (var uv in baseUVCoords)
            {
                // Нормализуем UV координаты относительно их собственного диапазона
                // и масштабируем до размера тайла, затем применяем смещение
                float normalizedU = (uv.X - minU) / widthU;
                float normalizedV = (uv.Y - minV) / heightV;

                float u = (normalizedU * tileSize) + offsetX;
                float v = (normalizedV * tileSize) + offsetZ;

                result.Add(new Vector2(u, v));
            }

            return result;
        }

        public static List<Vector2> GetBlockFaceUVCoords(GeometryManager geometryManager, string blockName, string faceName)
        {
            var block = geometryManager.GetBlock(blockName);
            if (block == null) return new List<Vector2>();

            var faceData = block.Faces?.FirstOrDefault(f => f.FaceName == faceName);
            if (faceData == null) return new List<Vector2>();

            var geometry = geometryManager.GetGeometry(block.GeometryType);
            var geometryFace = geometry?.Faces?.FirstOrDefault(f => f.Name == faceName);
            if (geometryFace?.Vertices == null) return new List<Vector2>();

            var baseUVCoords = GetBaseFaceUVCoordinates(geometryFace);
            return ApplyBlockOffsetToUVCoords(baseUVCoords, faceData.TextureX, faceData.TextureZ);
        }

        public static PointF[] ConvertUVToPixelPoints(List<Vector2> uvCoords, int textureWidth, int textureHeight)
        {
            return uvCoords.Select(uv =>
            {
                float x = uv.X * textureWidth;
                float y = uv.Y * textureHeight;
                return new PointF(x, y);
            }).ToArray();
        }

        public static PointF GetPolygonCenter(PointF[] points)
        {
            if (points.Length == 0) return PointF.Empty;

            float centerX = points.Average(p => p.X);
            float centerY = points.Average(p => p.Y);
            return new PointF(centerX, centerY);
        }

        // Метод для отладки - показывает информацию о UV координатах
        public static void DebugUVCoordinates(List<Vector2> baseCoords, List<Vector2> transformedCoords, int textureX, int textureZ)
        {
            Console.WriteLine($"Координаты блока: ({textureX}, {textureZ})");
            Console.WriteLine("Базовые UV координаты:");
            foreach (var uv in baseCoords)
            {
                Console.WriteLine($"  ({uv.X:F4}, {uv.Y:F4})");
            }

            Console.WriteLine("Преобразованные UV координаты:");
            foreach (var uv in transformedCoords)
            {
                Console.WriteLine($"  ({uv.X:F4}, {uv.Y:F4})");
            }

            float minU = baseCoords.Min(uv => uv.X);
            float maxU = baseCoords.Max(uv => uv.X);
            float minV = baseCoords.Min(uv => uv.Y);
            float maxV = baseCoords.Max(uv => uv.Y);

            Console.WriteLine($"Диапазон базовых UV: U[{minU:F4}-{maxU:F4}], V[{minV:F4}-{maxV:F4}]");
        }
    }
}