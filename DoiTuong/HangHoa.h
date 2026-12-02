#ifndef HANGHOA_H_INCLUDED_
#define HANGHOA_H_INCLUDED_

#include <string>

#include "NgayThang.h"

class HangHoa
{
public:
    /**********************************************************
     * @Description Khoi tao hang hoa mac dinh (gia va so luong = 0)
     * @return      Khong (constructor)
     **********************************************************/
    HangHoa();

    /**********************************************************
     * @Description Khoi tao hang hoa mau chi co ma hang de tra cuu BST
     * @return      Khong (constructor)
     **********************************************************/
    explicit HangHoa(const std::string& strMaHang);

    /**********************************************************
     * @Description Khoi tao hang hoa voi day du 7 thuoc tinh
     * @return      Khong (constructor)
     **********************************************************/
    HangHoa(const std::string& strMaHang, const std::string& strTenHang,
            const std::string& strNoiSanXuat, const std::string& strMauSac,
            const long long lGiaBan, const NgayThang& objNgayNhapKho,
            const int iSoLuong);

    /**********************************************************
     * @Description Lay ma hang hoa (4 ky tu)
     * @return      Tham chieu hang den chuoi ma hang
     **********************************************************/
    const std::string& layMa() const;

    /**********************************************************
     * @Description Lay ten hang hoa
     * @return      Tham chieu hang den chuoi ten hang
     **********************************************************/
    const std::string& layTen() const;

    /**********************************************************
     * @Description Lay noi san xuat cua hang hoa
     * @return      Tham chieu hang den chuoi noi san xuat
     **********************************************************/
    const std::string& layNoiSanXuat() const;

    /**********************************************************
     * @Description Lay mau sac cua hang hoa
     * @return      Tham chieu hang den chuoi mau sac
     **********************************************************/
    const std::string& layMauSac() const;

    /**********************************************************
     * @Description Lay gia ban don vi cua hang hoa (VND)
     * @return      Gia ban dang long long
     **********************************************************/
    long long layGiaBan() const;

    /**********************************************************
     * @Description Lay ngay nhap kho cua hang hoa
     * @return      Tham chieu hang den doi tuong NgayThang
     **********************************************************/
    const NgayThang& layNgayNhapKho() const;

    /**********************************************************
     * @Description Lay so luong ton kho hien tai cua hang hoa
     * @return      So luong ton kho
     **********************************************************/
    int laySoLuong() const;

    /**********************************************************
     * @Description Cap nhat so luong ton kho moi cho hang hoa
     * @return      void
     **********************************************************/
    void datSoLuong(const int iSoLuong);

    /**********************************************************
     * @Description So sanh nho hon theo ma hang de luu tren cay BST
     * @return      true neu ma hang hien tai nho hon objKhac
     **********************************************************/
    bool operator<(const HangHoa& objKhac) const;

    /**********************************************************
     * @Description So sanh lon hon theo ma hang de luu tren cay BST
     * @return      true neu ma hang hien tai lon hon objKhac
     **********************************************************/
    bool operator>(const HangHoa& objKhac) const;

    /**********************************************************
     * @Description Chuyen thong tin hang hoa thanh 1 dong ghi file
     * @return      Chuoi dinh dang ma|ten|noiSX|mau|gia|ngay|soLuong
     **********************************************************/
    std::string chuyenThanhChuoi() const;

    /**********************************************************
     * @Description Doc va kiem tra 1 dong tu file HangHoa.txt
     * @return      true neu hop le, false neu sai dinh dang/rang buoc
     **********************************************************/
    static bool taoTuChuoi(const std::string& strDong, HangHoa& objKetQua);

    /**********************************************************
     * @Description Ham so sanh cho Selection Sort theo gia ban tang dan
     * @return      true neu pTrai dung truoc pPhai
     **********************************************************/
    static bool dungTruocTheoGiaTang(const HangHoa* pTrai, const HangHoa* pPhai);

    /**********************************************************
     * @Description Ham so sanh cho Selection Sort theo gia ban giam dan
     * @return      true neu pTrai dung truoc pPhai
     **********************************************************/
    static bool dungTruocTheoGiaGiam(const HangHoa* pTrai, const HangHoa* pPhai);

    /**********************************************************
     * @Description Ham so sanh cho Selection Sort theo ten A -> Z
     * @return      true neu pTrai dung truoc pPhai
     **********************************************************/
    static bool dungTruocTheoTen(const HangHoa* pTrai, const HangHoa* pPhai);

    /**********************************************************
     * @Description Kiem tra ten hang (chu thuong) co chua tu khoa khong
     * @return      true neu khop tu khoa, false neu khong khop
     **********************************************************/
    static bool khopTenThuong(const HangHoa* pHang, const std::string& strTuKhoaThuong);

private:
    std::string _strMaHang;
    std::string _strTenHang;
    std::string _strNoiSanXuat;
    std::string _strMauSac;
    long long _lGiaBan;
    NgayThang _objNgayNhapKho;
    int _iSoLuong;
};

#endif
