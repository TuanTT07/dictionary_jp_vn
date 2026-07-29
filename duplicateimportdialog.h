#ifndef DUPLICATEIMPORTDIALOG_H
#define DUPLICATEIMPORTDIALOG_H

#include <QDialog>
#include <QList>

#include "databasemanager.h"

class QTableWidget;
class QCheckBox;

// Hop thoai hien danh sach cac tu bi trung (da co trong DB hoac trung trong
// chinh file CSV) khi import, cho nguoi dung tick chon tu nao van muon them.
class DuplicateImportDialog : public QDialog
{
    Q_OBJECT

public:
    explicit DuplicateImportDialog(const QList<WordEntry> &duplicates, QWidget *parent = nullptr);

    // Danh sach cac tu da duoc tick chon de them vao DB.
    QList<WordEntry> selectedEntries() const;

private:
    QList<WordEntry> entries;
    QTableWidget *table = nullptr;
};

#endif // DUPLICATEIMPORTDIALOG_H
