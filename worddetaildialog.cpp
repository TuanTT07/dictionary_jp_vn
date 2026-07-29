#include "worddetaildialog.h"
#include "exampledialog.h"
#include "databasemanager.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QGroupBox>
#include <QScrollArea>
#include <QPushButton>
#include <QFont>
#include <QMessageBox>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QSvgWidget>
#include <QUrl>
#include <QRegularExpression>
#include <QTimer>
#include <QSharedPointer>

WordDetailDialog::WordDetailDialog(int id, const QString &word, const QString &reading,
                                   const QString &meaning, const QString &level,
                                   const QString &type, const QString &exampleJp,
                                   const QString &exampleVi, QWidget *parent)
    : QDialog(parent)
    , wordId(id)
    , word(word)
    , exampleJpValue(exampleJp)
    , exampleViValue(exampleVi)
{
    setWindowTitle("🔎 Chi tiết: " + word);
    resize(520, 640);

    net = new QNetworkAccessManager(this);

    // --- Thong tin co ban tu DB ---
    QLabel *wordLabel = new QLabel(word);
    QFont big = wordLabel->font();
    big.setPointSize(32);
    big.setBold(true);
    wordLabel->setFont(big);
    wordLabel->setStyleSheet("color: #2D6CDF;");

    QFormLayout *info = new QFormLayout;
    info->setSpacing(10);
    info->addRow("Từ:",      wordLabel);
    info->addRow("Cách đọc:", new QLabel(reading));
    info->addRow("Nghĩa:",    new QLabel(meaning));
    info->addRow("Cấp độ:",   new QLabel(level));
    info->addRow("Loại từ:",  new QLabel(type.isEmpty() ? "-" : type));

    // --- Cau vi du (Tatoeba), co the lay/doi ngay tai day ---
    exampleLabel = new QLabel;
    exampleLabel->setWordWrap(true);
    updateExampleLabel();

    QPushButton *exampleBtn = new QPushButton("📖 Lấy/đổi câu ví dụ...");
    connect(exampleBtn, &QPushButton::clicked, this, &WordDetailDialog::onPickExample);

    QHBoxLayout *exampleRow = new QHBoxLayout;
    exampleRow->addWidget(exampleLabel, 1);
    exampleRow->addWidget(exampleBtn);
    info->addRow("Ví dụ:", exampleRow);

    // --- Vung chi tiet tung Kanji (cuon duoc) ---
    QWidget *kanjiContainer = new QWidget;
    kanjiLayout = new QVBoxLayout(kanjiContainer);
    kanjiLayout->setAlignment(Qt::AlignTop);
    kanjiLayout->setSpacing(12);

    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setWidget(kanjiContainer);

    QPushButton *closeBtn = new QPushButton("Đóng");
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);

    // Tao 1 section cho moi ky tu Kanji trong tu
    bool hasKanji = false;
    for (const QChar c : word) {
        if (isKanji(c)) {
            addKanjiSection(c);
            hasKanji = true;
        }
    }
    if (!hasKanji)
        kanjiLayout->addWidget(new QLabel("Từ này không chứa Kanji (chỉ có kana)."));

    // --- Ghep tat ca vao layout chinh cua dialog ---
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(14);
    mainLayout->addLayout(info);
    mainLayout->addWidget(scroll, 1);
    mainLayout->addWidget(closeBtn);
}

void WordDetailDialog::updateExampleLabel()
{
    exampleLabel->setText(exampleJpValue.isEmpty()
        ? "Chưa có câu ví dụ."
        : exampleJpValue + " — " + exampleViValue);
}

void WordDetailDialog::onPickExample()
{
    ExampleDialog dialog(word, this, exampleJpValue, exampleViValue);
    if (dialog.exec() != QDialog::Accepted)
        return;

    exampleJpValue = dialog.chosenJp();
    exampleViValue = dialog.chosenVi();

    if (DatabaseManager::updateExample(wordId, exampleJpValue, exampleViValue)) {
        updateExampleLabel();
    } else {
        QMessageBox::warning(this, "Lỗi",
                              "Không lưu được câu ví dụ vào cơ sở dữ liệu.");
    }
}

bool WordDetailDialog::isKanji(QChar c)
{
    const char16_t u = c.unicode();
    return (u >= 0x4E00 && u <= 0x9FFF);   // vung CJK Unified Ideographs
}

// KanjiVG ghi moi net ve la 1 the <path .../> rieng, dung theo thu tu viet thuc te
// (id dang "kvg:xxxxx-sN"). Ham nay tach ra tung net de dung lam hoat hinh:
// frame thu i = SVG chi chua i net dau tien.
QList<QByteArray> WordDetailDialog::buildStrokeFrames(const QByteArray &svgData)
{
    QList<QByteArray> frames;
    const QString svgText = QString::fromUtf8(svgData);

    // Giu nguyen the <svg ...> mo dau (xmlns, viewBox, width, height...)
    const QRegularExpression svgTagRe("<svg[^>]*>");
    const QRegularExpressionMatch svgTagMatch = svgTagRe.match(svgText);
    if (!svgTagMatch.hasMatch())
        return frames;
    const QString svgOpenTag = svgTagMatch.captured(0);

    // Style ve net (mau, do day...) lay tu nhom StrokePaths trong file goc
    const QRegularExpression styleRe(
        "id=\"kvg:StrokePaths[^\"]*\"[^>]*style=\"([^\"]*)\"");
    const QRegularExpressionMatch styleMatch = styleRe.match(svgText);
    const QString strokeStyle = styleMatch.hasMatch()
        ? styleMatch.captured(1)
        : QStringLiteral("fill:none;stroke:#000000;stroke-width:3;"
                          "stroke-linecap:round;stroke-linejoin:round;");

    // Lay tat ca cac net theo dung thu tu xuat hien trong file
    const QRegularExpression pathRe("<path\\b[^>]*/>");
    QRegularExpressionMatchIterator it = pathRe.globalMatch(svgText);
    QStringList paths;
    while (it.hasNext())
        paths << it.next().captured(0);

    if (paths.isEmpty())
        return frames;

    for (int i = 1; i <= paths.size(); ++i) {
        const QString frame = svgOpenTag + "<g style=\"" + strokeStyle + "\">"
                             + paths.mid(0, i).join(QString())
                             + "</g></svg>";
        frames << frame.toUtf8();
    }
    return frames;
}

void WordDetailDialog::addKanjiSection(QChar kanji)
{
    QGroupBox *box = new QGroupBox(QString(kanji));
    QHBoxLayout *h = new QHBoxLayout(box);

    // Trai: hinh thu tu net (SVG)
    QSvgWidget *svg = new QSvgWidget;
    svg->setFixedSize(120, 120);
    h->addWidget(svg);

    // Phai: thong tin chu
    QLabel *infoLabel = new QLabel("⏳ Đang tải...");
    infoLabel->setWordWrap(true);
    infoLabel->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    infoLabel->setTextFormat(Qt::RichText);
    h->addWidget(infoLabel, 1);

    kanjiLayout->addWidget(box);

    // --- Tai SVG thu tu net tu KanjiVG (ten file = ma unicode 5 chu so hex) ---
    const QString hex = QString("%1").arg(static_cast<uint>(kanji.unicode()), 5, 16, QChar('0'));
    const QUrl svgUrl(
        "https://raw.githubusercontent.com/KanjiVG/kanjivg/master/kanji/" + hex + ".svg");

    QNetworkReply *svgReply = net->get(QNetworkRequest(svgUrl));
    svgReply->setParent(net);   // gan parent -> neu dialog dong khi request con chay, reply bi xoa cung net (khong ro ri)
    connect(svgReply, &QNetworkReply::finished, this, [svg, svgReply]() {
        if (svgReply->error() == QNetworkReply::NoError) {
            const QByteArray fullSvg = svgReply->readAll();
            const QList<QByteArray> frames = buildStrokeFrames(fullSvg);

            if (frames.size() > 1) {
                // Phat hoat hinh: hien dan tung net theo dung thu tu viet,
                // ve xong thi dung lai 1 nhip roi lap lai tu dau.
                const int pauseTicks = 3;
                const int totalTicks = frames.size() + pauseTicks;

                auto *timer = new QTimer(svg);
                auto step = QSharedPointer<int>::create(0);
                connect(timer, &QTimer::timeout, svg, [svg, frames, step, totalTicks]() {
                    const int idx = qMin(*step, frames.size() - 1);
                    svg->load(frames.at(idx));
                    *step = (*step + 1) % totalTicks;
                });
                timer->start(450);
            } else {
                svg->load(fullSvg);   // khong tach duoc net -> hien anh tinh nhu cu
            }
        } else {
            // Tai SVG that bai (404 / mat mang) -> ve dau X mo + tooltip thay vi de trong hoan toan.
            static const QByteArray failSvg =
                "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 120 120'>"
                "<line x1='42' y1='42' x2='78' y2='78' stroke='#CCCCCC' stroke-width='4' stroke-linecap='round'/>"
                "<line x1='78' y1='42' x2='42' y2='78' stroke='#CCCCCC' stroke-width='4' stroke-linecap='round'/>"
                "</svg>";
            svg->load(failSvg);
            svg->setToolTip(QStringLiteral("Không tải được cách viết (kiểm tra kết nối mạng)."));
        }
        svgReply->deleteLater();
    });

    // --- Tai thong tin chu tu kanjiapi.dev (JSON) ---
    const QUrl apiUrl("https://kanjiapi.dev/v1/kanji/" + QString(kanji));
    QNetworkReply *apiReply = net->get(QNetworkRequest(apiUrl));
    apiReply->setParent(net);   // gan parent -> neu dialog dong khi request con chay, reply bi xoa cung net (khong ro ri)
    connect(apiReply, &QNetworkReply::finished, this, [infoLabel, apiReply]() {
        QJsonParseError parseError;
        const QJsonDocument doc = apiReply->error() == QNetworkReply::NoError
            ? QJsonDocument::fromJson(apiReply->readAll(), &parseError)
            : QJsonDocument();

        const bool ok = apiReply->error() == QNetworkReply::NoError
            && parseError.error == QJsonParseError::NoError
            && doc.isObject()
            && doc.object().contains("stroke_count");

        if (ok) {
            const QJsonObject obj = doc.object();

            const int strokes = obj.value("stroke_count").toInt();
            QStringList on, kun;
            for (const QJsonValue &v : obj.value("on_readings").toArray())  on   << v.toString();
            for (const QJsonValue &v : obj.value("kun_readings").toArray()) kun  << v.toString();

            infoLabel->setText(
                QString("S\u1ed1 n\u00e9t: <b>%1</b><br>\u00c2m On: %2<br>\u00c2m Kun: %3")
                    .arg(strokes)
                    .arg(on.isEmpty()  ? "-" : on.join(QStringLiteral("\u3001")))
                    .arg(kun.isEmpty() ? "-" : kun.join(QStringLiteral("\u3001"))));
        } else {
            infoLabel->setText("\u26a0\ufe0f Kh\u00f4ng t\u1ea3i \u0111\u01b0\u1ee3c th\u00f4ng tin (ki\u1ec3m tra k\u1ebft n\u1ed1i m\u1ea1ng).");
        }
        apiReply->deleteLater();
    });
}
