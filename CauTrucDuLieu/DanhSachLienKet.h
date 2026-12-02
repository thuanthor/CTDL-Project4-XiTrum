#ifndef DANHSACHLIENKET_H_INCLUDED_
#define DANHSACHLIENKET_H_INCLUDED_

#include "Node.h"

// Chuong 3: Danh sach lien ket don cai dat bang OOP va Template
template <class DataType>
class DanhSachLienKet
{
public:
    /**********************************************************
     * @Description Khoi tao danh sach lien ket don rong
     * @return      Khong (constructor)
     **********************************************************/
    DanhSachLienKet() : _pDau(NULL), _pCuoi(NULL), _iSoPhanTu(0)
    {
    }

    /**********************************************************
     * @Description Khoi tao sao chep sau tu danh sach lien ket khac
     * @return      Khong (copy constructor)
     **********************************************************/
    DanhSachLienKet(const DanhSachLienKet<DataType>& dsKhac)
        : _pDau(NULL), _pCuoi(NULL), _iSoPhanTu(0)
    {
        this->saoChep(dsKhac);
    }

    /**********************************************************
     * @Description Toan tu gan sao chep sau tu danh sach khac
     * @return      Tham chieu den danh sach hien tai
     **********************************************************/
    DanhSachLienKet<DataType>& operator=(const DanhSachLienKet<DataType>& dsKhac)
    {
        if (this != &dsKhac)
        {
            this->xoaTatCa();
            this->saoChep(dsKhac);
        }
        return *this;
    }

    /**********************************************************
     * @Description Huy danh sach va giai phong toan bo bo nho dong
     * @return      Khong (destructor)
     **********************************************************/
    ~DanhSachLienKet()
    {
        this->xoaTatCa();
    }

    /**********************************************************
     * @Description Them mot phan tu moi vao cuoi danh sach - O(1)
     * @return      void
     **********************************************************/
    void themCuoi(const DataType& objDuLieu)
    {
        Node<DataType>* pNutMoi = new Node<DataType>(objDuLieu);
        if (this->_pDau == NULL)
        {
            this->_pDau = pNutMoi;
            this->_pCuoi = pNutMoi;
        }
        else
        {
            this->_pCuoi->_pNext = pNutMoi;
            this->_pCuoi = pNutMoi;
        }
        ++this->_iSoPhanTu;
    }

    /**********************************************************
     * @Description Lay con tro nut dau tien cua danh sach
     * @return      Con tro Node<DataType>* hoac NULL neu rong
     **********************************************************/
    Node<DataType>* layDau()
    {
        return this->_pDau;
    }

    /**********************************************************
     * @Description Lay con tro hang nut dau tien cua danh sach
     * @return      Con tro hang const Node<DataType>* hoac NULL
     **********************************************************/
    const Node<DataType>* layDau() const
    {
        return this->_pDau;
    }

    /**********************************************************
     * @Description Lay so luong phan tu hien co trong danh sach
     * @return      So nguyen la kich thuoc danh sach
     **********************************************************/
    int kichThuoc() const
    {
        return this->_iSoPhanTu;
    }

    /**********************************************************
     * @Description Kiem tra danh sach lien ket co dang rong khong
     * @return      true neu rong, false neu co phan tu
     **********************************************************/
    bool laRong() const
    {
        return (this->_iSoPhanTu == 0);
    }

    /**********************************************************
     * @Description Giai phong toan bo cac nut da cap phat dong
     * @return      void
     **********************************************************/
    void xoaTatCa()
    {
        while (this->_pDau != NULL)
        {
            Node<DataType>* pTam = this->_pDau;
            this->_pDau = this->_pDau->_pNext;
            delete pTam;
        }
        this->_pCuoi = NULL;
        this->_iSoPhanTu = 0;
    }

private:
    /**********************************************************
     * @Description Sao chep tuan tu tat ca phan tu tu danh sach khac
     * @return      void
     **********************************************************/
    void saoChep(const DanhSachLienKet<DataType>& dsKhac)
    {
        const Node<DataType>* pChay = dsKhac._pDau;
        while (pChay != NULL)
        {
            this->themCuoi(pChay->_objDuLieu);
            pChay = pChay->_pNext;
        }
    }

    Node<DataType>* _pDau;
    Node<DataType>* _pCuoi;
    int _iSoPhanTu;
};

#endif
