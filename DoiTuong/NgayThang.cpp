#include "NgayThang.h"

#include <ctime>
#include <vector>

#include "HangSo.h"
#include "XuLiChuoi.h"

using namespace std;

NgayThang::NgayThang() : _iNgay(NGAY_MAC_DINH), _iThang(THANG_MAC_DINH), _iNam(NAM_MAC_DINH)
{
}

NgayThang::NgayThang(const int iNgay, const int iThang, const int iNam)
    : _iNgay(iNgay), _iThang(iThang), _iNam(iNam)
{
}

int NgayThang::layNgay() const
{
    return this->_iNgay;
}

int NgayThang::layThang() const
{
    return this->_iThang;
}

int NgayThang::layNam() const
{
    return this->_iNam;
}

bool NgayThang::laNamNhuan(const int iNam)
{
    const int CHU_KY_NHUAN_4 = 4;
    const int CHU_KY_THE_KY = 100;
    const int CHU_KY_NHUAN_400 = 400;
    return (iNam % CHU_KY_NHUAN_4 == 0 && iNam % CHU_KY_THE_KY != 0) ||
           (iNam % CHU_KY_NHUAN_400 == 0);
}

int NgayThang::soNgayTrongThang(const int iThang, const int iNam)
{
    if (iThang < THANG_TOI_THIEU || iThang > THANG_TOI_DA)
    {
        return 0;
    }
    static const int SO_NGAY_MOI_THANG[SO_THANG_TRONG_NAM] = {
        NGAY_THANG_THUONG_31, NGAY_THANG_HAI_THUONG, NGAY_THANG_THUONG_31,
        NGAY_THANG_THUONG_30, NGAY_THANG_THUONG_31,  NGAY_THANG_THUONG_30,
        NGAY_THANG_THUONG_31, NGAY_THANG_THUONG_31,  NGAY_THANG_THUONG_30,
        NGAY_THANG_THUONG_31, NGAY_THANG_THUONG_30,  NGAY_THANG_THUONG_31
    };
    if (iThang == THANG_HAI && NgayThang::laNamNhuan(iNam))
    {
        return NGAY_THANG_HAI_NHUAN;
    }
    return SO_NGAY_MOI_THANG[iThang - 1];
}

bool NgayThang::hopLe() const
{
    if (this->_iNam < NAM_TOI_THIEU || this->_iNam > NAM_TOI_DA)
    {
        return false;
    }
    if (this->_iThang < THANG_TOI_THIEU || this->_iThang > THANG_TOI_DA)
    {
        return false;
    }
    int iSoNgayToiDa = NgayThang::soNgayTrongThang(this->_iThang, this->_iNam);
    return (this->_iNgay >= NGAY_TOI_THIEU && this->_iNgay <= iSoNgayToiDa);
}

bool NgayThang::lonHon(const NgayThang& objKhac) const
{
    if (this->_iNam != objKhac._iNam)
    {
        return (this->_iNam > objKhac._iNam);
    }
    if (this->_iThang != objKhac._iThang)
    {
        return (this->_iThang > objKhac._iThang);
    }
    return (this->_iNgay > objKhac._iNgay);
}

NgayThang NgayThang::homNay()
{
    const int NAM_GOC_TM = 1900;
    time_t tThoiGianHienTai = time(0);
    tm* pThoiGian = localtime(&tThoiGianHienTai);
    if (pThoiGian == NULL)
    {
        return NgayThang();
    }
    return NgayThang(pThoiGian->tm_mday, pThoiGian->tm_mon + 1, pThoiGian->tm_year + NAM_GOC_TM);
}

string NgayThang::chuyenThanhChuoi() const
{
    const int GIOI_HAN_HAI_CHU_SO = 10;
    string strNgay = (this->_iNgay < GIOI_HAN_HAI_CHU_SO ? "0" : "") + to_string(this->_iNgay);
    string strThang = (this->_iThang < GIOI_HAN_HAI_CHU_SO ? "0" : "") + to_string(this->_iThang);
    return strNgay + "/" + strThang + "/" + to_string(this->_iNam);
}

bool NgayThang::taoTuChuoi(const string& strChuoi, NgayThang& objKetQua)
{
    vector<string> vecPhan = XuLiChuoi::tachChuoi(strChuoi, '/');
    if (static_cast<int>(vecPhan.size()) != SO_TRUONG_NGAY)
    {
        return false;
    }
    for (int iChiSo = 0; iChiSo < SO_TRUONG_NGAY; ++iChiSo)
    {
        if (!XuLiChuoi::laSoNguyenKhongAm(vecPhan[iChiSo]))
        {
            return false;
        }
    }
    if (vecPhan[TRUONG_NGAY].empty() ||
        static_cast<int>(vecPhan[TRUONG_NGAY].size()) > DO_DAI_NGAY_THANG_TOI_DA)
    {
        return false;
    }
    if (vecPhan[TRUONG_THANG].empty() ||
        static_cast<int>(vecPhan[TRUONG_THANG].size()) > DO_DAI_NGAY_THANG_TOI_DA)
    {
        return false;
    }
    if (static_cast<int>(vecPhan[TRUONG_NAM].size()) != DO_DAI_NAM)
    {
        return false;
    }

    NgayThang objNgayTam(stoi(vecPhan[TRUONG_NGAY]), stoi(vecPhan[TRUONG_THANG]),
                         stoi(vecPhan[TRUONG_NAM]));
    if (!objNgayTam.hopLe())
    {
        return false;
    }
    objKetQua = objNgayTam;
    return true;
}
