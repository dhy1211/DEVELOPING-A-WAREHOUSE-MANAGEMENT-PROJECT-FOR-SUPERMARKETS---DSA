#pragma once                       // mỗi file .h chỉ được nạp 1 lần
#include "../Models/Batch.h"       // kiểu Batch của Bảo (".." = lùi ra 1 thư mục)
using namespace std;

// ---------------------------------------------------------------
// NutLo: MỘT NÚT (một "toa tàu") của danh sách liên kết đơn
// Là cấu trúc tự trỏ: có con trỏ trỏ tới chính kiểu của nó (Chương 4)
// ---------------------------------------------------------------
struct NutLo {
    Batch lo;                      // dữ liệu: thông tin một lô hàng
    NutLo* tiepTheo;               // địa chỉ nút đứng sau (nút cuối: nullptr)
};

// ---------------------------------------------------------------
// BatchQueue: HÀNG ĐỢI các lô của MỘT sản phẩm, cài bằng DSLK đơn
// Vào trước ra trước (FIFO): lô nhập cũ nhất được xuất trước
// ---------------------------------------------------------------
class BatchQueue {
private:
    NutLo* dau;                    // nút ĐẦU: nơi LẤY ra (lô cũ nhất)
    NutLo* cuoi;                   // nút CUỐI: nơi THÊM vào (lô mới nhất)

public:
    BatchQueue();                  // tạo hàng đợi rỗng

    bool laRong() const;                   // true nếu không có lô nào
    void themVaoCuoi(const Batch& lo);     // thêm 1 lô vào CUỐI hàng đợi
    bool layLoDauRa(Batch& lo);            // lấy lô ĐẦU ra, trả qua lo; false nếu rỗng
    Batch* xemLoDau();                     // XEM lô đầu (không lấy ra); nullptr nếu rỗng
    int tongSoLuongTon() const;            // cộng số lượng còn lại của mọi lô = tồn kho
    void xoaTatCa();                       // giải phóng toàn bộ nút

    // --- duyệt các lô mà KHÔNG làm đổi thứ tự (để lưu file, cảnh báo hạn dùng) ---
    int demSoLo() const;                   // số lô đang có
    Batch* layLoThu(int viTri);            // lô ở vị trí viTri (0 = đầu); nullptr nếu ngoài khoảng

    // --- 3 hàm quản lý bộ nhớ (vì nút được cấp phát bằng new) ---
    BatchQueue(const BatchQueue& khac);              // sao chép SÂU khi tạo bản sao
    BatchQueue& operator=(const BatchQueue& khac);   // sao chép SÂU khi gán a = b
    ~BatchQueue();                                   // tự giải phóng khi hết vòng đời
};
