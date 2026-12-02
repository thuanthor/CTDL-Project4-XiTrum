#include "HangHoa.h"

#include <vector>

#include "HangSo.h"
#include "KiemTra.h"
#include "XuLiChuoi.h"

using namespace std;

HangHoa::HangHoa() : _lGiaBan(0), _iSoLuong(0)
{
}

HangHoa::HangHoa(const string& strMaHang)
    : _strMaHang(strMaHang), _lGiaBan(0), _iSoLuong(0)
{
}

HangHoa::HangHoa(const string& strMaHang, const string& strTenHang,
                 const string& strNoiSanXuat, const string& strMauSac,
                 const long long lGiaBan, const NgayThang& objNgayNhapKho,
                 const int iSoLuong)
    : _strMaHang(strMaHang), _strTenHang(strTenHang), _strNoiSanXuat(strNoiSanXuat),
      _strMauSac(strMauSac), _lGiaBan(lGiaBan), _objNgayNhapKho(objNgayNhapKho),
      _iSoLuong(iSoLuong)
{
}

const string& HangHoa::layMa() const
{
    return this->_strMaHang;
}

const string& HangHoa::layTen() const
{
    return this->_strTenHang;
}

const string& HangHoa::layNoiSanXuat() const
{
    return this->_strNoiSanXuat;
}

const string& HangHoa::layMauSac() const
{
    return this->_strMauSac;
}

long long HangHoa::layGiaBan() const
{
    return this->_lGiaBan;
}

const NgayThang& HangHoa::layNgayNhapKho() const
{
    return this->_objNgayNhapKho;
}

int HangHoa::laySoLuong() const
{
    return this->_iSoLuong;
}

void HangHoa::datSoLuong(const int iSoLuong)
{
    this->_iSoLuong = iSoLuong;
}

bool HangHoa::operator<(const HangHoa& objKhac) const
{
    return (this->_strMaHang < objKhac._strMaHang);
}

bool HangHoa::operator>(const HangHoa& objKhac) const
{
    return (this->_strMaHang > objKhac._strMaHang);
}

string HangHoa::chuyenThanhChuoi() const
{
    return this->_strMaHang + "|" + this->_strTenHang + "|" + this->_strNoiSanXuat + "|" +
           this->_strMauSac + "|" + to_string(this->_lGiaBan) + "|" +
           this->_objNgayNhapKho.chuyenThanhChuoi() + "|" + to_string(this->_iSoLuong);
}

bool HangHoa::taoTuChuoi(const string& strDong, HangHoa& objKetQua)
{
    vector<string> vecPhan = XuLiChuoi::tachChuoi(strDong, '|');
    if (static_cast<int>(vecPhan.size()) != SO_TRUONG_HANG_HOA)
    {
        return false;
    }

    string strLoi = "";
    string strMa = "";
    if (!KiemTra::maHang(vecPhan[TRUONG_HH_MA], strMa, strLoi))
    {
        return false;
    }

    string strTen = "";
    if (!KiemTra::chuoiKhongRong(vecPhan[TRUONG_HH_TEN], "Ten hang", strTen, strLoi))
    {
        return false;
    }

    string strNoi = "";
    if (!KiemTra::chuoiKhongCoSo(vecPhan[TRUONG_HH_NOI_SX], "Noi san xuat", strNoi, strLoi))
    {
        return false;
    }

    string strMau = "";
    if (!KiemTra::chuoiKhongCoSo(vecPhan[TRUONG_HH_MAU], "Mau sac", strMau, strLoi))
    {
        return false;
    }

    long long lGia = 0;
    if (!KiemTra::giaBan(vecPhan[TRUONG_HH_GIA], lGia, strLoi))
    {
        return false;
    }

    NgayThang objNgayNhap;
    if (!KiemTra::ngayNhapKho(vecPhan[TRUONG_HH_NGAY], objNgayNhap, strLoi))
    {
        return false;
    }

    long long lSoLuong = 0;
    if (!KiemTra::soNguyen(vecPhan[TRUONG_HH_SO_LUONG], "So luong", SO_LUONG_TON_TOI_THIEU,
                           SO_LUONG_TOI_DA, lSoLuong, strLoi))
    {
        return false;
    }

    objKetQua = HangHoa(strMa, strTen, strNoi, strMau, lGia, objNgayNhap, static_cast<int>(lSoLuong));
    return true;
}

bool HangHoa::dungTruocTheoGiaTang(const HangHoa* pTrai, const HangHoa* pPhai)
{
    if (pTrai == NULL || pPhai == NULL)
    {
        return false;
    }
    if (pTrai->_lGiaBan != pPhai->_lGiaBan)
    {
        return (pTrai->_lGiaBan < pPhai->_lGiaBan);
    }
    return (pTrai->_strMaHang < pPhai->_strMaHang);
}

bool HangHoa::dungTruocTheoGiaGiam(const HangHoa* pTrai, const HangHoa* pPhai)
{
    if (pTrai == NULL || pPhai == NULL)
    {
        return false;
    }
    if (pTrai->_lGiaBan != pPhai->_lGiaBan)
    {
        return (pTrai->_lGiaBan > pPhai->_lGiaBan);
    }
    return (pTrai->_strMaHang < pPhai->_strMaHang);
}

bool HangHoa::dungTruocTheoTen(const HangHoa* pTrai, const HangHoa* pPhai)
{
    if (pTrai == NULL || pPhai == NULL)
    {
        return false;
    }
    string strTenTrai = XuLiChuoi::chuyenChuThuong(pTrai->_strTenHang);
    string strTenPhai = XuLiChuoi::chuyenChuThuong(pPhai->_strTenHang);
    if (strTenTrai != strTenPhai)
    {
        return (strTenTrai < strTenPhai);
    }
    return (pTrai->_strMaHang < pPhai->_strMaHang);
}

bool HangHoa::khopTenThuong(const HangHoa* pHang, const string& strTuKhoaThuong)
{
    if (pHang == NULL)
    {
        return false;
    }
    string strTenThuong = XuLiChuoi::chuyenChuThuong(pHang->_strTenHang);
    return (strTenThuong.find(strTuKhoaThuong) != string::npos);
}
