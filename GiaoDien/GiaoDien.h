#ifndef GIAODIEN_H_INCLUDED_
#define GIAODIEN_H_INCLUDED_

#include <string>
#include <utility>
#include <vector>

#include "CotBang.h"

class GiaoDien
{
public:
    enum MauSac
    {
        MAC_DINH = 0,
        DO = 1,
        XANH_LA = 2,
        VANG = 3,
        XANH_DUONG = 4,
        TIM = 5,
        XANH_NGOC = 6,
        TRANG = 7,
        XAM = 8,
        DEN = 9
    };

    /**********************************************************
     * @Description Khoi tao console Windows UTF-8 va che do mau ANSI
     * @return      void
     **********************************************************/
    static void khoiTao();

    /**********************************************************
     * @Description Kiem tra dau vao chuan stdin co phai ban phim tuong tac
     * @return      true neu la TTY tuong tac, false neu la pipe/file
     **********************************************************/
    static bool laBanPhimTuongTac();

    /**********************************************************
     * @Description Dat mau chu ANSI cho dau ra console
     * @return      void
     **********************************************************/
    static void datMau(const MauSac eMau);

    /**********************************************************
     * @Description Dat dong thoi mau chu va mau nen ANSI cho console
     * @return      void
     **********************************************************/
    static void datMauNen(const MauSac eMauChu, const MauSac eMauNen);

    /**********************************************************
     * @Description Xoa man hinh console (hoac xuong dong neu khong ho tro ANSI)
     * @return      void
     **********************************************************/
    static void xoaManHinh();

    /**********************************************************
     * @Description In banner logo chinh cua chuong trinh khi khoi dong
     * @return      void
     **********************************************************/
    static void inBanner();

    /**********************************************************
     * @Description In khung tieu de cho tung man hinh chuc nang
     * @return      void
     **********************************************************/
    static void inTieuDe(const std::string& strTieuDe, const MauSac eMau = XANH_NGOC);

    /**********************************************************
     * @Description In khung tieu de DANG NHAP HE THONG mau vang theo mau de bai
     * @return      void
     **********************************************************/
    static void inTieuDeDangNhap();

    /**********************************************************
     * @Description In menu lua chon gom tieu de, cac muc danh so va muc thoat
     * @return      void
     **********************************************************/
    static void inMenu(const std::string& strTieuDe,
                       const std::vector<std::string>& vecMuc,
                       const std::string& strMucThoat);

    /**********************************************************
     * @Description In bang du lieu ke khung voi danh sach cot, hang va mau hang
     * @return      void
     **********************************************************/
    static void inBang(const std::vector<CotBang>& vecCot,
                       const std::vector<std::vector<std::string> >& vecHang,
                       const std::vector<MauSac>& vecMauHang = std::vector<MauSac>());

    /**********************************************************
     * @Description In khung chi tiet gom cac cap (nhan, gia tri)
     * @return      void
     **********************************************************/
    static void inThongTin(const std::string& strTieuDe,
                           const std::vector<std::pair<std::string, std::string> >& vecTruong,
                           const MauSac eMau = XANH_NGOC);

    /**********************************************************
     * @Description In dong nhan mau vang kem gia tri noi bat mau xanh la
     * @return      void
     **********************************************************/
    static void inDongNoiBat(const std::string& strNhan, const std::string& strGiaTri);

    /**********************************************************
     * @Description In mot dong van ban voi mau sac chi dinh
     * @return      void
     **********************************************************/
    static void inDong(const std::string& strNoiDung, const MauSac eMau = MAC_DINH);

    /**********************************************************
     * @Description In thong bao loi kem huy hieu [LOI] mau do
     * @return      void
     **********************************************************/
    static void thongBaoLoi(const std::string& strNoiDung);

    /**********************************************************
     * @Description In thong bao thanh cong kem huy hieu [OK] mau xanh la
     * @return      void
     **********************************************************/
    static void thongBaoThanhCong(const std::string& strNoiDung);

    /**********************************************************
     * @Description In thong bao thong tin kem huy hieu [!] mau vang
     * @return      void
     **********************************************************/
    static void thongBaoThongTin(const std::string& strNoiDung);

    /**********************************************************
     * @Description Kiem tra luong nhap chuan cin da ket thuc (EOF) hay chua
     * @return      true neu da het du lieu vao, false neu con
     **********************************************************/
    static bool hetDuLieuVao();

    /**********************************************************
     * @Description In nhan nhac va doc mot dong van ban tu ban phim
     * @return      Chuoi nguoi dung da nhap (da bo '\r')
     **********************************************************/
    static std::string nhapDong(const std::string& strNhan);

    /**********************************************************
     * @Description Hoi xac nhan co/khong ('c' hoac 'k') cho den khi hop le
     * @return      true neu chon 'c'/'C', false neu chon 'k'/'K' hoac EOF
     **********************************************************/
    static bool hoiCoKhong(const std::string& strCauHoi);

    /**********************************************************
     * @Description Tam dung chuong trinh cho nguoi dung nhan Enter
     * @return      void
     **********************************************************/
    static void tamDung(const std::string& strNhan = "Nhan Enter de tiep tuc...");

    /**********************************************************
     * @Description Nhap chuoi bang tung phim, ho tro an '*' va ESC
     * @return      false neu nhan ESC, true neu nhan Enter
     **********************************************************/
    static bool nhapDangNhap(const std::string& strNhan, const bool bAnMatKhau,
                             std::string& strKetQua, const MauSac eMauNhan = XANH_LA);

private:
    enum ViTriVien
    {
        VIEN_TREN = 0,
        VIEN_GIUA = 1,
        VIEN_DUOI = 2
    };

    enum KyTuKhung
    {
        KHUNG_GOC_TREN_TRAI = 0,
        KHUNG_GOC_TREN_PHAI = 1,
        KHUNG_GOC_DUOI_TRAI = 2,
        KHUNG_GOC_DUOI_PHAI = 3,
        KHUNG_NGANG = 4,
        KHUNG_DOC = 5,
        KHUNG_NOI_TRAI = 6,
        KHUNG_NOI_PHAI = 7
    };

    enum KyTuBang
    {
        BANG_GOC_TREN_TRAI = 0,
        BANG_NOI_TREN = 1,
        BANG_GOC_TREN_PHAI = 2,
        BANG_NOI_TRAI = 3,
        BANG_NOI_GIUA = 4,
        BANG_NOI_PHAI = 5,
        BANG_GOC_DUOI_TRAI = 6,
        BANG_NOI_DUOI = 7,
        BANG_GOC_DUOI_PHAI = 8,
        BANG_NGANG = 9,
        BANG_DOC = 10
    };

    /**********************************************************
     * @Description Lay tham chieu co trang thai bat/tat mau ANSI
     * @return      Tham chieu bool cho biet mau ANSI co hoat dong
     **********************************************************/
    static bool& mauHoatDong();

    /**********************************************************
     * @Description Anh xa MauSac sang ma mau co ban ANSI (0..7)
     * @return      Ma mau ANSI tuong ung
     **********************************************************/
    static int maAnsi(const MauSac eMau);

    /**********************************************************
     * @Description Xac dinh co su dung ky tu ke khung Unicode hay khong
     * @return      true neu dung Unicode, false neu dung ASCII
     **********************************************************/
    static bool dungKhungUnicode();

    /**********************************************************
     * @Description Tao chuoi gom iSoKyTu khoang trang lien tiep
     * @return      Chuoi khoang trang
     **********************************************************/
    static std::string khoangTrang(const int iSoKyTu);

    /**********************************************************
     * @Description Lap lai chuoi strMau dung iSoLan lan
     * @return      Chuoi da duoc lap lai
     **********************************************************/
    static std::string lapChuoi(const std::string& strMau, const int iSoLan);

    /**********************************************************
     * @Description Tinh do rong hien thi theo so ky tu UTF-8 cua chuoi
     * @return      So ky tu hien thi
     **********************************************************/
    static int doRongHienThi(const std::string& strChuoi);

    /**********************************************************
     * @Description Can giua chuoi strChuoi trong khung rong iRong ky tu
     * @return      Chuoi da dem khoang trang hai ben
     **********************************************************/
    static std::string canGiua(const std::string& strChuoi, const int iRong);

    /**********************************************************
     * @Description Cat va dem khoang trang de chuoi vua khit do rong o bang
     * @return      Chuoi da can chinh theo chieu rong o
     **********************************************************/
    static std::string vuaO(const std::string& strChuoi, const int iRong, const bool bCanPhai);

    /**********************************************************
     * @Description Lay chuoi ky tu ke khung hop theo loai KyTuKhung
     * @return      Ky tu khung Unicode hoac ASCII
     **********************************************************/
    static std::string kyTuKhung(const KyTuKhung eLoai);

    /**********************************************************
     * @Description Lay chuoi ky tu ke bang theo loai KyTuBang
     * @return      Ky tu bang Unicode hoac ASCII
     **********************************************************/
    static std::string kyTuBang(const KyTuBang eLoai);

    /**********************************************************
     * @Description In duong vien ngang tren, giua hoac duoi cua khung hop
     * @return      void
     **********************************************************/
    static void inVien(const ViTriVien eViTri, const int iRong, const MauSac eMau);

    /**********************************************************
     * @Description In mot dong noi dung nam ben trong 2 vien doc cua khung
     * @return      void
     **********************************************************/
    static void inDongKhung(const std::string& strNoiDung, const int iRong,
                            const MauSac eMauKhung, const MauSac eMauChu, const bool bGiua);

    /**********************************************************
     * @Description In mot dong lua chon ben trong khung menu
     * @return      void
     **********************************************************/
    static void inMucMenu(const std::string& strSo, const std::string& strChu,
                          const int iRong, const MauSac eMauSo, const MauSac eMauChu);

    /**********************************************************
     * @Description In duong vien ngang tren, giua hoac duoi cua bang du lieu
     * @return      void
     **********************************************************/
    static void inVienBang(const std::vector<CotBang>& vecCot, const ViTriVien eViTri);

    /**********************************************************
     * @Description In thong bao kem huy hieu nen mau noi bat phia truoc
     * @return      void
     **********************************************************/
    static void inHuyHieu(const std::string& strNhan, const MauSac eMauChuNhan,
                          const MauSac eNenNhan, const std::string& strNoiDung,
                          const MauSac eMauNoiDung);

    /**********************************************************
     * @Description Tra ve mot hang pixel ASCII/Unicode cua chu cai logo
     * @return      Chuoi bieu dien hang iHang cua ky tu cKyTu
     **********************************************************/
    static std::string veChuLogo(const char cKyTu, const int iHang);
};

#endif
