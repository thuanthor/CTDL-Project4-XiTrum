#ifndef CAYNHIPHANTIMKIEM_H_INCLUDED_
#define CAYNHIPHANTIMKIEM_H_INCLUDED_

#include <vector>

#include "NutCay.h"

// Chuong 5: Cay nhi phan tim kiem (BST) cai dat bang OOP va Template
// Yeu cau DataType dinh nghia toan tu < va > theo khoa tim kiem
template <class DataType>
class CayNhiPhanTimKiem
{
public:
    /**********************************************************
     * @Description Khoi tao cay nhi phan tim kiem (BST) rong
     * @return      Khong (constructor)
     **********************************************************/
    CayNhiPhanTimKiem() : _pGoc(NULL), _iSoPhanTu(0)
    {
    }

    /**********************************************************
     * @Description Huy cay BST va giai phong toan bo cac nut
     * @return      Khong (destructor)
     **********************************************************/
    ~CayNhiPhanTimKiem()
    {
        this->xoaTatCa();
    }

    /**********************************************************
     * @Description Chen phan tu moi vao cay BST (khong chen trung khoa)
     * @return      true neu chen thanh cong, false neu trung khoa
     **********************************************************/
    bool chen(const DataType& objDuLieu)
    {
        bool bDaChen = false;
        this->_pGoc = this->chenDeQuy(this->_pGoc, objDuLieu, bDaChen);
        if (bDaChen)
        {
            ++this->_iSoPhanTu;
        }
        return bDaChen;
    }

    /**********************************************************
     * @Description Tim kiem phan tu tren BST theo vat mau chua khoa
     * @return      Pointer tro den DataType hoac NULL neu khong thay
     **********************************************************/
    DataType* timKiem(const DataType& objKhoaMau)
    {
        NutCay<DataType>* pChay = this->_pGoc;
        while (pChay != NULL)
        {
            if (objKhoaMau < pChay->_objDuLieu)
            {
                pChay = pChay->_pTrai;
            }
            else if (objKhoaMau > pChay->_objDuLieu)
            {
                pChay = pChay->_pPhai;
            }
            else
            {
                return &pChay->_objDuLieu;
            }
        }
        return NULL;
    }

    /**********************************************************
     * @Description Tim kiem chi doc tren BST theo vat mau chua khoa
     * @return      Pointer hang tro den DataType hoac NULL
     **********************************************************/
    const DataType* timKiem(const DataType& objKhoaMau) const
    {
        const NutCay<DataType>* pChay = this->_pGoc;
        while (pChay != NULL)
        {
            if (objKhoaMau < pChay->_objDuLieu)
            {
                pChay = pChay->_pTrai;
            }
            else if (objKhoaMau > pChay->_objDuLieu)
            {
                pChay = pChay->_pPhai;
            }
            else
            {
                return &pChay->_objDuLieu;
            }
        }
        return NULL;
    }

    /**********************************************************
     * @Description Xoa phan tu khoi BST (xu li du 3 truong hop xoa nut)
     * @return      true neu xoa thanh cong, false neu khong tim thay
     **********************************************************/
    bool xoa(const DataType& objKhoaMau)
    {
        bool bDaXoa = false;
        this->_pGoc = this->xoaDeQuy(this->_pGoc, objKhoaMau, bDaXoa);
        if (bDaXoa)
        {
            --this->_iSoPhanTu;
        }
        return bDaXoa;
    }

    /**********************************************************
     * @Description Duyet trung thu tu (Left - Node - Right) tang dan
     * @return      void
     **********************************************************/
    void layDanhSachLNR(std::vector<const DataType*>& vecKetQua) const
    {
        vecKetQua.clear();
        this->duyetLNR(this->_pGoc, vecKetQua);
    }

    /**********************************************************
     * @Description Lay so luong nut hien co trong cay BST
     * @return      So nguyen la so phan tu tren cay
     **********************************************************/
    int kichThuoc() const
    {
        return this->_iSoPhanTu;
    }

    /**********************************************************
     * @Description Kiem tra cay BST co dang rong khong
     * @return      true neu rong, false neu con phan tu
     **********************************************************/
    bool laRong() const
    {
        return (this->_iSoPhanTu == 0);
    }

    /**********************************************************
     * @Description Giai phong toan bo cac nut va dat cay ve rong
     * @return      void
     **********************************************************/
    void xoaTatCa()
    {
        this->giaiPhong(this->_pGoc);
        this->_pGoc = NULL;
        this->_iSoPhanTu = 0;
    }

private:
    /**********************************************************
     * @Description Khoa copy constructor de tranh sao chep nong con tro
     * @return      Khong (private copy constructor)
     **********************************************************/
    CayNhiPhanTimKiem(const CayNhiPhanTimKiem<DataType>&);

    /**********************************************************
     * @Description Khoa toan tu gan de tranh sao chep nong con tro
     * @return      Tham chieu CayNhiPhanTimKiem<DataType>&
     **********************************************************/
    CayNhiPhanTimKiem<DataType>& operator=(const CayNhiPhanTimKiem<DataType>&);

    /**********************************************************
     * @Description Chen de quy phan tu moi vao cay con goc pNut
     * @return      Con tro nut goc sau khi chen
     **********************************************************/
    NutCay<DataType>* chenDeQuy(NutCay<DataType>* pNut, const DataType& objDuLieu, bool& bDaChen)
    {
        if (pNut == NULL)
        {
            bDaChen = true;
            return new NutCay<DataType>(objDuLieu);
        }
        if (objDuLieu < pNut->_objDuLieu)
        {
            pNut->_pTrai = this->chenDeQuy(pNut->_pTrai, objDuLieu, bDaChen);
        }
        else if (objDuLieu > pNut->_objDuLieu)
        {
            pNut->_pPhai = this->chenDeQuy(pNut->_pPhai, objDuLieu, bDaChen);
        }
        else
        {
            bDaChen = false;
        }
        return pNut;
    }

    /**********************************************************
     * @Description Tim nut co khoa nho nhat trong cay con goc pNut
     * @return      Con tro den nut nho nhat hoac NULL
     **********************************************************/
    NutCay<DataType>* timNutNhoNhat(NutCay<DataType>* pNut) const
    {
        NutCay<DataType>* pChay = pNut;
        while (pChay != NULL && pChay->_pTrai != NULL)
        {
            pChay = pChay->_pTrai;
        }
        return pChay;
    }

    /**********************************************************
     * @Description Xoa de quy nut co khoa objKhoaMau khoi cay con pNut
     * @return      Con tro nut goc sau khi xoa
     **********************************************************/
    NutCay<DataType>* xoaDeQuy(NutCay<DataType>* pNut, const DataType& objKhoaMau, bool& bDaXoa)
    {
        if (pNut == NULL)
        {
            bDaXoa = false;
            return NULL;
        }
        if (objKhoaMau < pNut->_objDuLieu)
        {
            pNut->_pTrai = this->xoaDeQuy(pNut->_pTrai, objKhoaMau, bDaXoa);
        }
        else if (objKhoaMau > pNut->_objDuLieu)
        {
            pNut->_pPhai = this->xoaDeQuy(pNut->_pPhai, objKhoaMau, bDaXoa);
        }
        else
        {
            bDaXoa = true;
            // Truong hop 1: nut la hoac chi co cay con phai
            if (pNut->_pTrai == NULL)
            {
                NutCay<DataType>* pConPhai = pNut->_pPhai;
                delete pNut;
                return pConPhai;
            }
            // Truong hop 2: chi co cay con trai
            if (pNut->_pPhai == NULL)
            {
                NutCay<DataType>* pConTrai = pNut->_pTrai;
                delete pNut;
                return pConTrai;
            }
            // Truong hop 3: co du 2 con -> thay bang nut nho nhat cua cay con phai
            NutCay<DataType>* pTheMang = this->timNutNhoNhat(pNut->_pPhai);
            pNut->_objDuLieu = pTheMang->_objDuLieu;
            bool bXoaTam = false;
            pNut->_pPhai = this->xoaDeQuy(pNut->_pPhai, pTheMang->_objDuLieu, bXoaTam);
        }
        return pNut;
    }

    /**********************************************************
     * @Description Duyet de quy trung thu tu LNR va dua vao vector
     * @return      void
     **********************************************************/
    void duyetLNR(const NutCay<DataType>* pNut, std::vector<const DataType*>& vecKetQua) const
    {
        if (pNut == NULL)
        {
            return;
        }
        this->duyetLNR(pNut->_pTrai, vecKetQua);
        vecKetQua.push_back(&pNut->_objDuLieu);
        this->duyetLNR(pNut->_pPhai, vecKetQua);
    }

    /**********************************************************
     * @Description Giai phong de quy theo thu tu sau (LRN) tat ca nut
     * @return      void
     **********************************************************/
    void giaiPhong(NutCay<DataType>* pNut)
    {
        if (pNut == NULL)
        {
            return;
        }
        this->giaiPhong(pNut->_pTrai);
        this->giaiPhong(pNut->_pPhai);
        delete pNut;
    }

    NutCay<DataType>* _pGoc;
    int _iSoPhanTu;
};

#endif
