#include "worddialog.h"
#include "exampledialog.h"

#include <QLineEdit>
#include <QComboBox>
#include <QLabel>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDialogButtonBox>
#include <QPushButton>
#include <QMessageBox>

WordDialog::WordDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("📝 Thông tin từ");
    setMinimumWidth(420);

    wordEdit    = new QLineEdit;
    wordEdit->setPlaceholderText("Vd: 食べる");
    readingEdit = new QLineEdit;
    readingEdit->setPlaceholderText("Vd: たべる");
    meaningEdit = new QLineEdit;
    meaningEdit->setPlaceholderText("Vd: ăn");

    levelCombo = new QComboBox;
    levelCombo->setEditable(true);   // cho phep go "Trợ từ", "Từ láy"...
    levelCombo->addItems({"N5", "N4", "N3", "N2", "N1", "Trợ từ", "Từ láy"});

    typeEdit = new QLineEdit;
    typeEdit->setPlaceholderText("N / V / A ...");

    QFormLayout *form = new QFormLayout;
    form->setSpacing(12);
    form->addRow("Từ (kanji/kana):", wordEdit);
    form->addRow("Cách đọc:",        readingEdit);
    form->addRow("Nghĩa:",           meaningEdit);
    form->addRow("Cấp độ:",          levelCombo);
    form->addRow("Loại từ:",         typeEdit);

    exampleLabel = new QLabel;
    exampleLabel->setWordWrap(true);
    exampleLabel->setStyleSheet("color: gray;");
    updateExampleLabel();

    QPushButton *exampleBtn = new QPushButton("📖 Câu ví dụ...");
    connect(exampleBtn, &QPushButton::clicked, this, &WordDialog::onPickExample);

    QHBoxLayout *exampleRow = new QHBoxLayout;
    exampleRow->addWidget(exampleLabel, 1);
    exampleRow->addWidget(exampleBtn);

    QDialogButtonBox *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setObjectName("primaryButton");
    buttons->button(QDialogButtonBox::Ok)->setText("💾  Lưu");
    buttons->button(QDialogButtonBox::Cancel)->setText("Huỷ");

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(16);
    layout->addLayout(form);
    layout->addLayout(exampleRow);
    layout->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, this, [this]() {
        if (wordEdit->text().trimmed().isEmpty() ||
            readingEdit->text().trimmed().isEmpty() ||
            meaningEdit->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "Thiếu dữ liệu",
                                 "Từ, Cách đọc và Nghĩa không được để trống.");
            return;
        }
        accept();
    });
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

QString WordDialog::word() const    { return wordEdit->text().trimmed(); }
QString WordDialog::reading() const { return readingEdit->text().trimmed(); }
QString WordDialog::meaning() const { return meaningEdit->text().trimmed(); }
QString WordDialog::level() const   { return levelCombo->currentText().trimmed(); }
QString WordDialog::type() const    { return typeEdit->text().trimmed(); }

void WordDialog::setWord(const QString &value)    { wordEdit->setText(value); }
void WordDialog::setReading(const QString &value) { readingEdit->setText(value); }
void WordDialog::setMeaning(const QString &value) { meaningEdit->setText(value); }
void WordDialog::setLevel(const QString &value)   { levelCombo->setCurrentText(value); }
void WordDialog::setType(const QString &value)    { typeEdit->setText(value); }

void WordDialog::setExample(const QString &jp, const QString &vi)
{
    exampleJpValue = jp;
    exampleViValue = vi;
    updateExampleLabel();
}

void WordDialog::updateExampleLabel()
{
    exampleLabel->setText(exampleJpValue.isEmpty()
        ? "Chưa có câu ví dụ."
        : "Câu ví dụ: " + exampleJpValue + " — " + exampleViValue);
}

void WordDialog::onPickExample()
{
    const QString w = wordEdit->text().trimmed();
    if (w.isEmpty()) {
        QMessageBox::warning(this, "Thiếu dữ liệu", "Hãy nhập Từ trước khi tìm câu ví dụ.");
        return;
    }

    ExampleDialog dialog(w, this, exampleJpValue, exampleViValue);
    if (dialog.exec() == QDialog::Accepted)
        setExample(dialog.chosenJp(), dialog.chosenVi());
}
