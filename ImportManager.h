#pragma once
#include "../DataStructures/BTree.h"
#include "ReceiptStore.h"

class ImportManager {
private:
    BTree& cay;
    ReceiptStore& khoPhieu;

public:
    ImportManager(
        BTree& cayDuLieu,
        ReceiptStore& khoLuuPhieu
    );

    bool nhapHang(
        const string& maVach,
        const string& maLo,
        int soLuong,
        const string& ngayNhap,
        const string& ngayHetHan,
        const string& maPhieuNhap
    );
};