#include "ExportManager.h"

ExportManager::ExportManager(
    BTree& cayDuLieu,
    ReceiptStore& khoLuuPhieu
) : cay(cayDuLieu), khoPhieu(khoLuuPhieu) {}

bool ExportManager::xuatHang(
    const string& maVach,
    int soLuong,
    const string& ngayXuat,
    const string& maPhieuXuat
) {
    if (maVach.empty() ||
        maPhieuXuat.empty() ||
        ngayXuat.empty() ||
        soLuong <= 0) {
        return false;
    }
    MucSanPham* muc = cay.timSanPham(maVach);
    if (muc == nullptr ||
        muc->cacLo.tongSoLuongTon() < soLuong) {
        return false;
    }
    ExportReceipt phieu{
        maPhieuXuat,
        maVach,
        soLuong,
        ngayXuat
    };
    if (!khoPhieu.themPhieuXuat(phieu))
        return false;

    int conCanXuat = soLuong;
    while (conCanXuat > 0) {
        Batch* loDau = muc->cacLo.xemLoDau();

        if (loDau == nullptr)
            return false;
        int lay = (loDau->remainingQuantity < conCanXuat)
            ? loDau->remainingQuantity
            : conCanXuat;

        loDau->remainingQuantity -= lay;
        conCanXuat -= lay;
        if (loDau->remainingQuantity == 0) {
            Batch loDaHet;
            muc->cacLo.layLoDauRa(loDaHet);
        }
    }
    return true;
}