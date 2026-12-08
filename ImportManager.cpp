#include "ImportManager.h"

ImportManager::ImportManager(
    BTree& cayDuLieu,
    ReceiptStore& khoLuuPhieu
) : cay(cayDuLieu), khoPhieu(khoLuuPhieu) {}

bool ImportManager::nhapHang(
    const string& maVach,
    const string& maLo,
    int soLuong,
    const string& ngayNhap,
    const string& ngayHetHan,
    const string& maPhieuNhap
) {
    if (maVach.empty() ||
        maLo.empty() ||
        maPhieuNhap.empty() ||
        soLuong <= 0 ||
        ngayNhap.empty() ||
        ngayHetHan.empty() ||
        ngayHetHan < ngayNhap) {
        return false;
    }

    MucSanPham* muc = cay.timSanPham(maVach);

    if (muc == nullptr || !muc->sanPham.isActive)
        return false;

    ImportReceipt phieu{
        maPhieuNhap,
        maVach,
        soLuong,
        ngayNhap
    };

    if (!khoPhieu.themPhieuNhap(phieu))
        return false;

    Batch lo{
        maLo,
        maVach,
        soLuong,
        ngayNhap,
        ngayHetHan
    };

    muc->cacLo.themVaoCuoi(lo);

    return true;
}