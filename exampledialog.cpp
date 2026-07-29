#include "exampledialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QListWidgetItem>
#include <QStackedWidget>
#include <QPushButton>
#include <QFont>

ExampleDialog::ExampleDialog(const QString &word, QWidget *parent,
                             const QString &currentJp, const QString &currentVi)
    : QDialog(parent)
    , hasCurrent(!currentJp.isEmpty())
    , resultJp(currentJp)
    , resultVi(currentVi)
{
    setWindowTitle("Câu ví dụ");
    setMinimumWidth(440);

    QLabel *titleLabel = new QLabel("Câu ví dụ cho: <b>" + word.toHtmlEscaped() + "</b>");
    titleLabel->setTextFormat(Qt::RichText);

    QLabel *currentLabel = nullptr;
    if (hasCurrent) {
        currentLabel = new QLabel(
            "Hiện tại: " + currentJp.toHtmlEscaped() + " — " + currentVi.toHtmlEscaped());
        currentLabel->setWordWrap(true);
        currentLabel->setStyleSheet("color: gray;");
    }

    // --- Trang "dang tai / loi" ---
    statusLabel = new QLabel("⏳ Đang tìm câu ví dụ...");
    statusLabel->setWordWrap(true);
    statusLabel->setAlignment(Qt::AlignCenter);

    // --- Trang goi y hang dau ---
    suggestionLabel = new QLabel;
    suggestionLabel->setWordWrap(true);
    suggestionLabel->setTextFormat(Qt::RichText);

    QPushButton *acceptBtn = new QPushButton("Đồng ý");
    QPushButton *othersBtn = new QPushButton("Chọn câu khác...");
    QHBoxLayout *suggestionBtns = new QHBoxLayout;
    suggestionBtns->addWidget(acceptBtn);
    suggestionBtns->addWidget(othersBtn);

    QWidget *suggestionPage = new QWidget;
    QVBoxLayout *suggestionLayout = new QVBoxLayout(suggestionPage);
    suggestionLayout->setContentsMargins(0, 0, 0, 0);
    suggestionLayout->addWidget(suggestionLabel);
    suggestionLayout->addLayout(suggestionBtns);

    connect(acceptBtn, &QPushButton::clicked, this, [this]() {
        if (!fetched.isEmpty())
            acceptSentence(fetched.first());
    });
    connect(othersBtn, &QPushButton::clicked, this, &ExampleDialog::showList);

    // --- Trang danh sach cac cau con lai ---
    listWidget = new QListWidget;
    QPushButton *chooseBtn = new QPushButton("Chọn câu này");
    QPushButton *backBtn   = new QPushButton("◀ Quay lại");
    QHBoxLayout *listBtns = new QHBoxLayout;
    listBtns->addWidget(backBtn);
    listBtns->addWidget(chooseBtn);

    QWidget *listPage = new QWidget;
    QVBoxLayout *listLayout = new QVBoxLayout(listPage);
    listLayout->setContentsMargins(0, 0, 0, 0);
    listLayout->addWidget(listWidget);
    listLayout->addLayout(listBtns);

    connect(chooseBtn, &QPushButton::clicked, this, [this]() {
        const int row = listWidget->currentRow();
        if (row >= 0 && row < fetched.size())
            acceptSentence(fetched.at(row));
    });
    connect(listWidget, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem *item) {
        const int row = item->data(Qt::UserRole).toInt();
        if (row >= 0 && row < fetched.size())
            acceptSentence(fetched.at(row));
    });
    connect(backBtn, &QPushButton::clicked, this, [this]() { stack->setCurrentIndex(1); });

    // --- Stack chua 3 trang: 0 = trang thai (loading/loi), 1 = goi y, 2 = danh sach ---
    stack = new QStackedWidget;
    stack->addWidget(statusLabel);
    stack->addWidget(suggestionPage);
    stack->addWidget(listPage);

    // --- Thanh nut duoi cung: "Bo qua" = khong doi gi (reject); neu da co san cau vi du
    // thi them nut rieng de chu dong xoa no di.
    QPushButton *skipBtn = new QPushButton(hasCurrent ? "Bỏ qua (giữ nguyên)" : "Bỏ qua");
    connect(skipBtn, &QPushButton::clicked, this, &QDialog::reject);

    QHBoxLayout *bottomBtns = new QHBoxLayout;
    if (hasCurrent) {
        QPushButton *clearBtn = new QPushButton("Xoá câu ví dụ");
        connect(clearBtn, &QPushButton::clicked, this, &ExampleDialog::acceptCleared);
        bottomBtns->addWidget(clearBtn);
    }
    bottomBtns->addStretch(1);
    bottomBtns->addWidget(skipBtn);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(14);
    mainLayout->addWidget(titleLabel);
    if (currentLabel)
        mainLayout->addWidget(currentLabel);
    mainLayout->addWidget(stack, 1);
    mainLayout->addLayout(bottomBtns);

    client = new TatoebaClient(this);
    connect(client, &TatoebaClient::finished, this, &ExampleDialog::showResults);
    connect(client, &TatoebaClient::failed, this, &ExampleDialog::showError);

    showLoading();
    client->search(word, 10);
}

void ExampleDialog::showLoading()
{
    statusLabel->setText("⏳ Đang tìm câu ví dụ...");
    stack->setCurrentIndex(0);
}

void ExampleDialog::showError(const QString &message)
{
    statusLabel->setText("⚠️ " + message);
    stack->setCurrentIndex(0);
}

void ExampleDialog::showResults(const QList<ExampleSentence> &results)
{
    fetched = results;

    if (fetched.isEmpty()) {
        showError("Không tìm thấy câu ví dụ tiếng Việt phù hợp cho từ này.");
        return;
    }

    const ExampleSentence &top = fetched.first();
    suggestionLabel->setText(
        "<b>" + top.japanese.toHtmlEscaped() + "</b><br>" + top.vietnamese.toHtmlEscaped());
    stack->setCurrentIndex(1);
}

void ExampleDialog::showList()
{
    listWidget->clear();
    for (int i = 0; i < fetched.size(); ++i) {
        const ExampleSentence &s = fetched.at(i);
        QListWidgetItem *item = new QListWidgetItem(s.japanese + "\n" + s.vietnamese);
        item->setData(Qt::UserRole, i);
        listWidget->addItem(item);
    }
    stack->setCurrentIndex(2);
}

void ExampleDialog::acceptSentence(const ExampleSentence &sentence)
{
    resultJp = sentence.japanese;
    resultVi = sentence.vietnamese;
    QDialog::accept();
}

void ExampleDialog::acceptCleared()
{
    resultJp.clear();
    resultVi.clear();
    QDialog::accept();
}
