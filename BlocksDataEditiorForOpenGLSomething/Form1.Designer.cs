// Form1.Designer.cs (обновлённый)

namespace BlocksDataEditiorForOpenGLSomething
{
    partial class Form1
    {
        /// <summary>
        ///  Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        ///  Clean up any resources being used.
        /// </summary>
        /// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer generated code

        /// <summary>
        ///  Required method for Designer support - do not modify
        ///  the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            menuStrip1 = new MenuStrip();
            файлToolStripMenuItem = new ToolStripMenuItem();
            открытьToolStripMenuItem = new ToolStripMenuItem();
            открытьДанныеБлоковToolStripMenuItem = new ToolStripMenuItem();
            открытьТекстурныйАтласToolStripMenuItem = new ToolStripMenuItem();
            сохранитьБлокиToolStripMenuItem = new ToolStripMenuItem();
            geometryComboBox = new ComboBox();
            label1 = new Label();
            label2 = new Label();
            faceComboBox = new ComboBox();
            texturePictureBox = new PictureBox();
            label3 = new Label();
            blocksComboBox = new ComboBox();
            textureXTextBox = new TextBox();
            textureZTextBox = new TextBox();
            label4 = new Label();
            label5 = new Label();
            addBlockButton = new Button();
            editCoordsButton = new Button();
            deleteBlockButton = new Button();
            isTransparentCheckBox = new CheckBox();
            isSolidCheckBox = new CheckBox();
            menuStrip1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)texturePictureBox).BeginInit();
            SuspendLayout();
            // 
            // menuStrip1
            // 
            menuStrip1.ImageScalingSize = new Size(20, 20);
            menuStrip1.Items.AddRange(new ToolStripItem[] { файлToolStripMenuItem });
            menuStrip1.Location = new Point(0, 0);
            menuStrip1.Name = "menuStrip1";
            menuStrip1.Size = new Size(1057, 28);
            menuStrip1.TabIndex = 0;
            menuStrip1.Text = "menuStrip1";
            // 
            // файлToolStripMenuItem
            // 
            файлToolStripMenuItem.DropDownItems.AddRange(new ToolStripItem[] { открытьToolStripMenuItem, открытьДанныеБлоковToolStripMenuItem, открытьТекстурныйАтласToolStripMenuItem, сохранитьБлокиToolStripMenuItem });
            файлToolStripMenuItem.Name = "файлToolStripMenuItem";
            файлToolStripMenuItem.Size = new Size(59, 24);
            файлToolStripMenuItem.Text = "Файл";
            // 
            // открытьToolStripMenuItem
            // 
            открытьToolStripMenuItem.Name = "открытьToolStripMenuItem";
            открытьToolStripMenuItem.Size = new Size(286, 26);
            открытьToolStripMenuItem.Text = "Открыть данные геометрии";
            открытьToolStripMenuItem.Click += открытьToolStripMenuItem_Click;
            // 
            // открытьДанныеБлоковToolStripMenuItem
            // 
            открытьДанныеБлоковToolStripMenuItem.Name = "открытьДанныеБлоковToolStripMenuItem";
            открытьДанныеБлоковToolStripMenuItem.Size = new Size(286, 26);
            открытьДанныеБлоковToolStripMenuItem.Text = "Открыть данные блоков";
            открытьДанныеБлоковToolStripMenuItem.Click += открытьДанныеБлоковToolStripMenuItem_Click;
            // 
            // открытьТекстурныйАтласToolStripMenuItem
            // 
            открытьТекстурныйАтласToolStripMenuItem.Name = "открытьТекстурныйАтласToolStripMenuItem";
            открытьТекстурныйАтласToolStripMenuItem.Size = new Size(286, 26);
            открытьТекстурныйАтласToolStripMenuItem.Text = "Открыть текстурный атлас";
            открытьТекстурныйАтласToolStripMenuItem.Click += открытьТекстурныйАтласToolStripMenuItem_Click;
            // 
            // сохранитьБлокиToolStripMenuItem
            // 
            сохранитьБлокиToolStripMenuItem.Name = "сохранитьБлокиToolStripMenuItem";
            сохранитьБлокиToolStripMenuItem.Size = new Size(286, 26);
            сохранитьБлокиToolStripMenuItem.Text = "Сохранить блоки";
            сохранитьБлокиToolStripMenuItem.Click += сохранитьБлокиToolStripMenuItem_Click;
            // 
            // geometryComboBox
            // 
            geometryComboBox.FormattingEnabled = true;
            geometryComboBox.Location = new Point(49, 82);
            geometryComboBox.Name = "geometryComboBox";
            geometryComboBox.Size = new Size(151, 28);
            geometryComboBox.TabIndex = 1;
            geometryComboBox.SelectedIndexChanged += geometryComboBox_SelectedIndexChanged;
            // 
            // label1
            // 
            label1.AutoSize = true;
            label1.Location = new Point(49, 46);
            label1.Name = "label1";
            label1.Size = new Size(84, 20);
            label1.TabIndex = 2;
            label1.Text = "geometries";
            // 
            // label2
            // 
            label2.AutoSize = true;
            label2.Location = new Point(50, 223);
            label2.Name = "label2";
            label2.Size = new Size(43, 20);
            label2.TabIndex = 3;
            label2.Text = "faces";
            // 
            // faceComboBox
            // 
            faceComboBox.FormattingEnabled = true;
            faceComboBox.Location = new Point(50, 260);
            faceComboBox.Name = "faceComboBox";
            faceComboBox.Size = new Size(151, 28);
            faceComboBox.TabIndex = 4;
            faceComboBox.SelectedIndexChanged += faceComboBox_SelectedIndexChanged;
            // 
            // texturePictureBox
            // 
            texturePictureBox.BackColor = SystemColors.ControlDark;
            texturePictureBox.Location = new Point(245, 12);
            texturePictureBox.Name = "texturePictureBox";
            texturePictureBox.Size = new Size(800, 800);
            texturePictureBox.SizeMode = PictureBoxSizeMode.Zoom;
            texturePictureBox.TabIndex = 5;
            texturePictureBox.TabStop = false;
            // 
            // label3
            // 
            label3.AutoSize = true;
            label3.Location = new Point(49, 132);
            label3.Name = "label3";
            label3.Size = new Size(51, 20);
            label3.TabIndex = 6;
            label3.Text = "blocks";
            // 
            // blocksComboBox
            // 
            blocksComboBox.FormattingEnabled = true;
            blocksComboBox.Location = new Point(50, 181);
            blocksComboBox.Name = "blocksComboBox";
            blocksComboBox.Size = new Size(151, 28);
            blocksComboBox.TabIndex = 7;
            blocksComboBox.SelectedIndexChanged += blocksComboBox_SelectedIndexChanged;
            // 
            // textureXTextBox
            // 
            textureXTextBox.Location = new Point(49, 354);
            textureXTextBox.Name = "textureXTextBox";
            textureXTextBox.Size = new Size(125, 27);
            textureXTextBox.TabIndex = 8;
            textureXTextBox.TextChanged += OnTextureCoordinateChanged;
            // 
            // textureZTextBox
            // 
            textureZTextBox.Location = new Point(49, 423);
            textureZTextBox.MaxLength = 3;
            textureZTextBox.Name = "textureZTextBox";
            textureZTextBox.Size = new Size(125, 27);
            textureZTextBox.TabIndex = 9;
            textureZTextBox.TextChanged += OnTextureCoordinateChanged;
            // 
            // label4
            // 
            label4.AutoSize = true;
            label4.Location = new Point(49, 400);
            label4.Name = "label4";
            label4.Size = new Size(100, 20);
            label4.TabIndex = 10;
            label4.Text = "face texture Z";
            // 
            // label5
            // 
            label5.AutoSize = true;
            label5.Location = new Point(49, 331);
            label5.Name = "label5";
            label5.Size = new Size(100, 20);
            label5.TabIndex = 11;
            label5.Text = "face texture X";
            // 
            // addBlockButton
            // 
            addBlockButton.Location = new Point(49, 567);
            addBlockButton.Name = "addBlockButton";
            addBlockButton.Size = new Size(94, 29);
            addBlockButton.TabIndex = 12;
            addBlockButton.Text = "Add block";
            addBlockButton.UseVisualStyleBackColor = true;
            addBlockButton.Click += addBlockButton_Click;
            // 
            // editCoordsButton
            // 
            editCoordsButton.Location = new Point(49, 532);
            editCoordsButton.Name = "editCoordsButton";
            editCoordsButton.Size = new Size(138, 29);
            editCoordsButton.TabIndex = 14;
            editCoordsButton.Text = "Edit";
            editCoordsButton.UseVisualStyleBackColor = true;
            editCoordsButton.Click += editCoordsButton_Click;
            // 
            // deleteBlockButton
            // 
            deleteBlockButton.Location = new Point(49, 619);
            deleteBlockButton.Name = "deleteBlockButton";
            deleteBlockButton.Size = new Size(94, 29);
            deleteBlockButton.TabIndex = 15;
            deleteBlockButton.Text = "Delete block";
            deleteBlockButton.UseVisualStyleBackColor = true;
            deleteBlockButton.Click += deleteBlockButton_Click;
            // 
            // isTransparentCheckBox
            // 
            isTransparentCheckBox.Location = new Point(50, 480);
            isTransparentCheckBox.Name = "isTransparentCheckBox";
            isTransparentCheckBox.Size = new Size(150, 20);
            isTransparentCheckBox.TabIndex = 16;
            isTransparentCheckBox.Text = "Is Transparent";
            isTransparentCheckBox.CheckedChanged += IsTransparentCheckBox_CheckedChanged;
            // 
            // isSolidCheckBox
            // 
            isSolidCheckBox.Location = new Point(50, 506);
            isSolidCheckBox.Name = "isSolidCheckBox";
            isSolidCheckBox.Size = new Size(150, 20);
            isSolidCheckBox.TabIndex = 0;
            isSolidCheckBox.Text = "Is Solid";
            isSolidCheckBox.CheckedChanged += IsSolidCheckBox_CheckedChanged;
            // 
            // Form1
            // 
            AutoScaleDimensions = new SizeF(8F, 20F);
            AutoScaleMode = AutoScaleMode.Font;
            ClientSize = new Size(1057, 827);
            Controls.Add(deleteBlockButton);
            Controls.Add(editCoordsButton);
            Controls.Add(addBlockButton);
            Controls.Add(label5);
            Controls.Add(label4);
            Controls.Add(textureZTextBox);
            Controls.Add(textureXTextBox);
            Controls.Add(blocksComboBox);
            Controls.Add(label3);
            Controls.Add(texturePictureBox);
            Controls.Add(faceComboBox);
            Controls.Add(label2);
            Controls.Add(label1);
            Controls.Add(geometryComboBox);
            Controls.Add(menuStrip1);
            Controls.Add(isTransparentCheckBox);
            Controls.Add(isSolidCheckBox);
            MainMenuStrip = menuStrip1;
            Name = "Form1";
            Text = "Редактор графических данных блоков";
            Shown += Form1_Shown;
            menuStrip1.ResumeLayout(false);
            menuStrip1.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)texturePictureBox).EndInit();
            ResumeLayout(false);
            PerformLayout();
        }

        #endregion


        private CheckBox isTransparentCheckBox;
        private CheckBox isSolidCheckBox;
        private MenuStrip menuStrip1;
        private ToolStripMenuItem файлToolStripMenuItem;
        private ToolStripMenuItem открытьToolStripMenuItem;
        private ComboBox geometryComboBox;
        private Label label1;
        private Label label2;
        private ComboBox faceComboBox;
        private PictureBox texturePictureBox;
        private ToolStripMenuItem открытьДанныеБлоковToolStripMenuItem;
        private ToolStripMenuItem открытьТекстурныйАтласToolStripMenuItem;
        private Label label3;
        private ComboBox blocksComboBox;
        private TextBox textureXTextBox;
        private TextBox textureZTextBox;
        private Label label4;
        private Label label5;
        private Button addBlockButton;
        private ToolStripMenuItem сохранитьБлокиToolStripMenuItem;
        private Button editTextureXButton;
        private Button editCoordsButton;
        private Button deleteBlockButton;
        // --- Конец нового поля ---
    }
}