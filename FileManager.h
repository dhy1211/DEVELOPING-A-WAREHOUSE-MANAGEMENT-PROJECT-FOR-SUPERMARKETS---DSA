#pragma once

#include <string>
#include "../DataStructures/BTree.h"
#include "../Services/ReceiptStore.h"

class FileManager {
public:
    // Đọc bậc B-Tree từ settings.txt.
    // Nếu chưa có file hoặc dữ liệu không hợp lệ, trả về bậc mặc định.
    static int docBacCay(
        const std::string& duongDanSettings,
        int bacMacDinh = 5
    );

    // Đọc toàn bộ dữ liệu sản phẩm, lô hàng và phiếu.
    static bool napDuLieu(
        BTree& cay,
        ReceiptStore& khoPhieu,
        const std::string& thuMucData
    );

    // Ghi toàn bộ dữ liệu hiện tại xuống các file TXT.
    static bool ghiDuLieu(
        BTree& cay,
        const ReceiptStore& khoPhieu,
        const std::string& thuMucData
    );

    // Tạo dữ liệu mẫu ban đầu nếu các file dữ liệu chưa có.
    static bool taoDuLieuMau(
        const std::string& thuMucData
    );
};
