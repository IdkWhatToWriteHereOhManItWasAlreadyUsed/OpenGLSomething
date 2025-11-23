
using Label = System.Windows.Forms.Label;

namespace BlocksDataEditiorForOpenGLSomething
{

    public partial class AddBlockForm
    {
        private System.ComponentModel.IContainer components = null;
        private TextBox blockNameTextBox;
        private ComboBox geometryComboBox;
        private Button okButton;
        private Button cancelButton;
        private Label blockNameLabel;
        private Label geometryLabel;

        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        private void InitializeComponent()
        {
            this.blockNameLabel = new Label();
            this.geometryLabel = new Label();
            this.blockNameTextBox = new TextBox();
            this.geometryComboBox = new ComboBox();
            this.okButton = new Button();
            this.cancelButton = new Button();
            this.SuspendLayout();

            // blockNameLabel
            this.blockNameLabel.Location = new Point(12, 15);
            this.blockNameLabel.Size = new Size(100, 20);
            this.blockNameLabel.Text = "Название блока:";
            this.blockNameLabel.TextAlign = ContentAlignment.MiddleLeft;

            // geometryLabel
            this.geometryLabel.Location = new Point(12, 45);
            this.geometryLabel.Size = new Size(100, 20);
            this.geometryLabel.Text = "Тип геометрии:";
            this.geometryLabel.TextAlign = ContentAlignment.MiddleLeft;

            // blockNameTextBox
            this.blockNameTextBox.Location = new Point(118, 15);
            this.blockNameTextBox.Size = new Size(200, 20);
            this.blockNameTextBox.TabIndex = 0;

            // geometryComboBox
            this.geometryComboBox.DropDownStyle = ComboBoxStyle.DropDownList;
            this.geometryComboBox.Location = new Point(118, 45);
            this.geometryComboBox.Size = new Size(200, 21);
            this.geometryComboBox.TabIndex = 1;

            // okButton
            this.okButton.Location = new Point(162, 80);
            this.okButton.Size = new Size(75, 25);
            this.okButton.Text = "OK";
            this.okButton.TabIndex = 2;
            this.okButton.UseVisualStyleBackColor = true;
            this.okButton.Click += okButton_Click;

            // cancelButton
            this.cancelButton.Location = new Point(243, 80);
            this.cancelButton.Size = new Size(75, 25);
            this.cancelButton.Text = "Отмена";
            this.cancelButton.TabIndex = 3;
            this.cancelButton.UseVisualStyleBackColor = true;
            this.cancelButton.Click += cancelButton_Click;

            // AddBlockForm
            this.ClientSize = new Size(330, 120);
            this.Controls.AddRange(new Control[] {
            this.blockNameLabel,
            this.geometryLabel,
            this.blockNameTextBox,
            this.geometryComboBox,
            this.okButton,
            this.cancelButton
        });
            this.FormBorderStyle = FormBorderStyle.FixedDialog;
            this.MaximizeBox = false;
            this.MinimizeBox = false;
            this.StartPosition = FormStartPosition.CenterParent;
            this.Text = "Добавить новый блок";
            this.ResumeLayout(false);
            this.PerformLayout();
        }
    }
}

namespace BlocksDataEditiorForOpenGLSomething
{
    public partial class AddBlockForm : Form
    {
        private GeometryManager geometryManager;
        public BlockData? NewBlock { get; private set; }

        public AddBlockForm(GeometryManager geometryManager)
        {
            InitializeComponent();
            this.geometryManager = geometryManager;
            InitializeControls();
        }

        private void InitializeControls()
        {
            // Заполняем комбобокс геометриями
            geometryComboBox.Items.Clear();
            foreach (var geometry in geometryManager.Geometries)
            {
                geometryComboBox.Items.Add(geometry.GeometryType);
            }

            if (geometryComboBox.Items.Count > 0)
                geometryComboBox.SelectedIndex = 0;
        }

        private void okButton_Click(object sender, EventArgs e)
        {
            if (string.IsNullOrWhiteSpace(blockNameTextBox.Text))
            {
                MessageBox.Show("Введите название блока!", "Ошибка",
                              MessageBoxButtons.OK, MessageBoxIcon.Warning);
                return;
            }

            if (geometryComboBox.SelectedItem == null)
            {
                MessageBox.Show("Выберите тип геометрии!", "Ошибка",
                              MessageBoxButtons.OK, MessageBoxIcon.Warning);
                return;
            }

            // Проверяем, нет ли уже блока с таким именем
            if (geometryManager.GetBlock(blockNameTextBox.Text.Trim()) != null)
            {
                MessageBox.Show("Блок с таким именем уже существует!", "Ошибка",
                              MessageBoxButtons.OK, MessageBoxIcon.Warning);
                return;
            }

            // Создаем новый блок
            NewBlock = new BlockData
            {
                BlockName = blockNameTextBox.Text.Trim(),
                GeometryType = geometryComboBox.SelectedItem.ToString(),
                Faces = new List<BlockFaceData>()
            };

            // Создаем грани по умолчанию (все координаты 0,0)
            var geometry = geometryManager.GetGeometry(NewBlock.GeometryType);
            if (geometry != null)
            {
                foreach (var face in geometry.Faces)
                {
                    NewBlock.Faces.Add(new BlockFaceData
                    {
                        FaceName = face.Name,
                        TextureX = 0,
                        TextureZ = 0
                    });
                }
            }

            DialogResult = DialogResult.OK;
            Close();
        }

        private void cancelButton_Click(object sender, EventArgs e)
        {
            DialogResult = DialogResult.Cancel;
            Close();
        }
    }
}