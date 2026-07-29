#include "duplicateimportdialog.h"

#include <QTableWidget>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QCheckBox>
#include <QVBoxLayout>
#include <QLabel>
#include <QDialogButtonBox>
#include <QPushButton>

DuplicateImportDialog::DuplicateImportDialog(const QList<WordEntry> &duplicates, QWidget *parent)
    : QDialog(parent), entries(duplicates)
{
    setWindowTitle("Từ bị trùng");
    setMinimumSize(560, 420);

    QLabel *info = new QLabel(QString(
        "Có %1 từ trong file CSV trùng với từ đã có (cùng cách đọc).\n"
        "Tick chọn từ nào bạn vẫn muốn thêm vào (sẽ tạo thêm 1 bản ghi mới):")
        .arg(entries.size()));

    auto *selectAllBox = new QCheckBox("Chọn tất cả");

    // Cot 0 la checkbox that (QCheckBox rieng), de nhin va de bam hon la
    // checkbox nho nhung trong QTableWidgetItem.
    table = new QTableWidget(entries.size(), 6);
    table->setHorizontalHeaderLabels({"Chọn", "Từ", "Cách đọc", "Nghĩa", "Cấp độ", "Loại"});
    table->verticalHeader()->setVisible(false);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    for (int col = 1; col < 6; ++col)
        table->horizontalHeader()->setSectionResizeMode(col, QHeaderView::Stretch);

    for (int row = 0; row < entries.size(); ++row) {
        const WordEntry &e = entries.at(row);

        auto *checkBox = new QCheckBox;
        auto *checkHolder = new QWidget;
        auto *checkLayout = new QHBoxLayout(checkHolder);
        checkLayout->addWidget(checkBox);
        checkLayout->setAlignment(Qt::AlignCenter);
        checkLayout->setContentsMargins(0, 0, 0, 0);
        table->setCellWidget(row, 0, checkHolder);

        table->setItem(row, 1, new QTableWidgetItem(e.word));
        table->setItem(row, 2, new QTableWidgetItem(e.reading));
        table->setItem(row, 3, new QTableWidgetItem(e.meaning));
        table->setItem(row, 4, new QTableWidgetItem(e.level));
        table->setItem(row, 5, new QTableWidgetItem(e.type));
    }

    // Bam vao bat ky o nao trong dong (ngoai cot checkbox) cung tick/bo tick duoc,
    // khong bat buoc phai bam trung vao o checkbox nho.
    connect(table, &QTableWidget::cellClicked, this, [this](int row, int column) {
        if (column == 0)
            return;
        auto *checkBox = table->cellWidget(row, 0)->findChild<QCheckBox *>();
        checkBox->setChecked(!checkBox->isChecked());
    });

    connect(selectAllBox, &QCheckBox::toggled, this, [this](bool checked) {
        for (int row = 0; row < table->rowCount(); ++row)
            table->cellWidget(row, 0)->findChild<QCheckBox *>()->setChecked(checked);
    });

    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setObjectName("primaryButton");
    buttons->button(QDialogButtonBox::Ok)->setText("➕  Thêm mục đã chọn");
    buttons->button(QDialogButtonBox::Cancel)->setText("Bỏ qua tất cả");

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(12);
    layout->addWidget(info);
    layout->addWidget(selectAllBox);
    layout->addWidget(table, 1);
    layout->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

QList<WordEntry> DuplicateImportDialog::selectedEntries() const
{
    QList<WordEntry> selected;
    for (int row = 0; row < table->rowCount(); ++row) {
        auto *checkBox = table->cellWidget(row, 0)->findChild<QCheckBox *>();
        if (checkBox->isChecked())
            selected << entries.at(row);
    }
    return selected;
}
