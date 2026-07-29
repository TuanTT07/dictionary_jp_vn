#include "mainwindow.h"
#include "worddialog.h"
#include "worddetaildialog.h"
#include "exampledialog.h"
#include "databasemanager.h"
#include "duplicateimportdialog.h"
#include "dictionarymodel.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QTableView>
#include <QHeaderView>
#include <QMessageBox>
#include <QFileDialog>
#include <QSqlTableModel>
#include <QSqlRecord>
#include <QSqlError>
#include <QSet>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUi();

    model = new DictionaryModel(this);
    model->setTable("words");
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    model->setSort(0, Qt::DescendingOrder);   // id giam dan -> tu moi them/sua len dau
    if (!model->select())
        QMessageBox::warning(this, "Lỗi", "Không tải được dữ liệu:\n" + model->lastError().text());

    // Cot: 0 id (an) | 1 word | 2 reading | 3 meaning | 4 level | 5 type
    model->setHeaderData(1, Qt::Horizontal, "Từ");
    model->setHeaderData(2, Qt::Horizontal, "Cách đọc");
    model->setHeaderData(3, Qt::Horizontal, "Nghĩa");
    model->setHeaderData(4, Qt::Horizontal, "Cấp độ");
    model->setHeaderData(5, Qt::Horizontal, "Loại");

    tableView->setModel(model);
    tableView->hideColumn(0);
    tableView->hideColumn(model->fieldIndex("example_jp"));
    tableView->hideColumn(model->fieldIndex("example_vi"));
    tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // Nhap DUP (double-click) vao 1 dong -> mo cua so chi tiet + cach viet Kanji.
    // Neu muon mo bang 1 lan nhap, doi &QTableView::doubleClicked -> &QTableView::clicked
    connect(tableView, &QTableView::doubleClicked, this, &MainWindow::onShowDetail);

    refresh();
}

void MainWindow::setupUi()
{
    setWindowTitle("Từ Điển Nhật - Việt");
    resize(1080, 720);

    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QLabel *titleLabel = new QLabel("📖 Từ Điển Nhật - Việt");
    titleLabel->setObjectName("titleLabel");

    searchEdit = new QLineEdit;
    searchEdit->setPlaceholderText("Nhập từ, cách đọc hoặc nghĩa...");

    levelFilter = new QComboBox;
    levelFilter->addItems({"Tất cả", "N5", "N4", "N3", "N2", "N1", "Trợ từ", "Từ láy"});

    QHBoxLayout *searchRow = new QHBoxLayout;
    searchRow->addWidget(searchEdit, 1);
    searchRow->addWidget(new QLabel("Cấp độ:"));
    searchRow->addWidget(levelFilter);

    tableView = new QTableView;
    tableView->setAlternatingRowColors(true);
    tableView->verticalHeader()->setVisible(false);
    tableView->verticalHeader()->setDefaultSectionSize(34);

    QPushButton *addBtn    = new QPushButton("➕  Thêm");
    QPushButton *editBtn   = new QPushButton("✏️  Sửa");
    QPushButton *delBtn    = new QPushButton("🗑️  Xoá");
    QPushButton *detailBtn = new QPushButton("🔎  Chi tiết");
    QPushButton *importBtn = new QPushButton("📂  Import CSV");

    addBtn->setObjectName("primaryButton");
    delBtn->setObjectName("dangerButton");

    QHBoxLayout *buttonRow = new QHBoxLayout;
    buttonRow->addWidget(addBtn);
    buttonRow->addWidget(editBtn);
    buttonRow->addWidget(delBtn);
    buttonRow->addWidget(detailBtn);
    buttonRow->addStretch();
    buttonRow->addWidget(importBtn);

    QVBoxLayout *layout = new QVBoxLayout(central);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(12);
    layout->addWidget(titleLabel);
    layout->addLayout(searchRow);
    layout->addWidget(tableView, 1);
    layout->addLayout(buttonRow);

    connect(searchEdit,  &QLineEdit::textChanged,        this, &MainWindow::onSearch);
    connect(levelFilter, &QComboBox::currentTextChanged, this, &MainWindow::onSearch);
    connect(addBtn,      &QPushButton::clicked, this, &MainWindow::onAdd);
    connect(editBtn,     &QPushButton::clicked, this, &MainWindow::onEdit);
    connect(delBtn,      &QPushButton::clicked, this, &MainWindow::onDelete);
    connect(importBtn,   &QPushButton::clicked, this, &MainWindow::onImportCsv);
    // Nut "Chi tiet" mo chi tiet cho dong dang chon
    connect(detailBtn,   &QPushButton::clicked, this, [this]() {
        onShowDetail(tableView->currentIndex());
    });
}

void MainWindow::refresh()
{
    if (!model->select()) {
        QMessageBox::warning(this, "Lỗi", "Không tải được dữ liệu:\n" + model->lastError().text());
        return;
    }
    while (model->canFetchMore())   // nap het thay vi gioi han 256 dong
        model->fetchMore();
}

void MainWindow::onSearch()
{
    const QString keyword = searchEdit->text().trimmed();
    model->setSearchKeyword(keyword);   // de model sap xep theo do khop khi tim kiem

    QStringList conditions;

    if (!keyword.isEmpty()) {
        // Escape ky tu dai dien cua LIKE (\ % _) de tim dung nghia den (khong coi la wildcard),
        // roi moi escape ' cho chuoi SQL. Them ESCAPE '\' de SQLite hieu tien to \.
        QString kw = keyword;
        kw.replace("\\", "\\\\").replace("%", "\\%").replace("_", "\\_");
        kw.replace("'", "''");
        conditions << QString(
            "(word LIKE '%%1%' ESCAPE '\\' OR reading LIKE '%%1%' ESCAPE '\\' "
            "OR meaning LIKE '%%1%' ESCAPE '\\')").arg(kw);
    }

    // So theo index (0 = "Tất cả") thay vi so chuoi, tranh sai lech dau/khong dau.
    if (levelFilter->currentIndex() != 0) {
        QString level = levelFilter->currentText();
        level.replace("'", "''");   // phong truong hop sau nay combobox tro thanh editable
        conditions << QString("level = '%1'").arg(level);
    }

    model->setFilter(conditions.join(" AND "));
    refresh();
}

void MainWindow::onAdd()
{
    WordDialog dialog(this);
    if (dialog.exec() != QDialog::Accepted)
        return;

    if (DatabaseManager::keyExists(dialog.word(), dialog.reading())) {
        const auto ans = QMessageBox::question(
            this, "Từ đã tồn tại",
            QString("Từ \"%1\" (%2) đã có trong database.\nVẫn muốn thêm thành 1 bản ghi mới?")
                .arg(dialog.word(), dialog.reading()),
            QMessageBox::Yes | QMessageBox::No);
        if (ans != QMessageBox::Yes)
            return;
    }

    // Neu nguoi dung chua tu chon cau vi du nao qua nut trong WordDialog,
    // tu dong goi y 1 lan truoc khi luu tu moi.
    QString exampleJp = dialog.exampleJp();
    QString exampleVi = dialog.exampleVi();
    if (exampleJp.isEmpty()) {
        ExampleDialog exampleDialog(dialog.word(), this);
        if (exampleDialog.exec() == QDialog::Accepted) {
            exampleJp = exampleDialog.chosenJp();
            exampleVi = exampleDialog.chosenVi();
        }
    }

    QSqlRecord record = model->record();
    record.setValue("word",       dialog.word());
    record.setValue("reading",    dialog.reading());
    record.setValue("meaning",    dialog.meaning());
    record.setValue("level",      dialog.level());
    record.setValue("type",       dialog.type());
    record.setValue("example_jp", exampleJp);
    record.setValue("example_vi", exampleVi);

    if (model->insertRecord(-1, record) && model->submitAll()) {
        refresh();
    } else {
        model->revertAll();
        QMessageBox::warning(this, "Lỗi", "Không thêm được:\n" + model->lastError().text());
    }
}

void MainWindow::onEdit()
{
    const QModelIndex index = tableView->currentIndex();
    if (!index.isValid()) {
        QMessageBox::information(this, "Chọn từ", "Hãy chọn một từ để sữa.");
        return;
    }

    const int row = index.row();
    QSqlRecord record = model->record(row);

    WordDialog dialog(this);
    dialog.setWord(record.value("word").toString());
    dialog.setReading(record.value("reading").toString());
    dialog.setMeaning(record.value("meaning").toString());
    dialog.setLevel(record.value("level").toString());
    dialog.setType(record.value("type").toString());
    dialog.setExample(record.value("example_jp").toString(), record.value("example_vi").toString());

    if (dialog.exec() != QDialog::Accepted)
        return;

    const int id = record.value("id").toInt();
    if (DatabaseManager::keyExists(dialog.word(), dialog.reading(), id)) {
        const auto ans = QMessageBox::question(
            this, "Từ đã tồn tại",
            QString("Từ \"%1\" (%2) đã có ở dòng khác.\nVẫn muốn lưu?")
                .arg(dialog.word(), dialog.reading()),
            QMessageBox::Yes | QMessageBox::No);
        if (ans != QMessageBox::Yes)
            return;
    }

    record.setValue("word",       dialog.word());
    record.setValue("reading",    dialog.reading());
    record.setValue("meaning",    dialog.meaning());
    record.setValue("level",      dialog.level());
    record.setValue("type",       dialog.type());
    record.setValue("example_jp", dialog.exampleJp());
    record.setValue("example_vi", dialog.exampleVi());

    if (model->setRecord(row, record) && model->submitAll()) {
        refresh();
    } else {
        model->revertAll();
        QMessageBox::warning(this, "Lỗi", "Không cập nhật được:\n" + model->lastError().text());
    }
}

void MainWindow::onDelete()
{
    const QModelIndex index = tableView->currentIndex();
    if (!index.isValid()) {
        QMessageBox::information(this, "Chon tu", "Hay chon mot tu de xoa.");
        return;
    }

    if (QMessageBox::question(this, "Xác nhận", "Xoá từ đã chọn?") != QMessageBox::Yes)
        return;

    model->removeRow(index.row());
    if (model->submitAll()) {
        refresh();
    } else {
        model->revertAll();
        QMessageBox::warning(this, "Lối", "Không xoá được:\n" + model->lastError().text());
    }
}

void MainWindow::onShowDetail(const QModelIndex &index)
{
    if (!index.isValid()) {
        QMessageBox::information(this, "Chon từ", "Hãy chọn một từ để xem chi tiết.");
        return;
    }

    const QSqlRecord r = model->record(index.row());
    WordDetailDialog dlg(r.value("id").toInt(),
                         r.value("word").toString(),
                         r.value("reading").toString(),
                         r.value("meaning").toString(),
                         r.value("level").toString(),
                         r.value("type").toString(),
                         r.value("example_jp").toString(),
                         r.value("example_vi").toString(),
                         this);
    dlg.exec();
    refresh();   // cau vi du co the da duoc doi truc tiep xuong DB tu trong dialog
}

void MainWindow::onImportCsv()
{
    const QString path = QFileDialog::getOpenFileName(
        this, "Chon file CSV", QString(), "CSV files (*.csv);;All files (*)");
    if (path.isEmpty())
        return;

    const QList<WordEntry> parsed = DatabaseManager::parseCsvFile(path);
    if (parsed.isEmpty()) {
        QMessageBox::warning(this, "Import", "Không đọc được dữ liệu từ file này.");
        return;
    }

    // Tach ra tu nao da co san (trong DB hoac trung ngay trong file CSV) va tu nao moi.
    const QSet<QString> existingKeys = DatabaseManager::loadExistingKeys();
    QSet<QString> seenInFile;
    QList<WordEntry> toInsert;
    QList<WordEntry> duplicates;

    for (const WordEntry &entry : parsed) {
        const QString key = DatabaseManager::dedupKey(entry.word, entry.reading);
        if (existingKeys.contains(key) || seenInFile.contains(key)) {
            duplicates << entry;
        } else {
            toInsert << entry;
            seenInFile.insert(key);
        }
    }

    int added = DatabaseManager::insertWords(toInsert);

    // Voi tu bi trung, hoi nguoi dung muon them tu nao.
    if (!duplicates.isEmpty()) {
        DuplicateImportDialog dlg(duplicates, this);
        if (dlg.exec() == QDialog::Accepted)
            added += DatabaseManager::insertWords(dlg.selectedEntries());
    }

    refresh();
    QMessageBox::information(this, "Import", QString("Đã thêm %1 từ.").arg(added));
}
