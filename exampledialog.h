#ifndef EXAMPLEDIALOG_H
#define EXAMPLEDIALOG_H

#include <QDialog>
#include <QList>
#include "tatoebaclient.h"

class QLabel;
class QListWidget;
class QStackedWidget;
class QPushButton;

// Hop thoai goi y cau vi du (Tatoeba) cho 1 tu: tu dong tim khi mo, cho phep
// dong y cau goi y dau tien, chon 1 cau khac trong danh sach, hoac bo qua.
// Neu truyen san currentJp/currentVi (tu da co cau vi du), hien them lua chon
// "Giu nguyen" de khong doi gi ca.
class ExampleDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ExampleDialog(const QString &word, QWidget *parent = nullptr,
                            const QString &currentJp = QString(),
                            const QString &currentVi = QString());

    // Chi doc khi exec() == Accepted. Rejected (Bo qua) nghia la "khong doi gi ca".
    // Ca 2 rong (kem Accepted) nghia la nguoi dung chu dong xoa cau vi du.
    QString chosenJp() const { return resultJp; }
    QString chosenVi() const { return resultVi; }

private:
    void showLoading();
    void showResults(const QList<ExampleSentence> &results);
    void showError(const QString &message);
    void showList();
    void acceptSentence(const ExampleSentence &sentence);
    void acceptCleared();

    TatoebaClient *client = nullptr;
    QList<ExampleSentence> fetched;
    bool hasCurrent = false;

    QString resultJp;
    QString resultVi;

    QStackedWidget *stack = nullptr;
    QLabel *statusLabel     = nullptr;   // trang "dang tai" / loi
    QLabel *suggestionLabel = nullptr;   // hien cau goi y hang dau
    QListWidget *listWidget = nullptr;   // danh sach cac cau con lai de chon
};

#endif // EXAMPLEDIALOG_H
