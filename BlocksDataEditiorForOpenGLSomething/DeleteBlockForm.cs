using System.Windows.Forms;

namespace BlocksDataEditiorForOpenGLSomething
{
    public partial class DeleteBlockForm : Form
    {
        private GeometryManager geometryManager;
        public string? SelectedBlockName { get; private set; }

        public DeleteBlockForm(GeometryManager geometryManager)
        {
            InitializeComponent();
            this.geometryManager = geometryManager;
            InitializeControls();
        }

        private void InitializeControls()
        {
            // Заполняем список блоков
            blocksListBox.Items.Clear();
            foreach (var blockName in geometryManager.GetBlockNames())
            {
                blocksListBox.Items.Add(blockName);
            }

            if (blocksListBox.Items.Count > 0)
                blocksListBox.SelectedIndex = 0;
        }

        private void deleteButton_Click(object sender, EventArgs e)
        {
            if (blocksListBox.SelectedItem == null)
            {
                MessageBox.Show("Выберите блок для удаления!", "Ошибка",
                              MessageBoxButtons.OK, MessageBoxIcon.Warning);
                return;
            }

            string blockName = blocksListBox.SelectedItem.ToString();

            // Подтверждение удаления
            var result = MessageBox.Show($"Вы уверены, что хотите удалить блок '{blockName}'?",
                                       "Подтверждение удаления",
                                       MessageBoxButtons.YesNo, MessageBoxIcon.Warning);

            if (result == DialogResult.Yes)
            {
                SelectedBlockName = blockName;
                DialogResult = DialogResult.OK;
                Close();
            }
        }

        private void cancelButton_Click(object sender, EventArgs e)
        {
            DialogResult = DialogResult.Cancel;
            Close();
        }

        private void blocksListBox_SelectedIndexChanged(object sender, EventArgs e)
        {
            // Можно добавить предпросмотр информации о блоке
            if (blocksListBox.SelectedItem != null)
            {
                string blockName = blocksListBox.SelectedItem.ToString();
                var block = geometryManager.GetBlock(blockName);
                if (block != null)
                {
                    blockInfoLabel.Text = $"Геометрия: {block.GeometryType}\nГраней: {block.Faces?.Count ?? 0}";
                }
            }
        }
    }


    partial class DeleteBlockForm
    {
        private System.ComponentModel.IContainer components = null;
        private ListBox blocksListBox;
        private Button deleteButton;
        private Button cancelButton;
        private Label selectBlockLabel;
        private Label blockInfoLabel;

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
            this.selectBlockLabel = new Label();
            this.blocksListBox = new ListBox();
            this.deleteButton = new Button();
            this.cancelButton = new Button();
            this.blockInfoLabel = new Label();
            this.SuspendLayout();

            // selectBlockLabel
            this.selectBlockLabel.Location = new Point(12, 15);
            this.selectBlockLabel.Size = new Size(200, 20);
            this.selectBlockLabel.Text = "Выберите блок для удаления:";
            this.selectBlockLabel.TextAlign = ContentAlignment.MiddleLeft;

            // blocksListBox
            this.blocksListBox.Location = new Point(12, 40);
            this.blocksListBox.Size = new Size(250, 150);
            this.blocksListBox.TabIndex = 0;
            this.blocksListBox.SelectedIndexChanged += blocksListBox_SelectedIndexChanged;

            // blockInfoLabel
            this.blockInfoLabel.Location = new Point(12, 200);
            this.blockInfoLabel.Size = new Size(250, 40);
            this.blockInfoLabel.Text = "Выберите блок для просмотра информации";
            this.blockInfoLabel.TextAlign = ContentAlignment.MiddleLeft;
            this.blockInfoLabel.BorderStyle = BorderStyle.FixedSingle;

            // deleteButton
            this.deleteButton.Location = new Point(107, 250);
            this.deleteButton.Size = new Size(75, 25);
            this.deleteButton.Text = "Удалить";
            this.deleteButton.TabIndex = 1;
            this.deleteButton.UseVisualStyleBackColor = true;
            this.deleteButton.Click += deleteButton_Click;

            // cancelButton
            this.cancelButton.Location = new Point(188, 250);
            this.cancelButton.Size = new Size(75, 25);
            this.cancelButton.Text = "Отмена";
            this.cancelButton.TabIndex = 2;
            this.cancelButton.UseVisualStyleBackColor = true;
            this.cancelButton.Click += cancelButton_Click;

            // DeleteBlockForm
            this.ClientSize = new Size(275, 290);
            this.Controls.AddRange(new Control[] {
            this.selectBlockLabel,
            this.blocksListBox,
            this.blockInfoLabel,
            this.deleteButton,
            this.cancelButton
        });
            this.FormBorderStyle = FormBorderStyle.FixedDialog;
            this.MaximizeBox = false;
            this.MinimizeBox = false;
            this.StartPosition = FormStartPosition.CenterParent;
            this.Text = "Удаление блока";
            this.ResumeLayout(false);
        }
    }
}
