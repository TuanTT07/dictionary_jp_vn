#ifndef TATOEBACLIENT_H
#define TATOEBACLIENT_H

#include <QObject>
#include <QString>
#include <QList>

class QNetworkAccessManager;

// 1 cau vi du tieng Nhat kem ban dich tieng Viet, lay tu Tatoeba.
struct ExampleSentence {
    QString japanese;
    QString vietnamese;
};

// Goi Tatoeba API (https://api.tatoeba.org) de tim cau vi du tieng Nhat
// co ban dich tieng Viet cho 1 tu.
class TatoebaClient : public QObject
{
    Q_OBJECT

public:
    explicit TatoebaClient(QObject *parent = nullptr);

    // Tim toi da "limit" cau chua "word", uu tien theo do lien quan (relevance).
    // Ket qua/loi bao ve qua signal finished()/failed() (bat dong bo).
    void search(const QString &word, int limit = 10);

signals:
    void finished(const QList<ExampleSentence> &results);   // co the rong neu khong tim thay
    void failed(const QString &errorMessage);

private:
    QNetworkAccessManager *net = nullptr;
};

#endif // TATOEBACLIENT_H
