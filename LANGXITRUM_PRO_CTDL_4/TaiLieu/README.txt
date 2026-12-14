PRO_CTDL_4 - CHUONG TRINH QUAN LI BAN HANG ONLINE
Cai dat theo OOP + Template & tuan thu C++ Coding Standard Version 2 (To KHMT - HCMUE)

Cau truc thu muc ma nguon (cac folder class gom chung trong src/, moi class tach rieng .h / .cpp):
- src/CauTrucDuLieu/ : Node.h, DanhSachLienKet.h (Ch.3), HangDoi.h (Ch.4),
                       NutCay.h, CayNhiPhanTimKiem.h (Ch.5), ThuatToan.h (Ch.2)
- src/DoiTuong/      : HangHoa.h/.cpp, TaiKhoan.h/.cpp, MucDonHang.h/.cpp,
                       DonHang.h/.cpp, NgayThang.h/.cpp
- src/TienIch/       : HangSo.h, XuLiChuoi.h/.cpp, KiemTra.h/.cpp
- src/GiaoDien/      : CotBang.h/.cpp, GiaoDien.h/.cpp
- src/NghiepVu/      : CuaHang.h/.cpp, UngDung.h/.cpp
- main.cpp           : Diem khoi chay chuong trinh
- DuLieu/            : HangHoa.txt, DonHang.txt, Admin.txt (ho tro doc an toan UTF-8 co BOM)
- BaoCao_PRO_CTDL_4_LangXiTrum_V2.docx : Bao cao do an chuan theo MauBaoCao.docx
- LINK_VIDEO_DEMO.txt : Lien ket Google Drive video demo co thuyet minh (file .mov 221MB dat cung thu muc khi nop bai)
- TaiLieu/           : README.txt, BANG_TU_VIET_TAT.md, KichBan_QuayVideo_LangXiTrum.md, QUY TAC CUA THAY/
- HDSD/              : HUONG_DAN_SU_DUNG.md
- tests/             : Bo 8 kich ban kiem thu tu dong PowerShell (chay bang he_thong_toan_dien_test.ps1)

Bien dich toan bo project (MinGW-W64 / MSYS2 g++):
    g++ -std=c++11 -Wall -Wextra -pedantic -g -Isrc/CauTrucDuLieu -Isrc/DoiTuong -Isrc/TienIch -Isrc/GiaoDien -Isrc/NghiepVu main.cpp src/DoiTuong/*.cpp src/TienIch/*.cpp src/GiaoDien/*.cpp src/NghiepVu/*.cpp -o main.exe

Chay chuong trinh tu thu muc LANGXITRUM_PRO_CTDL_4:
    ./main.exe

Trong VS Code: Mo thu muc LANGXITRUM_PRO_CTDL_4, nhan F5 de build & chay.
Tai khoan mau (DuLieu/Admin.txt): admin / admin123 ; user1 / 12345678
Xem chi tiet quy uoc viet tat & Hungarian Notation tai: TaiLieu/BANG_TU_VIET_TAT.md
