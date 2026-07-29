# Từ điển Nhật - Việt (Qt6 + SQLite)

App từ điển desktop bằng Qt Widgets, dữ liệu lưu trong SQLite.
Đủ 5 chức năng bắt buộc (Thêm/Sửa/Xoá/Tìm kiếm/Lọc) + xem chi tiết + cách viết
Kanji + câu ví dụ, dùng 2 API ngoài (kanji: KanjiVG + kanjiapi.dev, câu ví dụ: Tatoeba).

## Cấu trúc file

| File                             | Vai trò                                                              |
| -------------------------------- | --------------------------------------------------------------------- |
| `CMakeLists.txt`                 | Cấu hình build (Widgets + Sql + Network + Svg + SvgWidgets)          |
| `main.cpp`                       | Mở DB rồi hiện cửa sổ chính                                          |
| `databasemanager.h/.cpp`         | Kết nối SQLite, tạo bảng, migrate cột, **đọc CSV có dấu ngoặc kép**  |
| `mainwindow.h/.cpp`               | Cửa sổ chính: bảng, tìm kiếm, lọc, các nút CRUD, import CSV          |
| `worddialog.h/.cpp`               | Form nhập liệu (dùng chung Thêm & Sửa), có nút chọn câu ví dụ         |
| `worddetaildialog.h/.cpp`         | Cửa sổ chi tiết + cách viết Kanji + lấy/đổi câu ví dụ                |
| `duplicateimportdialog.h/.cpp`    | Hộp thoại chọn từ nào vẫn thêm khi import CSV bị trùng               |
| `tatoebaclient.h/.cpp`            | Gọi Tatoeba API tìm câu ví dụ tiếng Nhật kèm bản dịch tiếng Việt      |
| `exampledialog.h/.cpp`            | Hộp thoại gợi ý / chọn câu ví dụ (dùng chung cho Thêm/Sửa/Chi tiết)  |

## Khớp với file CSV

Cột: `word, reading, meaning, level, type` (có dòng header, phân tách dấu phẩy,
ô nghĩa có thể bọc trong dấu ngoặc kép nếu chứa dấu phẩy — vd `"Cô, thầy giáo"`).
Trình đọc CSV đã xử lý đúng trường hợp ngoặc kép này.

Bảng `words` trong SQLite có thêm 2 cột `example_jp` / `example_vi` (câu ví dụ +
bản dịch) không nằm trong CSV — được set qua tính năng "Lấy/đổi câu ví dụ".
DB tạo từ bản cũ (chưa có 2 cột này) sẽ được tự động `ALTER TABLE` bổ sung khi mở.

## Cách chạy

1. Qt Creator → `File > Open File or Project...` → chọn `CMakeLists.txt`.
2. Chọn kit `Desktop Qt 6.x.x` → Configure Project.
3. Nhấn **Run** (Ctrl+R). Cửa sổ hiện ra (bảng trống lần đầu).
4. Nhấn **Import CSV** → chọn `dictionary_jp_full.csv` → dữ liệu nạp vào.

## Các chức năng

- **Tìm kiếm**: gõ vào ô Tìm — lọc ngay theo từ / cách đọc / nghĩa.
- **Lọc cấp độ**: chọn N5–N1 / Trợ từ / Từ láy.
- **Thêm / Sửa / Xóa**: chọn 1 dòng rồi nhấn nút tương ứng. Form Thêm/Sửa cho
  phép gắn luôn 1 câu ví dụ (gợi ý tự động từ Tatoeba nếu chưa chọn).
- **Import CSV**: đọc file CSV, tự phát hiện từ trùng (đã có trong DB hoặc
  trùng ngay trong file) và cho người dùng tick chọn từ nào vẫn muốn thêm
  (`DuplicateImportDialog`).
- **Chi tiết**: **nhấp đúp** vào 1 dòng (hoặc chọn dòng rồi nhấn nút "Chi tiết").
  Cửa sổ chi tiết hiện thông tin từ + câu ví dụ (có thể lấy/đổi ngay tại đây,
  ghi thẳng xuống DB) + với mỗi ký tự Kanji sẽ tải:
    - **Cách viết (thứ tự nét)** dạng hoạt hình, từ **KanjiVG**
    - **Số nét, âm On/Kun, nghĩa** từ **kanjiapi.dev**

    > Các tính năng trên cần Internet. Không có mạng thì vẫn xem được thông tin
    > cơ bản từ DB.

## API dùng trong app

**1. Kanji (cách viết + thông tin chữ)** — gọi trong `worddetaildialog.cpp`,
   cho mỗi ký tự Kanji trong từ đang xem chi tiết:
    - `https://raw.githubusercontent.com/KanjiVG/kanjivg/master/kanji/<hex>.svg`
      — SVG thứ tự nét, tên file là mã Unicode 5 chữ số hex (vd 私 → `079c1.svg`).
      Ứng dụng tách từng nét trong SVG để phát hoạt hình theo đúng thứ tự viết.
      Giấy phép **CC BY-SA 3.0** → nếu nộp bài nhớ ghi nguồn KanjiVG.
    - `https://kanjiapi.dev/v1/kanji/<kanji>` — JSON: stroke_count, on/kun
      readings, meanings. Dữ liệu từ EDICT/KANJIDIC → ghi nguồn kanjiapi.dev.

**2. Câu ví dụ** — gọi trong `tatoebaclient.cpp` (`TatoebaClient::search`),
   dùng ở `ExampleDialog` (Thêm/Sửa/Chi tiết):
    - `https://api.tatoeba.org/v1/sentences?lang=jpn&trans:lang=vie&sort=relevance&q=<từ>&limit=<n>`
      — tìm câu tiếng Nhật chứa từ, kèm bản dịch tiếng Việt, sắp theo độ liên quan.
      Chỉ giữ lại câu nào có bản dịch tiếng Việt.

## Đổi sang PostgreSQL

Chỉ sửa `openDatabase` trong `databasemanager.cpp`:

```cpp
QSqlDatabase db = QSqlDatabase::addDatabase("QPSQL");
db.setHostName("localhost");
db.setDatabaseName("dictionary");
db.setUserName("postgres");
db.setPassword("...");
db.setPort(5432);
```

Toàn bộ code CRUD giữ nguyên.

## Ý tưởng mở rộng

- Từ vựng yêu thích + flashcard ôn tập
- Lịch sử tra cứu
- Phát âm tiếng Nhật (Qt TextToSpeech)
- Thống kê số từ theo cấp N5–N1 (Qt Charts)
