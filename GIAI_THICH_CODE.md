# Giải thích code để lên demo — Từ điển Nhật-Việt

Đọc tài liệu này 1–2 lần tối nay là đủ tự tin trả lời review. Không cần học thuộc,
chỉ cần **hiểu luồng chạy** và **nhớ ý chính** của mỗi phần.

---

## PHẦN 1 — Nói 30 giây khi mở đầu demo

> "Đây là app từ điển Nhật-Việt viết bằng **C++ với thư viện Qt6**, dữ liệu lưu trong
> **SQLite**. App có đủ chức năng Thêm / Sửa / Xoá / Tìm kiếm / Lọc, thêm phần xem
> chi tiết cách viết Kanji và câu ví dụ lấy từ **API ngoài**. Giao diện là Qt Widgets."

Chỉ cần nói được đoạn này là đã ghi điểm phần "hiểu tổng quan".

---

## PHẦN 2 — Bức tranh tổng thể (nhớ cái này là quan trọng nhất)

Chương trình chạy theo luồng:

```
main.cpp
  └─ mở database SQLite (dictionary.db)
  └─ hiện cửa sổ chính (MainWindow)
        ├─ ô tìm kiếm + combobox lọc cấp độ
        ├─ bảng hiển thị từ (QTableView + model)
        └─ các nút: Thêm / Sửa / Xoá / Chi tiết / Import CSV
              ├─ Thêm/Sửa  → mở WordDialog (form nhập)
              ├─ Chi tiết  → mở WordDetailDialog (Kanji + câu ví dụ)
              ├─ Import    → đọc CSV, phát hiện trùng → DuplicateImportDialog
              └─ câu ví dụ → ExampleDialog → gọi TatoebaClient (API)
```

**Vai trò từng file** (nhớ 1 câu cho mỗi file):

| File | Làm gì |
| --- | --- |
| `main.cpp` | Điểm bắt đầu: mở DB rồi hiện cửa sổ chính. Cũng đặt màu sắc/giao diện (stylesheet). |
| `databasemanager.*` | Mọi thứ liên quan **database**: mở DB, tạo bảng, đọc file CSV, thêm từ, kiểm tra trùng. |
| `dictionarymodel.h` | "Cầu nối" giữa bảng SQLite và bảng hiển thị; lo việc **sắp xếp theo độ khớp** khi tìm kiếm. |
| `mainwindow.*` | Cửa sổ chính: nút bấm, ô tìm kiếm, xử lý Thêm/Sửa/Xoá/Import. |
| `worddialog.*` | Form nhập liệu (dùng chung cho Thêm và Sửa). |
| `worddetaildialog.*` | Cửa sổ chi tiết: tải cách viết Kanji + thông tin chữ từ API. |
| `exampledialog.*` | Hộp thoại gợi ý câu ví dụ. |
| `duplicateimportdialog.*` | Khi import CSV bị trùng, hiện danh sách cho người dùng chọn. |
| `tatoebaclient.*` | Gọi API Tatoeba để lấy câu ví dụ tiếng Nhật + bản dịch tiếng Việt. |

> Mẹo: nếu bị hỏi "cái này nằm ở đâu", cứ nhìn bảng trên mà chỉ đúng file. Đó là 80%
> câu hỏi review.

---

## PHẦN 3 — 4 khái niệm Qt cần hiểu (giải thích đời thường)

### 1. Signal & Slot (tín hiệu & khe cắm)
Qt kết nối "khi X xảy ra → chạy hàm Y" bằng `connect(...)`.
Ví dụ trong `mainwindow.cpp`:
```cpp
connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAdd);
```
Đọc là: **"Khi nút Thêm được bấm → gọi hàm onAdd()"**. Đơn giản vậy thôi.

### 2. Model/View (mô hình / khung nhìn)
Bảng hiển thị (`QTableView`) không tự chứa dữ liệu. Nó lấy dữ liệu từ một **model**
(`DictionaryModel`, kế thừa `QSqlTableModel`). Model đọc thẳng từ bảng `words` trong
SQLite. Sửa dữ liệu qua model → tự động lưu xuống DB. **View chỉ để hiển thị, Model
mới giữ dữ liệu.**

### 3. Dialog (hộp thoại)
Các form là cửa sổ con. Gọi `dialog.exec()` sẽ **dừng lại chờ** người dùng bấm OK/Cancel:
```cpp
if (dialog.exec() == QDialog::Accepted) { ... }  // người dùng bấm Lưu
```

### 4. Gọi mạng bất đồng bộ (async)
Khi lấy dữ liệu Kanji/câu ví dụ, app **không đứng đợi** mạng (nếu đợi thì UI đơ). Nó
gửi yêu cầu đi, rồi khi có kết quả thì Qt "gọi ngược" lại hàm xử lý. Đó là lý do có
chữ "⏳ Đang tải..." — trong lúc chờ, giao diện vẫn dùng được.

---

## PHẦN 4 — Giải thích các phần "khó" hay bị hỏi

### A. Chống SQL injection (rất hay được hỏi)
**Câu hỏi:** "Người dùng nhập chữ độc hại vào có phá được database không?"
**Trả lời:** Không, vì các câu lệnh ghi/sửa dùng **prepared statement** — dữ liệu được
truyền qua `bindValue`, tách rời khỏi câu SQL nên không bị chèn lệnh. Xem `databasemanager.cpp`:
```cpp
query.prepare("INSERT INTO words (...) VALUES (:word, :reading, ...)");
query.bindValue(":word", entry.word);   // dữ liệu đi riêng, an toàn
```
Riêng ô tìm kiếm phải ghép chuỗi thì mình **escape dấu nháy `'`** và các ký tự đại diện
`% _` trước khi ghép (trong `mainwindow.cpp` hàm `onSearch`).

### B. Đọc file CSV có dấu phẩy trong ô
**Câu hỏi:** "Nếu nghĩa của từ có dấu phẩy, ví dụ `giáo viên, nhà giáo` thì đọc CSV có bị tách sai cột không?"
**Trả lời:** Không. Hàm `parseCsvLine` trong `databasemanager.cpp` hiểu quy tắc: ô nào
bọc trong dấu `"..."` thì dấu phẩy bên trong được coi là **chữ thường**, không phải dấu
tách cột. Đó là lý do file CSV ghi `"giáo viên, nhà giáo"`.

### C. Sắp xếp theo độ khớp khi tìm kiếm (phần mình vừa cải tiến)
**Câu hỏi:** "Tìm kiếm xếp kết quả thế nào?"
**Trả lời:** Từ **khớp sát nhất hiện lên đầu**. Mình xếp hạng theo cột và mức độ khớp:
word trước, rồi reading, rồi meaning; mỗi cột lại chia 3 mức: **bằng > bắt đầu bằng > chứa**.
Ví dụ gõ "thư": từ có nghĩa đúng "thư" (`手紙`) lên trên từ có nghĩa "thư viện" (`図書館`).
Cái này nằm trong `dictionarymodel.h`, hàm `orderByClause()`.

### D. Migrate cột khi database cũ
**Câu hỏi:** "Database tạo từ trước, chưa có cột câu ví dụ, mở lên có lỗi không?"
**Trả lời:** Không. Khi mở DB, hàm `migrateExampleColumns()` kiểm tra nếu thiếu cột
`example_jp`/`example_vi` thì tự `ALTER TABLE` thêm vào. Nên bản DB cũ vẫn chạy được.

### E. Vì sao import nhanh
**Câu hỏi:** "Import file nhiều dòng có chậm không?"
**Trả lời:** Nhanh, vì tất cả lệnh INSERT được gói trong **1 transaction**
(`transaction()` ... `commit()`), thay vì ghi đĩa từng dòng một.

---

## PHẦN 5 — Ngân hàng câu hỏi review (học thuộc ý, không cần thuộc chữ)

| Câu hỏi | Trả lời ngắn |
| --- | --- |
| Dùng ngôn ngữ / thư viện gì? | C++ với Qt6 (Qt Widgets), database SQLite. |
| Dữ liệu lưu ở đâu? | File `dictionary.db` (SQLite), cùng thư mục chạy app. |
| Bảng có những cột gì? | id, word, reading, meaning, level, type, example_jp, example_vi. |
| Thêm/Sửa/Xoá làm ở đâu? | `mainwindow.cpp`: `onAdd`, `onEdit`, `onDelete`. |
| Chống trùng khi thêm? | Hàm `keyExists()` kiểm tra cùng word+reading; nếu trùng thì hỏi lại người dùng. |
| Tìm kiếm hoạt động sao? | Lọc bằng `LIKE` trên word/reading/nghĩa, rồi sắp theo độ khớp. |
| Lọc cấp độ sao? | Combobox chọn N5–N1/Trợ từ/Từ láy → thêm điều kiện `level = ...`. |
| Có chống SQL injection không? | Có — prepared statement + bindValue; ô tìm kiếm thì escape. |
| Gọi API nào? | KanjiVG (cách viết nét), kanjiapi.dev (thông tin chữ), Tatoeba (câu ví dụ). |
| Gọi mạng có làm treo app không? | Không — gọi bất đồng bộ, UI vẫn hoạt động. |
| Muốn đổi sang PostgreSQL? | Chỉ sửa hàm `openDatabase` (đổi driver + thông tin kết nối), CRUD giữ nguyên. |
| Kiến trúc theo mẫu gì? | Model/View của Qt: `QTableView` hiển thị, `QSqlTableModel` giữ dữ liệu. |

---

## PHẦN 6 — Nếu bị hỏi câu mà bạn KHÔNG biết

Đừng bịa. Cách trả lời an toàn, vẫn ghi điểm thái độ:

- **"Phần đó em dùng thư viện Qt xử lý sẵn, em nắm được ý chính là [nói ý bạn nhớ],
  còn chi tiết bên trong em cần xem lại thêm ạ."**
- Hoặc chỉ vào đúng file/hàm: **"Chỗ này nằm trong `...`, em có thể mở ra xem cùng thầy/cô."**
  → Cho thấy bạn biết code nằm ở đâu, đó đã là hiểu cấu trúc.
- Nếu hỏi về 1 dòng cụ thể bạn không rõ: đọc to comment tiếng Việt ngay trên dòng đó
  (code đã có sẵn comment giải thích) rồi diễn giải lại.

> Hội đồng đánh giá **bạn có hiểu tổng thể và trung thực** hơn là thuộc lòng từng dòng.

---

## PHẦN 7 — Checklist tối nay

- [ ] Đọc PHẦN 2 (bức tranh tổng thể) đến khi vẽ lại được sơ đồ luồng bằng trí nhớ.
- [ ] Đọc to PHẦN 5 vài lần cho quen miệng.
- [ ] Mở app chạy thử theo `TESTCASES.md` — mục "Kịch bản demo nhanh".
- [ ] Mở 2 file `mainwindow.cpp` và `databasemanager.cpp`, đọc lướt các **comment tiếng Việt**
      (code này mỗi đoạn khó đều có chú thích sẵn).
- [ ] Ngủ sớm 😄
