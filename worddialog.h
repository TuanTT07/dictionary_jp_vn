#ifndef WORDDIALOG_H
#define WORDDIALOG_H

#include <QDialog>

class QLineEdit;
class QComboBox;

// Hop thoai dung chung cho THEM MOI va SUA (khop cot: word, reading, meaning, level, type).
class WordDialog : public QDialog
{
    Q_OBJECT

public:
    explicit WordDialog(QWidget *parent = nullptr);

    QString word() const;
    QString reading() const;
    QString meaning() const;
    QString level() const;
    QString type() const;
    QString exampleJp() const { return exampleJpValue; }
    QString exampleVi() const { return exampleViValue; }

    void setWord(const QString &value);
    void setReading(const QString &value);
    void setMeaning(const QString &value);
    void setLevel(const QString &value);
    void setType(const QString &value);
    void setExample(const QString &jp, const QString &vi);

private:
    void onPickExample();
    void updateExampleLabel();

    QLineEdit *wordEdit    = nullptr;
    QLineEdit *readingEdit = nullptr;
    QLineEdit *meaningEdit = nullptr;
    QComboBox *levelCombo  = nullptr;   // editable: chon N5..N1 hoac go khac
    QLineEdit *typeEdit    = nullptr;

    class QLabel *exampleLabel = nullptr;
    QString exampleJpValue;
    QString exampleViValue;
};

#endif // WORDDIALOG_H
