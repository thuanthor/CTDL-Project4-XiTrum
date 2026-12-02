# <img src="https://api.iconify.design/lucide/languages.svg?color=%233b82f6" width="28" height="28" align="absmiddle" alt="" /> Bảng Thống Kê Các Từ Viết Tắt & Quy Ước Tiền Tố Hungarian (`PRO_CTDL_4`)

Tài liệu này thống kê đầy đủ các từ viết tắt và tiền tố kiểu dữ liệu (Hungarian Notation) được sử dụng trong mã nguồn và giao diện của dự án **CTDL-Project4-XiTrum**, tuân thủ mục **II.2.3** và **II.3.4** của `C++ coding standard_V2.pdf`.

---

## <img src="https://api.iconify.design/lucide/book-open.svg?color=%2310b981" width="22" height="22" align="absmiddle" alt="" /> 1. Bảng từ viết tắt nghiệp vụ, giao diện và kỹ thuật

| Từ viết tắt | Tên đầy đủ | Ý nghĩa / Ngữ cảnh sử dụng |
| :--- | :--- | :--- |
| **ANSI** | American National Standards Institute | Chuẩn mã điều khiển màu sắc/xóa màn hình console (`\033[...]`) |
| **BOM** | Byte Order Mark | 3 byte đầu tệp UTF-8 (`0xEF 0xBB 0xBF`), tự động loại bỏ khi đọc file |
| **BST** | Binary Search Tree | Cây nhị phân tìm kiếm (`CayNhiPhanTimKiem<T>`) lưu danh sách hàng hóa |
| **CR / LF** | Carriage Return / Line Feed | Ký tự kết thúc dòng `\r` (`13`) và `\n` (`10`) |
| **CTDL** | Cấu trúc dữ liệu | Tên học phần và mã đề tài `PRO_CTDL_4` |
| **DH** | Đơn hàng | Tiền tố hằng số trường đơn hàng (`TRUONG_DH_*`) |
| **DSLK** | Danh sách liên kết | Cấu trúc `DanhSachLienKet<T>` |
| **ESC** | Escape | Phím thoát (`ASCII 27`) tại màn hình đăng nhập |
| **FIFO** | First In, First Out | Nguyên tắc hàng đợi xử lý đơn đặt trước trước (`HangDoi<DonHang>`) |
| **HDSD** | Hướng dẫn sử dụng | Thư mục tài liệu `HDSD/HUONG_DAN_SU_DUNG.md` |
| **HH** | Hàng hóa | Tiền tố hằng số trường hàng hóa (`TRUONG_HH_*`) |
| **LNR** | Left – Node – Right | Phép duyệt trung thứ tự trên cây BST để lấy danh sách tăng dần theo Mã hàng |
| **OOP** | Object-Oriented Programming | Phương pháp lập trình hướng đối tượng |
| **SDT** | Số điện thoại | Tiêu đề cột bảng và hằng số `TRUONG_DH_SDT`, `RONG_SDT` |
| **SL** | Số lượng | Tiêu đề cột bảng chi tiết đơn và hằng số `RONG_SL` |
| **STT** | Số thứ tự | Tiêu đề cột bảng và hằng số `RONG_STT`, `TRUONG_DH_STT` |
| **SX** | Sản xuất | Tiêu đề cột `Noi SX` và hằng số `RONG_NOI_SX`, `TRUONG_HH_NOI_SX` |
| **TK** | Tài khoản | Tiền tố hằng số trường tài khoản (`TRUONG_TK_*`) |
| **TM** | `struct tm` (`<ctime>`) | Cấu trúc thời gian chuẩn C++ (`NAM_GOC_TM = 1900`) |
| **UTF-8** | 8-bit Unicode Transformation Format | Bảng mã ký tự hỗ trợ hiển thị và nhập tiếng Việt có dấu |
| **VND** | Việt Nam Đồng | Đơn vị tiền tệ hiển thị giá bán, thành tiền và tổng tiền |

---

## <img src="https://api.iconify.design/lucide/code-2.svg?color=%238b5cf6" width="22" height="22" align="absmiddle" alt="" /> 2. Bảng quy ước tiền tố Hungarian Notation trong mã nguồn C++

| Tiền tố | Kiểu dữ liệu / Phạm vi | Ví dụ trong dự án |
| :--- | :--- | :--- |
| `_` | Biến thành viên (`private` member) của lớp | `_iSoThuTu`, `_strMaHang`, `_pDau`, `_objNgayDat` |
| `i` | `int`, `size_t` | `iSoLuong`, `iViTri`, `iChiSo`, `_iSoPhanTu` |
| `l` | `long long` | `lGiaBan`, `lTongTien`, `lThanhTien` |
| `b` | `bool` | `bTiepTuc`, `bAnMatKhau`, `bLaDongDau`, `_bCanPhai` |
| `c` | `char`, `unsigned char` | `cKyTu`, `cPhanCach`, `cByte` |
| `str` | `std::string` | `strMaHang`, `strTenKhach`, `strLoi`, `_strFileHangHoa` |
| `e` | `enum` | `eMau`, `eKetQua`, `eViTri`, `eLoai` |
| `p` | Con trỏ (`T*`, hàm con trỏ) | `pHang`, `pChay`, `pNut`, `pHamDungTruoc`, `_pGoc`, `_pNext` |
| `vec` | `std::vector<T>` | `vecDanhSach`, `vecCot`, `vecBang`, `vecPhan` |
| `obj` | Đối tượng lớp / kiểu khuôn hình (`DataType`, `HangHoa`, `DonHang`, `NgayThang`, ...) | `objDuLieu`, `objDonMoi`, `objHangMoi`, `_objCuaHang`, `_objNgayNhapKho` |
| `ds` | `DanhSachLienKet<T>` | `_dsTaiKhoan`, `_dsCacMuc`, `dsKhac` |
| `hd` | `HangDoi<T>` | `_hdDonHang`, `hdKhac` |
| `bst` | `CayNhiPhanTimKiem<T>` | `_bstHangHoa` |
| `ifs` | `std::ifstream` | `ifsDoc` |
| `ofs` | `std::ofstream` | `ofsGhi` |
| `ss` | `std::istringstream` | `ssLuongChuoi` |
| `t` | `time_t` | `tThoiGianHienTai` |
| `h` | WinAPI `HANDLE` | `hDauRa` |
| `dw` | WinAPI `DWORD` | `dwCheDo` |
