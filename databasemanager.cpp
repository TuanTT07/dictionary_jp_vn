#include "databasemanager.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QFile>
#include <QTextStream>
#include <QStringConverter>
#include <QDebug>

bool DatabaseManager::openDatabase(const QString &path)
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(path);

    if (!db.open()) {
        qWarning() << "Khong mo duoc database:" << db.lastError().text();
        return false;
    }
    if (!createTable())
        return false;
    migrateExampleColumns();
    return true;
}

bool DatabaseManager::createTable()
{
    // Cot khop voi file CSV: word, reading, meaning, level, type
    QSqlQuery query;
    const QString sql =
        "CREATE TABLE IF NOT EXISTS words ("
        "  id         INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  word       TEXT,"     // tu (kanji/kana), vd: 先生
        "  reading    TEXT,"     // cach doc (kana), vd: せんせい
        "  meaning    TEXT,"     // nghia tieng Viet
        "  level      TEXT,"     // N5..N1 / Tro tu / Tu lay
        "  type       TEXT,"     // loai tu: N, V, A...
        "  example_jp TEXT,"     // cau vi du tieng Nhat (Tatoeba)
        "  example_vi TEXT"      // ban dich tieng Viet cua cau vi du
        ")";

    if (!query.exec(sql)) {
        qWarning() << "Khong tao duoc bang:" << query.lastError().text();
        return false;
    }
    return true;
}

// DB tao truoc khi co tinh nang cau vi du se chua co 2 cot nay (CREATE TABLE IF NOT EXISTS
// khong tu them cot vao bang da ton tai) -> kiem tra va ALTER TABLE bo sung neu thieu.
void DatabaseManager::migrateExampleColumns()
{
    QSqlQuery info("PRAGMA table_info(words)");
    QSet<QString> columns;
    while (info.next())
        columns.insert(info.value("name").toString());

    if (!columns.contains("example_jp"))
        QSqlQuery().exec("ALTER TABLE words ADD COLUMN example_jp TEXT");
    if (!columns.contains("example_vi"))
        QSqlQuery().exec("ALTER TABLE words ADD COLUMN example_vi TEXT");
}

QSet<QString> DatabaseManager::loadExistingKeys()
{
    QSet<QString> keys;
    QSqlQuery query("SELECT word, reading FROM words");
    while (query.next())
        keys.insert(dedupKey(query.value(0).toString(), query.value(1).toString()));
    return keys;
}

QString DatabaseManager::dedupKey(const QString &word, const QString &reading)
{
    // Tien to do dai cua word -> tach lai duoc, nen 2 cap (word, reading) khac nhau
    // luon cho khoa khac nhau (du word/reading co chua bat ky ky tu nao).
    return QString::number(word.size()) + ':' + word + reading;
}

// Doc 1 dong CSV dung cach: o duoc bao trong "..." co the chua dau phay,
// va "" ben trong o nghia la 1 dau nhay kep that.
QStringList DatabaseManager::parseCsvLine(const QString &line, QChar separator)
{
    QStringList fields;
    QString field;
    bool inQuotes = false;

    for (int i = 0; i < line.size(); ++i) {
        const QChar c = line.at(i);

        if (inQuotes) {
            if (c == '"') {
                if (i + 1 < line.size() && line.at(i + 1) == '"') {
                    field += '"';   // dau nhay kep escape ("")
                    ++i;
                } else {
                    inQuotes = false;
                }
            } else {
                field += c;
            }
        } else {
            if (c == '"') {
                inQuotes = true;
            } else if (c == separator) {
                fields << field;
                field.clear();
            } else {
                field += c;
            }
        }
    }
    fields << field;
    return fields;
}

QList<WordEntry> DatabaseManager::parseCsvFile(const QString &path)
{
    QList<WordEntry> entries;

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Không mở được file CSV:" << path;
        return entries;
    }

    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);   // BAT BUOC de doc tieng Nhat dung

    bool firstLine = true;

    while (!in.atEnd()) {
        QString line = in.readLine();
        line.remove('\r');   // bo ky tu xuong dong thua (file dung CRLF)

        // Bo dong header dau tien: word,reading,meaning,level,type
        if (firstLine) { firstLine = false; continue; }

        if (line.trimmed().isEmpty())
            continue;

        const QStringList cols = parseCsvLine(line, ',');
        if (cols.size() < 3)      // toi thieu can word, reading, meaning
            continue;

        WordEntry entry;
        entry.word    = cols.value(0).trimmed();
        entry.reading = cols.value(1).trimmed();
        entry.meaning = cols.value(2).trimmed();
        entry.level   = cols.value(3).trimmed();
        entry.type    = cols.value(4).trimmed();
        entries << entry;
    }

    return entries;
}

int DatabaseManager::insertWords(const QList<WordEntry> &entries)
{
    // Goi toan bo INSERT trong 1 transaction -> nhanh hon rat nhieu
    QSqlDatabase::database().transaction();

    QSqlQuery query;
    query.prepare("INSERT INTO words (word, reading, meaning, level, type, example_jp, example_vi) "
                  "VALUES (:word, :reading, :meaning, :level, :type, :exampleJp, :exampleVi)");

    int count = 0;
    for (const WordEntry &entry : entries) {
        query.bindValue(":word",      entry.word);
        query.bindValue(":reading",   entry.reading);
        query.bindValue(":meaning",   entry.meaning);
        query.bindValue(":level",     entry.level);
        query.bindValue(":type",      entry.type);
        query.bindValue(":exampleJp", entry.exampleJp);
        query.bindValue(":exampleVi", entry.exampleVi);

        if (query.exec())
            ++count;
        else
            qWarning() << "Khong them duoc tu" << entry.word << entry.reading
                       << ":" << query.lastError().text();
    }

    QSqlDatabase::database().commit();
    return count;
}

bool DatabaseManager::keyExists(const QString &word, const QString &reading, int excludeId)
{
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM words "
                  "WHERE word = :word AND reading = :reading AND id != :excludeId");
    query.bindValue(":word",      word);
    query.bindValue(":reading",   reading);
    query.bindValue(":excludeId", excludeId);

    if (query.exec() && query.next())
        return query.value(0).toInt() > 0;
    return false;
}

bool DatabaseManager::updateExample(int id, const QString &exampleJp, const QString &exampleVi)
{
    QSqlQuery query;
    query.prepare("UPDATE words SET example_jp = :exampleJp, example_vi = :exampleVi "
                  "WHERE id = :id");
    query.bindValue(":exampleJp", exampleJp);
    query.bindValue(":exampleVi", exampleVi);
    query.bindValue(":id", id);

    if (!query.exec()) {
        qWarning() << "Khong cap nhat duoc cau vi du:" << query.lastError().text();
        return false;
    }
    return true;
}
