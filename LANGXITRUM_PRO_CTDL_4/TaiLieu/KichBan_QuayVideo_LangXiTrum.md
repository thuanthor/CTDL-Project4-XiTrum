# Kịch bản Quay Video Chi tiết — `PRO_CTDL_4` (Làng Xì Trum Shop)

> **Đề tài:** `PRO_CTDL_4` — *Chương trình Quản lý Bán hàng Online (Làng Xì Trum Shop)* | Học phần **CTDL & GT** (`2611COMP101602`, Khoa CNTT — ĐH Sư phạm TP.HCM).  
> **Giảng viên hướng dẫn:** ThS. Nguyễn Đỗ Thái Nguyên | **Nhóm thực hiện:** Làng Xì Trum (5 thành viên).  
> **Thư mục mã nguồn trên máy:** `d:\DaiHoc\CTDL\LANGXITRUM\CTDL-Project5-XiTrum` *(khi thuyết minh đọc tên mã đề tài chính thức **`PRO_CTDL_4`**)*.  
> **Tổng thời lượng mục tiêu:** **`06:20`** (6 phân đoạn, gồm **5 lần đối chiếu file `.txt` trực tiếp** sau từng thao tác ghi).  
> **Lưu ý khi quay:** Tuyệt đối **không** nhắc chức năng thống kê doanh thu (không có trong đề bài và mã nguồn).

---

## 0. Thiết lập nhanh trước khi bấm Record (làm trước 1 lần)

1. **Chia đôi màn hình (1920×1080):**
   - **Nửa TRÁI (55% màn hình):** Mở **Windows Terminal (PowerShell)** tại `d:\DaiHoc\CTDL\LANGXITRUM\CTDL-Project5-XiTrum`, font **Cascadia Mono / Consolas** cỡ **14–16pt**, kéo ngang tối thiểu **115–120 cột** (để bảng 8 cột không bị xuống dòng).
   - **Nửa PHẢI (45% màn hình):** Mở **VS Code** tại thư mục `CTDL-Project5-XiTrum`, thu gọn Terminal/Panel dưới, phóng chữ (`Ctrl` + `=`) cho dễ đọc. Mở sẵn **5 tab** theo đúng thứ tự:
     1. `src/CauTrucDuLieu/CayNhiPhanTimKiem.h`
     2. `src/TienIch/HangSo.h`
     3. `DuLieu/HangHoa.txt` *(ghim tab)*
     4. `DuLieu/DonHang.txt` *(ghim tab)*
     5. `DuLieu/Admin.txt`
   - **Cực kỳ quan trọng:** Tuyệt đối **không gõ sửa tay hay bấm `Ctrl+S`** vào `HangHoa.txt` và `DonHang.txt` bên VS Code trong lúc quay — giữ nguyên để VS Code **tự động tải lại (auto-reload)** ngay khi `main.exe` ghi file.
2. **Bật tiếng Việt & Âm thanh:**
   - Bật **Unikey / EVKey** ở bảng mã **Unicode** *(dựng sẵn)* để nhập `Nguyễn Văn Minh` có dấu.
   - Bật **Do Not Disturb / Focus Assist** tắt mọi thông báo Windows, Zalo, trình duyệt.
   - Thử mic 10 giây bằng OBS Studio / Xbox Game Bar đảm bảo giọng nói rõ, không rè.
3. **Chạy 1 lần khối lệnh chuẩn bị trong Windows Terminal (trước khi bấm Record):**
   ```powershell
   cd d:\DaiHoc\CTDL\LANGXITRUM\CTDL-Project5-XiTrum
   chcp 65001 | Out-Null
   $BackupDir = "$env:TEMP\XiTrum_DuLieu_Goc"
   Copy-Item -Path ".\DuLieu" -Destination $BackupDir -Recurse -Force
   New-Item -ItemType Directory -Path "D:\DaiHoc\CTDL\LANGXITRUM\LangXiTrum_PRO_CTDL_4" -Force | Out-Null
   cls
   ```
   *(Lệnh `chcp 65001` bắt buộc chạy trước để cửa sổ PowerShell nhập tên tiếng Việt UTF-8 `Nguyễn Văn Minh` không bị lỗi mã hóa CP437; `$BackupDir` dùng để khôi phục dữ liệu gốc sau khi quay xong).*

---

## Phần 3: Kịch bản Quay Video Chi tiết từng thao tác (`06:20`)

### 3.1. Tổng quan 6 phân đoạn & 5 mốc đối chiếu file `.txt`

| Phân đoạn | Timecode | Thời lượng | Nội dung thao tác chính | Mốc đối chiếu file `.txt` |
| :-: | :---: | :-: | :--- | :--- |
| **1** | `00:00 – 00:45` | 45s | Giới thiệu `PRO_CTDL_4`, cây thư mục `src/` (OOP + Template + Coding V2) & 3 tệp dữ liệu gốc | Mở xem trước `HangHoa.txt`, `DonHang.txt`, `Admin.txt` |
| **2** | `00:45 – 01:15` | 30s | Biên dịch `g++ -Wall -Wextra` (0 warning) & khởi chạy `./main.exe` (Banner + Menu chính) | — |
| **3** | `01:15 – 02:05` | 50s | Khách hàng `[1]` Hiển thị BST (LNR) + Selection Sort; `[2]` Tìm kiếm tuyến tính + test lỗi rỗng | — |
| **4** | `02:05 – 03:25` | 80s | Khách hàng `[3]` Test lỗi SĐT & giữ hàng FIFO -> Đặt đơn số 3 gồm **2 mã** (tên UTF-8) | **ĐỐI CHIẾU #1:** `DonHang.txt` (`#NEXT\|4` + đơn 3) & `HangHoa.txt` (chưa trừ) |
| **5** | `03:25 – 05:35` | 130s | Quản lý `[4]`: Đăng nhập (`Backspace`, `ESC`, `user1`) -> `[1]` Xử lý đơn FIFO -> `[2]` Thêm / Sửa SL / Xóa hàng hóa | **ĐỐI CHIẾU #2–#5:** Đối chiếu `DonHang.txt` & `HangHoa.txt` ngay sau **mỗi** thao tác ghi |
| **6** | `05:35 – 06:20` | 45s | Chạy `chuan_code_v2_test.ps1` & `he_thong_toan_dien_test.ps1` (PASS 100%) + Lời kết | — |

---

### 3.2. Kịch bản chi tiết từng bước (Click — Nhập — Phím — Kiểm tra màn hình — Thoại)

> **Quy ước ký hiệu trong từng bước:**
> - **[PHẢI — VS Code]** / **[TRÁI — Terminal]**: Cửa sổ cần click chuột vào trước khi thao tác.
> - **Dấu nhắc:** Dòng chữ chương trình đang hiển thị chờ bạn nhập.
> - **Gõ / Bấm:** Chính xác từng ký tự cần gõ và phím cần bấm (`Enter`, `Backspace`, `ESC`, `↑`).
> - **Kiểm tra màn hình:** Kết quả phải khớp trên Terminal/VS Code trước khi đi tiếp.
> - **Thoại:** Câu thuyết minh đọc ngay trong lúc tay thực hiện thao tác đó.

---

#### Phân đoạn 1 (`00:00 – 00:45` | 45 giây): Giới thiệu đề tài, kiến trúc OOP/Template & 3 file dữ liệu gốc

##### Bước 1.1 (`00:00 – 00:15`) — Trình chiếu cây thư mục 5 tầng `src/`
- **[PHẢI — VS Code]:** Mở sẵn thanh Explorer bên trái của VS Code, bung thư mục `src/`.
- **Thao tác chuột:** Rà con trỏ lần lượt từ trên xuống dưới qua 5 thư mục con:
  1. `src/CauTrucDuLieu/` *(6 file `.h`: `Node.h`, `DanhSachLienKet.h`, `HangDoi.h`, `NutCay.h`, `CayNhiPhanTimKiem.h`, `ThuatToan.h`)*
  2. `src/DoiTuong/` *(5 cặp lớp thực thể)*
  3. `src/TienIch/` *(`HangSo.h`, `KiemTra`, `XuLiChuoi`)*
  4. `src/GiaoDien/` *(`CotBang`, `GiaoDien`)*
  5. `src/NghiepVu/` *(`CuaHang`, `UngDung`)*
- **Thoại:**
  > *"Xin chào thầy và các bạn. Em đại diện nhóm Làng Xì Trum xin trình bày video demo đồ án `PRO_CTDL_4`: Chương trình Quản lý Bán hàng Online — Làng Xì Trum Shop. Toàn bộ mã nguồn C++ được thiết kế theo hướng đối tượng và Template, gồm 17 lớp tách riêng tệp chia thành 5 tầng rõ ràng."*

##### Bước 1.2 (`00:15 – 00:30`) — Minh chứng Template & C++ Coding Standard V2
- **[PHẢI — VS Code]:**
  1. Click tab **`src/CauTrucDuLieu/CayNhiPhanTimKiem.h`** -> Di chuột chỉ dòng 10 (`template <class DataType>`) và block comment chuẩn `/** @Description ... */`.
  2. Click tab **`src/TienIch/HangSo.h`** -> Lướt nhẹ xuống cho thấy toàn bộ hằng số và `enum` được gom tập trung (không hardcode magic number).
- **Thoại:**
  > *"Dự án tuân thủ nghiêm ngặt C++ Coding Standard V2: đặt tên Hungarian Notation, block comment Doxygen, thụt Tab và gom toàn bộ hằng số vào `HangSo.h`. Hệ thống tự cài đặt đủ 4 cấu trúc dữ liệu và giải thuật từ Chương 2 đến Chương 5: Selection Sort và Linear Search ở `ThuatToan.h`, Danh sách liên kết đơn cho tài khoản và chi tiết đơn hàng, Hàng đợi FIFO cho hàng chờ duyệt đơn, và Cây nhị phân tìm kiếm BST lưu kho hàng theo mã."*

##### Bước 1.3 (`00:30 – 00:45`) — Mở xem trạng thái gốc của 3 tệp dữ liệu `DuLieu/`
- **[PHẢI — VS Code]:** Lần lượt click và dừng 3–4 giây ở mỗi tab:
  1. Click tab **`DuLieu/HangHoa.txt`** -> Chỉ chuột vào dòng 1..8 (8 mặt hàng từ `A001` đến `D002`), dừng trỏ tại **dòng 4** (`B002|Dep sandal|Thai Lan|Nau|220000|05/11/2026|0` — số lượng = `0`).
  2. Click tab **`DuLieu/DonHang.txt`** -> Chỉ chuột vào **dòng 1** (`#NEXT|3`), **dòng 2** (đơn 1 `Nguyen Van An`, `A001:3:450000`) và **dòng 3** (đơn 2 `Tran Thi Binh`, nhiều mã `B001:2:1300000,C002:1:120000`).
  3. Click tab **`DuLieu/Admin.txt`** -> Chỉ chuột vào 2 dòng (`admin|admin123`, `user1|12345678`).
  4. **Click quay lại giữ tab `DuLieu/DonHang.txt` hiển thị sẵn** *(để chuẩn bị cho Đối chiếu #1 ở Phân đoạn 4)*.
- **Thoại:**
  > *"Đây là 3 tệp dữ liệu gốc trong `DuLieu/`: `HangHoa.txt` gồm 8 sản phẩm với `B002` đang hết hàng; `DonHang.txt` có `#NEXT|3` và 2 đơn đang chờ xử lý, trong đó đơn số 2 đặt cùng lúc 2 mã hàng; và `Admin.txt` lưu các tài khoản quản trị."*

---

#### Phân đoạn 2 (`00:45 – 01:15` | 30 giây): Biên dịch sạch (0 warning) & Khởi chạy ứng dụng

##### Bước 2.1 (`00:45 – 01:00`) — Biên dịch toàn bộ 30 tệp nguồn bằng `g++`
- **[TRÁI — Terminal]:** Click vào cửa sổ Windows Terminal bên trái.
- **Dán lệnh và bấm `Enter`:**
  ```powershell
  g++ -std=c++11 -Wall -Wextra -g -Isrc/CauTrucDuLieu -Isrc/DoiTuong -Isrc/TienIch -Isrc/GiaoDien -Isrc/NghiepVu main.cpp src/DoiTuong/*.cpp src/TienIch/*.cpp src/GiaoDien/*.cpp src/NghiepVu/*.cpp -o main.exe
  ```
- **Kiểm tra màn hình:** Chờ ~2–3 giây con trỏ quay lại dấu nhắc `PS ...>` mà **không in bất kỳ dòng lỗi hay cảnh báo nào** (`-Wall -Wextra` = 0 warning).
- **Thoại:**
  > *"Bây giờ em biên dịch toàn bộ 30 tệp mã nguồn bằng `g++` với cờ `-std=c++11 -Wall -Wextra`. Quá trình biên dịch hoàn tất sạch sẽ, không có bất kỳ lỗi hay cảnh báo nào."*

##### Bước 2.2 (`01:00 – 01:15`) — Khởi chạy `./main.exe` & vào Menu chính
- **[TRÁI — Terminal]:**
  1. Gõ `./main.exe` rồi bấm **`Enter`**.
  2. **Kiểm tra màn hình:** Hiện khung Banner nhiều màu **`LANG XI TRUM SHOP`**, dòng `CHUONG TRINH QUAN LI BAN HANG ONLINE`, `Mon Cau truc du lieu - Project 4 (PRO_CTDL_4)`, dòng xám `Dang tai du lieu tu file...` và dấu nhắc `Nhan Enter de bat dau...`.
  3. **Dừng 2 giây** để người xem nhìn rõ Banner, sau đó bấm **`Enter`**.
  4. **Kiểm tra màn hình:** Màn hình xóa sạch, mở khung **`QUAN LI BAN HANG ONLINE`** gồm `[1]..[4]`, `[0] Thoat chuong trinh`, dòng `Hom nay: dd/mm/yyyy` và dấu nhắc `>> Chon chuc nang: `.
- **Thoại:**
  > *"Em khởi chạy `./main.exe`. Chương trình tự động bật chế độ UTF-8 và màu ANSI, hiển thị banner Làng Xì Trum Shop, nạp dữ liệu từ 3 tệp `.txt` — hỗ trợ an toàn cả trường hợp tệp có UTF-8 BOM — nhấn Enter để vào Menu chính."*

---

#### Phân đoạn 3 (`01:15 – 02:05` | 50 giây): Phân hệ Khách hàng — `[1]` Hiển thị & Sắp xếp + `[2]` Tìm kiếm

##### Bước 3.1 (`01:15 – 01:28`) — `[1]` Hiển thị danh sách hàng hóa (duyệt LNR cây BST)
- **[TRÁI — Terminal]:**
  - Dấu nhắc: `>> Chon chuc nang: `
  - **Gõ:** `1` -> bấm **`Enter`**.
- **Kiểm tra màn hình:**
  - Tiêu đề `THONG TIN HANG HOA`.
  - Bảng 8 cột (`STT | Ma | Ten hang | Noi SX | Mau sac | Gia ban (VND) | Ngay nhap | So luong`) có 8 dòng từ `A001` đến `D002`.
  - **Dòng 4 (`B002 | Dep sandal`) tô ĐỎ toàn dòng**, cột `So luong` ghi **`Het hang`**.
  - Dòng xanh ngọc: `Tong so mat hang: 8  (Dang hien thi theo Ma hang tang dan - duyet LNR cay BST)`.
  - Dòng vàng bên dưới: `Tuy chon sap xep (Selection Sort): [1] Gia tang dan | [2] Gia giam dan | [3] Ten A-Z | [4] Ma hang (BST) | [0] Quay lai`.
  - Dấu nhắc: `>> Chon (0-4): `.
- **Thao tác chuột:** Rà chuột nhanh dọc cột `Ma` (`A001` -> `D002`) rồi chỉ vào dòng đỏ `B002` `Het hang`.
- **Thoại:**
  > *"Đầu tiên là chức năng 1: Hiển thị thông tin hàng hóa. Hệ thống duyệt trung thứ tự LNR trên cây BST nên danh sách tự động sắp theo mã hàng tăng dần từ `A001` đến `D002`. Sản phẩm có số lượng bằng 0 như `B002` được tô đỏ chữ `Het hang` rất dễ nhận biết."*

##### Bước 3.2 (`01:28 – 01:40`) — Sắp xếp Selection Sort theo Giá tăng dần & quay về Menu chính
- **[TRÁI — Terminal]:**
  1. Tại dấu nhắc `>> Chon (0-4): ` -> **Gõ:** `1` -> bấm **`Enter`**.
  2. **Kiểm tra màn hình:** In lại bảng đã sắp xếp: dòng 1 là **`C002` (`120.000`)**, dòng 3 là **`B002` (`220.000`, tô đỏ)**, dòng 8 cuối bảng là **`D001` (`1.850.000`)**; bên dưới có dòng xanh lá: `Da sap xep theo: Gia ban tang dan (Selection Sort)`.
  3. Tại dấu nhắc `>> Chon (0-4): ` -> **Gõ:** `0` -> bấm **`Enter`** *(thoát menu sắp xếp)*.
  4. Hiện câu hỏi: `Ban co muon thuc hien chuc nang khac? (c: Quay lai menu / k: Ket thuc): ` -> **Gõ:** `c` -> bấm **`Enter`**.
  5. **Kiểm tra màn hình:** Xóa màn hình, quay về Menu chính `QUAN LI BAN HANG ONLINE`.
- **Thoại:**
  > *"Em chọn `1` để chạy thuật toán Selection Sort sắp xếp theo giá bán tăng dần: `C002` giá `120.000` đồng được đưa lên đầu và `D001` giá `1.850.000` đồng xuống cuối. Nhấn `0` để quay lại rồi chọn `c` để tiếp tục chức năng khác."*

##### Bước 3.3 (`01:40 – 01:52`) — `[2]` Tìm kiếm hàng hóa: Test lỗi nhập toàn khoảng trắng
- **[TRÁI — Terminal]:**
  1. Tại `>> Chon chuc nang: ` -> **Gõ:** `2` -> bấm **`Enter`**.
  2. Hiện tiêu đề `TIM KIEM THONG TIN HANG HOA` và dấu nhắc `Nhap ten hang hoa can tim: `.
  3. **Gõ:** nhấn phím **`Space` 3 lần** (`   `) -> bấm **`Enter`**.
  4. **Kiểm tra màn hình:**
     - Badge đỏ **` LOI `** `Ten hang can tim khong hop le: khong duoc de trong hoac chi nhap khoang trang.`
     - Badge đỏ **` LOI `** `Chuc nang dang thuc hien da bi huy do du lieu khong hop le.`
  5. Tại `Ban co muon thuc hien chuc nang khac? (c: Quay lai menu / k: Ket thuc): ` -> **Gõ:** `c` -> bấm **`Enter`** *(quay về Menu chính)*.
- **Thoại:**
  > *"Tiếp theo là chức năng 2: Tìm kiếm theo tên. Trước hết em thử nhập toàn khoảng trắng: hệ thống lập tức báo lỗi màu đỏ, hủy chức năng đang thực hiện và hỏi quay lại menu đúng theo yêu cầu đề bài."*

##### Bước 3.4 (`01:52 – 02:05`) — `[2]` Tìm kiếm hợp lệ với từ khóa `ao` (Linear Search)
- **[TRÁI — Terminal]:**
  1. Tại `>> Chon chuc nang: ` -> **Gõ:** `2` -> bấm **`Enter`**.
  2. Tại `Nhap ten hang hoa can tim: ` -> **Gõ:** `ao` -> bấm **`Enter`**.
  3. **Kiểm tra màn hình:**
     - Bảng 2 kết quả: `1 | A001 | Ao thun nam | ...` và `2 | B001 | Giay the thao | ...`.
     - Badge xanh lá **` OK `** `Tim thay 2 mat hang phu hop voi tu khoa "ao".`
  4. Tại `Ban co muon thuc hien chuc nang khac? (c: Quay lai menu / k: Ket thuc): ` -> **Gõ:** `c` -> bấm **`Enter`** *(quay về Menu chính)*.
- **Thoại:**
  > *"Em chọn `c` rồi tìm lại với từ khóa `ao`: thuật toán Linear Search khớp chuỗi con không phân biệt hoa thường trả về ngay 2 mặt hàng là `Ao thun nam` và `Giay the thao`."*

---

#### Phân đoạn 4 (`02:05 – 03:25` | 80 giây): Phân hệ Khách hàng — `[3]` Đặt hàng Online, Ràng buộc & Đối chiếu `DonHang.txt` (#1)

##### Bước 4.1 (`02:05 – 02:20`) — Test ràng buộc #1: Số điện thoại sai (thiếu chữ số)
- **[TRÁI — Terminal]:**
  1. Tại `>> Chon chuc nang: ` -> **Gõ:** `3` -> bấm **`Enter`**. *(Hiện tiêu đề `DAT HANG ONLINE` và bảng 8 sản phẩm).*
  2. `Ten khach hang     : ` -> **Gõ:** `Le Minh` -> bấm **`Enter`**.
  3. `Dia chi khach hang : ` -> **Gõ:** `10 Le Loi` -> bấm **`Enter`**.
  4. `So dien thoai      : ` -> **Gõ:** `090123` *(chỉ 6 chữ số)* -> bấm **`Enter`**.
- **Kiểm tra màn hình:**
  - Badge đỏ **` LOI `** `So dien thoai khong hop le: phai gom DUNG 10 chu so (ban nhap 6 chu so).`
  - Badge đỏ **` LOI `** `Chuc nang dang thuc hien da bi huy do du lieu khong hop le.`
  - Tab `DonHang.txt` bên phải **không thay đổi gì**.
- **Thoát về Menu chính:** Tại câu hỏi tiếp tục `(c/k)` -> **Gõ:** `c` -> bấm **`Enter`**.
- **Thoại:**
  > *"Sang chức năng 3: Đặt hàng online. Em kiểm chứng trước các ràng buộc dữ liệu: tên khách hỗ trợ tiếng Việt UTF-8 có dấu từ 2 chữ cái trở lên và không chứa số; địa chỉ không được rỗng hay chứa dấu gạch đứng; số điện thoại bắt buộc đúng 10 chữ số bắt đầu bằng 0 — nhập thiếu chỉ 6 số `090123`, hệ thống báo lỗi, hủy chức năng ngay và không ghi rác vào file."*

##### Bước 4.2 (`02:20 – 02:40`) — Test ràng buộc #2: Vượt số lượng khả dụng do đơn chờ giữ hàng FIFO
- **[TRÁI — Terminal]:**
  1. Tại `>> Chon chuc nang: ` -> **Gõ:** `3` -> bấm **`Enter`**.
  2. `Ten khach hang     : ` -> **Gõ:** `Le Minh` -> bấm **`Enter`**.
  3. `Dia chi khach hang : ` -> **Gõ:** `10 Le Loi` -> bấm **`Enter`**.
  4. `So dien thoai      : ` -> **Gõ:** `0901234567` -> bấm **`Enter`**.
  5. `Ma hang (4 ky tu)  : ` -> **Gõ:** `A001` -> bấm **`Enter`**.
  6. **Dừng 1 giây chỉ chuột vào dòng xanh ngọc vừa hiện:**  
     `-> Ten hang: Ao thun nam | Don gia: 150.000 VND | Ton kho: 50 | Cho xu li: 3 | Co the dat toi da: 47`
  7. `So luong dat       : ` -> **Gõ:** `48` -> bấm **`Enter`**.
- **Kiểm tra màn hình:**
  - Badge đỏ **` LOI `** `So luong dat khong hop le: phai nam trong khoang tu 1 den 47.`
  - Badge đỏ **` LOI `** `Chuc nang dang thuc hien da bi huy do du lieu khong hop le.`
- **Thoát về Menu chính:** Tại câu hỏi tiếp tục `(c/k)` -> **Gõ:** `c` -> bấm **`Enter`**.
- **Thoại:**
  > *"Ngoài ra hệ thống không cho đặt mặt hàng đã hết như `B002`, và tự động trừ số lượng các đơn chờ đang giữ. Mã `A001` tồn kho 50 nhưng đơn số 1 đang chờ giữ 3 cái nên chỉ còn đặt tối đa 47; em cố nhập 48 thì hệ thống chặn ngay lập tức."*

##### Bước 4.3 (`02:40 – 03:10`) — Đặt đơn hợp lệ (Đơn số 3) tên tiếng Việt có dấu, gồm 2 mã hàng
- **[TRÁI — Terminal]:**
  1. Tại `>> Chon chuc nang: ` -> **Gõ:** `3` -> bấm **`Enter`**.
  2. `Ten khach hang     : ` -> **Gõ (hoặc dán):** `Nguyễn Văn Minh` -> bấm **`Enter`**.
  3. `Dia chi khach hang : ` -> **Gõ:** `25 Nguyen Trai, Quan 5, TP.HCM` -> bấm **`Enter`**.
  4. `So dien thoai      : ` -> **Gõ:** `0987654321` -> bấm **`Enter`**.
  5. **Nhập mã hàng thứ 1 (chữ thường để thấy tự động in hoa):**
     - `Ma hang (4 ky tu)  : ` -> **Gõ:** `a001` -> bấm **`Enter`**. *(Hiện dòng gợi ý `Co the dat toi da: 47`).*
     - `So luong dat       : ` -> **Gõ:** `2` -> bấm **`Enter`**.
  6. **Chọn đặt thêm mã hàng thứ 2:**
     - `Ban co muon dat them ma hang khac vao don nay? (c/k): ` -> **Gõ:** `c` -> bấm **`Enter`**.
     - `Ma hang (4 ky tu)  : ` -> **Gõ:** `C001` -> bấm **`Enter`**. *(Hiện `Balo laptop | Don gia: 480.000 VND | Ton kho: 15 | Cho xu li: 0 | Co the dat toi da: 15`).*
     - `So luong dat       : ` -> **Gõ:** `1` -> bấm **`Enter`**.
     - `Ban co muon dat them ma hang khac vao don nay? (c/k): ` -> **Gõ:** `k` -> bấm **`Enter`**.
  7. **Kiểm tra màn hình tóm tắt đơn hàng vừa hiện:**
     - Khung **`DON HANG SO 3`**: `Khach hang : Nguyễn Văn Minh`, `Dia chi : 25 Nguyen Trai, Quan 5, TP.HCM`, `So dien thoai : 0987654321`, `Ngay dat : <ngày hôm nay>`.
     - Bảng 2 dòng: `A001 | Ao thun nam | 2 | 300.000` và `C001 | Balo laptop | 1 | 480.000`.
     - Dòng nổi bật: **`TONG TIEN : 780.000 VND`**.
  8. **Xác nhận đặt đơn:**
     - `Xac nhan dat don hang nay? (c/k): ` -> **Gõ:** `c` -> bấm **`Enter`**.
  9. **Kiểm tra màn hình:**
     - Badge xanh lá **` OK `** `Don hang dang cho xu li (Don so 3). Da luu vao file DuLieu/DonHang.txt.`
     - **Dừng lại** tại dấu nhắc `Ban co muon thuc hien chuc nang khac? (c: Quay lai menu / k: Ket thuc): ` *(chưa bấm `c` vội để đi đối chiếu file)*.
- **Thoại:**
  > *"Bây giờ em đặt một đơn hợp lệ cho khách hàng tên tiếng Việt có dấu `Nguyễn Văn Minh`, đặt 2 mã trong cùng một đơn: đầu tiên là `a001` số lượng 2 — mã tự chuẩn hóa in hoa thành `A001` — chọn `c` để thêm mã `C001` số lượng 1, rồi chọn `k`. Hệ thống xuất tóm tắt Đơn hàng số 3 tổng tiền `780.000` đồng. Em gõ `c` xác nhận thì nhận thông báo đơn số 3 đang chờ xử lý."*

##### Bước 4.4 (`03:10 – 03:25`) — **[ĐỐI CHIẾU FILE #1]** Kiểm tra `DonHang.txt` & `HangHoa.txt` ngay sau khi đặt hàng
- **[PHẢI — VS Code]:**
  1. Click tab **`DuLieu/DonHang.txt`** -> Dùng chuột bôi đen / chỉ lần lượt vào:
     - **Dòng 1:** Đã đổi từ `#NEXT|3` thành **`#NEXT|4`**.
     - **Dòng 4 (mới xuất hiện):**  
       `3|Nguyễn Văn Minh|25 Nguyen Trai, Quan 5, TP.HCM|0987654321|<ngay_hom_nay>|780000|A001:2:300000,C001:1:480000`
  2. Click nhanh sang tab **`DuLieu/HangHoa.txt`** -> Chỉ chuột vào cuối dòng 1 (`A001|...|50`) và cuối dòng 5 (`C001|...|15`): **số lượng chưa bị trừ** vì đơn mới đang ở trạng thái chờ xử lý.
- **[TRÁI — Terminal]:** Click lại cửa sổ Terminal -> **Gõ:** `c` -> bấm **`Enter`** *(quay về Menu chính `QUAN LI BAN HANG ONLINE`)*.
- **Thoại:**
  > *"Quan sát ngay tệp `DonHang.txt` bên phải: `#NEXT` tự tăng lên `4` và dòng đơn số 3 với hai mặt hàng `A001:2:300000,C001:1:480000` đã được ghi tức thì vào file. Còn trong `HangHoa.txt`, tồn kho `A001` vẫn là 50 và `C001` vẫn là 15 vì đơn chưa được duyệt."*

---

#### Phân đoạn 5 (`03:25 – 05:35` | 130 giây): Phân hệ Quản lý `[4]` — Đăng nhập, Xử lý đơn FIFO & Quản lý hàng hóa (Đối chiếu #2–#5)

##### 5A. Đăng nhập chuẩn đề (`Backspace`, `ESC` & Đăng nhập `user1`) (`03:25 – 03:55`)

###### Bước 5.1 (`03:25 – 03:42`) — Mở khung đăng nhập, ẩn mật khẩu `*`, xóa `Backspace` & thoát bằng `ESC`
- **[TRÁI — Terminal]:**
  1. Tại Menu chính (`>> Chon chuc nang: `) -> **Gõ:** `4` -> bấm **`Enter`**.
  2. **Kiểm tra màn hình:**
     - Khung viền `*` và chữ `DANG NHAP HE THONG` **màu vàng**.
     - Badge vàng **` ! `** `Nhan ESC de thoat he thong. Nhap sai 3 lan se thoat he thong.`
     - Nhãn **màu xanh lá:** `    User     : `
  3. Di chuột nhanh chỉ khung vàng và nhãn xanh lá, rồi **Gõ:** `user1` -> bấm **`Enter`**.
  4. Hiện nhãn **màu xanh lá:** `    Password : `
  5. **Gõ:** `123456789` *(màn hình hiện 9 dấu `*********`)*.
  6. **Bấm phím `Backspace` 1 lần** *(màn hình xóa bớt 1 dấu sao còn `********`)*.
  7. **Bấm phím `ESC`** *(tuyệt đối không bấm Enter)*.
- **Kiểm tra màn hình:** Lập tức thoát không cần nhấn Enter, in 2 dòng badge vàng:
  - **` ! `** `Da nhan ESC. Thoat khoi he thong.`
  - **` ! `** `Ket thuc chuong trinh. Tam biet!`
  - Con trỏ trả về dấu nhắc PowerShell (`PS ...>`).
- **Thoại:**
  > *"Tiếp theo là phân hệ 4: Quản lý. Màn hình đăng nhập hiển thị khung dấu sao và tiêu đề màu vàng, nhãn User và Password màu xanh lá đúng mẫu đề bài. Khi gõ mật khẩu, ký tự được mã hóa thành dấu sao và hỗ trợ phím Backspace để xóa sửa. Nếu nhấn ESC tại bất kỳ ô nào — như em bấm ESC ngay lúc này — hệ thống thoát lập tức; ngoài ra nhập sai 3 lần hệ thống cũng tự động thoát."*

###### Bước 5.2 (`03:42 – 03:55`) — Khởi chạy lại & Đăng nhập thành công tài khoản `user1`
- **[TRÁI — Terminal]:**
  1. Bấm phím **mũi tên lên `↑`** *(hiện lại `./main.exe`)* -> bấm **`Enter`**.
  2. Hiện Banner + `Nhan Enter de bat dau...` -> bấm **`Enter`**.
  3. Tại Menu chính (`>> Chon chuc nang: `) -> **Gõ:** `4` -> bấm **`Enter`**.
  4. Tại `    User     : ` -> **Gõ:** `user1` -> bấm **`Enter`**.
  5. Tại `    Password : ` -> **Gõ:** `12345678` *(hiện `********`)* -> bấm **`Enter`**.
  6. **Kiểm tra màn hình:**
     - Badge xanh lá **` OK `** `Dang nhap thanh cong! Xin chao quan tri vien user1.`
     - Dòng xám: `Nhan Enter de tiep tuc...`
  7. **Bấm `Enter`** *(bắt buộc bấm thêm lần Enter này để qua màn hình tạm dừng)*.
  8. **Kiểm tra màn hình:** Xóa trắng, hiện **`MENU QUAN LI`**: `[1] Xu li don hang`, `[2] Quan li hang hoa`, `[0] Dang xuat ve menu chinh`.
- **Thoại:**
  > *"Em chạy lại ứng dụng và đăng nhập bằng tài khoản `user1`, mật khẩu `12345678` trong `Admin.txt`, nhấn Enter để vào Menu Quản lý."*

---

##### 5B. Xử lý đơn hàng theo Hàng đợi FIFO (`[1]`) (`03:55 – 04:25`)

###### Bước 5.3 (`03:55 – 04:10`) — Xem hàng đợi 3 đơn chờ & duyệt đơn đầu hàng đợi (Đơn số 1)
- **[TRÁI — Terminal]:**
  1. Tại `MENU QUAN LI` (`>> Chon chuc nang: `) -> **Gõ:** `1` -> bấm **`Enter`**.
  2. **Kiểm tra màn hình:**
     - Tiêu đề `XU LI DON HANG (HANG DOI FIFO)`.
     - Dòng vàng: `Co 3 don hang dang cho (don dat truoc xu li truoc):`
     - Bảng 3 đơn chờ (`1`, `2`, `3`), trong đó **dòng đơn số `1` (`Nguyen Van An`, `450.000`) được tô VÀNG nổi bật**.
     - Khung chi tiết **`DON HANG SO 1`** (`A001 | Ao thun nam | 3 | 450.000`, `TONG TIEN : 450.000 VND`).
     - Dấu nhắc: `Xac nhan xu li don hang so 1? (c/k): `.
  3. Di chuột chỉ vào dòng số `1` màu vàng, rồi **Gõ:** `c` -> bấm **`Enter`**.
  4. **Kiểm tra màn hình:**
     - Badge xanh lá **` OK `** `Da xu li xong don hang so 1. Da xoa khoi DuLieu/DonHang.txt va cap nhat so luong trong DuLieu/HangHoa.txt.`
     - **Dừng lại** tại dấu nhắc `Ban co muon thuc hien chuc nang khac? (c: Quay lai menu / k: Ket thuc): `.
- **Thoại:**
  > *"Trước hết là chức năng 1: Xử lý đơn hàng theo nguyên tắc hàng đợi FIFO — đặt trước xử lý trước. Đơn số 1 ở đầu hàng đợi được tô màu vàng nổi bật kèm chi tiết đặt 3 áo thun `A001`. Khi em nhấn `c` xác nhận, hệ thống trừ tồn kho trên cây BST và gọi `boDau()` loại bỏ đơn khỏi hàng đợi."*

###### Bước 5.4 (`04:10 – 04:25`) — **[ĐỐI CHIẾU FILE #2 — ĐỒNG THỜI 2 FILE]** Kiểm tra `DonHang.txt` & `HangHoa.txt`
- **[PHẢI — VS Code]:**
  1. Click tab **`DuLieu/DonHang.txt`** -> Chỉ chuột vào 3 dòng còn lại:
     - Dòng 1 vẫn là `#NEXT|4`.
     - **Đơn số `1` (`Nguyen Van An`) đã biến mất hoàn toàn**; **Đơn số `2` (`Tran Thi Binh`)** đã lên đầu danh sách chờ, tiếp theo là **Đơn số `3` (`Nguyễn Văn Minh`)**.
  2. Click tab **`DuLieu/HangHoa.txt`** -> Chỉ chuột vào cuối **dòng 1**:
     - `A001|Ao thun nam|Viet Nam|Den|150000|10/10/2026|47` — số lượng đã **giảm từ `50` xuống còn `47`**.
  3. **Giữ nguyên tab `DuLieu/HangHoa.txt` mở sẵn** *(dùng liên tục cho 3 lần đối chiếu #3, #4, #5 tiếp theo)*.
- **[TRÁI — Terminal]:** Click lại Terminal -> **Gõ:** `c` -> bấm **`Enter`** *(quay về `MENU QUAN LI`)*.
- **Thoại:**
  > *"Đối chiếu ngay cả hai tệp bên phải: trong `DonHang.txt`, đơn số 1 đã bị xóa để đơn số 2 lên đầu; đồng thời trong `HangHoa.txt`, mã `A001` đã lập tức giảm tồn kho từ `50` xuống còn `47`."*

---

##### 5C. Quản lý hàng hóa trên Cây BST (`[2]`): Thêm -> Cập nhật SL -> Xóa (`04:25 – 05:35`)

###### Bước 5.5 (`04:25 – 04:28`) — Vào menu con `QUAN LI HANG HOA`
- **[TRÁI — Terminal]:**
  - Tại `MENU QUAN LI` (`>> Chon chuc nang: `) -> **Gõ:** `2` -> bấm **`Enter`**.
  - **Kiểm tra màn hình:** Hiện khung **`QUAN LI HANG HOA`**: `[1] Them hang hoa moi`, `[2] Xoa hang hoa theo ma hang`, `[3] Cap nhat so luong hang hoa`, `[0] Quay lai menu quan li`.

###### Bước 5.6 (`04:28 – 04:38`) — `[1]` Thêm hàng mới: Test lỗi mã sai độ dài (`E01`)
- **[TRÁI — Terminal]:**
  1. Tại `>> Chon chuc nang: ` -> **Gõ:** `1` -> bấm **`Enter`**.
  2. Hiện tiêu đề `THEM HANG HOA MOI` và dấu nhắc `Ma hang (4 ky tu)       : `.
  3. **Gõ:** `E01` *(chỉ 3 ký tự)* -> bấm **`Enter`**.
  4. **Kiểm tra màn hình:**
     - Badge đỏ **` LOI `** `Ma hang khong hop le: phai gom DUNG 4 ky tu (ban nhap 3 ky tu).`
     - Badge đỏ **` LOI `** `Chuc nang dang thuc hien da bi huy do du lieu khong hop le.`
  5. Tại `Ban co muon thuc hien chuc nang khac? (c: Quay lai menu / k: Ket thuc): ` -> **Gõ:** `c` -> bấm **`Enter`** *(quay về lại `QUAN LI HANG HOA`)*.
- **Thoại:**
  > *"Sang chức năng 2: Quản lý hàng hóa trên cây BST. Đầu tiên là Thêm hàng mới: hệ thống kiểm tra mã đúng 4 ký tự không trùng — em thử nhập `E01` 3 ký tự thì bị báo lỗi và hủy ngay."*

###### Bước 5.7 (`04:38 – 04:55`) — `[1]` Thêm hàng mới hợp lệ: `E001` (nhập đủ 7 trường)
- **[TRÁI — Terminal]:**
  1. Tại `QUAN LI HANG HOA` (`>> Chon chuc nang: `) -> **Gõ:** `1` -> bấm **`Enter`**.
  2. Nhập lần lượt đúng 7 dấu nhắc:
     - `Ma hang (4 ky tu)       : ` -> **Gõ:** `E001` -> **`Enter`**
     - `Ten hang                : ` -> **Gõ:** `Ao khoac gio` -> **`Enter`**
     - `Noi san xuat            : ` -> **Gõ:** `Viet Nam` -> **`Enter`**
     - `Mau sac                 : ` -> **Gõ:** `Xanh riu` -> **`Enter`**
     - `Gia ban (boi so 1000)   : ` -> **Gõ:** `450000` -> **`Enter`**
     - `Ngay nhap (dd/mm/yyyy)  : ` -> **Gõ:** `20/11/2026` -> **`Enter`** *(đảm bảo ≤ ngày hệ thống đang hiện ở Menu chính)*
     - `So luong                : ` -> **Gõ:** `25` -> **`Enter`**
  3. **Kiểm tra màn hình:**
     - Badge xanh lá **` OK `** `Da them hang hoa E001 - Ao khoac gio va luu vao file DuLieu/HangHoa.txt.`
     - **Dừng lại** tại câu hỏi `(c/k)` để đối chiếu file.
- **Thoại:**
  > *"Em thêm mới hợp lệ mã `E001`, tên `Ao khoac gio`, nơi sản xuất `Viet Nam`, màu `Xanh riu` — hai trường này cấm chứa chữ số — giá bán `450000` là bội số của 1.000 từ 1.000 đến 1 tỷ, ngày nhập `20/11/2026` đúng lịch không vượt quá hôm nay, số lượng `25`."*

###### Bước 5.8 (`04:55 – 05:00`) — **[ĐỐI CHIẾU FILE #3]** Kiểm tra `HangHoa.txt` sau khi Thêm `E001`
- **[PHẢI — VS Code]:**
  - Quan sát tab **`DuLieu/HangHoa.txt`**, chỉ chuột vào **dòng 9 (mới thêm cuối file):**  
    `E001|Ao khoac gio|Viet Nam|Xanh riu|450000|20/11/2026|25`
- **[TRÁI — Terminal]:** Click lại Terminal -> **Gõ:** `c` -> bấm **`Enter`** *(quay về `QUAN LI HANG HOA`)*.
- **Thoại:**
  > *"Nhìn sang `HangHoa.txt` bên phải: dòng `E001` đã được chèn vào cây BST và ghi ngay vào cuối tệp theo thứ tự tăng dần."*

###### Bước 5.9 (`05:00 – 05:12`) — `[3]` Cập nhật số lượng: Nhập kho `B002` từ `0` lên `25`
- **[TRÁI — Terminal]:**
  1. Tại `QUAN LI HANG HOA` (`>> Chon chuc nang: `) -> **Gõ:** `3` -> bấm **`Enter`**. *(Hiện tiêu đề `CAP NHAT SO LUONG HANG HOA` và bảng 9 mặt hàng).*
  2. `Nhap ma hang can cap nhat (4 ky tu): ` -> **Gõ:** `B002` -> bấm **`Enter`**.
  3. **Kiểm tra màn hình:** Hiện dòng xanh ngọc `-> Dep sandal | So luong hien tai: 0 | Dang cho xu li: 0`.
  4. `Nhap so luong moi: ` -> **Gõ:** `25` -> bấm **`Enter`**.
  5. **Kiểm tra màn hình:**
     - Badge xanh lá **` OK `** `Da cap nhat so luong hang B002 thanh 25 va luu vao file DuLieu/HangHoa.txt.`
     - **Dừng lại** tại câu hỏi `(c/k)` để đối chiếu file.
- **Thoại:**
  > *"Kế đến là chức năng 3: Cập nhật số lượng. Hệ thống bảo vệ không cho giảm tồn kho xuống thấp hơn số lượng đơn chờ đang giữ. Em nhập thêm hàng cho mã `B002` đang hết hàng, cập nhật từ `0` lên `25`."*

###### Bước 5.10 (`05:12 – 05:16`) — **[ĐỐI CHIẾU FILE #4]** Kiểm tra `HangHoa.txt` sau khi Cập nhật `B002`
- **[PHẢI — VS Code]:**
  - Chỉ chuột vào cuối **dòng 4** của tab **`DuLieu/HangHoa.txt`**:  
    `B002|Dep sandal|Thai Lan|Nau|220000|05/11/2026|25` — số lượng đã đổi ngay từ `0` thành **`25`**.
- **[TRÁI — Terminal]:** Click lại Terminal -> **Gõ:** `c` -> bấm **`Enter`** *(quay về `QUAN LI HANG HOA`)*.
- **Thoại:**
  > *"Trong `HangHoa.txt` bên phải, dòng `B002` đã lập tức đổi số lượng từ `0` thành `25`."*

###### Bước 5.11 (`05:16 – 05:24`) — `[2]` Xóa hàng hóa: Test chặn xóa mã đang có đơn chờ (`B001`)
- **[TRÁI — Terminal]:**
  1. Tại `QUAN LI HANG HOA` (`>> Chon chuc nang: `) -> **Gõ:** `2` -> bấm **`Enter`**. *(Hiện tiêu đề `XOA HANG HOA THEO MA HANG` và bảng 9 mặt hàng — lúc này `B002` đã hết tô đỏ).*
  2. `Nhap ma hang can xoa (4 ky tu): ` -> **Gõ:** `B001` -> bấm **`Enter`**.
  3. **Kiểm tra màn hình:**
     - Badge đỏ **` LOI `** `Khong the xoa: ma hang B001 dang nam trong don hang cho xu li (2 san pham). Vui long xu li don hang truoc.`
     - Badge đỏ **` LOI `** `Chuc nang dang thuc hien da bi huy do du lieu khong hop le.`
  4. Tại câu hỏi `(c/k)` -> **Gõ:** `c` -> bấm **`Enter`** *(quay về `QUAN LI HANG HOA`)*.
- **Thoại:**
  > *"Cuối cùng là chức năng 2: Xóa hàng hóa. Để bảo toàn toàn vẹn đơn hàng, nếu xóa mã `B001` đang nằm trong đơn chờ số 2, hệ thống lập tức chặn lại và hủy thao tác."*

###### Bước 5.12 (`05:24 – 05:31`) — `[2]` Xóa hàng hóa hợp lệ: Xóa `E001`
- **[TRÁI — Terminal]:**
  1. Tại `QUAN LI HANG HOA` (`>> Chon chuc nang: `) -> **Gõ:** `2` -> bấm **`Enter`**.
  2. `Nhap ma hang can xoa (4 ky tu): ` -> **Gõ:** `E001` -> bấm **`Enter`**.
  3. **Kiểm tra màn hình:** In bảng xem trước 1 dòng của `E001` (`Ao khoac gio`, SL `25`) và hỏi: `Ban co chac chan muon xoa ma hang E001? (c/k): `.
  4. **Gõ:** `c` -> bấm **`Enter`**.
  5. **Kiểm tra màn hình:**
     - Badge xanh lá **` OK `** `Da xoa hang hoa E001 va cap nhat file DuLieu/HangHoa.txt.`
     - **Dừng lại** tại câu hỏi `(c/k)` để đối chiếu file lần cuối.
- **Thoại:**
  > *"Em chuyển sang xóa mã `E001` vừa thêm và gõ `c` xác nhận: nút `E001` được xóa khỏi cây BST."*

###### Bước 5.13 (`05:31 – 05:35`) — **[ĐỐI CHIẾU FILE #5]** Kiểm tra `HangHoa.txt` mất dòng `E001` & Kết thúc bằng `k`
- **[PHẢI — VS Code]:**
  - Chỉ chuột vào cuối tab **`DuLieu/HangHoa.txt`**: **dòng 9 (`E001`) đã biến mất**, file chỉ còn 8 dòng từ `A001` đến `D002`.
- **[TRÁI — Terminal]:** Click lại Terminal -> tại câu hỏi `Ban co muon thuc hien chuc nang khac? (c: Quay lai menu / k: Ket thuc): ` -> **Gõ:** `k` -> bấm **`Enter`**.
- **Kiểm tra màn hình:** In badge vàng **` ! `** `Ket thuc chuong trinh. Tam biet!` và thoát sạch về dấu nhắc PowerShell (`PS ...>`).
- **Thoại:**
  > *"Nhìn sang `HangHoa.txt`, dòng `E001` đã biến mất ngay lập tức. Em nhập `k` để kết thúc chương trình sạch sẽ."*

---

#### Phân đoạn 6 (`05:35 – 06:20` | 45 giây): Kiểm thử tự động (`tests/`) & Lời kết

##### Bước 6.1 (`05:35 – 05:50`) — Chạy kiểm thử tự động chuẩn C++ Coding Standard V2
- **[TRÁI — Terminal]:** Dán lệnh sau và bấm **`Enter`:**
  ```powershell
  powershell -ExecutionPolicy Bypass -File tests\chuan_code_v2_test.ps1
  ```
- **Kiểm tra màn hình (chờ ~8–14 giây):** In đúng dòng kết quả:  
  `PASS: chuan_code_v2_test.ps1 (30 tep, Tab=3553, 4Space=0, Guards=18/18, Doxygen=100%, 0 warning)`
- **Thoại:**
  > *"Cuối cùng, để kiểm chứng độ ổn định và chuẩn code toàn diện, nhóm đã viết bộ kiểm thử tự động bằng PowerShell chạy hoàn toàn trên bản sao độc lập. Đầu tiên, `chuan_code_v2_test.ps1` xác nhận 30 trên 30 tệp nguồn tuân thủ 100% C++ Coding Standard V2: 0 dòng thụt space sai, 18 trên 18 include guard, 100% Doxygen và 0 cảnh báo biên dịch."*

##### Bước 6.2 (`05:50 – 06:12`) — Chạy bộ kiểm thử toàn diện toàn hệ thống
- **[TRÁI — Terminal]:** Dán lệnh sau và bấm **`Enter`:**
  ```powershell
  powershell -ExecutionPolicy Bypass -File tests\he_thong_toan_dien_test.ps1
  ```
- **Kiểm tra màn hình:** Lần lượt in `PASS` đủ 7 dòng và chốt bằng dòng cuối:
  - `PASS: TC-01..TC-10 (chuc nang, rang buoc, I/O Truoc/Sau)`
  - `PASS: utf8_bom_test.ps1 (...)`
  - `PASS: ten_khach_hang_utf8_test.ps1 (...)`
  - `PASS: don_hang_tong_tien_test.ps1 (...)`
  - `PASS: dang_nhap_esc_test.ps1 (...)`
  - `PASS: dang_nhap_ui_test.ps1 (...)`
  - `PASS: chuan_code_v2_test.ps1 (...)`
  - **`ALL TESTS PASSED 100%!`**
- **Thoại:**
  > *"Tiếp theo, `he_thong_toan_dien_test.ps1` tự động chạy qua toàn bộ 10 nhóm test case chức năng, ràng buộc, nhập sai 3 lần, I/O trước và sau cùng 6 kịch bản chuyên biệt như đọc UTF-8 BOM, tên tiếng Việt có dấu, phím ESC và giao diện đăng nhập — tất cả đều đạt `ALL TESTS PASSED 100%`."*

##### Bước 6.3 (`06:12 – 06:20`) — Lời kết & Dừng quay
- **Thao tác:** Giữ màn hình hiển thị dòng `ALL TESTS PASSED 100%!` trong 2–3 giây sau khi đọc xong lời kết, rồi bấm **Stop Record**.
- **Thoại:**
  > *"Phần demo sản phẩm `PRO_CTDL_4` của nhóm Làng Xì Trum đến đây là kết thúc. Em xin chân thành cảm ơn thầy Nguyễn Đỗ Thái Nguyên và các bạn đã theo dõi!"*

---

### 3.3. Cheat-sheet chuỗi gõ nhanh theo đúng thứ tự bấm phím *(Mở trên điện thoại/màn hình phụ khi quay)*

| Mốc | Thao tác | Trình tự bấm chính xác *(mỗi `→` = nhấn `Enter`, trừ chỗ ghi chú riêng)* |
| :-: | :--- | :--- |
| **PĐ 2** | Build & Chạy | *(dán lệnh `g++ ...`)* `→` `./main.exe` `→` *(chờ 2s tại Banner)* → `Enter` |
| **PĐ 3** | `[1]` Hiển thị & Sắp xếp | `1` `→` `1` `→` `0` `→` `c` `→` |
| **PĐ 3** | `[2]` Tìm kiếm (lỗi + `ao`) | `2` `→` `   ` *(3 dấu cách)* `→` `c` `→` `2` `→` `ao` `→` `c` `→` |
| **PĐ 4** | `[3]` Test lỗi SĐT | `3` `→` `Le Minh` `→` `10 Le Loi` `→` `090123` `→` `c` `→` |
| **PĐ 4** | `[3]` Test lỗi vượt giữ hàng | `3` `→` `Le Minh` `→` `10 Le Loi` `→` `0901234567` `→` `A001` `→` `48` `→` `c` `→` |
| **PĐ 4** | `[3]` Đặt đơn 3 (2 mã + UTF-8) | `3` `→` `Nguyễn Văn Minh` `→` `25 Nguyen Trai, Quan 5, TP.HCM` `→` `0987654321` `→` `a001` `→` `2` `→` `c` `→` `C001` `→` `1` `→` `k` `→` `c` `→` *(**[ĐỐI CHIẾU #1]** `DonHang.txt` & `HangHoa.txt`)* sau đó `c` `→` |
| **PĐ 5A** | `[4]` Đăng nhập — `Backspace` + `ESC` | `4` `→` `user1` `→` gõ `123456789` *(không Enter)* → bấm `Backspace` → bấm **`ESC`** |
| **PĐ 5A** | `[4]` Đăng nhập `user1` thành công | bấm `↑` `→` *(Banner)* `Enter` → `4` `→` `user1` `→` `12345678` `→` *(tạm dừng)* `Enter` |
| **PĐ 5B** | `[1]` Xử lý đơn FIFO | `1` `→` `c` `→` *(**[ĐỐI CHIẾU #2]** `DonHang.txt` & `HangHoa.txt`)* sau đó `c` `→` |
| **PĐ 5C** | `[2]→[1]` Thêm hàng (lỗi + `E001`) | `2` `→` `1` `→` `E01` `→` `c` `→` `1` `→` `E001` `→` `Ao khoac gio` `→` `Viet Nam` `→` `Xanh riu` `→` `450000` `→` `20/11/2026` `→` `25` `→` *(**[ĐỐI CHIẾU #3]** `HangHoa.txt`)* sau đó `c` `→` |
| **PĐ 5C** | `[2]→[3]` Cập nhật SL `B002` | `3` `→` `B002` `→` `25` `→` *(**[ĐỐI CHIẾU #4]** `HangHoa.txt`)* sau đó `c` `→` |
| **PĐ 5C** | `[2]→[2]` Xóa hàng (chặn `B001` + xóa `E001`) | `2` `→` `B001` `→` `c` `→` `2` `→` `E001` `→` `c` `→` *(**[ĐỐI CHIẾU #5]** `HangHoa.txt`)* sau đó `k` `→` |
| **PĐ 6** | Test tự động | `powershell -ExecutionPolicy Bypass -File tests\chuan_code_v2_test.ps1` `→` `powershell -ExecutionPolicy Bypass -File tests\he_thong_toan_dien_test.ps1` `→` |

---

### 3.4. Việc cần làm ngay sau khi bấm Stop Record

1. **Khôi phục dữ liệu mẫu sạch `DuLieu/`** (chạy ngay trước khi nén/nộp mã nguồn):
   ```powershell
   cd d:\DaiHoc\CTDL\LANGXITRUM\CTDL-Project5-XiTrum
   $BackupDir = "$env:TEMP\XiTrum_DuLieu_Goc"
   Copy-Item -Path "$BackupDir\*" -Destination ".\DuLieu" -Force
   Remove-Item -Path $BackupDir -Recurse -Force
   ```
2. **Lưu tệp video vào thư mục chuẩn `TenNhom_TenProject`:**
   - Chép tệp video xuất ra (`.mp4`) vào **`D:\DaiHoc\CTDL\LANGXITRUM\LangXiTrum_PRO_CTDL_4\`**.
3. **Kiểm tra nhanh video trước khi nộp:**
   - Nghe lại tiếng thuyết minh ở cả 6 phân đoạn có rõ và khớp thao tác không.
   - Kiểm tra 5 điểm đối chiếu `DonHang.txt` và `HangHoa.txt` bên VS Code có đủ nét để đọc rõ từng dòng thay đổi không.
