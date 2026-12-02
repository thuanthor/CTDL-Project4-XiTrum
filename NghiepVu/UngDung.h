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

    /**********************************************************
     * @Description Hoi nguoi dung chon quay lai menu hay ket thuc chuong trinh
     * @return      true neu tiep tuc, false neu ket thuc
     **********************************************************/
    bool hoiTiepTucSauChucNang() const;

    /**********************************************************
     * @Description Dieu phoi dang nhap va vong lap menu khu vuc quan li
     * @return      true neu dang xuat ve menu chinh, false neu thoat chuong trinh
     **********************************************************/
    bool chayKhuVucQuanLi();

    /**********************************************************
     * @Description Dieu phoi vong lap menu con quan li hang hoa (them/xoa/sua)
     * @return      true neu quay lai menu quan li, false neu thoat chuong trinh
     **********************************************************/
    bool chayMenuHangHoa();

    /**********************************************************
     * @Description Doc va chuyen doi lua chon so (0..9) tu ban phim
     * @return      So nguyen 0..9 neu hop le, -1 neu khong hop le
     **********************************************************/
    int docLuaChon() const;

    /**********************************************************
     * @Description Thong bao lua chon menu khong hop le va tam dung cho xem
     * @return      void
     **********************************************************/
    void baoLuaChonSai() const;

    CuaHang _objCuaHang;
};

#endif
