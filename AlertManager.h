#pragma once
#include "../DataStructures/BTree.h"

class AlertManager {
private:
    BTree& cay;
    int nguongTonThap;

public:
    explicit AlertManager(
        BTree& cayDuLieu,
        int nguong = 10
    );

    int layCanhBaoTonThap(
        MucSanPham** ketQua,
        int sucChua
    ) const;

    int layLoSapHetHan(
        const string& ngayHienTai,
        Batch** ketQua,
        int sucChua
    ) const;

    int layLoDaHetHan(
        const string& ngayHienTai,
        Batch** ketQua,
        int sucChua
    ) const;
};