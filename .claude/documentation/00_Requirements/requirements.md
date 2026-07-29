# Yêu cầu đề bài (Từ điển Nhật - Việt)

Tổng hợp yêu cầu mentor đưa ra và đối chiếu với những gì project hiện tại (README.md gốc) đã làm được.

## Đề bài gốc từ mentor

> Dùng ngôn ngữ C xây dựng ứng dụng từ điển (Anh-Việt OR Nhật-Việt).
>
> Chức năng bắt buộc:
> 1. Đọc data từ file (csv, data,...), hiển thị danh sách từ. (Data từ 5000 từ trở lên)
> 2. Tìm kiếm
> 3. Thêm mới
> 4. Edit/Update
> 5. Delete
>
> Level:
> 1. Chạy command line
> 2. Kết hợp Qt, tạo UI
> 3. Kết hợp SQL (SQLite, PostgreSQL) để lưu data
>
> Ngoài ra có thể tự do sáng tạo, add thêm các chức năng khác nếu thấy hay.

## Lựa chọn ngôn ngữ: C++ (Qt) thay vì C thuần

Đề bài ghi rõ "dùng ngôn ngữ C", nhưng project chọn đi thẳng lên **C++ với Qt Widgets**. Đây là quyết định có chủ đích, không phải bỏ sót:

- Level 2 (Qt UI) và Level 3 (SQL) đòi hỏi binding/thư viện mà bản thân chúng đã là C++ (Qt Widgets, Qt Sql) — viết bằng C thuần rồi tự bọc UI/DB sẽ tốn công dựng lại những gì Qt cung cấp sẵn.
- Toàn bộ 5 chức năng bắt buộc (đọc file, tìm kiếm, thêm, sửa, xoá) vẫn được cài đặt tường minh bằng logic thủ công (đọc CSV bằng tay xử lý dấu ngoặc kép, build câu SQL filter thủ công...) chứ không dựa vào cú pháp "ma thuật" chỉ có ở C++ — nên phần lõi vẫn thể hiện đúng tinh thần yêu cầu ban đầu.
- Vì đã lên thẳng Level 3, project **bỏ qua Level 1 (chạy command line thuần)** — không có bản CLI riêng.

Nếu mentor chấm điểm nghiêm ngặt theo "phải là ngôn ngữ C", cần trao đổi thêm hoặc chuẩn bị câu trả lời giải thích lựa chọn này khi báo cáo.

## Đối chiếu chức năng bắt buộc

| # | Yêu cầu | Trạng thái | Vị trí trong code |
|---|---|---|---|
| 1 | Đọc data từ CSV, hiển thị danh sách, ≥5000 từ | ✅ Đã làm — đọc CSV tự xử lý dấu ngoặc kép, hiển thị qua `QTableView` | `databasemanager.cpp` (parseCsvFile), `mainwindow.cpp` (refresh) |
| 2 | Tìm kiếm | ✅ Đã làm — lọc theo từ / cách đọc / nghĩa, kèm lọc theo cấp độ N5–N1 | `mainwindow.cpp` (onSearch) |
| 3 | Thêm mới | ✅ Đã làm — form dùng chung `WordDialog`, có cảnh báo trùng từ | `mainwindow.cpp` (onAdd), `worddialog.cpp` |
| 4 | Edit/Update | ✅ Đã làm — sửa trực tiếp trên dòng đang chọn | `mainwindow.cpp` (onEdit) |
| 5 | Delete | ✅ Đã làm — xoá dòng đang chọn, có xác nhận | `mainwindow.cpp` (onDelete) |

> Lưu ý: chưa xác nhận số lượng từ thực tế trong file CSV nguồn (`dictionary_jp_full.csv`) có đạt ≥5000 từ hay không — cần kiểm tra lại trước khi nộp bài, vì file này hiện không có trong thư mục project.

## Đối chiếu Level

| Level | Yêu cầu | Trạng thái |
|---|---|---|
| 1 | Command line | ❌ Không có — project bỏ qua, đi thẳng lên GUI |
| 2 | Qt UI | ✅ Đã làm — Qt Widgets, bảng + form + dialog chi tiết |
| 3 | SQL (SQLite/PostgreSQL) | ✅ Đã làm — SQLite mặc định, README có sẵn hướng dẫn đổi sang PostgreSQL (chỉ cần sửa `openDatabase`) |

## Tính năng sáng tạo thêm (ngoài yêu cầu bắt buộc)

- Xem chi tiết một từ (double-click), kèm tra cứu online:
  - Thứ tự nét chữ Kanji (ảnh SVG từ KanjiVG)
  - Số nét, âm On/Kun, nghĩa (JSON từ kanjiapi.dev)
- Import CSV có phát hiện trùng lặp, cho người dùng chọn giữ/bỏ từng từ trùng (`duplicateimportdialog.cpp`)
- Lọc theo cấp độ N5–N1 / Trợ từ / Từ láy

## Việc cần làm tiếp (gợi ý, chưa làm)

- Xác minh file CSV nguồn có ≥5000 từ.
- Quyết định có cần bổ sung bản CLI (Level 1) để tài liệu hoá đầy đủ 3 level hay không.
- Cân nhắc ghi chú nguồn dữ liệu KanjiVG (CC BY-SA 3.0) và kanjiapi.dev khi nộp bài, như README đã nhắc.
- Ý tưởng mở rộng đã liệt kê trong README (flashcard, lịch sử tra cứu, text-to-speech, thống kê theo cấp độ, câu ví dụ) — chưa triển khai.
