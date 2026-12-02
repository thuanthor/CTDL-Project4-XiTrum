#include "DonHang.h"

#include <vector>

#include "HangSo.h"
#include "KiemTra.h"
#include "XuLiChuoi.h"

using namespace std;

DonHang::DonHang() : _iSoThuTu(0), _lTongTien(0)
{
}

DonHang::DonHang(const int iSoThuTu, const string& strTenKhach,
                 const string& strDiaChi, const string& strSoDienThoai,
                 const NgayThang& objNgayDat)
    : _iSoThuTu(iSoThuTu), _strTenKhach(strTenKhach), _strDiaChi(strDiaChi),
      _strSoDienThoai(strSoDienThoai), _objNgayDat(objNgayDat), _lTongTien(0)
{
}

int DonHang::laySoThuTu() const
{
    return this->_iSoThuTu;
}

const string& DonHang::layTenKhach() const
{
    return this->_strTenKhach;
}

const string& DonHang::layDiaChi() const
{
    return this->_strDiaChi;
}

const string& DonHang::laySoDienThoai() const
{
    return this->_strSoDienThoai;
}

const NgayThang& DonHang::layNgayDat() const
{
    return this->_objNgayDat;
}

long long DonHang::layTongTien() const
{
    return this->_lTongTien;
}

const DanhSachLienKet<MucDonHang>& DonHang::layCacMuc() const
{
    return this->_dsCacMuc;
}

void DonHang::themMuc(const MucDonHang& objMucMoi)
{
    this->_dsCacMuc.themCuoi(objMucMoi);
    this->_lTongTien += objMucMoi.layThanhTien();
}

bool DonHang::coMaHang(const string& strMaHang) const
{
    const Node<MucDonHang>* pChay = this->_dsCacMuc.layDau();
    while (pChay != NULL)
    {
        if (pChay->layDuLieu().layMaHang() == strMaHang)
        {
            return true;
        }
        pChay = pChay->layTiep();
    }
    return false;
}

string DonHang::chuyenThanhChuoi() const
{
    string strCacMuc = "";
    const Node<MucDonHang>* pChay = this->_dsCacMuc.layDau();
    while (pChay != NULL)
    {
        if (!strCacMuc.empty())
        {
            strCacMuc += ",";
        }
        const MucDonHang& objMuc = pChay->layDuLieu();
        strCacMuc += objMuc.layMaHang() + ":" + to_string(objMuc.laySoLuong()) + ":" +
                     to_string(objMuc.layThanhTien());
        pChay = pChay->layTiep();
    }
    return to_string(this->_iSoThuTu) + "|" + this->_strTenKhach + "|" +
           this->_strDiaChi + "|" + this->_strSoDienThoai + "|" +
           this->_objNgayDat.chuyenThanhChuoi() + "|" + to_string(this->_lTongTien) + "|" +
           strCacMuc;
}

bool DonHang::taoTuChuoi(const string& strDong, DonHang& objKetQua)
{
    vector<string> vecPhan = XuLiChuoi::tachChuoi(strDong, '|');
    if (static_cast<int>(vecPhan.size()) != SO_TRUONG_DON_HANG)
    {
        return false;
    }

    string strLoi = "";
    long long lSoThuTu = 0;
    if (!KiemTra::soNguyen(vecPhan[TRUONG_DH_STT], "So thu tu", SO_THU_TU_DON_TOI_THIEU,
                           SO_THU_TU_DON_TOI_DA, lSoThuTu, strLoi))
    {
        return false;
    }

    string strTen = "";
    if (!KiemTra::tenKhachHang(vecPhan[TRUONG_DH_TEN], strTen, strLoi))
    {
        return false;
    }

    string strDiaChi = "";
    if (!KiemTra::chuoiKhongRong(vecPhan[TRUONG_DH_DIA_CHI], "Dia chi", strDiaChi, strLoi))
    {
        return false;
    }

    string strSdt = "";
    if (!KiemTra::soDienThoai(vecPhan[TRUONG_DH_SDT], strSdt, strLoi))
    {
        return false;
    }

    NgayThang objNgayDat;
    if (!NgayThang::taoTuChuoi(vecPhan[TRUONG_DH_NGAY], objNgayDat))
    {
        return false;
    }

    long long lTongTienFile = 0;
    if (!KiemTra::soNguyen(vecPhan[TRUONG_DH_TONG_TIEN], "Tong tien", THANH_TIEN_TOI_THIEU,
                           THANH_TIEN_TOI_DA, lTongTienFile, strLoi))
    {
        return false;
    }

    DonHang objDonMoi(static_cast<int>(lSoThuTu), strTen, strDiaChi, strSdt, objNgayDat);
    vector<string> vecMuc = XuLiChuoi::tachChuoi(vecPhan[TRUONG_DH_CAC_MUC], ',');
    if (vecMuc.empty())
    {
        return false;
    }

    for (size_t iChiSo = 0; iChiSo < vecMuc.size(); ++iChiSo)
    {
        vector<string> vecTruong = XuLiChuoi::tachChuoi(vecMuc[iChiSo], ':');
        if (static_cast<int>(vecTruong.size()) != SO_TRUONG_MUC_DON)
        {
            return false;
        }
        string strMa = "";
        if (!KiemTra::maHang(vecTruong[TRUONG_MUC_MA], strMa, strLoi) || objDonMoi.coMaHang(strMa))
        {
            return false;
        }
        long long lSoLuong = 0;
        if (!KiemTra::soNguyen(vecTruong[TRUONG_MUC_SO_LUONG], "So luong", SO_LUONG_DAT_TOI_THIEU,
                               SO_LUONG_TOI_DA, lSoLuong, strLoi))
        {
            return false;
        }
        long long lThanhTien = 0;
        if (!KiemTra::soNguyen(vecTruong[TRUONG_MUC_THANH_TIEN], "Thanh tien", THANH_TIEN_TOI_THIEU,
                               THANH_TIEN_TOI_DA, lThanhTien, strLoi))
        {
            return false;
        }
        objDonMoi.themMuc(MucDonHang(strMa, static_cast<int>(lSoLuong), lThanhTien));
    }
    if (lTongTienFile != objDonMoi.layTongTien())
    {
        return false;
    }
    objKetQua = objDonMoi;
    return true;
}
