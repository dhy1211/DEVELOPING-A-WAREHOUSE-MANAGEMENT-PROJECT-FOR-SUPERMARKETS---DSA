#include "InventoryManager.h"
#include <cctype>
InventoryManager::InventoryManager(BTree& cayDuLieu)
    : cay(cayDuLieu) {}
bool InventoryManager::themSanPham(const Product& sanPham) {
    if (sanPham.barcode.empty() ||
        sanPham.name.empty() ||
        sanPham.category.empty() ||
        sanPham.unitPrice < 0)
        return false;
    Product moi = sanPham;
    moi.isActive = true;
    return cay.themSanPham(moi);
}
// Xoa san pham khoi B-Tree
bool InventoryManager::xoaSanPham(const string& maVach) {
    if (maVach.empty())
        return false;

    return cay.xoaSanPham(maVach);
}
bool InventoryManager::ngungKinhDoanh(const string& maVach) {
    MucSanPham* muc = cay.timSanPham(maVach);
    if (muc == nullptr || !muc->sanPham.isActive)
        return false;
    muc->sanPham.isActive = false;
    return true;
}
// Mo lai kinh doanh san pham
bool InventoryManager::moKinhDoanh(const string& maVach) {
    MucSanPham* muc = cay.timSanPham(maVach);

    if (muc == nullptr || muc->sanPham.isActive)
        return false;

    muc->sanPham.isActive = true;
    return true;
}
MucSanPham* InventoryManager::timTheoMaVach(const string& maVach) const {
    return cay.timSanPham(maVach);
}
static char kyTuThuong(char c) {
    return static_cast<char>(
        tolower(static_cast<unsigned char>(c))
    );
}
static bool chuaChuoiKhongPhanBietHoaThuong(const string& chuoi,const string& tuKhoa) 
{
    if (tuKhoa.empty()) return true;
    if (tuKhoa.size() > chuoi.size()) return false;
    for (size_t i = 0; i + tuKhoa.size() <= chuoi.size(); ++i) {
        size_t j = 0;

        while (j < tuKhoa.size() &&
               kyTuThuong(chuoi[i + j]) ==
               kyTuThuong(tuKhoa[j])) {
            ++j;
        }

        if (j == tuKhoa.size()) return true;
    }

    return false;
}
int InventoryManager::timTheoTen(const string& tuKhoa,MucSanPham** ketQua,int sucChua) const {
    if (ketQua == nullptr || sucChua <= 0)
        return 0;
    int n = cay.demSoSanPham();
    if (n <= 0) return 0;
    MucSanPham** tam = new MucSanPham*[n];
    int tong = cay.layTatCaSanPham(tam, n);
    int dem = 0;
    for (int i = 0; i < tong && dem < sucChua; ++i) {
        if (tam[i] &&
            chuaChuoiKhongPhanBietHoaThuong(
                tam[i]->sanPham.name, tuKhoa
            )) {
            ketQua[dem++] = tam[i];
        }
    }
    delete[] tam;
    return dem;
}
int InventoryManager::lietKeTheoDanhMuc(
    const string& danhMuc,
    MucSanPham** ketQua,
    int sucChua,
    bool chiDangKinhDoanh
) const {
    if (ketQua == nullptr || sucChua <= 0)
        return 0;
    int n = cay.demSoSanPham();
    if (n <= 0) return 0;
    MucSanPham** tam = new MucSanPham*[n];
    int tong = cay.layTatCaSanPham(tam, n);
    int dem = 0;
    for (int i = 0; i < tong && dem < sucChua; ++i) {
        if (!tam[i]) continue;
        bool dungTrangThai =
            !chiDangKinhDoanh || tam[i]->sanPham.isActive;
        if (dungTrangThai &&
            tam[i]->sanPham.category == danhMuc) {
            ketQua[dem++] = tam[i];
        }
    }
    delete[] tam;
    return dem;
}
int InventoryManager::layTatCa(
    MucSanPham** ketQua,
    int sucChua
) const {
    return cay.layTatCaSanPham(ketQua, sucChua);
}
int InventoryManager::tinhTonKho(
    const string& maVach
) const {
    MucSanPham* muc = cay.timSanPham(maVach);

    return muc
        ? muc->cacLo.tongSoLuongTon()
        : -1;
}