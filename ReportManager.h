#pragma once
#include "../DataStructures/BTree.h"
#include "ReceiptStore.h"

struct CategoryValue {
    string category;
    double totalValue;
};

struct TopSellingProduct {
    string barcode;
    string name;
    int totalExported;
};

class ReportManager {
private:
    BTree& cay;
    const ReceiptStore& khoPhieu;

public:
    ReportManager(
        BTree& cayDuLieu,
        const ReceiptStore& khoLuuPhieu
    );

    int thongKeGiaTriTonTheoDanhMuc(
        CategoryValue* ketQua,
        int sucChua
    ) const;

    int top10BanChay(
        int thang,
        int nam,
        TopSellingProduct ketQua[10]
    ) const;
};