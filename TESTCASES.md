# Test Case — Từ điển Nhật-Việt (Qt6 + SQLite)

Tài liệu dùng để **demo + review**. Đi lần lượt từng mục, tick vào cột ✔ khi chạy đúng.

---

## 1. Chuẩn bị trước khi demo

| Việc cần làm | Ghi chú |
| --- | --- |
| Build & chạy `JapaneseDictionary.exe` | Kit: Desktop Qt 6.11.1 MinGW 64-bit |
| Có **Internet** | Cần cho Kanji (KanjiVG, kanjiapi.dev) và câu ví dụ (Tatoeba) |
| Chuẩn bị file `test_import.csv` (đã kèm trong dự án) | Dùng cho phần Import |
| (Tuỳ chọn) Xoá `dictionary.db` để bắt đầu với DB trống | File nằm cùng thư mục chạy |

**File `test_import.csv` được thiết kế để bung ra các ca đặc biệt:**
- `図書館` xuất hiện 2 lần → test **trùng ngay trong file**.
- `教師` có nghĩa `"giáo viên, nhà giáo"` bọc ngoặc kép → test **đọc CSV có dấu phẩy trong ô**.
- `割引` có nghĩa chứa `50%` → test **tìm kiếm ký tự `%`** (lỗi đã sửa).
- `食べる` (có Kanji), `水` (1 Kanji), `みず`… → test **màn hình chi tiết Kanji**.

---

## 2. Kịch bản demo nhanh (happy path, ~3 phút)

Chạy đúng thứ tự này để buổi demo trôi chảy:

1. Mở app (bảng trống lần đầu) → **Import CSV** → chọn `test_import.csv`.
2. Hộp thoại "Từ bị trùng" hiện ra (do có dòng `図書館` lặp) → tick 0 dòng → **Bỏ qua tất cả** → thông báo "Đã thêm 8 từ".
3. Gõ `thư` vào ô tìm → bảng lọc còn dòng `図書館`.
4. Chọn cấp độ `N5` → chỉ còn các từ N5.
5. Chọn dòng `食べる` → **Sửa** → đổi nghĩa → Lưu → dòng cập nhật lên đầu bảng.
6. **Nhấp đúp** dòng `食べる` → cửa sổ chi tiết: Kanji `食` chạy hoạt hình thứ tự nét + số nét/âm On-Kun; nhấn **Lấy/đổi câu ví dụ** → chọn 1 câu → câu ví dụ lưu xuống DB.
7. Chọn 1 dòng → **Xoá** → xác nhận → dòng biến mất.

---

## 3. Tìm kiếm & Lọc

| Mã | Bước | Kết quả mong đợi | ✔ |
| --- | --- | --- | --- |
| TC-SEARCH-01 | Gõ `thư` vào ô tìm | Chỉ hiện từ có `thư` trong từ/cách đọc/nghĩa (vd `図書館`) | |
| TC-SEARCH-02 | Gõ `たべ` | Lọc theo **cách đọc** → hiện `食べる` | |
| TC-SEARCH-03 | Gõ `せんせい` rồi xoá hết | Xoá hết → hiện lại **toàn bộ** danh sách | |
| TC-SEARCH-04 | Chọn cấp độ `N5` | Chỉ hiện các từ cấp `N5` | |
| TC-SEARCH-05 | Chọn `Tất cả` | Bỏ lọc cấp độ, hiện lại tất cả | |
| TC-SEARCH-06 | Gõ `水` **và** chọn `N5` | Kết hợp 2 điều kiện (AND): từ vừa khớp `水` vừa là N5 | |
| TC-SEARCH-07 | Gõ 1 chuỗi vô nghĩa `xyzxyz` | Bảng trống, không lỗi | |
| TC-SEARCH-08 *(regression)* | Gõ `50%` | **Chỉ** khớp `割引` (nghĩa chứa `50%`). `%` được coi là ký tự thường, không phải wildcard | |
| TC-SEARCH-09 *(regression)* | Gõ 1 dấu `%` | Chỉ khớp dòng thật sự chứa `%` (không hiện toàn bộ bảng như lỗi cũ) | |
| TC-SEARCH-10 — Xếp theo độ khớp (cột từ) | Có sẵn cả `水` (từ = 水) và 1 từ khác chỉ *chứa* 水 (vd `水曜日`) → gõ `水` | Dòng **khớp chính xác `水`** nằm **trên cùng**, sau đó mới đến `水曜日` (chỉ chứa 水) | |
| TC-SEARCH-11 — Xếp theo độ khớp (cột nghĩa) | Có `手紙` (nghĩa `thư`) và `図書館` (nghĩa `thư viện`) → gõ `thư` | `手紙` (nghĩa **đúng bằng** "thư") nằm **trên** `図書館` (nghĩa chỉ **bắt đầu bằng** "thư") — không còn bị đẩy xuống cuối | |

> Lưu ý kỹ thuật khi review: SQLite `LIKE` chỉ không phân biệt hoa/thường với ASCII; chữ Nhật/Việt có dấu là so khớp chính xác. Đây là hành vi bình thường, không phải lỗi.

---

## 4. Thêm từ (nút ➕ Thêm)

| Mã | Bước | Kết quả mong đợi | ✔ |
| --- | --- | --- | --- |
| TC-ADD-01 | Mở form, để trống **Từ** → Lưu | Cảnh báo "Từ, Cách đọc và Nghĩa không được để trống", không lưu | |
| TC-ADD-02 | Nhập đủ Từ/Cách đọc/Nghĩa mới, **không** chọn câu ví dụ → Lưu | Tự động bật hộp thoại gợi ý câu ví dụ (Tatoeba) trước khi lưu | |
| TC-ADD-03 | Trong hộp gợi ý → **Bỏ qua** | Vẫn lưu từ (không có câu ví dụ); từ mới lên **đầu** bảng | |
| TC-ADD-04 | Thêm từ trùng `先生 / せんせい` (đã có) | Hỏi "Từ đã tồn tại… vẫn thêm?" → chọn **No** thì không thêm | |
| TC-ADD-05 | Cùng ca trên → chọn **Yes** | Tạo thêm 1 bản ghi mới (cho phép trùng có chủ đích) | |
| TC-ADD-06 | Nhập Cấp độ tự gõ `Trợ từ` (combobox editable) | Lưu đúng giá trị `Trợ từ` | |

---

## 5. Sửa từ (nút ✏️ Sửa)

| Mã | Bước | Kết quả mong đợi | ✔ |
| --- | --- | --- | --- |
| TC-EDIT-01 | Không chọn dòng nào → Sửa | Thông báo "Hãy chọn một từ để sửa" | |
| TC-EDIT-02 | Chọn 1 dòng → Sửa → đổi Nghĩa → Lưu | Bảng cập nhật, dòng vừa sửa lên đầu | |
| TC-EDIT-03 | Sửa 1 từ nhưng **không đổi** word/reading → Lưu | **Không** báo trùng với chính nó (loại trừ id của nó) | |
| TC-EDIT-04 | Sửa word/reading thành trùng 1 dòng khác | Hỏi "đã có ở dòng khác… vẫn lưu?" | |
| TC-EDIT-05 | Xoá trống Nghĩa → Lưu | Cảnh báo thiếu dữ liệu, không lưu | |

---

## 6. Xoá từ (nút 🗑️ Xoá)

| Mã | Bước | Kết quả mong đợi | ✔ |
| --- | --- | --- | --- |
| TC-DEL-01 | Không chọn dòng → Xoá | Thông báo "Hãy chọn một từ để xoá" | |
| TC-DEL-02 | Chọn dòng → Xoá → **No** | Không xoá gì | |
| TC-DEL-03 | Chọn dòng → Xoá → **Yes** | Dòng biến mất khỏi bảng và DB | |

---

## 7. Import CSV (nút 📂 Import CSV)

| Mã | Bước | Kết quả mong đợi | ✔ |
| --- | --- | --- | --- |
| TC-IMP-01 | Import `test_import.csv` vào DB trống | Hộp "Từ bị trùng" hiện `図書館` (lặp trong file); các từ còn lại vào thẳng | |
| TC-IMP-02 | Ở hộp trùng → **Bỏ qua tất cả** | Thông báo "Đã thêm 8 từ" (bỏ dòng lặp) | |
| TC-IMP-03 | Import lại **cùng file** lần 2 | Lần này **tất cả** đều bị coi là trùng (đã có trong DB) → hộp trùng liệt kê hết | |
| TC-IMP-04 | Ở hộp trùng → tick 1–2 dòng → **Thêm mục đã chọn** | Chỉ thêm đúng số dòng đã tick; thông báo đúng số lượng | |
| TC-IMP-05 | Kiểm tra dòng `教師` sau import | Nghĩa hiển thị đầy đủ `giáo viên, nhà giáo` (dấu phẩy trong ngoặc kép được đọc đúng, không bị tách cột) | |
| TC-IMP-06 | Trong hộp trùng bấm "Chọn tất cả" | Mọi checkbox được tick; bấm lần nữa thì bỏ tick hết | |
| TC-IMP-07 | Chọn 1 file không phải CSV / rỗng | Thông báo "Không đọc được dữ liệu từ file này" | |

---

## 8. Chi tiết + Kanji + Câu ví dụ

| Mã | Bước | Kết quả mong đợi | ✔ |
| --- | --- | --- | --- |
| TC-DET-01 | **Nhấp đúp** 1 dòng (hoặc chọn dòng + nút 🔎 Chi tiết) | Mở cửa sổ chi tiết đúng từ | |
| TC-DET-02 | Xem từ có Kanji (`食べる`) | Mỗi Kanji có 1 khung: hình **hoạt hình thứ tự nét** + số nét, âm On/Kun | |
| TC-DET-03 | Thêm 1 từ có ô **Từ** chỉ gồm kana (vd `たべる`) rồi mở Chi tiết | Hiện dòng "Từ này không chứa Kanji (chỉ có kana)" | |
| TC-DET-04 | Nhấn **Lấy/đổi câu ví dụ** → chọn câu → chọn | Câu ví dụ hiển thị và được **lưu thẳng xuống DB** (mở lại vẫn còn) | |
| TC-DET-05 | Trong hộp câu ví dụ → **Chọn câu khác** | Hiện danh sách các câu còn lại; chọn/ nhấp đúp 1 câu để lấy | |
| TC-DET-06 | Từ đã có câu ví dụ → **Xoá câu ví dụ** | Câu ví dụ bị xoá khỏi DB | |
| TC-DET-07 | Từ đã có câu ví dụ → **Bỏ qua (giữ nguyên)** | Không đổi gì cả | |

---

## 9. Regression — 4 lỗi vừa sửa (phần "ăn điểm" khi review)

| Mã | Cách tái hiện | Kết quả mong đợi (sau khi sửa) | ✔ |
| --- | --- | --- | --- |
| TC-FIX-01 — Rò rỉ QNetworkReply | Mở cửa sổ Chi tiết 1 từ có Kanji rồi **đóng ngay** khi còn "Đang tải…"; lặp lại ~20 lần | App vẫn ổn định, không tăng bộ nhớ bất thường. Reply được gán parent nên bị huỷ cùng dialog | |
| TC-FIX-02 — Search `%` | (Xem TC-SEARCH-08/09) | `%`, `_` được tìm đúng nghĩa đen, không còn là wildcard | |
| TC-FIX-03 — SVG lỗi mạng | **Tắt Internet** → mở Chi tiết 1 từ có Kanji | Khung Kanji hiện **dấu X mờ** + tooltip "Không tải được cách viết (kiểm tra kết nối mạng)" thay vì để trống | |
| TC-FIX-04 — Khoá chống trùng | Import bộ dữ liệu có word/reading chứa ký tự lạ | Không báo trùng nhầm giữa 2 từ khác nhau (khoá dùng tiền tố độ dài, không dựa vào dấu `\|`) | |

---

## 10. Câu hỏi review có thể gặp & trả lời nhanh

- **Có chống SQL injection không?** Có. Toàn bộ INSERT/UPDATE/keyExists/updateExample dùng **prepared statement + bindValue**. Riêng ô tìm kiếm ghép chuỗi thì đã escape `'` và các ký tự wildcard `\ % _` kèm mệnh đề `ESCAPE '\'`.
- **Gọi mạng có làm treo giao diện không?** Không. Dùng `QNetworkAccessManager` **bất đồng bộ** (signal/slot), UI không bị chặn.
- **DB cũ chưa có cột câu ví dụ thì sao?** Khi mở DB, `migrateExampleColumns()` tự `ALTER TABLE` thêm `example_jp`/`example_vi` nếu thiếu.
- **Đọc CSV có xử lý dấu phẩy trong ô không?** Có, `parseCsvLine` hiểu ô bọc `"..."` và `""` là một dấu nháy kép thật (xem TC-IMP-05).
- **Import nhiều dòng có nhanh không?** Có, toàn bộ INSERT gói trong 1 **transaction**.
- **Đổi sang PostgreSQL có khó không?** Chỉ sửa `openDatabase` (đổi driver `QPSQL` + thông tin kết nối), phần CRUD giữ nguyên.
