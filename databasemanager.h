#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QString>
#include <QStringList>
#include <QList>
#include <QSet>

// Mot dong du lieu tu (khop cot trong bang words).
struct WordEntry {
    QString word;
    QString reading;
    QString meaning;
    QString level;
    QString type;
    QString exampleJp;   // cau vi du tieng Nhat (Tatoeba)
    QString exampleVi;   // ban dich tieng Viet cua cau vi du
};

// Lo phan ket noi SQLite + tao bang + import CSV.
class DatabaseManager
{
public:
    // Mo (hoac tao moi) file SQLite va tao bang words neu chua co.
    static bool openDatabase(const QString &path);

    // Doc file CSV thanh danh sach WordEntry (chua insert vao DB).
    static QList<WordEntry> parseCsvFile(const QString &path);

    // Lay danh sach khoa chong trung dang co san trong bang words,
    // dung de phat hien tu trung khi import.
    static QSet<QString> loadExistingKeys();

    // Tao khoa chong trung tu (word, reading). Dung tien to do dai nen 2 cap khac nhau
    // luon ra khoa khac nhau, tranh nhap nhang khi word/reading co chua ky tu phan tach.
    static QString dedupKey(const QString &word, const QString &reading);

    // Insert danh sach WordEntry vao bang words. Tra ve so dong da them.
    static int insertWords(const QList<WordEntry> &entries);

    // Kiem tra da co dong nao voi cung word+reading chua (bo qua dong id = excludeId,
    // dung khi sua 1 tu de khong tu bao trung voi chinh no).
    static bool keyExists(const QString &word, const QString &reading, int excludeId = -1);

    // Cap nhat truc tiep cau vi du (jp/vi) cho 1 dong theo id.
    static bool updateExample(int id, const QString &exampleJp, const QString &exampleVi);

private:
    static bool createTable();

    // Them cot moi neu DB cu (tao truoc khi co tinh nang cau vi du) chua co.
    static void migrateExampleColumns();

    // Trinh doc 1 dong CSV: hieu duoc dau ngoac kep "..." bao quanh o co dau phay.
    static QStringList parseCsvLine(const QString &line, QChar separator = ',');
};

#endif // DATABASEMANAGER_H
