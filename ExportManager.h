#pragma once
#include "../DataStructures/BTree.h"
#include "ReceiptStore.h"

class ExportManager {
private:
    BTree& cay;
    ReceiptStore& khoPhieu;

public:
    ExportManager(
        BTree& cayDuLieu,
        ReceiptStore& khoLuuPhieu
    );

    bool xuatHang(
        const string& maVach,
        int soLuong,
        const string& ngayXuat,
        const string& maPhieuXuat
    );
};




