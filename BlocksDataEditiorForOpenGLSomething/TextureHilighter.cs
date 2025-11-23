namespace BlocksDataEditiorForOpenGLSomething
{
    public class TextureHighlighter
    {
        public static void HighlightFaceOnTexture(Face face, ref Bitmap textureBitmap, Bitmap originalTextureBitmap)
        {
            if (originalTextureBitmap == null || face?.Vertices == null)
                return;

            textureBitmap?.Dispose();
            textureBitmap = new Bitmap(originalTextureBitmap);

            using (var graphics = Graphics.FromImage(textureBitmap))
            {
                graphics.SmoothingMode = System.Drawing.Drawing2D.SmoothingMode.AntiAlias;

                var baseUVCoords = TextureHelper.GetBaseFaceUVCoordinates(face);
                if (baseUVCoords.Count < 2) return;

                var points = TextureHelper.ConvertUVToPixelPoints(baseUVCoords, textureBitmap.Width, textureBitmap.Height);
                if (points.Length < 2) return;

                using (var fillBrush = new SolidBrush(Color.FromArgb(80, Color.Red)))
                {
                    graphics.FillPolygon(fillBrush, points);
                }

                using (var outlinePen = new Pen(Color.Red, 3))
                {
                    graphics.DrawPolygon(outlinePen, points);
                }
            }
        }

        public static void HighlightBlockFaceOnTexture(GeometryManager geometryManager, string blockName, string faceName, ref Bitmap textureBitmap, Bitmap originalTextureBitmap)
        {
            if (originalTextureBitmap == null) return;

            var uvCoords = TextureHelper.GetBlockFaceUVCoords(geometryManager, blockName, faceName);
            if (uvCoords.Count < 3) return;

            textureBitmap?.Dispose();
            textureBitmap = new Bitmap(originalTextureBitmap);

            using (var graphics = Graphics.FromImage(textureBitmap))
            {
                graphics.SmoothingMode = System.Drawing.Drawing2D.SmoothingMode.AntiAlias;

                var points = TextureHelper.ConvertUVToPixelPoints(uvCoords, textureBitmap.Width, textureBitmap.Height);
                if (points.Length < 3) return;

                using (var fillBrush = new SolidBrush(Color.FromArgb(80, Color.Red)))
                {
                    graphics.FillPolygon(fillBrush, points);
                }

                using (var outlinePen = new Pen(Color.Red, 3))
                {
                    graphics.DrawPolygon(outlinePen, points);
                }

                var block = geometryManager.GetBlock(blockName);
                var faceData = block?.Faces?.FirstOrDefault(f => f.FaceName == faceName);

                if (faceData != null)
                {
                    using (var textBrush = new SolidBrush(Color.White))
                    using (var font = new Font("Arial", 14, FontStyle.Bold))
                    {
                        var center = TextureHelper.GetPolygonCenter(points);
                        string info = $"{blockName}\n{faceName}\n({faceData.TextureX}, {faceData.TextureZ})";
                        graphics.DrawString(info, font, textBrush, center.X, center.Y - 40);
                    }
                }
            }
        }

        public static void HighlightBlockFaceWithCustomCoords(GeometryManager geometryManager, string blockName, string faceName, int textureX, int textureZ, ref Bitmap textureBitmap, Bitmap originalTextureBitmap)
        {
            if (originalTextureBitmap == null) return;

            var block = geometryManager.GetBlock(blockName);
            if (block == null) return;

            var geometry = geometryManager.GetGeometry(block.GeometryType);
            var geometryFace = geometry?.Faces?.FirstOrDefault(f => f.Name == faceName);
            if (geometryFace?.Vertices == null) return;

            var baseUVCoords = TextureHelper.GetBaseFaceUVCoordinates(geometryFace);
            var uvCoords = TextureHelper.ApplyBlockOffsetToUVCoords(baseUVCoords, textureX, textureZ);

            // Отладочная информация
            TextureHelper.DebugUVCoordinates(baseUVCoords, uvCoords, textureX, textureZ);

            if (uvCoords.Count < 3) return;

            textureBitmap?.Dispose();
            textureBitmap = new Bitmap(originalTextureBitmap);

            using (var graphics = Graphics.FromImage(textureBitmap))
            {
                graphics.SmoothingMode = System.Drawing.Drawing2D.SmoothingMode.AntiAlias;

                var points = TextureHelper.ConvertUVToPixelPoints(uvCoords, textureBitmap.Width, textureBitmap.Height);
                if (points.Length < 3) return;

                using (var fillBrush = new SolidBrush(Color.FromArgb(80, Color.Green)))
                {
                    graphics.FillPolygon(fillBrush, points);
                }

                using (var outlinePen = new Pen(Color.Green, 3))
                {
                    graphics.DrawPolygon(outlinePen, points);
                }

                using (var textBrush = new SolidBrush(Color.White))
                using (var font = new Font("Arial", 10, FontStyle.Bold))
                {
                    var center = TextureHelper.GetPolygonCenter(points);
                    string info = $"{blockName}\n{faceName}\n({textureX}, {textureZ})";
                    graphics.DrawString(info, font, textBrush, center.X, center.Y - 40);
                }
            }
        }
    }
}