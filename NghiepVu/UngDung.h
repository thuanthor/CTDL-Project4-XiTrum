#ifndef UNGDUNG_H_INCLUDED_
#define UNGDUNG_H_INCLUDED_

#include "CuaHang.h"

class UngDung
{
public:
    /**********************************************************
     * @Description Khoi chay vong lap menu chinh cua chuong trinh
     * @return      void
     **********************************************************/
    void chay();

private:
    enum LuaChonMenuChinh
    {
        MENU_CHINH_THOAT = 0,
        MENU_CHINH_HIEN_THI = 1,
        MENU_CHINH_TIM_KIEM = 2,
        MENU_CHINH_DAT_HANG = 3,
        MENU_CHINH_QUAN_LI = 4
    };

    enum LuaChonMenuQuanLi
    {
        MENU_QUAN_LI_DANG_XUAT = 0,
        MENU_QUAN_LI_XU_LI_DON = 1,
        MENU_QUAN_LI_HANG_HOA = 2
    };

    enum LuaChonMenuHangHoa
    {
        MENU_HANG_HOA_QUAY_LAI = 0,
        MENU_HANG_HOA_THEM = 1,
        MENU_HANG_HOA_XOA = 2,
        MENU_HANG_HOA_CAP_NHAT = 3
    };

    bool hoiTiepTucSauChucNang() const;
    bool chayKhuVucQuanLi();
    bool chayMenuHangHoa();
    int docLuaChon() const;
    void baoLuaChonSai() const;

    CuaHang _objCuaHang;
};

#endif
