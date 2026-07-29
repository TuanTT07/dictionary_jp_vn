#include "tatoebaclient.h"

#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUrl>

TatoebaClient::TatoebaClient(QObject *parent)
    : QObject(parent)
{
    net = new QNetworkAccessManager(this);
}

void TatoebaClient::search(const QString &word, int limit)
{
    // "trans:lang" la 1 param dac biet cua Tatoeba (loc theo ngon ngu ban dich),
    // dau ":" phai giu nguyen dang %3A trong query string (khong de QUrlQuery tu ma hoa lai).
    const QString url = QString(
        "https://api.tatoeba.org/v1/sentences"
        "?lang=jpn&trans%3Alang=vie&sort=relevance&q=%1&limit=%2")
        .arg(QString::fromUtf8(QUrl::toPercentEncoding(word)))
        .arg(limit);

    QNetworkReply *reply = net->get(QNetworkRequest(QUrl(url)));
    reply->setParent(net);   // gan parent -> neu dialog dong khi request con chay, reply bi xoa cung net (khong ro ri)
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();

        if (reply->error() != QNetworkReply::NoError) {
            emit failed(reply->errorString());
            return;
        }

        QJsonParseError parseError;
        const QJsonDocument doc = QJsonDocument::fromJson(reply->readAll(), &parseError);
        if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
            emit failed("Dữ liệu trả về không hợp lệ.");
            return;
        }

        const QJsonObject root = doc.object();
        QList<ExampleSentence> results;

        for (const QJsonValue &v : root.value("data").toArray()) {
            const QJsonObject item = v.toObject();
            QString vi;
            for (const QJsonValue &t : item.value("translations").toArray()) {
                const QJsonObject tr = t.toObject();
                if (tr.value("lang").toString() == "vie") {
                    vi = tr.value("text").toString();
                    break;
                }
            }
            if (vi.isEmpty())
                continue;   // bo qua cau khong co ban dich tieng Viet

            results << ExampleSentence{item.value("text").toString(), vi};
        }

        emit finished(results);
    });
}
