#ifndef NUTCAY_H_INCLUDED_
#define NUTCAY_H_INCLUDED_

#include <cstddef>

template <class DataType>
class CayNhiPhanTimKiem;

template <class DataType>
class NutCay
{
public:
    explicit NutCay(const DataType& objDuLieu) : _objDuLieu(objDuLieu), _pTrai(NULL), _pPhai(NULL)
    {
    }

    DataType& layDuLieu()
    {
        return this->_objDuLieu;
    }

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
