#include "FileManager.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdlib>

using namespace std;

static string ghepDuongDan(
    const string& thuMuc,
    const string& tenFile
) {
    if (thuMuc.empty()) return tenFile;

    char cuoi = thuMuc[thuMuc.size() - 1];

    if (cuoi == '/' || cuoi == '\\')
        return thuMuc + tenFile;

    return thuMuc + "/" + tenFile;
}

static bool tachDong(
    const string& dong,
    string truong[],
    int soTruong
) {
    stringstream ss(dong);
    string giaTri;

    for (int i = 0; i < soTruong; ++i) {
        if (!getline(ss, giaTri, '|'))
            return false;

        truong[i] = giaTri;
    }

    // Không chấp nhận trường thừa.
    if (getline(ss, giaTri, '|'))
        return false;

    return true;
}

static bool laSoNguyen(
    const string& s,
    int& ketQua
) {
    if (s.empty()) return false;

    char* ketThuc = nullptr;
    long giaTri = strtol(s.c_str(), &ketThuc, 10);

    if (*ketThuc != '\0' ||
        giaTri < -2147483647L - 1 ||
        giaTri > 2147483647L) {
        return false;
    }

    ketQua = static_cast<int>(giaTri);
    return true;
}

static bool laSoThuc(
    const string& s,
    double& ketQua
) {
    if (s.empty()) return false;

    char* ketThuc = nullptr;
    ketQua = strtod(s.c_str(), &ketThuc);

    return *ketThuc == '\0' &&
           ketQua >= 0;
}

int FileManager::docBacCay(
    const string& duongDanSettings,
    int bacMacDinh
) {
    if (bacMacDinh != 3 &&
        bacMacDinh != 5 &&
        bacMacDinh != 10) {
        bacMacDinh = 5;
    }

    ifstream file(duongDanSettings);

    if (!file.is_open())
        return bacMacDinh;

    int bac = 0;
    file >> bac;

    if (bac != 3 && bac != 5 && bac != 10)
        return bacMacDinh;

    return bac;
}

bool FileManager::napDuLieu(
    BTree& cay,
    ReceiptStore& khoPhieu,
    const string& thuMucData
) {
    // --------------------------------
    // 1. Đọc sản phẩm
    // --------------------------------

    string duongDan =
        ghepDuongDan(thuMucData, "products.txt");

    ifstream fileSP(duongDan);

    if (!fileSP.is_open())
        return false;

    string dong;

    while (getline(fileSP, dong)) {
        if (dong.empty()) continue;

        string truong[5];

        if (!tachDong(dong, truong, 5))
            continue;

        double donGia;
        int trangThai;

        if (!laSoThuc(truong[3], donGia) ||
            !laSoNguyen(truong[4], trangThai) ||
            (trangThai != 0 && trangThai != 1)) {
            continue;
        }

        Product sp{
            truong[0],
            truong[1],
            truong[2],
            donGia,
            trangThai == 1
        };

        if (sp.barcode.empty() ||
            sp.name.empty() ||
            sp.category.empty()) {
            continue;
        }

        cay.themSanPham(sp);
    }

    fileSP.close();

    // --------------------------------
    // 2. Đọc các lô hàng
    // --------------------------------

    duongDan =
        ghepDuongDan(thuMucData, "batches.txt");

    ifstream fileLo(duongDan);

    if (!fileLo.is_open())
        return false;

    while (getline(fileLo, dong)) {
        if (dong.empty()) continue;

        string truong[5];

        if (!tachDong(dong, truong, 5))
            continue;

        int soLuong;

        if (!laSoNguyen(truong[2], soLuong) ||
            soLuong <= 0) {
            continue;
        }

        MucSanPham* muc =
            cay.timSanPham(truong[1]);

        if (muc == nullptr)
            continue;

        Batch lo{
            truong[0],
            truong[1],
            soLuong,
            truong[3],
            truong[4]
        };

        muc->cacLo.themVaoCuoi(lo);
    }

    fileLo.close();

    // --------------------------------
    // 3. Đọc phiếu nhập
    // --------------------------------

    duongDan =
        ghepDuongDan(thuMucData, "import_receipts.txt");

    ifstream fileNhap(duongDan);

    if (!fileNhap.is_open())
        return false;

    while (getline(fileNhap, dong)) {
        if (dong.empty()) continue;

        string truong[4];

        if (!tachDong(dong, truong, 4))
            continue;

        int soLuong;

        if (!laSoNguyen(truong[2], soLuong) ||
            soLuong <= 0) {
            continue;
        }

        ImportReceipt phieu{
            truong[0],
            truong[1],
            soLuong,
            truong[3]
        };

        khoPhieu.themPhieuNhap(phieu);
    }

    fileNhap.close();

    // --------------------------------
    // 4. Đọc phiếu xuất
    // --------------------------------

    duongDan =
        ghepDuongDan(thuMucData, "export_receipts.txt");

    ifstream fileXuat(duongDan);

    if (!fileXuat.is_open())
        return false;

    while (getline(fileXuat, dong)) {
        if (dong.empty()) continue;

        string truong[4];

        if (!tachDong(dong, truong, 4))
            continue;

        int soLuong;

        if (!laSoNguyen(truong[2], soLuong) ||
            soLuong <= 0) {
            continue;
        }

        ExportReceipt phieu{
            truong[0],
            truong[1],
            soLuong,
            truong[3]
        };

        khoPhieu.themPhieuXuat(phieu);
    }

    fileXuat.close();

    return true;
}

bool FileManager::ghiDuLieu(
    BTree& cay,
    const ReceiptStore& khoPhieu,
    const string& thuMucData
) {
    // --------------------------------
    // 1. Ghi settings
    // --------------------------------

    ofstream fileSettings(
        ghepDuongDan(thuMucData, "settings.txt")
    );

    if (!fileSettings.is_open())
        return false;

    fileSettings << cay.layBac() << '\n';
    fileSettings.close();

    // --------------------------------
    // 2. Ghi sản phẩm
    // --------------------------------

    ofstream fileSP(
        ghepDuongDan(thuMucData, "products.txt")
    );

    if (!fileSP.is_open())
        return false;

    int n = cay.demSoSanPham();

    MucSanPham** tatCa =
        (n > 0) ? new MucSanPham*[n] : nullptr;

    int tong = cay.layTatCaSanPham(tatCa, n);

    for (int i = 0; i < tong; ++i) {
        if (!tatCa[i]) continue;

        const Product& sp = tatCa[i]->sanPham;

        fileSP
            << sp.barcode << '|'
            << sp.name << '|'
            << sp.category << '|'
            << setprecision(15) << sp.unitPrice << '|'
            << (sp.isActive ? 1 : 0)
            << '\n';
    }

    fileSP.close();

    // --------------------------------
    // 3. Ghi các lô hàng
    // --------------------------------

    ofstream fileLo(
        ghepDuongDan(thuMucData, "batches.txt")
    );

    if (!fileLo.is_open()) {
        delete[] tatCa;
        return false;
    }

    for (int i = 0; i < tong; ++i) {
        if (!tatCa[i]) continue;

        BatchQueue& queue = tatCa[i]->cacLo;

        int soLo = queue.demSoLo();

        for (int j = 0; j < soLo; ++j) {
            Batch* lo = queue.layLoThu(j);

            if (!lo) continue;

            fileLo
                << lo->batchID << '|'
                << lo->barcode << '|'
                << lo->remainingQuantity << '|'
                << lo->importDate << '|'
                << lo->expiryDate
                << '\n';
        }
    }

    fileLo.close();

    delete[] tatCa;

    // --------------------------------
    // 4. Ghi phiếu nhập
    // --------------------------------

    ofstream fileNhap(
        ghepDuongDan(thuMucData, "import_receipts.txt")
    );

    if (!fileNhap.is_open())
        return false;

    for (int i = 0;
         i < khoPhieu.demPhieuNhap();
         ++i) {
        const ImportReceipt* p =
            khoPhieu.layPhieuNhap(i);

        if (!p) continue;

        fileNhap
            << p->receiptID << '|'
            << p->barcode << '|'
            << p->quantity << '|'
            << p->importDate
            << '\n';
    }

    fileNhap.close();

    // --------------------------------
    // 5. Ghi phiếu xuất
    // --------------------------------

    ofstream fileXuat(
        ghepDuongDan(thuMucData, "export_receipts.txt")
    );

    if (!fileXuat.is_open())
        return false;

    for (int i = 0;
         i < khoPhieu.demPhieuXuat();
         ++i) {
        const ExportReceipt* p =
            khoPhieu.layPhieuXuat(i);

        if (!p) continue;

        fileXuat
            << p->receiptID << '|'
            << p->barcode << '|'
            << p->quantity << '|'
            << p->exportDate
            << '\n';
    }

    fileXuat.close();

    return true;
}

bool FileManager::taoDuLieuMau(
    const string& thuMucData
) {
    const string duongDanSP =
        ghepDuongDan(thuMucData, "products.txt");

    ifstream kiemTra(duongDanSP);

    // Nếu đã có file sản phẩm thì không ghi đè dữ liệu.
    if (kiemTra.good())
        return true;

    kiemTra.close();

    ofstream settings(
        ghepDuongDan(thuMucData, "settings.txt")
    );

    ofstream products(duongDanSP);

    ofstream batches(
        ghepDuongDan(thuMucData, "batches.txt")
    );

    ofstream imports(
        ghepDuongDan(thuMucData, "import_receipts.txt")
    );

    ofstream exports(
        ghepDuongDan(thuMucData, "export_receipts.txt")
    );

    if (!settings || !products ||
        !batches || !imports || !exports) {
        return false;
    }

    settings << 5 << '\n';

    const char* tenSP[30] = {
        "Sua tuoi", "Banh mi", "Nuoc suoi",
        "Mi goi", "Duong", "Muoi",
        "Dau an", "Gao", "Ca phe",
        "Tra xanh", "Nuoc ngot", "Banh quy",
        "Keo", "Sua chua", "Pho mai",
        "Bot giat", "Nuoc rua chen", "Dau goi",
        "Kem danh rang", "Khan giay",
        "Trung ga", "Thit hop", "Ca hop",
        "Tuong ot", "Nuoc mam", "Hat nem",
        "Bim bim", "Socola", "Sua dac",
        "Nuoc trai cay"
    };

    const char* danhMuc[30] = {
        "Thuc pham", "Thuc pham", "Do uong",
        "Thuc pham", "Gia vi", "Gia vi",
        "Gia vi", "Thuc pham", "Do uong",
        "Do uong", "Do uong", "Thuc pham",
        "Thuc pham", "Thuc pham", "Thuc pham",
        "Gia dung", "Gia dung", "Cham soc ca nhan",
        "Cham soc ca nhan", "Gia dung",
        "Thuc pham", "Thuc pham", "Thuc pham",
        "Gia vi", "Gia vi", "Gia vi",
        "Thuc pham", "Thuc pham", "Thuc pham",
        "Do uong"
    };

    for (int i = 0; i < 30; ++i) {
        stringstream ma;
        ma << "SP" << setw(3) << setfill('0') << i + 1;

        double gia = 5000 + i * 1500;

        products
            << ma.str() << '|'
            << tenSP[i] << '|'
            << danhMuc[i] << '|'
            << gia << "|1\n";

        stringstream maLo;
        maLo << "L" << setw(3) << setfill('0') << i + 1;

        stringstream maPhieu;
        maPhieu << "PN" << setw(3) << setfill('0') << i + 1;

        batches
            << maLo.str() << '|'
            << ma.str() << '|'
            << 20 + i << '|'
            << "2026-11-20|"
            << "2026-12-20\n";

        imports
            << maPhieu.str() << '|'
            << ma.str() << '|'
            << 20 + i << '|'
            << "2026-11-20\n";
    }

    return true;
}