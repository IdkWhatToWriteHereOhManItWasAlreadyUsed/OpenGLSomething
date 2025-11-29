
using System.Numerics;
using System.Dynamic; // Добавляем для ExpandoObject
using System.Windows.Forms; // Убедимся, что System.Windows.Forms доступен

namespace BlocksDataEditiorForOpenGLSomething
{
    public partial class Form1 : Form
    {
        private GeometryManager geometryManager = new GeometryManager();
        private Bitmap textureBitmap;
        private Bitmap originalTextureBitmap;
        private Face? currentlyHighlightedFace;
        private string? currentBlockName;
        private string? currentFaceName;
        private AppSettings appSettings;

        public Form1()
        {
            InitializeComponent();
            appSettings = AppSettings.Load();
            SetupEventHandlers();
        }

        private void SetupEventHandlers()
        {
            textureXTextBox.TextChanged += OnTextureCoordinateChanged;
            textureZTextBox.TextChanged += OnTextureCoordinateChanged;
        }

        private void Form1_Shown(object sender, EventArgs e)
        {
            LoadLastFiles();
        }

        private void LoadLastFiles()
        {
            var loadedFiles = new List<string>();

            // Загружаем текстуру
            if (!string.IsNullOrEmpty(appSettings.LastTexturePath) && File.Exists(appSettings.LastTexturePath))
            {
                try
                {
                    LoadTexture(appSettings.LastTexturePath, false);
                    loadedFiles.Add($"Текстура: {Path.GetFileName(appSettings.LastTexturePath)}");
                }
                catch (Exception ex)
                {
                    Console.WriteLine($"Ошибка загрузки последней текстуры: {ex.Message}");
                }
            }

            // Загружаем геометрии
            if (!string.IsNullOrEmpty(appSettings.LastGeometriesPath) && File.Exists(appSettings.LastGeometriesPath))
            {
                try
                {
                    geometryManager.LoadGeometriesFromJson(appSettings.LastGeometriesPath);
                    UpdateGeometryComboBox();
                    loadedFiles.Add($"Геометрии: {Path.GetFileName(appSettings.LastGeometriesPath)}");
                }
                catch (Exception ex)
                {
                    Console.WriteLine($"Ошибка загрузки последних геометрий: {ex.Message}");
                }
            }

            // Загружаем блоки
            if (!string.IsNullOrEmpty(appSettings.LastBlocksPath) && File.Exists(appSettings.LastBlocksPath))
            {
                try
                {
                    geometryManager.LoadBlocksFromJson(appSettings.LastBlocksPath);
                    UpdateBlocksComboBox();
                    loadedFiles.Add($"Блоки: {Path.GetFileName(appSettings.LastBlocksPath)}");
                }
                catch (Exception ex)
                {
                    Console.WriteLine($"Ошибка загрузки последних блоков: {ex.Message}");
                }
            }

            // Показываем сообщение о загруженных файлах
            if (loadedFiles.Count > 0)
            {
                string message = "Автоматически загружены файлы:\n" + string.Join("\n", loadedFiles);
                MessageBox.Show(message, "Загружены предыдущие файлы",
                              MessageBoxButtons.OK, MessageBoxIcon.Information);
            }
        }

        private void открытьToolStripMenuItem_Click(object sender, EventArgs e)
        {
            var openFileDialog = new OpenFileDialog();
            openFileDialog.Filter = "JSON files (*.json)|*.json|All files (*.*)|*.*";
            openFileDialog.Title = "Выберите файл геометрий";

            // Устанавливаем последний путь если есть
            if (!string.IsNullOrEmpty(appSettings.LastGeometriesPath))
            {
                openFileDialog.InitialDirectory = Path.GetDirectoryName(appSettings.LastGeometriesPath);
                openFileDialog.FileName = Path.GetFileName(appSettings.LastGeometriesPath);
            }

            if (openFileDialog.ShowDialog(this) == DialogResult.OK)
            {
                try
                {
                    geometryManager.LoadGeometriesFromJson(openFileDialog.FileName);
                    UpdateGeometryComboBox(); // Используем новый метод

                    // Сохраняем путь
                    appSettings.LastGeometriesPath = openFileDialog.FileName;
                    appSettings.Save();

                    MessageBox.Show($"Успешно загружены геометрии!\nФайл: {Path.GetFileName(openFileDialog.FileName)}\nГеометрий: {geometryManager.Geometries.Count}",
                                   "Успех", MessageBoxButtons.OK, MessageBoxIcon.Information);
                }
                catch (Exception ex)
                {
                    MessageBox.Show($"Ошибка загрузки геометрий: {ex.Message}");
                }
            }
        }

        private void geometryComboBox_SelectedIndexChanged(object sender, EventArgs e)
        {
            var selectedGeometry = geometryComboBox.SelectedItem?.ToString();
            if (string.IsNullOrEmpty(selectedGeometry)) return;

            faceComboBox.Items.Clear();

            var geometry = geometryManager.GetGeometry(selectedGeometry);
            if (geometry != null)
            {
                foreach (var face in geometry.Faces)
                {
                    faceComboBox.Items.Add(face.Name);
                }

                if (faceComboBox.Items.Count > 0)
                    faceComboBox.SelectedIndex = 0;
            }
        }

        private void открытьТекстурныйАтласToolStripMenuItem_Click(object sender, EventArgs e)
        {
            var openFileDialog = new OpenFileDialog();
            openFileDialog.Filter = "PNG files (*.png)|*.png|All files (*.*)|*.*";
            openFileDialog.Title = "Выберите текстуру атласа";

            // Устанавливаем последний путь если есть
            if (!string.IsNullOrEmpty(appSettings.LastTexturePath))
            {
                openFileDialog.InitialDirectory = Path.GetDirectoryName(appSettings.LastTexturePath);
                openFileDialog.FileName = Path.GetFileName(appSettings.LastTexturePath);
            }

            if (openFileDialog.ShowDialog(this) == DialogResult.OK)
            {
                LoadTexture(openFileDialog.FileName, true);
            }
        }

        private void LoadTexture(string filePath, bool showSuccessMessage = true)
        {
            try
            {
                textureBitmap?.Dispose();
                originalTextureBitmap?.Dispose();

                var originalImage = Image.FromFile(filePath);
                textureBitmap = new Bitmap(originalImage);
                originalTextureBitmap = new Bitmap(originalImage);

                texturePictureBox.Image = textureBitmap;
                currentlyHighlightedFace = null;

                // Сохраняем путь
                appSettings.LastTexturePath = filePath;
                appSettings.Save();

                if (showSuccessMessage)
                {
                    MessageBox.Show($"Текстура загружена успешно!\nФайл: {Path.GetFileName(filePath)}\nРазмер: {textureBitmap.Width}x{textureBitmap.Height}\nФормат: {textureBitmap.PixelFormat}",
                                   "Успех", MessageBoxButtons.OK, MessageBoxIcon.Information);
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show($"Ошибка загрузки текстуры: {ex.Message}", "Ошибка",
                               MessageBoxButtons.OK, MessageBoxIcon.Error);
            }
        }

        private void faceComboBox_SelectedIndexChanged(object sender, EventArgs e)
        {
            var selectedGeometry = geometryComboBox.SelectedItem?.ToString();
            var selectedFace = faceComboBox.SelectedItem?.ToString();

            if (string.IsNullOrEmpty(selectedGeometry) || string.IsNullOrEmpty(selectedFace))
                return;

            if (textureBitmap == null)
            {
                MessageBox.Show("Сначала загрузите текстуру!", "Внимание",
                               MessageBoxButtons.OK, MessageBoxIcon.Warning);
                return;
            }

            try
            {
                currentFaceName = selectedFace;
                UpdateTextureCoordinatesDisplay();
                HighlightCurrentFace();
            }
            catch (Exception ex)
            {
                MessageBox.Show($"Ошибка выделения грани: {ex.Message}", "Ошибка",
                               MessageBoxButtons.OK, MessageBoxIcon.Error);
            }
        }

        private void открытьДанныеБлоковToolStripMenuItem_Click(object sender, EventArgs e)
        {
            var openFileDialog = new OpenFileDialog();
            openFileDialog.Filter = "JSON files (*.json)|*.json|All files (*.*)|*.*";
            openFileDialog.Title = "Выберите файл блоков";

            // Устанавливаем последний путь если есть
            if (!string.IsNullOrEmpty(appSettings.LastBlocksPath))
            {
                openFileDialog.InitialDirectory = Path.GetDirectoryName(appSettings.LastBlocksPath);
                openFileDialog.FileName = Path.GetFileName(appSettings.LastBlocksPath);
            }

            if (openFileDialog.ShowDialog(this) == DialogResult.OK)
            {
                try
                {
                    geometryManager.LoadBlocksFromJson(openFileDialog.FileName);
                    UpdateBlocksComboBox();

                    // Сохраняем путь
                    appSettings.LastBlocksPath = openFileDialog.FileName;
                    appSettings.Save();

                    MessageBox.Show($"Успешно загружены блоки!\nФайл: {Path.GetFileName(openFileDialog.FileName)}\nБлоков: {geometryManager.Blocks.Count}",
                                   "Успех", MessageBoxButtons.OK, MessageBoxIcon.Information);
                }
                catch (Exception ex)
                {
                    MessageBox.Show($"Ошибка загрузки блоков: {ex.Message}");
                }
            }
        }

        private void UpdateGeometryComboBox()
        {
            geometryComboBox.Items.Clear();
            foreach (var geometry in geometryManager.Geometries)
            {
                geometryComboBox.Items.Add(geometry.GeometryType);
            }

            if (geometryComboBox.Items.Count > 0)
                geometryComboBox.SelectedIndex = 0;
        }

        private void blocksComboBox_SelectedIndexChanged(object sender, EventArgs e)
        {
            var selectedBlock = blocksComboBox.SelectedItem?.ToString();
            if (string.IsNullOrEmpty(selectedBlock)) return;

            currentBlockName = selectedBlock;
            ResetHighlight();

            var block = geometryManager.GetBlock(selectedBlock);
            if (block == null) return;

            var geometryIndex = geometryComboBox.Items.IndexOf(block.GeometryType);
            if (geometryIndex >= 0)
            {
                geometryComboBox.SelectedIndex = geometryIndex;
            }

            if (faceComboBox.Items.Count > 0)
            {
                faceComboBox.SelectedIndex = 0;
            }

            if (block != null)
            {
                isTransparentCheckBox.Checked = block.IsTransparent;
                isSolidCheckBox.Checked = block.IsSolid;
            }
            else
            {
                isTransparentCheckBox.Checked = false;
            }
        }

        private void UpdateBlocksComboBox()
        {
            blocksComboBox.Items.Clear();
            foreach (var blockName in geometryManager.GetBlockNames())
            {
                blocksComboBox.Items.Add(blockName);
            }

            if (blocksComboBox.Items.Count > 0)
                blocksComboBox.SelectedIndex = 0;
        }

        private void ResetHighlight()
        {
            if (originalTextureBitmap != null)
            {
                textureBitmap?.Dispose();
                textureBitmap = new Bitmap(originalTextureBitmap);
                texturePictureBox.Image = textureBitmap;
                currentlyHighlightedFace = null;
            }
            faceComboBox.SelectedIndex = -1;
            textureXTextBox.Text = "";
            textureZTextBox.Text = "";
        }

        private void UpdateTextureCoordinatesDisplay()
        {
            if (string.IsNullOrEmpty(currentBlockName) || string.IsNullOrEmpty(currentFaceName))
                return;

            var block = geometryManager.GetBlock(currentBlockName);
            if (block == null) return;

            var faceData = block.Faces?.FirstOrDefault(f => f.FaceName == currentFaceName);
            if (faceData == null) return;

            textureXTextBox.Text = faceData.TextureX.ToString();
            textureZTextBox.Text = faceData.TextureZ.ToString();
        }

        private void OnTextureCoordinateChanged(object sender, EventArgs e)
        {
            if (string.IsNullOrEmpty(currentBlockName) || string.IsNullOrEmpty(currentFaceName))
                return;

            if (int.TryParse(textureXTextBox.Text, out int x) && int.TryParse(textureZTextBox.Text, out int z))
            {
                if (x < 0 || x > 15 || z < 0 || z > 15)
                {
                    MessageBox.Show("Координаты должны быть в диапазоне от 0 до 15", "Ошибка",
                                   MessageBoxButtons.OK, MessageBoxIcon.Warning);
                    return;
                }

                UpdateBlockFaceTexture(currentBlockName, currentFaceName, x, z);
                HighlightCurrentFaceWithCustomCoords(x, z);
            }
        }

        private void UpdateBlockFaceTexture(string blockName, string faceName, int textureX, int textureZ)
        {
            var block = geometryManager.GetBlock(blockName);
            if (block == null) return;

            var faceData = block.Faces?.FirstOrDefault(f => f.FaceName == faceName);
            if (faceData != null)
            {
                faceData.TextureX = textureX;
                faceData.TextureZ = textureZ;
            }
        }

        private void HighlightCurrentFace()
        {
            if (string.IsNullOrEmpty(currentBlockName) || string.IsNullOrEmpty(currentFaceName))
                return;

            if (textureBitmap == null) return;

            try
            {
                var block = geometryManager.GetBlock(currentBlockName);
                if (block == null) return;

                var faceData = block.Faces?.FirstOrDefault(f => f.FaceName == currentFaceName);
                if (faceData == null) return;

                TextureHighlighter.HighlightBlockFaceOnTexture(
                    geometryManager,
                    currentBlockName,
                    currentFaceName,
                    ref textureBitmap,
                    originalTextureBitmap);

                texturePictureBox.Image = textureBitmap;
            }
            catch (Exception ex)
            {
                MessageBox.Show($"Ошибка подсветки грани: {ex.Message}", "Ошибка",
                               MessageBoxButtons.OK, MessageBoxIcon.Error);
            }
        }

        private void HighlightCurrentFaceWithCustomCoords(int textureX, int textureZ)
        {
            if (string.IsNullOrEmpty(currentBlockName) || string.IsNullOrEmpty(currentFaceName))
                return;

            if (textureBitmap == null) return;

            try
            {
                TextureHighlighter.HighlightBlockFaceWithCustomCoords(
                    geometryManager,
                    currentBlockName,
                    currentFaceName,
                    textureX,
                    textureZ,
                    ref textureBitmap,
                    originalTextureBitmap);

                texturePictureBox.Image = textureBitmap;
            }
            catch (Exception ex)
            {
                MessageBox.Show($"Ошибка подсветки грани: {ex.Message}", "Ошибка",
                               MessageBoxButtons.OK, MessageBoxIcon.Error);
            }
        }

        protected override void OnFormClosed(FormClosedEventArgs e)
        {
            textureBitmap?.Dispose();
            originalTextureBitmap?.Dispose();
            base.OnFormClosed(e);
        }

        // Добавим пункт меню для очистки кеша
        private void очиститьКешПутейToolStripMenuItem_Click(object sender, EventArgs e)
        {
            appSettings = new AppSettings();
            appSettings.Save();
            MessageBox.Show("Кеш путей очищен!", "Информация",
                          MessageBoxButtons.OK, MessageBoxIcon.Information);
        }

        private void addBlockButton_Click(object sender, EventArgs e)
        {
            AddNewBlock();
        }

        private void AddNewBlock()
        {
            // Проверяем, загружены ли геометрии
            if (geometryManager.Geometries.Count == 0)
            {
                MessageBox.Show("Сначала загрузите файл геометрий!", "Ошибка",
                              MessageBoxButtons.OK, MessageBoxIcon.Warning);
                return;
            }

            using (var addBlockForm = new AddBlockForm(geometryManager))
            {
                if (addBlockForm.ShowDialog(this) == DialogResult.OK)
                {
                    if (addBlockForm.NewBlock != null)
                    {
                        // Добавляем новый блок в менеджер
                        geometryManager.Blocks.Add(addBlockForm.NewBlock);

                        // Обновляем комбобокс блоков
                        UpdateBlocksComboBox();

                        // Выбираем новый блок
                        blocksComboBox.SelectedItem = addBlockForm.NewBlock.BlockName;

                        MessageBox.Show($"Блок '{addBlockForm.NewBlock.BlockName}' успешно создан!",
                                      "Успех", MessageBoxButtons.OK, MessageBoxIcon.Information);
                    }
                }
            }
        }

        private void сохранитьБлокиToolStripMenuItem_Click(object sender, EventArgs e)
        {
            SaveBlocks();
        }

        private void SaveBlocks()
        {
            if (geometryManager.Blocks.Count == 0)
            {
                MessageBox.Show("Нет блоков для сохранения!", "Внимание",
                              MessageBoxButtons.OK, MessageBoxIcon.Warning);
                return;
            }

            using (var saveFileDialog = new SaveFileDialog())
            {
                saveFileDialog.Filter = "JSON files (*.json)|*.json|All files (*.*)|*.*";
                saveFileDialog.Title = "Сохранить блоки";
                saveFileDialog.DefaultExt = "json";

                // Устанавливаем последний путь если есть
                if (!string.IsNullOrEmpty(appSettings.LastBlocksPath))
                {
                    saveFileDialog.InitialDirectory = Path.GetDirectoryName(appSettings.LastBlocksPath);
                    saveFileDialog.FileName = Path.GetFileName(appSettings.LastBlocksPath);
                }
                else
                {
                    saveFileDialog.FileName = "blocks.json";
                }

                if (saveFileDialog.ShowDialog(this) == DialogResult.OK)
                {
                    try
                    {
                        // Сохраняем с созданием backup
                        geometryManager.SaveBlocksToJsonWithBackup(saveFileDialog.FileName);

                        // Обновляем последний путь
                        appSettings.LastBlocksPath = saveFileDialog.FileName;
                        appSettings.Save();

                        MessageBox.Show($"Блоки успешно сохранены!\nФайл: {Path.GetFileName(saveFileDialog.FileName)}\nСохранено блоков: {geometryManager.Blocks.Count}",
                                      "Успех", MessageBoxButtons.OK, MessageBoxIcon.Information);
                    }
                    catch (Exception ex)
                    {
                        MessageBox.Show($"Ошибка сохранения блоков: {ex.Message}", "Ошибка",
                                      MessageBoxButtons.OK, MessageBoxIcon.Error);
                    }
                }
            }
        }

        private bool isEditingCoords = false;

        private void editCoordsButton_Click(object sender, EventArgs e)
        {
            StartCoordinateSelection();
        }

        private void StartCoordinateSelection()
        {
            if (textureBitmap == null)
            {
                MessageBox.Show("Сначала загрузите текстуру!", "Внимание",
                              MessageBoxButtons.OK, MessageBoxIcon.Warning);
                return;
            }

            if (string.IsNullOrEmpty(currentBlockName) || string.IsNullOrEmpty(currentFaceName))
            {
                MessageBox.Show("Сначала выберите блок и грань!", "Внимание",
                              MessageBoxButtons.OK, MessageBoxIcon.Warning);
                return;
            }

            // Блокируем контролы
            SetControlsEnabled(false);

            // Включаем режим редактирования
            isEditingCoords = true;

            // Меняем текст кнопки
            editCoordsButton.Text = "Отмена выбора";

            // Подписываемся на клик по картинке
            texturePictureBox.MouseDown += TexturePictureBox_MouseDown;
            texturePictureBox.Cursor = Cursors.Cross;
            return;
            MessageBox.Show("Кликните на текстуре чтобы выбрать координаты. Нажмите 'Отмена выбора' для отмены.",
                           "Выбор координат", MessageBoxButtons.OK, MessageBoxIcon.Information);
        }

        private void CancelCoordinateSelection()
        {
            // Разблокируем контролы
            SetControlsEnabled(true);

            // Выключаем режим редактирования
            isEditingCoords = false;

            // Возвращаем текст кнопки
            editCoordsButton.Text = "Выбрать на текстуре";

            // Отписываемся от клика
            texturePictureBox.MouseDown -= TexturePictureBox_MouseDown;
            texturePictureBox.Cursor = Cursors.Default;
        }

        private void TexturePictureBox_MouseDown(object sender, MouseEventArgs e)
        {
            if (!isEditingCoords) return;

            try
            {
                // Получаем координаты клика относительно изображения
                var textureCoords = GetTextureCoordinatesFromClick(e.Location);
                if (textureCoords.HasValue)
                {
                    int x = textureCoords.Value.X;
                    int z = textureCoords.Value.Y;

                    // Устанавливаем значения в текстовые поля
                    textureXTextBox.Text = x.ToString();
                    textureZTextBox.Text = z.ToString();

                    // Автоматически применяем изменения
                    UpdateBlockFaceTexture(currentBlockName, currentFaceName, x, z);
                    HighlightCurrentFaceWithCustomCoords(x, z);
                }
            }
            finally
            {
                // Всегда завершаем режим редактирования
                CancelCoordinateSelection();
            }
        }

        private (int X, int Y)? GetTextureCoordinatesFromClick(Point clickPoint)
        {
            if (texturePictureBox.Image == null) return null;

            // Получаем реальные размеры изображения в PictureBox
            var imageSize = texturePictureBox.Image.Size;
            var displayRect = GetImageDisplayRectangle();

            // Проверяем, что клик внутри изображения
            if (!displayRect.Contains(clickPoint))
                return null;

            // Вычисляем координаты относительно изображения
            float relativeX = (clickPoint.X - displayRect.X) / (float)displayRect.Width;
            float relativeY = (clickPoint.Y - displayRect.Y) / (float)displayRect.Height;

            // Преобразуем в координаты текстуры (0-15)
            int textureX = (int)(relativeX * 16);
            int textureZ = (int)(relativeY * 16);

            // Ограничиваем диапазон
            textureX = Math.Clamp(textureX, 0, 15);
            textureZ = Math.Clamp(textureZ, 0, 15);

            return (textureX, textureZ);
        }

        private Rectangle GetImageDisplayRectangle()
        {
            if (texturePictureBox.Image == null) return Rectangle.Empty;

            var imageSize = texturePictureBox.Image.Size;
            var clientSize = texturePictureBox.ClientSize;

            // Вычисляем прямоугольник отображения с учетом SizeMode.Zoom
            float imageAspect = imageSize.Width / (float)imageSize.Height;
            float clientAspect = clientSize.Width / (float)clientSize.Height;

            Rectangle displayRect;

            if (imageAspect > clientAspect)
            {
                // Изображение шире контрола
                int height = (int)(clientSize.Width / imageAspect);
                int y = (clientSize.Height - height) / 2;
                displayRect = new Rectangle(0, y, clientSize.Width, height);
            }
            else
            {
                // Изображение выше контрола
                int width = (int)(clientSize.Height * imageAspect);
                int x = (clientSize.Width - width) / 2;
                displayRect = new Rectangle(x, 0, width, clientSize.Height);
            }

            return displayRect;
        }

        private void SetControlsEnabled(bool enabled)
        {
            // Блокируем/разблокируем основные контролы
            geometryComboBox.Enabled = enabled;
            faceComboBox.Enabled = enabled;
            blocksComboBox.Enabled = enabled;
            textureXTextBox.Enabled = enabled;
            textureZTextBox.Enabled = enabled;
            addBlockButton.Enabled = enabled;
        }

        private void deleteBlockButton_Click(object sender, EventArgs e)
        {
            DeleteBlock();
        }

        private void DeleteBlock()
        {
            // Проверяем, есть ли блоки для удаления
            if (geometryManager.Blocks.Count == 0)
            {
                MessageBox.Show("Нет блоков для удаления!", "Внимание",
                              MessageBoxButtons.OK, MessageBoxIcon.Warning);
                return;
            }

            using (var deleteBlockForm = new DeleteBlockForm(geometryManager))
            {
                if (deleteBlockForm.ShowDialog(this) == DialogResult.OK)
                {
                    if (!string.IsNullOrEmpty(deleteBlockForm.SelectedBlockName))
                    {
                        string blockName = deleteBlockForm.SelectedBlockName;

                        // Удаляем блок из коллекции
                        var blockToRemove = geometryManager.GetBlock(blockName);
                        if (blockToRemove != null)
                        {
                            geometryManager.Blocks.Remove(blockToRemove);

                            // Обновляем интерфейс
                            UpdateBlocksComboBox();

                            // Сбрасываем выделение если удалили текущий блок
                            if (currentBlockName == blockName)
                            {
                                ResetHighlight();
                                currentBlockName = null;
                                currentFaceName = null;
                            }

                            MessageBox.Show($"Блок '{blockName}' успешно удален!",
                                          "Успех", MessageBoxButtons.OK, MessageBoxIcon.Information);
                        }
                    }
                }
            }
        }

        // --- Новый функционал для редактирования свойств геометрии ---

        // Добавим новый пункт меню "Редактировать свойства геометрии"
        private void редактироватьСвойстваГеометрииToolStripMenuItem_Click(object sender, EventArgs e)
        {
            ShowPropertiesForSelectedGeometry();
        }

        private void ShowPropertiesForSelectedGeometry()
        {
        }


        private void IsTransparentCheckBox_CheckedChanged(object sender, EventArgs e)
        {
            if (string.IsNullOrEmpty(currentBlockName)) return;

            var block = geometryManager.GetBlock(currentBlockName);
            if (block != null)
            {
                block.IsTransparent = isTransparentCheckBox.Checked;
            }
        }


        private void IsSolidCheckBox_CheckedChanged(object sender, EventArgs e)
        {
            if (string.IsNullOrEmpty(currentBlockName)) return;

            var block = geometryManager.GetBlock(currentBlockName);
            if (block != null)
            {
                block.IsSolid = isTransparentCheckBox.Checked;
            }
        }
    }


}