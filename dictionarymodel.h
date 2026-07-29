#ifndef DICTIONARYMODEL_H
#define DICTIONARYMODEL_H

#include <QSqlTableModel>
#include <QString>

// Van la QSqlTableModel (giu nguyen moi thao tac CRUD), nhung khi dang TIM KIEM
// thi sap xep theo DO KHOP thay vi chi theo id. Moi cot xet 3 muc (bang > bat dau > chua),
// va uu tien word > reading > meaning:
//   0. word    = tu khoa        3. reading = tu khoa        6. meaning = tu khoa
//   1. word    bat dau tu khoa  4. reading bat dau tu khoa  7. meaning bat dau tu khoa
//   2. word    chua tu khoa     5. reading chua tu khoa     8. meaning chua tu khoa
// Nho vay khi go "thu" (chi khop o nghia): "thu" (nghia dung bang) len tren "thu vien"
// (bat dau bang), roi moi den cac nghia chi chua "thu". Dong hang -> id giam dan.
// Khong tim kiem -> giu mac dinh id giam dan.
class DictionaryModel : public QSqlTableModel
{
public:
    using QSqlTableModel::QSqlTableModel;

    void setSearchKeyword(const QString &keyword) { m_keyword = keyword; }

protected:
    QString orderByClause() const override
    {
        if (m_keyword.isEmpty())
            return QSqlTableModel::orderByClause();   // mac dinh: ORDER BY id DESC

        // Escape ' cho chuoi SQL; ban '=' dung nhu tu khoa goc,
        // ban LIKE thi escape them ky tu dai dien \ % _ (kem ESCAPE '\').
        QString eq = m_keyword;
        eq.replace("'", "''");
        QString like = eq;
        like.replace("\\", "\\\\").replace("%", "\\%").replace("_", "\\_");

        return QString(
                   " ORDER BY CASE"
                   " WHEN word = '%1' THEN 0"
                   " WHEN word LIKE '%2%' ESCAPE '\\' THEN 1"
                   " WHEN word LIKE '%%2%' ESCAPE '\\' THEN 2"
                   " WHEN reading = '%1' THEN 3"
                   " WHEN reading LIKE '%2%' ESCAPE '\\' THEN 4"
                   " WHEN reading LIKE '%%2%' ESCAPE '\\' THEN 5"
                   " WHEN meaning = '%1' THEN 6"
                   " WHEN meaning LIKE '%2%' ESCAPE '\\' THEN 7"
                   " WHEN meaning LIKE '%%2%' ESCAPE '\\' THEN 8"
                   " ELSE 9 END, id DESC")
            .arg(eq, like);
    }

private:
    QString m_keyword;
};

#endif // DICTIONARYMODEL_H
