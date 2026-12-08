#include "ExperimentManager.h"
#include "../DataStructures/BTree.h"
#include "../Models/Product.h"

#include <chrono>
#include <string>
#include <iomanip>
#include <sstream>

using namespace std;
using namespace chrono;

string ExperimentManager::taoMaVach(int chiSo) {
    stringstream ss;

    ss << "TN"
       << setw(8)
       << setfill('0')
       << chiSo;

    return ss.str();
}

int ExperimentManager::chayThucNghiem(
    int soSanPham,
    int soLanTimKiem,
    ExperimentResult ketQua[3]
) const {
    if (!ketQua ||
        soSanPham <= 0 ||
        soLanTimKiem <= 0 ||
        soLanTimKiem > soSanPham) {
        return 0;
    }

    const int cacBac[3] = {3, 5, 10};

    for (int lan = 0; lan < 3; ++lan) {
        int bac = cacBac[lan];

        BTree cay(bac);

        // --------------------------------
        // 1. Đo thời gian chèn dữ liệu
        // --------------------------------

        auto batDauChen = high_resolution_clock::now();

        for (int i = 1; i <= soSanPham; ++i) {
            Product sp;

            sp.barcode = taoMaVach(i);
            sp.name = "San pham thu nghiem";
            sp.category = "Thu nghiem";
            sp.unitPrice = 10000;
            sp.isActive = true;

            cay.themSanPham(sp);
        }

        auto ketThucChen = high_resolution_clock::now();

        double thoiGianChen =
            duration<double, milli>(
                ketThucChen - batDauChen
            ).count();

        // --------------------------------
        // 2. Đo thời gian tìm kiếm
        // --------------------------------

        long long tongNut = 0;

        auto batDauTim = high_resolution_clock::now();

        for (int i = 0; i < soLanTimKiem; ++i) {
            int chiSo = 1;

            if (soLanTimKiem > 1) {
                chiSo = 1 +
                    (long long)i * (soSanPham - 1) /
                    (soLanTimKiem - 1);
            }

            string maVach = taoMaVach(chiSo);

            tongNut += cay.demSoNutTruyCap(maVach);
        }

        auto ketThucTim = high_resolution_clock::now();

        double thoiGianTim =
            duration<double, milli>(
                ketThucTim - batDauTim
            ).count();

        // --------------------------------
        // 3. Lưu kết quả
        // --------------------------------

        ketQua[lan].bacBTree = bac;
        ketQua[lan].soSanPham = soSanPham;
        ketQua[lan].soLanTimKiem = soLanTimKiem;
        ketQua[lan].tongSoNutTruyCap = tongNut;
        ketQua[lan].thoiGianChenMs = thoiGianChen;
        ketQua[lan].thoiGianTimMs = thoiGianTim;

        ketQua[lan].trungBinhNutTruyCap =
            static_cast<double>(tongNut) /
            soLanTimKiem;
    }

    return 3;
}