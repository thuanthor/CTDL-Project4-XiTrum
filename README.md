# <img src="https://api.iconify.design/lucide/shopping-cart.svg?color=%233b82f6" width="28" height="28" align="absmiddle" alt="" /> Chương Trình Quản Lý Bán Hàng Online — Làng Xì Trum Shop

![Language](https://img.shields.io/badge/C%2B%2B-11-00599C?logo=cplusplus&logoColor=white)
![Paradigm](https://img.shields.io/badge/Architecture-OOP%20%2B%20Template-2ea44f)
![Standard](https://img.shields.io/badge/Coding%20Standard-HCMUE%20V2-orange)
![Platform](https://img.shields.io/badge/Platform-Windows%20Console%20(UTF--8%2FANSI)-0078D6)
![License](https://img.shields.io/badge/License-MIT-eab308)

Đồ án môn **Cấu trúc dữ liệu & Giải thuật** (Mã đề tài: **`PRO_CTDL_4`**) mô phỏng hệ thống quản lý bán hàng trực tuyến của một website thương mại điện tử. Dự án được thiết kế hoàn toàn theo hướng đối tượng (**OOP**) kết hợp khuôn hình (**C++ Template**), tự cài đặt các cấu trúc dữ liệu cốt lõi và tuân thủ nghiêm ngặt **C++ Coding Standard Version 2**.

---

## <img src="https://api.iconify.design/lucide/sparkles.svg?color=%23f59e0b" width="22" height="22" align="absmiddle" alt="" /> Tính năng & Điểm nổi bật

### 1. Phân hệ Khách hàng
- **Hiển thị danh sách hàng hóa:** Duyệt trung thứ tự (`LNR`) trên cây nhị phân tìm kiếm (**BST**) để in bảng sản phẩm theo mã hàng tăng dần, tự động đánh dấu nổi bật mặt hàng **hết hàng (`Số lượng = 0`)** và hỗ trợ sắp xếp đa tiêu chí (giá tăng/giảm, tên `A -> Z`) bằng **Selection Sort**.
- **Tìm kiếm hàng hóa:** Tra cứu theo tên sản phẩm (khớp chuỗi con, không phân biệt hoa/thường) bằng thuật toán **Linear Search**.
- **Đặt hàng Online:** Hỗ trợ đặt **nhiều mã hàng trong cùng một đơn hàng**, tự động kiểm tra tồn kho khả dụng (trừ đi số lượng đang được giữ bởi các đơn chờ xử lý trước đó), tính thành tiền/tổng tiền và lưu tức thì vào `DuLieu/DonHang.txt`.

### 2. Phân hệ Nhân viên Quản lý
- **Đăng nhập bảo mật:** Giao diện khung đăng nhập riêng, ẩn mật khẩu thành dấu `*` (hỗ trợ `Backspace`), bắt phím `ESC` để thoát nhanh, và tự động thoát hệ thống khi nhập sai quá **3 lần**.
- **Xử lý đơn hàng theo hàng đợi `FIFO`:** Đơn hàng đặt trước được ưu tiên xử lý trước (`HangDoi<DonHang>`), tự động trừ tồn kho trên cây BST, loại bỏ đơn đã duyệt khỏi hàng đợi và đồng bộ ngay lập tức xuống cả `HangHoa.txt` lẫn `DonHang.txt`.
- **Quản lý kho hàng:** Thêm hàng hóa mới (kiểm tra mã 4 ký tự không trùng, giá bán bội số `1.000 VNĐ`, ngày nhập hợp lệ), cập nhật số lượng và xóa hàng hóa (có cơ chế bảo vệ toàn vẹn nếu mặt hàng đang nằm trong đơn chờ xử lý).

---

## <img src="https://api.iconify.design/lucide/network.svg?color=%238b5cf6" width="22" height="22" align="absmiddle" alt="" /> Cấu trúc dữ liệu & Giải thuật áp dụng

| Nội dung học phần | Tệp cài đặt (`src/CauTrucDuLieu/`) | Ứng dụng trong hệ thống |
| :--- | :--- | :--- |
| **Chương 2 — Sắp xếp & Tìm kiếm** | `ThuatToan.h` | Khuôn hình hàm `sapXepChon` (**Selection Sort**) và `timKiemTuyenTinh` (**Linear Search**). |
| **Chương 3 — Danh sách liên kết đơn** | `Node.h`, `DanhSachLienKet.h` | Lớp `DanhSachLienKet<T>` quản lý danh sách tài khoản quản trị (`TaiKhoan`) và danh sách mặt hàng trong mỗi đơn (`MucDonHang`). |
| **Chương 4 — Hàng đợi (`Queue`)** | `HangDoi.h` | Lớp `HangDoi<T>` hoạt động theo nguyên tắc **FIFO** (`them`, `layDau`, `boDau`) quản lý hàng đợi đơn hàng chờ duyệt. |
| **Chương 5 — Cây nhị phân tìm kiếm** | `NutCay.h`, `CayNhiPhanTimKiem.h` | Lớp `CayNhiPhanTimKiem<T>` (**BST**) lưu trữ kho hàng theo khóa `Mã hàng` (chèn, tìm kiếm, xóa đủ 3 trường hợp, duyệt `LNR`). |

---

## <img src="https://api.iconify.design/lucide/folder-tree.svg?color=%2310b981" width="22" height="22" align="absmiddle" alt="" /> Cấu trúc thư mục dự án

```text
CTDL-Project4-XiTrum/
├── .vscode/                                        # Cấu hình build/debug nhanh khi mở thư mục gốc repo
├── LANGXITRUM_PRO_CTDL_4/                          # Thư mục nộp bài chuẩn format TenNhom_TenProject
│   ├── .vscode/                                    # Cấu hình build/debug khi mở trực tiếp thư mục nộp bài
│   ├── BaoCao_PRO_CTDL_4_LangXiTrum_V2.docx        # Báo cáo đồ án (theo chuẩn MauBaoCao.docx)
│   ├── LINK_VIDEO_DEMO.txt                         # Liên kết Google Drive video demo có thuyết minh
│   ├── DuLieu/                                     # Dữ liệu lưu trữ bền vững (hỗ trợ đọc an toàn UTF-8 & BOM)
│   │   ├── Admin.txt                               # Danh sách tài khoản nhân viên quản lý
│   │   ├── DonHang.txt                             # Danh sách các đơn hàng đang chờ xử lý (FIFO)
│   │   └── HangHoa.txt                             # Danh mục hàng hóa và số lượng tồn kho
│   ├── HDSD/
│   │   └── HUONG_DAN_SU_DUNG.md                    # Tài liệu hướng dẫn sử dụng & kịch bản demo chi tiết
│   ├── TaiLieu/
│   │   ├── BANG_TU_VIET_TAT.md                     # Bảng thống kê từ viết tắt & quy ước Hungarian Notation
│   │   ├── KichBan_QuayVideo_LangXiTrum.md         # Kịch bản thuyết minh quay video demo
│   │   ├── README.txt                              # Tóm tắt cấu trúc dạng văn bản thuần
│   │   └── QUY TẮC CỦA THẦY/                       # Đề bài gốc, MauBaoCao.docx & C++ Coding Standard V2
│   ├── src/                                        # Mã nguồn C++ (mỗi lớp tách riêng .h và .cpp)
│   │   ├── CauTrucDuLieu/                          # Node, DanhSachLienKet, HangDoi, NutCay, CayNhiPhanTimKiem, ThuatToan
│   │   ├── DoiTuong/                               # HangHoa, DonHang, MucDonHang, TaiKhoan, NgayThang
│   │   ├── GiaoDien/                               # GiaoDien, CotBang (bảng màu ANSI, ReadConsoleW UTF-8, ẩn mật khẩu *)
│   │   ├── NghiepVu/                               # CuaHang (nghiệp vụ & đọc/ghi file), UngDung (vòng lặp điều phối)
│   │   └── TienIch/                                # HangSo, KiemTra (kiểm tra ràng buộc), XuLiChuoi
│   ├── tests/                                      # Bộ 8 script PowerShell kiểm thử tự động toàn diện
│   └── main.cpp                                    # Điểm khởi chạy chương trình
├── .gitignore
├── CONTRIBUTING.md                                 # Quy trình đóng góp, phân nhánh, kiểm thử & chuẩn C++ V2
├── LICENSE                                         # Giấy phép mã nguồn mở MIT
├── SECURITY.md                                     # Chính sách bảo mật & an toàn dữ liệu
└── README.md
```

---

## <img src="https://api.iconify.design/lucide/rocket.svg?color=%23ef4444" width="22" height="22" align="absmiddle" alt="" /> Hướng dẫn biên dịch & Khởi chạy

> [!IMPORTANT]
> Luôn khởi chạy `main.exe` tại thư mục **`LANGXITRUM_PRO_CTDL_4`** để chương trình đọc/ghi đúng đường dẫn tương đối `DuLieu/HangHoa.txt`, `DuLieu/DonHang.txt` và `DuLieu/Admin.txt`.

### Cách 1: Biên dịch bằng dòng lệnh (`MinGW-w64` / `MSYS2 g++`)
Mở Terminal (PowerShell / CMD / Git Bash) tại thư mục `LANGXITRUM_PRO_CTDL_4` và chạy:

```bash
cd LANGXITRUM_PRO_CTDL_4
g++ -std=c++11 -Wall -Wextra -pedantic -g -Isrc/CauTrucDuLieu -Isrc/DoiTuong -Isrc/TienIch -Isrc/GiaoDien -Isrc/NghiepVu main.cpp src/DoiTuong/*.cpp src/TienIch/*.cpp src/GiaoDien/*.cpp src/NghiepVu/*.cpp -o main.exe
./main.exe
```

### Cách 2: Chạy trực tiếp trên Visual Studio Code
1. Mở **VS Code**, chọn **File -> Open Folder...** và trỏ vào thư mục `LANGXITRUM_PRO_CTDL_4` (hoặc thư mục gốc repo).
2. Mở tệp `main.cpp` và nhấn **`F5`** (hoặc **`Ctrl + Shift + B`** để chỉ biên dịch).
3. *(Lưu ý: `.vscode/tasks.json` mặc định trỏ tới `C:\msys64\ucrt64\bin\g++.exe`; nếu trình biên dịch `g++` trên máy bạn nằm ở thư mục khác trong `PATH`, có thể đổi trường `"command"` thành `"g++"`).*

---

## <img src="https://api.iconify.design/lucide/key-round.svg?color=%23f59e0b" width="22" height="22" align="absmiddle" alt="" /> Tài khoản đăng nhập mẫu & Định dạng tệp dữ liệu

### Tài khoản quản lý (`DuLieu/Admin.txt`)
| Tên đăng nhập (`User`) | Mật khẩu (`Password`) |
| :--- | :--- |
| `admin` | `admin123` |
| `user1` | `12345678` |

### Quy ước định dạng lưu trữ
- **`DuLieu/HangHoa.txt`:** `MaHang|TenHang|NoiSanXuat|MauSac|GiaBan|NgayNhapKho|SoLuong`
- **`DuLieu/DonHang.txt`:** Dòng đầu `#NEXT|<STT_tiep_theo>`, các dòng sau:  
  `SoThuTu|TenKhach|DiaChi|SoDienThoai|NgayDat|TongTien|Ma1:SL1:ThanhTien1,Ma2:SL2:ThanhTien2`
- **`DuLieu/Admin.txt`:** `user|password`

---

## <img src="https://api.iconify.design/lucide/flask-conical.svg?color=%2306b6d4" width="22" height="22" align="absmiddle" alt="" /> Kiểm thử tự động

Dự án đi kèm bộ 8 kịch bản kiểm thử tự động trong thư mục `LANGXITRUM_PRO_CTDL_4/tests/` (kiểm tra chuẩn code V2, giao diện đăng nhập, phím `ESC`, nhập/hiển thị tiếng Việt UTF-8 trên WinAPI Console thật, tính tổng tiền đơn nhiều mặt hàng, xử lý UTF-8/BOM và luồng nghiệp vụ đầu-cuối). Chạy tại thư mục `LANGXITRUM_PRO_CTDL_4` bằng PowerShell:

```powershell
cd LANGXITRUM_PRO_CTDL_4
powershell -ExecutionPolicy Bypass -File tests\he_thong_toan_dien_test.ps1
powershell -ExecutionPolicy Bypass -File tests\chuan_code_v2_test.ps1
```

---

## <img src="https://api.iconify.design/lucide/video.svg?color=%23ef4444" width="22" height="22" align="absmiddle" alt="" /> Video Demo & Báo cáo

- **Báo cáo đồ án:** [`LANGXITRUM_PRO_CTDL_4/BaoCao_PRO_CTDL_4_LangXiTrum_V2.docx`](LANGXITRUM_PRO_CTDL_4/BaoCao_PRO_CTDL_4_LangXiTrum_V2.docx)
- **Thư mục Google Drive chứa video demo:** https://drive.google.com/drive/folders/1Khj9K_00N0ZHntzsYFATMdT3fTInHcvy
- **Link trực tiếp video demo có thuyết minh:** https://drive.google.com/file/d/1sdJptSDvwIGhEby3p83i8OrvDSf36W5P/view?usp=sharing

---

## <img src="https://api.iconify.design/lucide/book-open.svg?color=%233b82f6" width="22" height="22" align="absmiddle" alt="" /> Tài liệu tham khảo nội bộ

- <img src="https://api.iconify.design/lucide/file-text.svg?color=%233b82f6" width="18" height="18" align="absmiddle" alt="" /> [Hướng dẫn sử dụng & Kịch bản Demo chi tiết (`LANGXITRUM_PRO_CTDL_4/HDSD/HUONG_DAN_SU_DUNG.md`)](LANGXITRUM_PRO_CTDL_4/HDSD/HUONG_DAN_SU_DUNG.md)
- <img src="https://api.iconify.design/lucide/languages.svg?color=%2310b981" width="18" height="18" align="absmiddle" alt="" /> [Bảng từ viết tắt & Quy ước tiền tố Hungarian (`LANGXITRUM_PRO_CTDL_4/TaiLieu/BANG_TU_VIET_TAT.md`)](LANGXITRUM_PRO_CTDL_4/TaiLieu/BANG_TU_VIET_TAT.md)
- <img src="https://api.iconify.design/lucide/git-pull-request.svg?color=%238b5cf6" width="18" height="18" align="absmiddle" alt="" /> [Hướng dẫn đóng góp & Quy chuẩn mã nguồn (`CONTRIBUTING.md`)](CONTRIBUTING.md)
- <img src="https://api.iconify.design/lucide/shield-check.svg?color=%23f59e0b" width="18" height="18" align="absmiddle" alt="" /> [Chính sách Bảo mật & An toàn dữ liệu (`SECURITY.md`)](SECURITY.md)
- <img src="https://api.iconify.design/lucide/scale.svg?color=%23ef4444" width="18" height="18" align="absmiddle" alt="" /> [Giấy phép mã nguồn mở MIT (`LICENSE`)](LICENSE)
