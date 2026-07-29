#include <QApplication>
#include <QFont>

#include "databasemanager.h"
#include "mainwindow.h"

// Giao dien hien dai, chu to, mau sac diu mat - phu hop moi lua tuoi.
static const char *kAppStyleSheet = R"(
QWidget {
    background-color: #F5F7FA;
    color: #2B2E33;
    font-family: "Segoe UI", "Yu Gothic UI", sans-serif;
    font-size: 11pt;
}

QDialog {
    background-color: #FFFFFF;
}

QLabel#titleLabel {
    font-size: 20pt;
    font-weight: 600;
    color: #2D6CDF;
    padding: 4px 0;
}

QLineEdit, QComboBox {
    background-color: #FFFFFF;
    border: 1px solid #D6DBE3;
    border-radius: 8px;
    padding: 6px 10px;
    selection-background-color: #BFD7FF;
}
QLineEdit:focus, QComboBox:focus {
    border: 1px solid #2D6CDF;
}

QPushButton {
    background-color: #E8ECF3;
    border: none;
    border-radius: 8px;
    padding: 9px 18px;
    font-weight: 600;
    color: #2B2E33;
}
QPushButton:hover  { background-color: #DCE3EE; }
QPushButton:pressed { background-color: #CBD5E3; }

QPushButton#primaryButton {
    background-color: #2D6CDF;
    color: white;
}
QPushButton#primaryButton:hover   { background-color: #245BC0; }
QPushButton#primaryButton:pressed { background-color: #1D4A9E; }

QPushButton#dangerButton {
    background-color: #E5484D;
    color: white;
}
QPushButton#dangerButton:hover   { background-color: #CC3F44; }
QPushButton#dangerButton:pressed { background-color: #B3373B; }

QTableView {
    background-color: #FFFFFF;
    alternate-background-color: #F1F4F9;
    gridline-color: #E3E7EE;
    border: 1px solid #E3E7EE;
    border-radius: 8px;
    selection-background-color: #BFD7FF;
    selection-color: #1A1A1A;
}
QTableView::item {
    padding: 4px;
}
QHeaderView::section {
    background-color: #2D6CDF;
    color: white;
    padding: 8px;
    border: none;
    font-weight: 600;
}

QGroupBox {
    background-color: #FFFFFF;
    border: 1px solid #E3E7EE;
    border-radius: 10px;
    margin-top: 16px;
    padding: 12px;
    font-weight: 600;
}
QGroupBox::title {
    subcontrol-origin: margin;
    left: 12px;
    padding: 0 6px;
    color: #2D6CDF;
    font-size: 16pt;
}

QScrollArea {
    border: none;
    background: transparent;
}

QMessageBox {
    background-color: #FFFFFF;
}
)";

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setFont(QFont("Segoe UI", 11));
    app.setStyleSheet(kAppStyleSheet);

    // Mở (hoặc tạo mới) file SQLite "dictionary.db" và tạo bảng nếu chưa có.
    // File này nằm cùng thư mục chạy chương trình.
    if (!DatabaseManager::openDatabase("dictionary.db"))
        return -1;

    MainWindow window;
    window.show();

    return app.exec();
}
