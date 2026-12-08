#pragma once
#include "../DataStructures/BTree.h"
class InventoryManager{
private:
    BTree& cay;
public:
    explicit InventoryManager(BTree& cayDuLieu);
    bool themSanPham(const Product& sanPham);
    bool xoaSanPham(const string& maVach);
    bool ngungKinhDoanh(const string& maVach);
    bool moKinhDoanh(const string& maVach);
    MucSanPham* timTheoMaVach(const string& maVach) const;
    int timTheoTen(const string& tuKhoa, MucSanPham** ketQua, int sucChua) const;
    int lietKeTheoDanhMuc
    (const string& danhMuc, MucSanPham** ketQua, int sucChua,bool chiDangKinhDoanh = true) const;
    int layTatCa(MucSanPham** ketQua, int sucChua) const;
    int tinhTonKho(const string& maVach) const;
};





