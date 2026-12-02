#ifndef DONHANG_H_INCLUDED_
#define DONHANG_H_INCLUDED_

#include <string>

#include "DanhSachLienKet.h"
#include "MucDonHang.h"
#include "NgayThang.h"

class DonHang
{
public:
    /**********************************************************
     * @Description Khoi tao don hang mac dinh (STT va tong tien = 0)
     * @return      Khong (constructor)
     **********************************************************/
    DonHang();

    /**********************************************************
     * @Description Khoi tao don hang voi thong tin khach hang va ngay dat
     * @return      Khong (constructor)
     **********************************************************/
    DonHang(const int iSoThuTu, const std::string& strTenKhach,
            const std::string& strDiaChi, const std::string& strSoDienThoai,
            const NgayThang& objNgayDat);

    /**********************************************************
     * @Description Lay so thu tu cua don hang
     * @return      So thu tu don hang
     **********************************************************/
    int laySoThuTu() const;

    /**********************************************************
     * @Description Lay ten khach hang dat don
     * @return      Tham chieu hang den chuoi ten khach hang
     **********************************************************/
    const std::string& layTenKhach() const;

    /**********************************************************
     * @Description Lay dia chi giao hang cua khach
     * @return      Tham chieu hang den chuoi dia chi
     **********************************************************/
    const std::string& layDiaChi() const;

    /**********************************************************
     * @Description Lay so dien thoai khach hang
     * @return      Tham chieu hang den chuoi so dien thoai
     **********************************************************/
    const std::string& laySoDienThoai() const;

    /**********************************************************
     * @Description Lay ngay dat don hang
     * @return      Tham chieu hang den doi tuong NgayThang
     **********************************************************/
    const NgayThang& layNgayDat() const;

    /**********************************************************
     * @Description Lay tong so tien cua ca don hang (VND)
     * @return      Tong tien dang long long
     **********************************************************/
    long long layTongTien() const;

    /**********************************************************
     * @Description Lay danh sach cac muc hang hoa trong don
     * @return      Tham chieu hang den DanhSachLienKet<MucDonHang>
     **********************************************************/
    const DanhSachLienKet<MucDonHang>& layCacMuc() const;

    /**********************************************************
     * @Description Them mot mat hang vao don va cong don tong tien
     * @return      void
     **********************************************************/
    void themMuc(const MucDonHang& objMucMoi);

    /**********************************************************
     * @Description Kiem tra ma hang da ton tai trong don hang nay chua
     * @return      true neu da co, false neu chua co
     **********************************************************/
    bool coMaHang(const std::string& strMaHang) const;

    /**********************************************************
     * @Description Chuyen don hang thanh 1 dong ghi file DonHang.txt
     * @return      Chuoi bieu dien don hang
     **********************************************************/
    std::string chuyenThanhChuoi() const;

    /**********************************************************
     * @Description Doc va kiem tra 1 dong tu file DonHang.txt
     * @return      true neu hop le, false neu sai dinh dang/rang buoc
     **********************************************************/
    static bool taoTuChuoi(const std::string& strDong, DonHang& objKetQua);

private:
    int _iSoThuTu;
    std::string _strTenKhach;
    std::string _strDiaChi;
    std::string _strSoDienThoai;
    NgayThang _objNgayDat;
    long long _lTongTien;
    DanhSachLienKet<MucDonHang> _dsCacMuc;
};

#endif
