#include "ReceiptStore.h"

ReceiptStore::ReceiptStore()
    : phieuNhap(nullptr),
      soPhieuNhap(0),
      sucChuaPhieuNhap(0),
      phieuXuat(nullptr),
      soPhieuXuat(0),
      sucChuaPhieuXuat(0) {}

ReceiptStore::~ReceiptStore() {
    delete[] phieuNhap;
    delete[] phieuXuat;
}

void ReceiptStore::moRongMangNhap() {
    int sucChuaMoi =
        (sucChuaPhieuNhap == 0)
        ? 10
        : sucChuaPhieuNhap * 2;

    ImportReceipt* moi =
        new ImportReceipt[sucChuaMoi];

    for (int i = 0; i < soPhieuNhap; ++i)
        moi[i] = phieuNhap[i];

    delete[] phieuNhap;

    phieuNhap = moi;
    sucChuaPhieuNhap = sucChuaMoi;
}

void ReceiptStore::moRongMangXuat() {
    int sucChuaMoi =
        (sucChuaPhieuXuat == 0)
        ? 10
        : sucChuaPhieuXuat * 2;

    ExportReceipt* moi =
        new ExportReceipt[sucChuaMoi];

    for (int i = 0; i < soPhieuXuat; ++i)
        moi[i] = phieuXuat[i];

    delete[] phieuXuat;

    phieuXuat = moi;
    sucChuaPhieuXuat = sucChuaMoi;
}

bool ReceiptStore::themPhieuNhap(
    const ImportReceipt& phieu
) {
    if (phieu.receiptID.empty() ||
        phieu.barcode.empty() ||
        phieu.quantity <= 0 ||
        phieu.importDate.empty()) {
        return false;
    }

    if (soPhieuNhap == sucChuaPhieuNhap)
        moRongMangNhap();

    phieuNhap[soPhieuNhap++] = phieu;
    return true;
}

bool ReceiptStore::themPhieuXuat(
    const ExportReceipt& phieu
) {
    if (phieu.receiptID.empty() ||
        phieu.barcode.empty() ||
        phieu.quantity <= 0 ||
        phieu.exportDate.empty()) {
        return false;
    }

    if (soPhieuXuat == sucChuaPhieuXuat)
        moRongMangXuat();

    phieuXuat[soPhieuXuat++] = phieu;
    return true;
}

int ReceiptStore::demPhieuNhap() const {
    return soPhieuNhap;
}

int ReceiptStore::demPhieuXuat() const {
    return soPhieuXuat;
}

const ImportReceipt* ReceiptStore::layPhieuNhap(
    int viTri
) const {
    return (viTri < 0 || viTri >= soPhieuNhap)
        ? nullptr
        : &phieuNhap[viTri];
}

const ExportReceipt* ReceiptStore::layPhieuXuat(
    int viTri
) const {
    return (viTri < 0 || viTri >= soPhieuXuat)
        ? nullptr
        : &phieuXuat[viTri];
}

void ReceiptStore::xoaTatCa() {
    delete[] phieuNhap;
    phieuNhap = nullptr;
    soPhieuNhap = sucChuaPhieuNhap = 0;

    delete[] phieuXuat;
    phieuXuat = nullptr;
    soPhieuXuat = sucChuaPhieuXuat = 0;
}