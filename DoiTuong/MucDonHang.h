#ifndef MUCDONHANG_H_INCLUDED_
#define MUCDONHANG_H_INCLUDED_

#include <string>

class MucDonHang
{
public:
    /**********************************************************
     * @Description Khoi tao muc don hang mac dinh (so luong, tien = 0)
     * @return      Khong (constructor)
     **********************************************************/
    MucDonHang();

    /**********************************************************
     * @Description Khoi tao muc don hang voi ma hang, so luong, thanh tien
     * @return      Khong (constructor)
     **********************************************************/
    MucDonHang(const std::string& strMaHang, const int iSoLuong, const long long lThanhTien);

    /**********************************************************
     * @Description Lay ma hang cua muc don hang
     * @return      Tham chieu hang den chuoi ma hang
     **********************************************************/
    const std::string& layMaHang() const;

    /**********************************************************
     * @Description Lay so luong dat mua cua muc don hang
     * @return      So luong dat mua
     **********************************************************/
    int laySoLuong() const;

    /**********************************************************
     * @Description Lay thanh tien cua muc don hang (VND)
     * @return      Thanh tien dang long long
     **********************************************************/
    long long layThanhTien() const;

private:
    std::string _strMaHang;
    int _iSoLuong;
    long long _lThanhTien;
};

#endif
