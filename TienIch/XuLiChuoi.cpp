#include "XuLiChuoi.h"

#include <cctype>
#include <sstream>

#include "HangSo.h"

using namespace std;

void XuLiChuoi::xoaKyTuCR(string& strChuoi)
{
    if (!strChuoi.empty() && strChuoi[strChuoi.size() - 1] == '\r')
    {
        strChuoi.erase(strChuoi.size() - 1);
    }
}

void XuLiChuoi::xoaUtf8Bom(string& strChuoi)
{
    const string UTF8_BOM = "\xEF\xBB\xBF";
    if (strChuoi.compare(0, UTF8_BOM.size(), UTF8_BOM) == 0)
    {
        strChuoi.erase(0, UTF8_BOM.size());
    }
}

int XuLiChuoi::demKyTuUtf8(const string& strChuoi)
{
    int iDem = 0;
    for (size_t iViTri = 0; iViTri < strChuoi.size(); ++iViTri)
    {
        unsigned char cByte = static_cast<unsigned char>(strChuoi[iViTri]);
        if ((cByte & UTF8_MAT_NA_TIEP_NOI) != UTF8_GIA_TRI_TIEP_NOI)
        {
            ++iDem;
        }
    }
    return iDem;
}

bool XuLiChuoi::kiemTraKyTuUtf8DaByte(const string& strChuoi, const size_t iViTri, size_t& iSoByte)
{
    if (iViTri >= strChuoi.size())
    {
        return false;
    }
    unsigned char cDau = static_cast<unsigned char>(strChuoi[iViTri]);
    iSoByte = 0;
    if (cDau >= UTF8_DAU_2_BYTE_MIN && cDau <= UTF8_DAU_2_BYTE_MAX)
    {
        iSoByte = UTF8_DO_DAI_2_BYTE;
    }
    else if (cDau >= UTF8_DAU_3_BYTE_MIN && cDau <= UTF8_DAU_3_BYTE_MAX)
    {
        iSoByte = UTF8_DO_DAI_3_BYTE;
    }
    else if (cDau >= UTF8_DAU_4_BYTE_MIN && cDau <= UTF8_DAU_4_BYTE_MAX)
    {
        iSoByte = UTF8_DO_DAI_4_BYTE;
    }
    else
    {
        return false;
    }

    if (iViTri + iSoByte > strChuoi.size())
    {
        return false;
    }
    for (size_t iBu = 1; iBu < iSoByte; ++iBu)
    {
        unsigned char cTiep = static_cast<unsigned char>(strChuoi[iViTri + iBu]);
        if ((cTiep & UTF8_MAT_NA_TIEP_NOI) != UTF8_GIA_TRI_TIEP_NOI)
        {
            return false;
        }
    }
    return true;
}

string XuLiChuoi::catKhoangTrang(const string& strChuoi)
{
    size_t iDau = 0;
    size_t iCuoi = strChuoi.size();
    while (iDau < iCuoi && isspace(static_cast<unsigned char>(strChuoi[iDau])))
    {
        ++iDau;
    }
    while (iCuoi > iDau && isspace(static_cast<unsigned char>(strChuoi[iCuoi - 1])))
    {
        --iCuoi;
    }
    return strChuoi.substr(iDau, iCuoi - iDau);
}

string XuLiChuoi::chuyenChuHoa(const string& strChuoi)
{
    string strKetQua = strChuoi;
    for (size_t iViTri = 0; iViTri < strKetQua.size(); ++iViTri)
    {
        strKetQua[iViTri] = static_cast<char>(toupper(static_cast<unsigned char>(strKetQua[iViTri])));
    }
    return strKetQua;
}

string XuLiChuoi::chuyenChuThuong(const string& strChuoi)
{
    string strKetQua = strChuoi;
    for (size_t iViTri = 0; iViTri < strKetQua.size(); ++iViTri)
    {
        strKetQua[iViTri] = static_cast<char>(tolower(static_cast<unsigned char>(strKetQua[iViTri])));
    }
    return strKetQua;
}

bool XuLiChuoi::laSoNguyenKhongAm(const string& strChuoi)
{
    if (strChuoi.empty())
    {
        return false;
    }
    for (size_t iViTri = 0; iViTri < strChuoi.size(); ++iViTri)
    {
        if (!isdigit(static_cast<unsigned char>(strChuoi[iViTri])))
        {
            return false;
        }
    }
    return true;
}

vector<string> XuLiChuoi::tachChuoi(const string& strChuoi, const char cPhanCach)
{
    vector<string> vecKetQua;
    string strPhan = "";
    istringstream ssLuongChuoi(strChuoi);
    while (getline(ssLuongChuoi, strPhan, cPhanCach))
    {
        vecKetQua.push_back(strPhan);
    }
    if (!strChuoi.empty() && strChuoi[strChuoi.size() - 1] == cPhanCach)
    {
        vecKetQua.push_back("");
    }
    return vecKetQua;
}

string XuLiChuoi::dinhDangTien(const long long lSoTien)
{
    const int KHOANG_CACH_NGHIN = 3;
    string strSo = to_string(lSoTien);
    string strKetQua = "";
    int iDem = 0;
    for (int iViTri = static_cast<int>(strSo.size()) - 1; iViTri >= 0; --iViTri)
    {
        strKetQua.insert(strKetQua.begin(), strSo[iViTri]);
        ++iDem;
        if (iDem % KHOANG_CACH_NGHIN == 0 && iViTri > 0)
        {
            strKetQua.insert(strKetQua.begin(), '.');
        }
    }
    return strKetQua;
}
