#pragma once
#include <string>
struct ExperimentResult {
    int bacBTree;
    int soSanPham;
    int soLanTimKiem;
    long long tongSoNutTruyCap;
    double thoiGianChenMs;
    double thoiGianTimMs;
    double trungBinhNutTruyCap;
};

class ExperimentManager {
public:
    static const int SO_BAC_THU_NGHIEM = 3;
    static const int SO_SAN_PHAM_MAC_DINH = 100000;
    static const int SO_LAN_TIM_KIEM_MAC_DINH = 1000;

    int chayThucNghiem(
        int soSanPham,
        int soLanTimKiem,
        ExperimentResult ketQua[3]
    ) const;

private:
    static std::string taoMaVach(int chiSo);
};