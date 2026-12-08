// Kiểm thử BatchQueue (hàng đợi các lô)
// Biên dịch từ thư mục gốc SupermarketWarehouse:
//   g++ -std=c++17 -Wall tests/test_queue.cpp DataStructures/BatchQueue.cpp -o test_queue.exe
#include <iostream>
#include <string>
#include "../DataStructures/BatchQueue.h"
using namespace std;

int soDat = 0, soSai = 0;                       // đếm số ca đúng / sai

// In kết quả một ca kiểm thử
void kiemTra(const string& ten, bool dung) {
    if (dung) { soDat++; cout << "  [PASS] " << ten << endl; }
    else      { soSai++; cout << "  [FAIL] " << ten << endl; }
}

// Tạo nhanh một lô (Batch là struct của Bảo, gán các trường theo thứ tự khai báo)
Batch taoLo(const string& maLo, int soLuong) {
    Batch lo = { maLo, "893001", soLuong, "2026-11-01", "2026-12-01" };
    return lo;
}

int main() {
    cout << "=== TEST BATCHQUEUE ===" << endl;
    Batch lo;

    // Ca 1: hàng đợi rỗng
    BatchQueue hang;
    kiemTra("Rong: laRong() = true", hang.laRong());
    kiemTra("Rong: layLoDauRa() = false", !hang.layLoDauRa(lo));
    kiemTra("Rong: xemLoDau() = nullptr", hang.xemLoDau() == nullptr);
    kiemTra("Rong: tong so luong = 0", hang.tongSoLuongTon() == 0);
    kiemTra("Rong: demSoLo() = 0", hang.demSoLo() == 0);

    // Ca 2: thêm lô đầu tiên
    hang.themVaoCuoi(taoLo("LO001", 10));
    kiemTra("Them lo dau: khong con rong", !hang.laRong());
    kiemTra("Them lo dau: lo dau la LO001", hang.xemLoDau()->batchID == "LO001");

    // Ca 3: thêm lô thứ hai, thứ ba -> nằm ở cuối
    hang.themVaoCuoi(taoLo("LO002", 20));
    hang.themVaoCuoi(taoLo("LO003", 15));
    kiemTra("Them 3 lo: lo dau van la LO001", hang.xemLoDau()->batchID == "LO001");
    kiemTra("Tong so luong = 45", hang.tongSoLuongTon() == 45);
    kiemTra("demSoLo() = 3", hang.demSoLo() == 3);
    kiemTra("layLoThu(2) la LO003 (lo cuoi)", hang.layLoThu(2)->batchID == "LO003");
    kiemTra("layLoThu(3) = nullptr (ngoai khoang)", hang.layLoThu(3) == nullptr);
    kiemTra("layLoThu(-1) = nullptr", hang.layLoThu(-1) == nullptr);

    // Ca 4: sao chép sâu - lấy ở bản gốc không ảnh hưởng bản sao
    BatchQueue banSao = hang;
    hang.layLoDauRa(lo);
    kiemTra("Lay lo dau: dung LO001 (cu nhat)", lo.batchID == "LO001");
    kiemTra("Sau khi lay: lo dau la LO002", hang.xemLoDau()->batchID == "LO002");
    kiemTra("Ban sao khong bi anh huong (tong 45)", banSao.tongSoLuongTon() == 45);
    kiemTra("Ban sao van co lo dau LO001", banSao.xemLoDau()->batchID == "LO001");

    // Ca 5: xuất một phần -> lô vẫn còn trong hàng đợi
    hang.xemLoDau()->remainingQuantity -= 6;    // LO002: 20 -> 14
    kiemTra("Xuat mot phan: LO002 con 14", hang.xemLoDau()->remainingQuantity == 14);
    kiemTra("Xuat mot phan: LO002 van o dau hang doi", hang.xemLoDau()->batchID == "LO002");
    kiemTra("Tong con 14 + 15 = 29", hang.tongSoLuongTon() == 29);

    // Ca 6: xuất hết lô -> loại khỏi hàng đợi (đúng FIFO)
    hang.xemLoDau()->remainingQuantity = 0;
    hang.layLoDauRa(lo);
    kiemTra("Loai LO002: lo dau la LO003", hang.xemLoDau()->batchID == "LO003");

    // Ca 7: còn một nút rồi lấy ra -> dau và cuoi về rỗng
    hang.layLoDauRa(lo);
    kiemTra("Lay LO003 (nut cuoi): hang doi rong", hang.laRong());
    kiemTra("Rong lai: xemLoDau() = nullptr", hang.xemLoDau() == nullptr);

    // Ca 8: thêm lại sau khi vừa rỗng (kiểm tra cuoi đã reset đúng)
    hang.themVaoCuoi(taoLo("LO009", 5));
    hang.themVaoCuoi(taoLo("LO010", 7));
    kiemTra("Them lai sau khi rong: lo dau la LO009", hang.xemLoDau()->batchID == "LO009");
    kiemTra("Them lai sau khi rong: tong = 12", hang.tongSoLuongTon() == 12);

    // Ca 9: lấy qua nhiều lô đúng thứ tự FIFO
    hang.layLoDauRa(lo);
    string thuTu = lo.batchID;
    hang.layLoDauRa(lo);
    thuTu += lo.batchID;
    kiemTra("Thu tu FIFO: LO009 roi LO010", thuTu == "LO009LO010");

    // Ca 10: toán tử gán và tự gán
    BatchQueue khac;
    khac = banSao;
    khac = khac;
    kiemTra("Gan khac = banSao: tong 45", khac.tongSoLuongTon() == 45);
    kiemTra("Tu gan khac = khac: khong mat du lieu", khac.tongSoLuongTon() == 45);

    // Ca 11: xoaTatCa
    khac.xoaTatCa();
    kiemTra("xoaTatCa(): rong", khac.laRong());
    kiemTra("Sau xoaTatCa: demSoLo() = 0", khac.demSoLo() == 0);

    cout << "Ket qua: " << soDat << " dat, " << soSai << " sai" << endl;
    return soSai;
}
