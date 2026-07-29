#ifndef WORDDETAILDIALOG_H
#define WORDDETAILDIALOG_H

#include <QDialog>
#include <QList>
#include <QByteArray>

class QNetworkAccessManager;
class QVBoxLayout;
class QLabel;

// Cua so chi tiet 1 tu:
//  - Thong tin co ban lay tu DB (tu, cach doc, nghia, cap do, loai, cau vi du)
//  - Voi moi ky tu Kanji: goi API de lay CACH VIET (thu tu net, tu KanjiVG)
//    va thong tin chu (so net, am On/Kun, nghia, tu kanjiapi.dev)
//  - Cho phep lay/doi cau vi du (Tatoeba) ngay tai day, ghi thang xuong DB.
class WordDetailDialog : public QDialog
{
    Q_OBJECT

public:
    WordDetailDialog(int id,
                     const QString &word,
                     const QString &reading,
                     const QString &meaning,
                     const QString &level,
                     const QString &type,
                     const QString &exampleJp,
                     const QString &exampleVi,
                     QWidget *parent = nullptr);

private:
    void addKanjiSection(QChar kanji);
    static bool isKanji(QChar c);
    void onPickExample();
    void updateExampleLabel();

    // Tach chuoi SVG (KanjiVG) thanh danh sach frame, moi frame co them 1 net,
    // dung de phat hoat hinh net chu theo dung thu tu viet. Rong neu parse that bai.
    static QList<QByteArray> buildStrokeFrames(const QByteArray &svgData);

    QNetworkAccessManager *net = nullptr;
    QVBoxLayout *kanjiLayout = nullptr;

    int wordId = -1;
    QString word;
    QString exampleJpValue;
    QString exampleViValue;
    QLabel *exampleLabel = nullptr;
};

#endif // WORDDETAILDIALOG_H
