#ifndef COTBANG_H_INCLUDED_
#define COTBANG_H_INCLUDED_

#include <string>

class CotBang
{
public:
    /**********************************************************
     * @Description Khoi tao cau hinh mot cot trong bang hien thi
     * @return      Khong (constructor)
     **********************************************************/
    CotBang(const std::string& strTieuDe, const int iDoRong, const bool bCanPhai = false);

    /**********************************************************
     * @Description Lay tieu de hien thi cua cot
     * @return      Tham chieu hang den chuoi tieu de
     **********************************************************/
    const std::string& layTieuDe() const;

    /**********************************************************
     * @Description Lay do rong hien thi tinh theo so ky tu cua cot
     * @return      So nguyen la do rong cot
     **********************************************************/
    int layDoRong() const;

    /**********************************************************
     * @Description Kiem tra cot co can le phai hay khong
     * @return      true neu can phai, false neu can trai
     **********************************************************/
    bool laCanPhai() const;

private:
    std::string _strTieuDe;
    int _iDoRong;
    bool _bCanPhai;
};

#endif
