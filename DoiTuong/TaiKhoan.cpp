#include "TaiKhoan.h"

#include <vector>

#include "HangSo.h"
#include "XuLiChuoi.h"

using namespace std;

TaiKhoan::TaiKhoan()
{
}

TaiKhoan::TaiKhoan(const string& strUser, const string& strMatKhau)
    : _strUser(strUser), _strMatKhau(strMatKhau)
{
}

const string& TaiKhoan::layUser() const
{
    return this->_strUser;
}

bool TaiKhoan::khop(const string& strUser, const string& strMatKhau) const
{
    return (this->_strUser == strUser && this->_strMatKhau == strMatKhau);
}

bool TaiKhoan::taoTuChuoi(const string& strDong, TaiKhoan& objKetQua)
{
    vector<string> vecPhan = XuLiChuoi::tachChuoi(strDong, '|');
    if (static_cast<int>(vecPhan.size()) != SO_TRUONG_TAI_KHOAN)
    {
        return false;
    }
    if (vecPhan[TRUONG_TK_USER].empty() || vecPhan[TRUONG_TK_MAT_KHAU].empty())
    {
        return false;
    }
    objKetQua = TaiKhoan(vecPhan[TRUONG_TK_USER], vecPhan[TRUONG_TK_MAT_KHAU]);
    return true;
}
