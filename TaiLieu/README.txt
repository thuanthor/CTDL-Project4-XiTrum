PRO_CTDL_4 - CHUONG TRINH QUAN LI BAN HANG ONLINE
Cai dat theo OOP + Template & tuan thu C++ Coding Standard Version 2 (To KHMT - HCMUE)

Cau truc thu muc ma nguon (moi class tach rieng .h / .cpp):
- CauTrucDuLieu/ : Node.h, DanhSachLienKet.h (Ch.3), HangDoi.h (Ch.4),
                   NutCay.h, CayNhiPhanTimKiem.h (Ch.5), ThuatToan.h (Ch.2)
- DoiTuong/      : HangHoa.h/.cpp, TaiKhoan.h/.cpp, MucDonHang.h/.cpp,
                   DonHang.h/.cpp, NgayThang.h/.cpp
- TienIch/       : HangSo.h, XuLiChuoi.h/.cpp, KiemTra.h/.cpp
- GiaoDien/      : CotBang.h/.cpp, GiaoDien.h/.cpp
- NghiepVu/      : CuaHang.h/.cpp, UngDung.h/.cpp
- DuLieu/        : HangHoa.txt, DonHang.txt, Admin.txt (ho tro doc an toan UTF-8 co BOM)
- TaiLieu/       : README.txt, BANG_TU_VIET_TAT.md
- HDSD/          : HUONG_DAN_SU_DUNG.md
- tests/         : Bo kiem thu tu dong PowerShell (chay bang he_thong_toan_dien_test.ps1)
- main.cpp       : Diem khoi chay chuong trinh

Bien dich toan bo project (MinGW-W64 / MSYS2 g++):
    g++ -std=c++11 -Wall -Wextra -g -ICauTrucDuLieu -IDoiTuong -ITienIch -IGiaoDien -INghiepVu main.cpp DoiTuong/*.cpp TienIch/*.cpp GiaoDien/*.cpp NghiepVu/*.cpp -o main.exe

Chay chuong trinh tu thu muc goc du an:
    ./main.exe

Trong VS Code: Mo thu muc goc du an (CTDL-Project4-XiTrum), nhan F5 de build & chay.
Tai khoan mau (DuLieu/Admin.txt): admin / admin123 ; user1 / 12345678
Xem chi tiet quy uoc viet tat & Hungarian Notation tai: TaiLieu/BANG_TU_VIET_TAT.md
