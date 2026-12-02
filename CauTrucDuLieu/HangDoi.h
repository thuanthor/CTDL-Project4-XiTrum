#ifndef HANGDOI_H_INCLUDED_
#define HANGDOI_H_INCLUDED_

#include "Node.h"

// Chuong 4: Hang doi FIFO cai dat bang OOP va Template
template <class DataType>
class HangDoi
{
public:
    /**********************************************************
     * @Description Khoi tao hang doi FIFO rong
     * @return      Khong (constructor)
     **********************************************************/
    HangDoi() : _pDau(NULL), _pCuoi(NULL), _iSoPhanTu(0)
    {
    }

    /**********************************************************
     * @Description Khoi tao sao chep sau tu hang doi khac
     * @return      Khong (copy constructor)
     **********************************************************/
    HangDoi(const HangDoi<DataType>& hdKhac) : _pDau(NULL), _pCuoi(NULL), _iSoPhanTu(0)
    {
        this->saoChep(hdKhac);
    }

    /**********************************************************
     * @Description Toan tu gan sao chep sau tu hang doi khac
     * @return      Tham chieu den hang doi hien tai
     **********************************************************/
    HangDoi<DataType>& operator=(const HangDoi<DataType>& hdKhac)
    {
        if (this != &hdKhac)
        {
            this->xoaTatCa();
            this->saoChep(hdKhac);
        }
        return *this;
    }

    /**********************************************************
     * @Description Huy hang doi va giai phong toan bo cac nut
     * @return      Khong (destructor)
     **********************************************************/
    ~HangDoi()
    {
        this->xoaTatCa();
    }

    /**********************************************************
     * @Description Enqueue: Them phan tu vao cuoi hang doi
     * @return      void
     **********************************************************/
    void them(const DataType& objDuLieu)
    {
        Node<DataType>* pNutMoi = new Node<DataType>(objDuLieu);
        if (this->_pCuoi == NULL)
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
     * @Description Lay phan tu o dau hang doi
     * @return      Tham chieu hang den phan tu dau
     * @attention   Hang doi phai khong rong truoc khi goi
     **********************************************************/
    const DataType& layDau() const
    {
        return this->_pDau->_objDuLieu;
    }

    /**********************************************************
     * @Description Dequeue: Loai bo phan tu o dau hang doi
     * @return      void
     **********************************************************/
    void boDau()
    {
        if (this->_pDau == NULL)
        {
            return;
        }
        Node<DataType>* pTam = this->_pDau;
        this->_pDau = this->_pDau->_pNext;
        if (this->_pDau == NULL)
        {
            this->_pCuoi = NULL;
        }
        delete pTam;
        --this->_iSoPhanTu;
    }

    /**********************************************************
     * @Description Lay con tro hang nut dau de duyet cac phan tu cho
     * @return      Con tro const Node<DataType>* hoac NULL
     **********************************************************/
    const Node<DataType>* layNutDau() const
    {
        return this->_pDau;
    }

    /**********************************************************
     * @Description Lay so luong phan tu dang co trong hang doi
     * @return      So nguyen la kich thuoc hang doi
     **********************************************************/
    int kichThuoc() const
    {
        return this->_iSoPhanTu;
    }

    /**********************************************************
     * @Description Kiem tra hang doi co dang rong khong
     * @return      true neu rong, false neu con phan tu
     **********************************************************/
    bool laRong() const
    {
        return (this->_iSoPhanTu == 0);
    }

    /**********************************************************
     * @Description Loai bo va giai phong toan bo phan tu trong hang doi
     * @return      void
     **********************************************************/
    void xoaTatCa()
    {
        while (!this->laRong())
        {
            this->boDau();
        }
    }

private:
    /**********************************************************
     * @Description Sao chep tuan tu tat ca phan tu tu hang doi khac
     * @return      void
     **********************************************************/
    void saoChep(const HangDoi<DataType>& hdKhac)
    {
        const Node<DataType>* pChay = hdKhac._pDau;
        while (pChay != NULL)
        {
            this->them(pChay->_objDuLieu);
            pChay = pChay->_pNext;
        }
    }

    Node<DataType>* _pDau;
    Node<DataType>* _pCuoi;
    int _iSoPhanTu;
};

#endif
