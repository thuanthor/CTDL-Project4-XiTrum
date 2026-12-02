#ifndef NODE_H_INCLUDED_
#define NODE_H_INCLUDED_

#include <cstddef>

template <class DataType>
class DanhSachLienKet;

template <class DataType>
class HangDoi;

template <class DataType>
class Node
{
public:
    /**********************************************************
     * @Description Khoi tao nut moi voi du lieu cho truoc
     * @return      Khong (constructor)
     **********************************************************/
    explicit Node(const DataType& objDuLieu) : _objDuLieu(objDuLieu), _pNext(NULL)
    {
    }

    /**********************************************************
     * @Description Lay tham chieu den du lieu luu trong nut
     * @return      Tham chieu den DataType
     **********************************************************/
    DataType& layDuLieu()
    {
        return this->_objDuLieu;
    }

    /**********************************************************
     * @Description Lay tham chieu hang den du lieu luu trong nut
     * @return      Tham chieu hang den DataType
     **********************************************************/
    const DataType& layDuLieu() const
    {
        return this->_objDuLieu;
    }

    /**********************************************************
     * @Description Lay con tro den nut ke tiep trong danh sach
     * @return      Con tro Node<DataType>* hoac NULL
     **********************************************************/
    Node<DataType>* layTiep()
    {
        return this->_pNext;
    }

    /**********************************************************
     * @Description Lay con tro hang den nut ke tiep trong danh sach
     * @return      Con tro hang const Node<DataType>* hoac NULL
     **********************************************************/
    const Node<DataType>* layTiep() const
    {
        return this->_pNext;
    }

    friend class DanhSachLienKet<DataType>;
    friend class HangDoi<DataType>;

private:
    DataType _objDuLieu;
    Node<DataType>* _pNext;
};

#endif
