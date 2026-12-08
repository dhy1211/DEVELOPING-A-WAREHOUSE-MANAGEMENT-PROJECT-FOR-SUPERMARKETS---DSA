#pragma once
#include "../Models/ImportReceipt.h"
#include "../Models/ExportReceipt.h"

class ReceiptStore {
private:
    ImportReceipt* phieuNhap;
    int soPhieuNhap;
    int sucChuaPhieuNhap;

    ExportReceipt* phieuXuat;
    int soPhieuXuat;
    int sucChuaPhieuXuat;

    void moRongMangNhap();
    void moRongMangXuat();

public:
    ReceiptStore();
    ~ReceiptStore();

    ReceiptStore(const ReceiptStore&) = delete;
    ReceiptStore& operator=(const ReceiptStore&) = delete;

    bool themPhieuNhap(const ImportReceipt& phieu);
    bool themPhieuXuat(const ExportReceipt& phieu);

    int demPhieuNhap() const;
    int demPhieuXuat() const;

    const ImportReceipt* layPhieuNhap(int viTri) const;
    const ExportReceipt* layPhieuXuat(int viTri) const;

    void xoaTatCa();
};