#ifndef CUAHANG_H_INCLUDED_
#define CUAHANG_H_INCLUDED_

#include <string>
#include <vector>

#include "CayNhiPhanTimKiem.h"
#include "DanhSachLienKet.h"
#include "DonHang.h"
#include "HangDoi.h"
#include "HangHoa.h"
#include "TaiKhoan.h"

enum KetQuaDangNhap
{
    DANG_NHAP_THANH_CONG = 0,
    DANG_NHAP_SAI_QUA_3_LAN = 1,
    DANG_NHAP_THOAT_ESC = 2
};

class CuaHang
{
public:
    /**********************************************************
     * @Description Khoi tao cua hang voi duong dan tuong doi 3 file du lieu
     * @return      Khong (constructor)
     **********************************************************/
    CuaHang();

    /**********************************************************
     * @Description Doc toan bo du lieu tu 3 file khi khoi dong
     * @return      void
     **********************************************************/
    void taiDuLieu();

    /**********************************************************
     * @Description Hien thi bang hang hoa va tuy chon sap xep
     * @return      void
     **********************************************************/
    void hienThiHangHoa() const;

    /**********************************************************
     * @Description Tim kiem hang hoa theo ten (khong phan biet hoa/thuong)
     * @return      void
     **********************************************************/
    void timKiemHangHoa() const;

    /**********************************************************
     * @Description Tao don hang moi va dua vao hang doi cho xu li
     * @return      void
     **********************************************************/
    void datHang();

    /**********************************************************
     * @Description Dang nhap nhan vien quan li (toi da 3 lan, ho tro ESC)
     * @return      Trang thai KetQuaDangNhap
     **********************************************************/
    KetQuaDangNhap dangNhap() const;

    /**********************************************************
     * @Description Xu li don hang dau hang doi theo nguyen tac FIFO
     * @return      void
     **********************************************************/
    void xuLiDonHang();

    /**********************************************************
     * @Description Them hang hoa moi (ma 4 ky tu, khong trung)
     * @return      void
     **********************************************************/
    void themHangHoa();

    /**********************************************************
     * @Description Xoa hang hoa theo ma hang tren cay BST
     * @return      void
     **********************************************************/
    void xoaHangHoa();

    /**********************************************************
     * @Description Cap nhat lai so luong hang hoa theo ma hang
     * @return      void
     **********************************************************/
    void capNhatSoLuong();

private:
    /**********************************************************
     * @Description Doc danh sach hang hoa tu file HangHoa.txt vao BST
     * @return      void
     **********************************************************/
    void docFileHangHoa();

    /**********************************************************
     * @Description Ghi toan bo danh sach hang hoa tu BST xuong HangHoa.txt
     * @return      void
     **********************************************************/
    void ghiFileHangHoa() const;

    /**********************************************************
     * @Description Doc danh sach tai khoan quan li tu file Admin.txt
     * @return      void
     **********************************************************/
    void docFileAdmin();

    /**********************************************************
     * @Description Doc cac don hang cho xu li tu file DonHang.txt vao hang doi
     * @return      void
     **********************************************************/
    void docFileDonHang();

    /**********************************************************
     * @Description Ghi trang thai hang doi don cho va #NEXT xuong DonHang.txt
     * @return      void
     **********************************************************/
    void ghiFileDonHang() const;

    /**********************************************************
     * @Description Nhap va kiem tra mot mat hang dat them vao don hang
     * @return      true neu hop le va da them vao don, false neu bi huy do loi
     **********************************************************/
    bool nhapMotMucDonHang(DonHang& objDonHang) const;

    /**********************************************************
     * @Description In bang tom tat cac don hang dang cho trong hang doi FIFO
     * @return      void
     **********************************************************/
    void inBangDonCho() const;

    /**********************************************************
     * @Description Kiem tra ton kho hien tai co du de xu li don hang khong
     * @return      true neu du kho cho moi muc, false va gan strLyDoLoi neu thieu
     **********************************************************/
    bool kiemTraDuKhoChoDon(const DonHang& objDonHang, std::string& strLyDoLoi) const;

    /**********************************************************
     * @Description Tru so luong ton kho cua tung mat hang trong don da xu li
     * @return      void
     **********************************************************/
    void truTonKhoTheoDon(const DonHang& objDonHang);

    /**********************************************************
     * @Description In thong bao loi du lieu va thong bao huy chuc nang hien tai
     * @return      void
     **********************************************************/
    static void baoLoiVaHuy(const std::string& strNoiDungLoi);

    /**********************************************************
     * @Description Kiem tra thong tin dang nhap co khop trong danh sach Admin
     * @return      true neu khop tai khoan hop le, false neu sai
     **********************************************************/
    bool kiemTraTaiKhoan(const std::string& strUser, const std::string& strMatKhau) const;

    /**********************************************************
     * @Description Tinh tong so luong cua ma hang dang bi giu trong don cho
     * @return      Tong so luong dang cho xu li
     **********************************************************/
    int soLuongDaGiu(const std::string& strMaHang) const;

    /**********************************************************
     * @Description Kiem tra cua hang co it nhat 1 mat hang kha dung de dat
     * @return      true neu con hang dat duoc, false neu het
     **********************************************************/
    bool coHangDeDat() const;

    /**********************************************************
     * @Description In bang tat ca hang hoa trong BST theo thu tu ma tang dan
     * @return      void
     **********************************************************/
    void inBangTatCaHangHoa() const;

    /**********************************************************
     * @Description In bang danh sach hang hoa tu vector con tro HangHoa
     * @return      void
     **********************************************************/
    static void inBangHangHoa(const std::vector<const HangHoa*>& vecHangHoa);

    /**********************************************************
     * @Description In khung thong tin chi tiet khach hang va cac muc cua don
     * @return      void
     **********************************************************/
    void inChiTietDon(const DonHang& objDonHang) const;

    CayNhiPhanTimKiem<HangHoa> _bstHangHoa;
    HangDoi<DonHang> _hdDonHang;
    DanhSachLienKet<TaiKhoan> _dsTaiKhoan;
    std::string _strFileHangHoa;
    std::string _strFileDonHang;
    std::string _strFileAdmin;
    int _iSoDonTiepTheo;
};

#endif
