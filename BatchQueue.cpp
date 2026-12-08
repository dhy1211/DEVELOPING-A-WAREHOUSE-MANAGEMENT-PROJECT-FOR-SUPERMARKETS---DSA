#include "BatchQueue.h"            // nạp phần khai báo ở file .h

// Constructor: hàng đợi rỗng thì dau và cuoi đều không trỏ đâu cả
BatchQueue::BatchQueue() {
    dau = nullptr;
    cuoi = nullptr;
}

// Rỗng <=> không có nút đầu
bool BatchQueue::laRong() const {
    return dau == nullptr;
}

// THÊM VÀO CUỐI. Độ phức tạp O(1) nhờ có con trỏ cuoi (slide 47)
void BatchQueue::themVaoCuoi(const Batch& lo) {
    NutLo* p = new NutLo;          // tạo nút mới trên Heap
    p->lo = lo;                    // chép dữ liệu lô vào nút
    p->tiepTheo = nullptr;         // nút mới sẽ là nút cuối nên chưa trỏ tới đâu
    if (dau == nullptr) {          // TH1: hàng đợi đang rỗng
        dau = cuoi = p;            //   nút mới vừa là đầu vừa là cuối
    } else {                       // TH2: đã có nút
        cuoi->tiepTheo = p;        //   (1) nối nút cuối cũ tới nút mới
        cuoi = p;                  //   (2) dời cuoi sang nút mới
    }
}

// LẤY LÔ ĐẦU RA. Độ phức tạp O(1)
bool BatchQueue::layLoDauRa(Batch& lo) {
    if (dau == nullptr) return false;   // rỗng thì không lấy được
    NutLo* p = dau;                // giữ lại địa chỉ nút sắp xóa (nếu không sẽ bị mất => rò rỉ)
    lo = p->lo;                    // trả dữ liệu ra ngoài qua tham chiếu
    dau = p->tiepTheo;             // nút thứ hai trở thành nút đầu
    if (dau == nullptr)            // vừa lấy nút cuối cùng => hàng đợi thành rỗng
        cuoi = nullptr;            //   PHẢI reset cuoi, nếu không cuoi thành con trỏ treo
    delete p;                      // giải phóng nút đã tách (mỗi new có đúng 1 delete)
    return true;
}

// Xem lô đầu mà không lấy ra; trả ĐỊA CHỈ để người gọi sửa trực tiếp (vd trừ số lượng khi xuất)
Batch* BatchQueue::xemLoDau() {
    if (dau == nullptr) return nullptr;
    return &dau->lo;
}

// Duyệt từ đầu tới cuối cộng số lượng từng lô (giống PrintList, slide 15). O(n)
int BatchQueue::tongSoLuongTon() const {
    int tong = 0;
    for (NutLo* p = dau; p != nullptr; p = p->tiepTheo)
        tong += p->lo.remainingQuantity;
    return tong;
}

// Xóa toàn bộ nút (giống RemoveList, slide 20): lặp xóa nút đầu đến khi hết
void BatchQueue::xoaTatCa() {
    while (dau != nullptr) {
        NutLo* p = dau;            // giữ nút đầu
        dau = p->tiepTheo;         // dời đầu sang nút kế
        delete p;                  // giải phóng nút cũ
    }
    cuoi = nullptr;                // danh sách rỗng nên cuoi cũng về nullptr
}

// Đếm số lô bằng cách duyệt hết danh sách. O(n)
int BatchQueue::demSoLo() const {
    int dem = 0;
    for (NutLo* p = dau; p != nullptr; p = p->tiepTheo)
        dem++;
    return dem;
}

// Lấy lô thứ viTri (đếm từ 0). Đi từ đầu qua viTri bước. O(n)
Batch* BatchQueue::layLoThu(int viTri) {
    if (viTri < 0) return nullptr;
    NutLo* p = dau;
    for (int i = 0; i < viTri && p != nullptr; i++)
        p = p->tiepTheo;           // mỗi vòng đi sang nút kế tiếp
    if (p == nullptr) return nullptr;   // viTri vượt quá số lô
    return &p->lo;
}

// Copy constructor: tạo hàng đợi MỚI giống khac, nhưng nút MỚI hoàn toàn (sao chép sâu)
BatchQueue::BatchQueue(const BatchQueue& khac) {
    dau = nullptr;                 // bắt đầu từ rỗng
    cuoi = nullptr;
    for (NutLo* p = khac.dau; p != nullptr; p = p->tiepTheo)
        themVaoCuoi(p->lo);        // mỗi lần thêm tạo 1 nút mới, giữ nguyên thứ tự
}

// Toán tử gán: a = b khi a đã tồn tại
BatchQueue& BatchQueue::operator=(const BatchQueue& khac) {
    if (this != &khac) {           // chống tự gán a = a
        xoaTatCa();                // bỏ dữ liệu cũ của a để khỏi rò rỉ
        for (NutLo* p = khac.dau; p != nullptr; p = p->tiepTheo)
            themVaoCuoi(p->lo);    // chép sâu từng lô
    }
    return *this;                  // cho phép viết a = b = c
}

// Destructor: tự chạy khi đối tượng hết phạm vi => giải phóng mọi nút
BatchQueue::~BatchQueue() {
    xoaTatCa();
}
