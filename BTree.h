#pragma once
#include <string>
#include "../Models/Product.h"     // thông tin sản phẩm (Bảo)
#include "BatchQueue.h"            // hàng đợi các lô của từng sản phẩm
using namespace std;

// =====================================================================
// QUY ƯỚC BẬC B-CÂY (theo slide Chương 5) - m = bac
//   - Mỗi nút có TỐI ĐA m con và TỐI ĐA m-1 khóa
//   - Mỗi nút (trừ gốc) có TỐI THIỂU ceil(m/2) con => ít nhất ceil(m/2)-1 khóa
//   - Gốc (nếu không phải lá) có ít nhất 2 con
//   - Mọi lá nằm ở CÙNG một mức
//   - Mảng khóa dư 1 ô (m ô) và mảng con dư 1 ô (m+1 ô) để chứa tạm khi nút tràn
// Dùng ĐÚNG một quy ước này cho m = 3, 5, 10. Khóa của cây là MÃ VẠCH.
// =====================================================================

// ---------------------------------------------------------------
// MucSanPham: mọi thứ cây lưu cho MỘT khóa = một sản phẩm + hàng đợi lô của nó
// (Bản chốt: "mỗi sản phẩm có một Queue riêng")
// ---------------------------------------------------------------
struct MucSanPham {
    Product sanPham;               // thông tin sản phẩm (struct của Bảo)
    BatchQueue cacLo;              // hàng đợi các lô của sản phẩm này
};

// ---------------------------------------------------------------
// NutCay: một NÚT của B-cây (slide Chương 5). Bậc m do người dùng chọn lúc chạy
// nên các mảng được cấp phát bằng new (Chương 4, slide 5).
// ---------------------------------------------------------------
struct NutCay {
    int soKhoa;                    // số khóa hiện có trong nút
    string* khoa;                  // mảng khóa (mã vạch) tăng dần, m ô
    MucSanPham** duLieu;           // duLieu[i] là sản phẩm ứng với khoa[i]
    NutCay** con;                  // mảng con trỏ tới các nút con, m+1 ô
    bool laLa;                     // true nếu là nút lá

    NutCay(int bacCay, bool la);   // tạo nút rỗng cho B-cây bậc bacCay
    ~NutCay();                     // chỉ giải phóng 3 mảng; KHÔNG xóa con/sản phẩm
};

class BTree {
private:
    NutCay* goc;                   // nút gốc (nullptr nếu cây rỗng)
    int bac;                       // bậc m
    int soKhoaToiThieu;            // số khóa tối thiểu của nút không phải gốc = ceil(m/2)-1
    int tongSoSanPham;             // số sản phẩm đang có trong cây

    // Cấm sao chép cả cây (chỉ khai báo, không cài đặt)
    BTree(const BTree& khac);
    BTree& operator=(const BTree& khac);

    // --- hàm hỗ trợ (đều ở private) ---
    NutCay* taoNut(bool la);                                   // tạo nút mới theo bậc của cây
    NutCay* timNut(const string& maVach, int& viTri, int& soNutDaVao);  // tìm khóa + đếm nút đã vào
    void chenDeQuy(NutCay* nut, const string& k, MucSanPham* muc);      // chèn đệ quy
    void tachNutCon(NutCay* cha, int i);                       // TÁCH nút con thứ i của cha
    void xoaDeQuy(NutCay* nut, const string& k);               // xóa đệ quy
    void suaNutCon(NutCay* cha, int i);                        // sửa nút con i nếu thiếu khóa
    void muonTuAnhEmTrai(NutCay* cha, int i);                  // MƯỢN khóa từ anh em trái
    void muonTuAnhEmPhai(NutCay* cha, int i);                  // MƯỢN khóa từ anh em phải
    void gopNut(NutCay* cha, int i);                           // GỘP con i với con i+1
    void giaiPhongNut(NutCay* nut);                            // giải phóng cả cây con
    void duyetDeQuy(NutCay* nut);                              // duyệt giữa (trái-khóa-phải)
    void inDeQuy(NutCay* nut, int mucSau);                     // in cây thụt lề theo mức
    void gomDeQuy(NutCay* nut, MucSanPham** ketQua, int sucChua, int& dem);  // gom sản phẩm

public:
    BTree(int bacCay);             // tạo cây rỗng bậc bacCay (bacCay >= 3)
    ~BTree();                      // giải phóng toàn bộ nút và sản phẩm

    MucSanPham* timSanPham(const string& maVach);   // tìm theo mã vạch; nullptr nếu không có
    bool themSanPham(const Product& sp);            // thêm sản phẩm mới (hàng đợi rỗng); false nếu trùng mã vạch
    bool themMucSanPham(const MucSanPham& muc);     // thêm sản phẩm KÈM hàng đợi lô (dùng khi dựng lại cây); false nếu trùng
    bool xoaSanPham(const string& maVach);          // xóa khỏi cây; false nếu không có

    void inCacMaVach();            // in các mã vạch theo thứ tự tăng dần
    void inCay();                  // in cấu trúc cây (để minh họa tách/gộp nút)
    int demSoNutTruyCap(const string& maVach);      // số NÚT phải vào khi tìm maVach (thực nghiệm)

    int demSoSanPham() const;      // số sản phẩm trong cây
    int layBac() const;            // bậc m của cây (để lưu settings.txt)
    int layTatCaSanPham(MucSanPham** ketQua, int sucChua);   // chép con trỏ các mục theo thứ tự tăng dần
};
