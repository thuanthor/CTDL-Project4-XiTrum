#ifndef NUTCAY_H_INCLUDED_
#define NUTCAY_H_INCLUDED_

#include <cstddef>

template <class DataType>
class CayNhiPhanTimKiem;

template <class DataType>
class NutCay
{
public:
    /**********************************************************
     * @Description Khoi tao nut cay BST moi voi du lieu cho truoc
     * @return      Khong (constructor)
     **********************************************************/
    explicit NutCay(const DataType& objDuLieu) : _objDuLieu(objDuLieu), _pTrai(NULL), _pPhai(NULL)
    {
    }

    /**********************************************************
     * @Description Lay tham chieu den du lieu luu trong nut cay
     * @return      Tham chieu den DataType
     **********************************************************/
    DataType& layDuLieu()
    {
        return this->_objDuLieu;
    }

    /**********************************************************
     * @Description Lay tham chieu hang den du lieu luu trong nut cay
     * @return      Tham chieu hang den DataType
     **********************************************************/
    const DataType& layDuLieu() const
    {
        return this->_objDuLieu;
    }

    friend class CayNhiPhanTimKiem<DataType>;

private:
    DataType _objDuLieu;
    NutCay<DataType>* _pTrai;
    NutCay<DataType>* _pPhai;
};

#endif
