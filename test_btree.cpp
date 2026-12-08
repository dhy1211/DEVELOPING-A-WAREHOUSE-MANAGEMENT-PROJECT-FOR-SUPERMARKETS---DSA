// Kiểm thử B-Tree (lưu sản phẩm kèm hàng đợi lô)
// Biên dịch từ thư mục gốc SupermarketWarehouse:
//   g++ -std=c++17 -O2 -Wall tests/test_btree.cpp DataStructures/BTree.cpp DataStructures/BatchQueue.cpp -o test_btree.exe
#include <iostream>
#include <string>
#include "../DataStructures/BTree.h"
using namespace std;

int soDat = 0, soSai = 0;

void kiemTra(const string& ten, bool dung) {
    if (dung) { soDat++; cout << "  [PASS] " << ten << endl; }
    else      { soSai++; cout << "  [FAIL] " << ten << endl; }
}

// Tạo mã vạch dạng chuỗi có độ dài cố định (so sánh chuỗi cho cùng thứ tự với số)
string ma(int x, int doRong) {
    string s = to_string(x);
    while ((int)s.size() < doRong) s = "0" + s;
    return s;
}

// Product là struct của Bảo: {barcode, name, category, unitPrice, isActive}
Product taoSanPham(const string& maVach) {
    Product sp = { maVach, "San pham " + maVach, "Do uong", 10000, true };
    return sp;
}

// Batch là struct của Bảo: {batchID, barcode, remainingQuantity, importDate, expiryDate}
Batch taoLo(const string& maLo, const string& maVach, int soLuong) {
    Batch lo = { maLo, maVach, soLuong, "2026-11-01", "2026-12-01" };
    return lo;
}

// Bộ sinh số giả ngẫu nhiên tự viết
unsigned long long hat = 12345;
unsigned ngauNhien() {
    hat = hat * 6364136223846793005ULL + 1442695040888963407ULL;
    return (unsigned)(hat >> 33);
}

// Kiểm tra các khóa của cây có tăng dần và đủ số lượng không
bool tangDan(BTree& cay, int soLuongMongDoi) {
    int n = cay.demSoSanPham();
    MucSanPham** mang = new MucSanPham*[n + 1];
    int lay = cay.layTatCaSanPham(mang, n);
    bool dung = (lay == soLuongMongDoi);
    for (int i = 1; i < lay && dung; i++)
        if (!(mang[i - 1]->sanPham.barcode < mang[i]->sanPham.barcode)) dung = false;
    delete[] mang;
    return dung;
}

// ---------- Phần 1: các ca cơ bản (bậc 3) ----------
void testCoBan() {
    cout << "\n--- Phan 1: ca co ban (bac 3) ---" << endl;
    BTree cay(3);

    kiemTra("Cay rong: timSanPham = nullptr", cay.timSanPham("0001") == nullptr);
    kiemTra("Cay rong: xoaSanPham = false", !cay.xoaSanPham("0001"));
    kiemTra("Cay rong: so nut truy cap = 0", cay.demSoNutTruyCap("0001") == 0);

    kiemTra("Them 1 san pham: thanh cong", cay.themSanPham(taoSanPham("0001")));
    kiemTra("Them 1 san pham: tim thay", cay.timSanPham("0001") != nullptr);
    kiemTra("Cay 1 nut: truy cap 1 nut", cay.demSoNutTruyCap("0001") == 1);
    kiemTra("Them ma vach trung: bi tu choi", !cay.themSanPham(taoSanPham("0001")));
    kiemTra("Sau khi tu choi: van 1 san pham", cay.demSoSanPham() == 1);

    MucSanPham* muc = cay.timSanPham("0001");
    kiemTra("Tim ma vach co ton tai: dung san pham", muc != nullptr && muc->sanPham.name == "San pham 0001");
    kiemTra("Tim ma vach khong ton tai: nullptr", cay.timSanPham("9999") == nullptr);
    kiemTra("layBac() = 3", cay.layBac() == 3);
}

// ---------- Phần 2: sản phẩm kèm hàng đợi lô, ngừng kinh doanh ----------
void testSanPhamVaLo() {
    cout << "\n--- Phan 2: san pham kem hang doi lo (bac 3) ---" << endl;
    BTree cay(3);
    cay.themSanPham(taoSanPham("893001"));

    // Nhập hàng: tìm sản phẩm rồi thêm lô vào hàng đợi của nó
    MucSanPham* muc = cay.timSanPham("893001");
    muc->cacLo.themVaoCuoi(taoLo("LO001", "893001", 10));
    muc->cacLo.themVaoCuoi(taoLo("LO002", "893001", 20));
    kiemTra("Hang doi lo cua san pham: ton kho = 30", cay.timSanPham("893001")->cacLo.tongSoLuongTon() == 30);

    // Thêm nhiều sản phẩm khác gây nhiều lần tách nút
    for (int i = 1; i <= 200; i++) cay.themSanPham(taoSanPham(ma(i, 6)));
    kiemTra("Sau nhieu lan tach nut: san pham van tim thay", cay.timSanPham("893001") != nullptr);
    kiemTra("Sau nhieu lan tach nut: hang doi lo con nguyen (tong 30)", cay.timSanPham("893001")->cacLo.tongSoLuongTon() == 30);
    kiemTra("Sau nhieu lan tach nut: lo dau van la LO001", cay.timSanPham("893001")->cacLo.xemLoDau()->batchID == "LO001");

    // Ngừng kinh doanh: chỉ đổi trạng thái, KHÔNG xóa khỏi cây (theo bản chốt)
    int truoc = cay.demSoSanPham();
    cay.timSanPham("893001")->sanPham.isActive = false;
    kiemTra("Ngung kinh doanh: van con trong cay", cay.timSanPham("893001") != nullptr);
    kiemTra("Ngung kinh doanh: isActive = false", !cay.timSanPham("893001")->sanPham.isActive);
    kiemTra("Ngung kinh doanh: so san pham khong doi", cay.demSoSanPham() == truoc);
    kiemTra("Ngung kinh doanh: van xuat duoc phan ton con lai", cay.timSanPham("893001")->cacLo.tongSoLuongTon() == 30);
}

// ---------- Phần 3: minh họa tách nút và gộp nút (bài tập slide: bậc 3) ----------
void testTachGop() {
    cout << "\n--- Phan 3: minh hoa TACH va GOP nut (bac 3) ---" << endl;
    BTree cay(3);
    int khoa[9] = {15, 5, 25, 10, 30, 35, 20, 40, 45};   // dãy ở bài tập slide Chương 5
    for (int i = 0; i < 9; i++) {
        cay.themSanPham(taoSanPham(ma(khoa[i], 2)));
        cout << "Sau khi them " << khoa[i] << ":" << endl;
        cay.inCay();
    }
    kiemTra("Them 9 khoa: du 9 san pham, thu tu tang dan", tangDan(cay, 9));
    cout << "Duyet (tang dan): ";
    cay.inCacMaVach();

    cout << "\nBat dau xoa de thay MUON khoa va GOP nut:" << endl;
    int xoa[5] = {45, 40, 5, 10, 25};
    int con = 9;
    for (int i = 0; i < 5; i++) {
        bool ok = cay.xoaSanPham(ma(xoa[i], 2));
        con--;
        cout << "Sau khi xoa " << xoa[i] << ":" << endl;
        cay.inCay();
        kiemTra("Xoa " + to_string(xoa[i]) + ": thanh cong va cay van hop le", ok && tangDan(cay, con));
    }
    kiemTra("Xoa ma vach khong ton tai: false", !cay.xoaSanPham("99"));
}

// ---------- Phần 4: nhiều khóa ngẫu nhiên, ba bậc 3, 5, 10 ----------
void testNhieuKhoa(int bac) {
    cout << "\n--- Phan 4: 5000 khoa ngau nhien, bac " << bac << " ---" << endl;
    const int N = 5000;
    int* hoanVi = new int[N];
    for (int i = 0; i < N; i++) hoanVi[i] = i;
    for (int i = N - 1; i > 0; i--) {                    // xáo trộn Fisher-Yates
        int j = ngauNhien() % (i + 1);
        int tam = hoanVi[i]; hoanVi[i] = hoanVi[j]; hoanVi[j] = tam;
    }

    BTree cay(bac);
    bool themDung = true;
    for (int i = 0; i < N; i++)
        if (!cay.themSanPham(taoSanPham(ma(hoanVi[i], 6)))) themDung = false;
    kiemTra("Them 5000 san pham: tat ca thanh cong", themDung && cay.demSoSanPham() == N);
    kiemTra("Duyet dung thu tu tang dan", tangDan(cay, N));

    bool timDung = true;
    for (int i = 0; i < N; i++)
        if (cay.timSanPham(ma(i, 6)) == nullptr) timDung = false;
    kiemTra("Tim lai du 5000 san pham", timDung);

    int xoaThanhCong = 0;                                // xóa các khóa chẵn
    for (int i = 0; i < N; i += 2)
        if (cay.xoaSanPham(ma(i, 6))) xoaThanhCong++;
    kiemTra("Xoa 2500 khoa chan: tat ca thanh cong", xoaThanhCong == N / 2);
    kiemTra("Con lai 2500 khoa, thu tu tang dan", tangDan(cay, N / 2));

    bool conDung = true;
    for (int i = 0; i < N; i++) {
        bool coTrongCay = (cay.timSanPham(ma(i, 6)) != nullptr);
        if (coTrongCay != (i % 2 == 1)) conDung = false; // chỉ khóa lẻ còn lại
    }
    kiemTra("Chi con khoa le; khoa chan da bi xoa", conDung);

    for (int i = 1; i < N; i += 2) cay.xoaSanPham(ma(i, 6));
    kiemTra("Xoa het: cay rong", cay.demSoSanPham() == 0 && cay.timSanPham(ma(1, 6)) == nullptr);
    delete[] hoanVi;
}

// ---------- Phần 5: dựng lại cây khi đổi bậc (bản chốt), giữ nguyên hàng đợi lô ----------
void testDungLaiCay() {
    cout << "\n--- Phan 5: dung lai cay khi doi bac 3 -> 10 ---" << endl;
    BTree cayCu(3);
    for (int i = 1; i <= 500; i++) {
        string maVach = ma(i, 6);
        cayCu.themSanPham(taoSanPham(maVach));
        cayCu.timSanPham(maVach)->cacLo.themVaoCuoi(taoLo("LO" + maVach, maVach, i % 7 + 1));
    }

    int n = cayCu.demSoSanPham();
    MucSanPham** mang = new MucSanPham*[n];
    int lay = cayCu.layTatCaSanPham(mang, n);

    BTree cayMoi(10);                                    // bậc mới
    bool themDung = true;
    for (int i = 0; i < lay; i++)
        if (!cayMoi.themMucSanPham(*mang[i])) themDung = false;
    delete[] mang;

    kiemTra("Cay moi bac 10 co du 500 san pham", themDung && cayMoi.demSoSanPham() == 500 && cayMoi.layBac() == 10);
    kiemTra("Cay moi: thu tu tang dan", tangDan(cayMoi, 500));

    bool loDung = true;
    for (int i = 1; i <= 500; i++) {
        MucSanPham* muc = cayMoi.timSanPham(ma(i, 6));
        if (muc == nullptr || muc->cacLo.tongSoLuongTon() != i % 7 + 1) loDung = false;
    }
    kiemTra("Cay moi: hang doi lo cua moi san pham con nguyen", loDung);

    // Sao chép sâu: sửa cây cũ không ảnh hưởng cây mới
    cayCu.timSanPham(ma(1, 6))->cacLo.xoaTatCa();
    kiemTra("Doc lap voi cay cu: xoa lo o cay cu, cay moi van con", cayMoi.timSanPham(ma(1, 6))->cacLo.demSoLo() == 1);
}

// ---------- Phần 6: thực nghiệm số nút truy xuất, bậc 3, 5, 10 trên 100.000 sản phẩm ----------
void thucNghiem() {
    cout << "\n--- Phan 6: thuc nghiem so nut truy xuat (N = 100000) ---" << endl;
    cout << "Cung bo du lieu, cung tap truy van cho moi bac. Dem so NUT duoc vao." << endl;
    const int N = 100000;
    const int SO_TRUY_VAN = 10000;
    int bacThu[3] = {3, 5, 10};

    cout << "Bac | N      | TB nut (tim thay) | Max nut (tim thay) | TB nut (khong thay)" << endl;
    for (int b = 0; b < 3; b++) {
        hat = 2026;                                      // đặt lại seed: cùng dữ liệu cho cả 3 bậc
        int* hoanVi = new int[N];
        for (int i = 0; i < N; i++) hoanVi[i] = i * 2;   // khóa chẵn: 0,2,4,...
        for (int i = N - 1; i > 0; i--) {
            int j = ngauNhien() % (i + 1);
            int tam = hoanVi[i]; hoanVi[i] = hoanVi[j]; hoanVi[j] = tam;
        }
        BTree cay(bacThu[b]);
        for (int i = 0; i < N; i++) cay.themSanPham(taoSanPham(ma(hoanVi[i], 7)));

        long long tong = 0, tongKhongThay = 0;
        int lonNhat = 0;
        for (int i = 0; i < SO_TRUY_VAN; i++) {
            int x = (ngauNhien() % N) * 2;               // khóa chẵn: CÓ trong cây
            int d = cay.demSoNutTruyCap(ma(x, 7));
            tong += d;
            if (d > lonNhat) lonNhat = d;
            int y = (ngauNhien() % N) * 2 + 1;           // khóa lẻ: KHÔNG có trong cây
            tongKhongThay += cay.demSoNutTruyCap(ma(y, 7));
        }
        double tb = (double)tong / SO_TRUY_VAN;
        double tbKhong = (double)tongKhongThay / SO_TRUY_VAN;
        cout << "  " << bacThu[b] << " | " << N << " | " << tb << "               | "
             << lonNhat << "                  | " << tbKhong << endl;
        delete[] hoanVi;
    }
    cout << "(Do thoi gian chay do nguoi lam Experiments thuc hien.)" << endl;
}

int main() {
    cout << "=== TEST B-TREE ===" << endl;
    testCoBan();
    testSanPhamVaLo();
    testTachGop();
    testNhieuKhoa(3);
    testNhieuKhoa(5);
    testNhieuKhoa(10);
    testDungLaiCay();
    cout << "\nKet qua kiem thu: " << soDat << " dat, " << soSai << " sai" << endl;
    thucNghiem();
    return soSai;
}
