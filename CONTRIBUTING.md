# <img src="https://api.iconify.design/lucide/git-pull-request.svg?color=%233b82f6" width="28" height="28" align="absmiddle" alt="" /> Đóng góp cho CTDL-Project4-XiTrum

Mọi đóng góp về tính năng, sửa lỗi, cấu trúc dữ liệu, kiểm thử tự động và tài liệu cho **Chương Trình Quản Lý Bán Hàng Online — Làng Xì Trum Shop (`PRO_CTDL_4`)** đều được tiếp nhận qua **Issue** và **Pull Request** trên GitHub. Tài liệu này quy định quy trình chuẩn để mỗi thay đổi luôn dễ kiểm chứng, tái lập và không làm lệch tài liệu so với mã nguồn.

---

## <img src="https://api.iconify.design/lucide/bug.svg?color=%23ef4444" width="22" height="22" align="absmiddle" alt="" /> 1. Báo lỗi, đề xuất & Bảo mật

- **Báo lỗi (Bug report):** Mở [GitHub Issue](https://github.com/thuanthor/CTDL-Project4-XiTrum/issues) kèm phiên bản hệ điều hành Windows, trình biên dịch `g++`, trạng thái 3 tệp dữ liệu trong `DuLieu/` trước thao tác, các bước tái hiện, kết quả mong đợi và kết quả thực tế. **Lưu ý:** không đính kèm mật khẩu cá nhân thật, thông tin định danh thật hoặc tệp `.env` lên Issue.
- **Đề xuất tính năng / tối ưu giải thuật:** Mở Issue nêu rõ vấn đề cần giải quyết, hướng thiết kế theo hướng đối tượng (**OOP**) + khuôn hình (**Template**) và phạm vi ảnh hưởng tới `src/` và `DuLieu/`.
- **Lỗ hổng bảo mật & An toàn dữ liệu:** **Không** mở Issue công khai chứa dữ liệu khai thác gây crash hoặc làm hỏng tệp dữ liệu. Báo cáo riêng tư theo đúng quy trình tại [SECURITY.md](SECURITY.md).

---

## <img src="https://api.iconify.design/lucide/terminal.svg?color=%2310b981" width="22" height="22" align="absmiddle" alt="" /> 2. Thiết lập môi trường phát triển (`C++11` / `MinGW-w64`)

Dự án được viết thuần bằng `C++11`, không phụ thuộc thư viện ngoài, tương thích trực tiếp với môi trường Windows Console hỗ trợ bảng mã `UTF-8` và mã màu `ANSI`.

**Yêu cầu tối thiểu:**

- Trình biên dịch `g++` hỗ trợ chuẩn `C++11` (`MSYS2 UCRT64` hoặc `MinGW-w64`)
- `Git` và `PowerShell 5.1+` (để thực thi bộ kiểm thử tự động trong `tests/`)
- `Visual Studio Code` (khuyến nghị, đã cấu hình sẵn `.vscode/tasks.json` và `.vscode/launch.json`)

**Khởi chạy cục bộ:**

```bash
git clone https://github.com/thuanthor/CTDL-Project4-XiTrum.git
cd CTDL-Project4-XiTrum
g++ -std=c++11 -Wall -Wextra -g -Isrc/CauTrucDuLieu -Isrc/DoiTuong -Isrc/TienIch -Isrc/GiaoDien -Isrc/NghiepVu main.cpp src/DoiTuong/*.cpp src/TienIch/*.cpp src/GiaoDien/*.cpp src/NghiepVu/*.cpp -o main.exe
./main.exe
```

**Xác nhận hệ thống sẵn sàng:**

- Quá trình biên dịch hoàn tất sạch sẽ, **0 lỗi và 0 cảnh báo** với cờ `-Wall -Wextra`.
- Khởi chạy `./main.exe` tại thư mục gốc nạp thành công 3 tệp `DuLieu/HangHoa.txt`, `DuLieu/DonHang.txt`, `DuLieu/Admin.txt` và hiển thị bảng màu `UTF-8` không vỡ khung.
- Toàn bộ kịch bản kiểm thử cơ sở chạy đạt `PASS`:
  `powershell -ExecutionPolicy Bypass -File tests\he_thong_toan_dien_test.ps1`

---

## <img src="https://api.iconify.design/lucide/git-branch.svg?color=%238b5cf6" width="22" height="22" align="absmiddle" alt="" /> 3. Quy trình nhánh Git & Pull Request

Mọi thay đổi phát triển mới nên thực hiện trên nhánh riêng tách từ bản mới nhất của nhánh gốc (`main` hoặc `test`) và chỉ gộp vào `main` sau khi vượt qua toàn bộ bộ kiểm thử tự động:

| Tiền tố nhánh    | Mục đích                              | Ví dụ                              |
| :--------------- | :------------------------------------ | :--------------------------------- |
| `feat/<ten>`     | Thêm tính năng hoặc nghiệp vụ mới     | `feat/product-sort-menu`           |
| `fix/<ten>`      | Sửa lỗi nghiệp vụ, giao diện hoặc I/O | `fix/utf8-bom-reader`              |
| `test/<ten>`     | Bổ sung hoặc mở rộng kiểm thử tự động | `test/order-total-validation`      |
| `refactor/<ten>` | Tái cấu trúc mã không đổi hành vi     | `refactor/move-classes-to-src`     |
| `docs/<ten>`     | Cập nhật tài liệu / hướng dẫn         | `docs/add-contributing-guide`      |

```bash
# 1. Đồng bộ nhánh gốc mới nhất trước khi tách nhánh
git checkout main
git pull --ff-only origin main

# 2. Tạo nhánh làm việc riêng
git checkout -b feat/<ten-chuc-nang>

# 3. Code + viết test + chạy bộ kiểm thử PowerShell PASS 100% + dọn file tạm (*.exe, *.log)
# 4. Đẩy nhánh và mở Pull Request nhắm vào `test` hoặc `main`
git push -u origin feat/<ten-chuc-nang>
```

Sau khi Pull Request được merge, xóa nhánh đã dùng ở cả máy cục bộ và remote để giữ kho mã sạch gọn.

---

## <img src="https://api.iconify.design/lucide/flask-conical.svg?color=%2306b6d4" width="22" height="22" align="absmiddle" alt="" /> 4. Cổng kiểm thử bắt buộc (`tests/*.ps1`)

Tiêu chuẩn chất lượng của dự án được kiểm chứng bằng kịch bản tự động hóa kết hợp đối chiếu dữ liệu tệp trước/sau. Trước khi commit và trước khi mở Pull Request, chạy các bộ kiểm thử tại thư mục gốc:

```powershell
powershell -ExecutionPolicy Bypass -File tests\he_thong_toan_dien_test.ps1
powershell -ExecutionPolicy Bypass -File tests\chuan_code_v2_test.ps1
```

Thư mục `tests/` hiện duy trì **7 bộ kiểm thử tự động** chuyên biệt:

- **`tests/he_thong_toan_dien_test.ps1`:** Kiểm thử tích hợp đầu-cuối toàn bộ menu chính (hiển thị & sắp xếp, tìm kiếm, đặt hàng nhiều mã, đăng nhập, xử lý đơn `FIFO`, thêm/cập nhật/xóa hàng hóa và đối chiếu tệp `DuLieu/*.txt` trước/sau).
- **`tests/chuan_code_v2_test.ps1`:** Kiểm tra tĩnh toàn bộ mã nguồn theo **C++ Coding Standard Version 2** (tách riêng `.h`/`.cpp`, include guard, không dùng magic number, quy ước tiền tố Hungarian Notation).
- **`tests/dang_nhap_ui_test.ps1`:** Kiểm thử giao diện khung đăng nhập, che mật khẩu bằng dấu `*` và tự động thoát khi nhập sai đủ 3 lần.
- **`tests/dang_nhap_esc_test.ps1`:** Kiểm thử hủy phiên đăng nhập tức thì bằng phím `ESC`.
- **`tests/don_hang_tong_tien_test.ps1`:** Kiểm thử tính thành tiền từng mục, tổng tiền đơn hàng nhiều mã và cơ chế giữ tồn kho của các đơn đang chờ trong hàng đợi.
- **`tests/ten_khach_hang_utf8_test.ps1`:** Kiểm thử kiểm tra ràng buộc tên khách hàng tiếng Việt `UTF-8` có dấu.
- **`tests/utf8_bom_test.ps1`:** Kiểm thử đọc/ghi an toàn các tệp dữ liệu có đính kèm `UTF-8 BOM` và ký tự xuống dòng `CRLF`.

**Yêu cầu khi thêm hoặc sửa mã:**

- Mỗi tính năng hoặc bản sửa lỗi mới phải đi kèm kiểm thử tự động tương ứng tại `tests/<ten_chuc_nang>_test.ps1` (hoặc cập nhật vào bộ kiểm thử hiện có) và chạy đạt `100% PASS`.
- Nếu chức năng có thao tác ghi/sửa/xóa dữ liệu, bắt buộc kiểm chứng đối chiếu nội dung tệp trong `DuLieu/` **trước và sau** thao tác (và khôi phục lại bộ dữ liệu chuẩn ban đầu trước khi commit).
- Trước khi commit, xóa các tệp thực thi/tạm và xác nhận `git status` không chứa `*.exe`, `*.o`, `*.log`, `*.tmp`, `.env`.

---

## <img src="https://api.iconify.design/lucide/check-circle-2.svg?color=%23f59e0b" width="22" height="22" align="absmiddle" alt="" /> 5. Quy ước Commit, Chuẩn C++ V2 & Đồng bộ tài liệu

### Conventional Commits (1 dòng)

Mỗi commit là một thay đổi nhỏ, tách bạch (atomic) và dùng tiêu đề 1 dòng theo chuẩn [Conventional Commits 1.0.0](https://www.conventionalcommits.org/en/v1.0.0/):

| Tiền tố     | Mục đích                                        | Ví dụ                                                           |
| :---------- | :---------------------------------------------- | :-------------------------------------------------------------- |
| `feat:`     | Thêm tính năng mới                              | `feat: add multi-criteria Selection Sort in product view`       |
| `fix:`      | Sửa lỗi nghiệp vụ, ràng buộc hoặc bảo mật       | `fix: strip UTF-8 BOM before parsing first admin record`        |
| `test:`     | Thêm / cập nhật kịch bản kiểm thử tự động       | `test: add don_hang_tong_tien_test.ps1 for multi-item orders`   |
| `refactor:` | Tái cấu trúc mã không làm thay đổi hành vi      | `refactor: organize class headers and sources under src/`       |
| `docs:`     | Cập nhật tài liệu hướng dẫn                     | `docs: add CONTRIBUTING.md workflow and testing guidelines`     |
| `chore:`    | Dọn dẹp, cập nhật cấu hình `.vscode`, `.gitignore` | `chore: update VS Code build tasks for src/ directory layout`   |

### Chuẩn lập trình C++ OOP & Template (`C++ Coding Standard V2`)

- **Kiến trúc bắt buộc:** Cài đặt theo hướng đối tượng (**OOP**) và khuôn hình (**Template**); tự hiện thực các cấu trúc dữ liệu (`DanhSachLienKet<T>`, `HangDoi<T>`, `CayNhiPhanTimKiem<T>`, `ThuatToan.h`) kèm quản lý bộ nhớ động an toàn (**Rule of Three**).
- **Tổ chức tệp và hằng số:** Mỗi lớp tách riêng tệp khai báo (`.h`) và tệp định nghĩa (`.cpp`) đặt đúng thư mục phân lớp trong `src/`; mọi hằng số kích thước, giới hạn và mã phím khai báo tập trung tại `src/TienIch/HangSo.h`.
- **Quy ước đặt tên (Hungarian Notation):** Thuộc tính `private` bắt đầu bằng dấu gạch dưới `_` ghép cùng tiền tố kiểu dữ liệu (`_i`, `_l`, `_b`, `_str`, `_p`, `_obj`, `_ds`, `_hd`, `_bst`...); chi tiết quy ước xem tại [TaiLieu/BANG_TU_VIET_TAT.md](TaiLieu/BANG_TU_VIET_TAT.md).

### Không lệch tài liệu (Zero-Drift) & Quy tắc biểu tượng

- Khi thêm lớp mới, thay đổi cấu trúc thư mục, bổ sung tiền tố đặt tên hoặc thêm kịch bản kiểm thử, cập nhật đồng bộ:
  1. [README.md](README.md) (tổng quan kiến trúc, cây thư mục và hướng dẫn nhanh)
  2. [HDSD/HUONG_DAN_SU_DUNG.md](HDSD/HUONG_DAN_SU_DUNG.md) (hướng dẫn sử dụng chi tiết và bảng ràng buộc)
  3. [TaiLieu/BANG_TU_VIET_TAT.md](TaiLieu/BANG_TU_VIET_TAT.md) (bảng từ viết tắt & tiền tố Hungarian Notation)
  4. [SECURITY.md](SECURITY.md) (nếu thay đổi liên quan tới cơ chế xác thực hoặc kiểm chứng đầu vào)
- **Quy tắc biểu tượng trong tài liệu Markdown (`.md`):** Tuyệt đối **không sử dụng ký tự Emoji**; thống nhất sử dụng bộ biểu tượng SVG từ thư viện [Lucide](https://lucide.dev/).

---

## <img src="https://api.iconify.design/lucide/shield-check.svg?color=%233b82f6" width="22" height="22" align="absmiddle" alt="" /> 6. Cam kết đóng góp học thuật

Dự án được xây dựng phục vụ mục đích học tập và đánh giá học phần **Cấu trúc dữ liệu & Giải thuật (`PRO_CTDL_4`)**. Bằng việc gửi Pull Request vào kho mã nguồn **CTDL-Project4-XiTrum**, bạn xác nhận phần mã nguồn và tài liệu đóng góp là kết quả làm việc trung thực của nhóm và tuân thủ đầy đủ các tiêu chí chấm điểm của học phần.
