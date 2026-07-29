#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QLineEdit;
class QComboBox;
class QTableView;
class QModelIndex;
class DictionaryModel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onSearch();                             // tim kiem + loc theo cap do
    void onAdd();                                // them tu moi
    void onEdit();                               // sua tu dang chon
    void onDelete();                             // xoa tu dang chon
    void onImportCsv();                          // import du lieu tu file CSV
    void onShowDetail(const QModelIndex &index); // hien chi tiet + cach viet Kanji

private:
    void setupUi();
    void refresh();

    QLineEdit       *searchEdit = nullptr;
    QComboBox       *levelFilter = nullptr;
    QTableView      *tableView  = nullptr;
    DictionaryModel *model      = nullptr;
};

#endif // MAINWINDOW_H
