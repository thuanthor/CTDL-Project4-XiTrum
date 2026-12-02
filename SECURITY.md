# <img src="https://api.iconify.design/lucide/shield-check.svg?color=%2310b981" width="28" height="28" align="absmiddle" alt="" /> Chính Sách Bảo Mật & An Toàn Dữ Liệu (`SECURITY.md`)

Tài liệu này mô tả phạm vi hỗ trợ, các cơ chế bảo vệ dữ liệu và an toàn bộ nhớ đã được triển khai trong dự án **Chương Trình Quản Lý Bán Hàng Online — Làng Xì Trum Shop (`PRO_CTDL_4`)**, cũng như quy trình báo cáo khi phát hiện lỗ hổng.

---

## <img src="https://api.iconify.design/lucide/check-circle-2.svg?color=%233b82f6" width="22" height="22" align="absmiddle" alt="" /> 1. Phiên bản được hỗ trợ

Hiện tại nhóm phát triển tiếp nhận báo cáo lỗi bảo mật và toàn vẹn dữ liệu cho phiên bản mới nhất trên nhánh chính:

| Phiên bản / Nhánh | Chuẩn ngôn ngữ | Trạng thái hỗ trợ |
| :--- | :--- | :--- |
| `main` (`v1.0.x`) | `C++11` (OOP + Template, Coding Standard V2) | Đang được hỗ trợ tích cực |
| Các bản commit cũ trước cấu trúc `src/` | `C++11` | Không còn hỗ trợ |

---

## <img src="https://api.iconify.design/lucide/lock.svg?color=%23f59e0b" width="22" height="22" align="absmiddle" alt="" /> 2. Các cơ chế bảo vệ đã triển khai

### 2.1. Xác thực truy cập phân hệ Quản lý (`src/GiaoDien/GiaoDien`)
- **Ẩn mật khẩu thời gian thực:** Toàn bộ ký tự mật khẩu nhập từ bàn phím đều được che thành dấu `*` trên màn hình Console (hỗ trợ xóa sửa an toàn bằng `Backspace` mà không lộ ký tự gốc).
- **Chống dò mật khẩu vét cạn (Brute-force Limit):** Giới hạn tối đa **3 lần đăng nhập sai liên tiếp** (`SO_LAN_DANG_NHAP_TOI_DA = 3`). Khi nhập sai đủ 3 lần, chương trình lập tức khóa phiên làm việc hiện tại và thoát khỏi hệ thống.
- **Cơ chế hủy phiên chủ động:** Cho phép nhấn phím `ESC` ngay tại màn hình đăng nhập để hủy phiên xác thực an toàn bất kỳ lúc nào.

### 2.2. Kiểm chứng & Làm sạch dữ liệu đầu vào (`src/TienIch/KiemTra` & `XuLiChuoi`)
- **Chống chèn ký tự phân cách tệp (Delimiter Injection):** Mọi chuỗi đầu vào từ người dùng đều bị từ chối nếu rỗng, toàn khoảng trắng hoặc chứa ký tự phân cách bản ghi (`|`), ngăn chặn hành vi làm hỏng cấu trúc tệp `DuLieu/HangHoa.txt`, `DuLieu/DonHang.txt` và `DuLieu/Admin.txt`.
- **Chống tràn số nguyên (Integer Overflow Prevention):** Các giá trị số lượng, giá bán, số thứ tự đơn và thành tiền đều được kiểm tra độ dài chuỗi chữ số (`SO_CHU_SO_TOI_DA = 15`) và biên giá trị hợp lệ trước khi chuyển đổi sang kiểu `long long`.
- **Xử lý an toàn bảng mã UTF-8 & BOM:** Tự động bóc tách dấu `UTF-8 BOM` (`0xEF 0xBB 0xBF`) và ký tự `\r` (`CR`) khi nạp tệp văn bản, tránh lỗi sai lệch khóa đầu tệp (ví dụ tài khoản đầu tiên trong `Admin.txt` hoặc mã hàng đầu tiên trong `HangHoa.txt`).

### 2.3. Toàn vẹn nghiệp vụ & An toàn bộ nhớ C++ (`src/CauTrucDuLieu`)
- **Bảo vệ toàn vẹn tồn kho và hàng đợi `FIFO`:** Tồn kho khả dụng luôn trừ đi số lượng đang được giữ bởi các đơn chờ xử lý trong `HangDoi<DonHang>`; đồng thời chặn xóa mặt hàng hoặc hạ tồn kho xuống thấp hơn mức mà các đơn chờ đang giữ.
- **Quản lý bộ nhớ động an toàn (Rule of Three):** Các cấu trúc dữ liệu tự cài đặt (`DanhSachLienKet<T>`, `HangDoi<T>`, `CayNhiPhanTimKiem<T>`) đều định nghĩa đầy đủ hàm hủy (`Destructor`), hàm dựng sao chép (`Copy Constructor`) và toán tử gán (`Copy Assignment Operator`) nhằm ngăn chặn lỗi rò rỉ bộ nhớ (**Memory Leak**), giải phóng kép (**Double Free**) hoặc con trỏ treo (**Dangling Pointer**).

---

## <img src="https://api.iconify.design/lucide/file-warning.svg?color=%238b5cf6" width="22" height="22" align="absmiddle" alt="" /> 3. Phạm vi học thuật & Lưu ý khi sử dụng

- **Lưu trữ văn bản thuần theo yêu cầu đề bài:** Theo đặc tả chính thức của học phần Cấu trúc dữ liệu (`PRO_CTDL_4`), dữ liệu trong `DuLieu/Admin.txt`, `DuLieu/HangHoa.txt` và `DuLieu/DonHang.txt` được lưu dưới dạng văn bản thuần (`.txt`) để phục vụ kiểm chứng trực tiếp trước và sau thao tác đọc/ghi tệp.
- **Không dùng mật khẩu thật:** Tuyệt đối không lưu mật khẩu cá nhân thực tế hoặc thông tin định danh nhạy cảm của người dùng thật vào `DuLieu/Admin.txt` và `DuLieu/DonHang.txt`.
- **Kiểm soát tệp nhạy cảm qua Git:** Tệp `.gitignore` đã chặn sẵn các tệp cấu hình môi trường (`.env`, `.env.*`), tệp thực thi (`*.exe`) và nhật ký tạm (`*.log`, `*.tmp`, `*.bak`).

---

## <img src="https://api.iconify.design/lucide/shield-alert.svg?color=%23ef4444" width="22" height="22" align="absmiddle" alt="" /> 4. Quy trình báo cáo lỗ hổng bảo mật

Nếu bạn phát hiện lỗi liên quan đến an toàn bộ nhớ (crash, tràn bộ đệm, rò rỉ bộ nhớ), vượt qua bước xác thực đăng nhập, hoặc chuỗi đầu vào gây hỏng tệp dữ liệu trong `DuLieu/`:

1. **Không mở Issue công khai** chứa dữ liệu khai thác trực tiếp nếu lỗi có thể làm hỏng dữ liệu hoặc gây dừng chương trình.
2. Vui lòng gửi báo cáo riêng tư thông qua mục **Security Advisories** của kho mã nguồn tại:  
   https://github.com/thuanthor/CTDL-Project4-XiTrum/security/advisories
3. Trong nội dung báo cáo, vui lòng đính kèm:
   - Môi trường biên dịch và hệ điều hành (ví dụ: `MSYS2 MinGW-w64 g++`, Windows 10/11).
   - Các bước tái hiện chi tiết hoặc kịch bản đầu vào mẫu (`stdin` / trạng thái tệp `DuLieu/` trước khi chạy).
   - Tác động thực tế quan sát được so với hành vi kỳ vọng.
4. Nhóm phát triển sẽ xác nhận báo cáo trong vòng **48 giờ**, tiến hành khắc phục kèm kịch bản kiểm thử hồi quy trong thư mục `tests/` trước khi phát hành bản vá lên nhánh `main`.
