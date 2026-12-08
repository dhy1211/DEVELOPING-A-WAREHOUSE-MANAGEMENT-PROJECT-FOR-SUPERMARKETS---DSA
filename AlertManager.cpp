#include "AlertManager.h"
#include "../Algorithms/QuickSort.h"

AlertManager::AlertManager(
    BTree& cayDuLieu,
    int nguong
) : cay(cayDuLieu),
    nguongTonThap(nguong < 0 ? 0 : nguong) {}

int AlertManager::layCanhBaoTonThap(
    MucSanPham** ketQua,
    int sucChua
) const {
    if (!ketQua || sucChua <= 0)
        return 0;

    int n = cay.demSoSanPham();
    if (n <= 0) return 0;

    MucSanPham** tatCa = new MucSanPham*[n];

    int tong = cay.layTatCaSanPham(tatCa, n);
    int dem = 0;

    for (int i = 0; i < tong && dem < sucChua; ++i) {
        if (tatCa[i] &&
            tatCa[i]->sanPham.isActive &&
            tatCa[i]->cacLo.tongSoLuongTon() < nguongTonThap) {
            ketQua[dem++] = tatCa[i];
        }
    }

    delete[] tatCa;
    return dem;
}

int AlertManager::layLoSapHetHan(
    const string& ngayHienTai,
    Batch** ketQua,
    int sucChua
) const {
    if (ngayHienTai.size() != 10 ||
        !ketQua ||
        sucChua <= 0) {
        return 0;
    }
    int n = cay.demSoSanPham();
    if (n <= 0) return 0;

    MucSanPham** tatCa = new MucSanPham*[n];

    int tongSP = cay.layTatCaSanPham(tatCa, n);

    string mocCuoi = ngayHienTai;

    int y = 0, m = 0, d = 0;

    if (ngayHienTai[4] != '-' ||
        ngayHienTai[7] != '-') {
        delete[] tatCa;
        return 0;
    }

    for (int i = 0; i < 4; ++i) {
        if (ngayHienTai[i] < '0' ||
            ngayHienTai[i] > '9') {
            delete[] tatCa;
            return 0;}

        y = y * 10 + ngayHienTai[i] - '0';}

    if (ngayHienTai[5] < '0' ||
        ngayHienTai[5] > '9' ||
        ngayHienTai[6] < '0' ||
        ngayHienTai[6] > '9' ||
        ngayHienTai[8] < '0' ||
        ngayHienTai[8] > '9' ||
        ngayHienTai[9] < '0' ||
        ngayHienTai[9] > '9') {
        delete[] tatCa;
        return 0;}

    m = (ngayHienTai[5] - '0') * 10
        + ngayHienTai[6] - '0';
    d = (ngayHienTai[8] - '0') * 10
        + ngayHienTai[9] - '0';
    const int soNgayThang[] = {
        0, 31, 28, 31, 30, 31,
        30, 31, 31, 30, 31, 30, 31
    };
    if (m < 1 || m > 12 ||
        d < 1 ||
        d > soNgayThang[m] +
        ((m == 2 &&
        ((y % 400 == 0) ||
        (y % 4 == 0 && y % 100 != 0))) ? 1 : 0)) {
        delete[] tatCa;
        return 0;}
    for (int buoc = 0; buoc < 7; ++buoc) {
        ++d;
        int gioiHan = soNgayThang[m] +
            ((m == 2 &&
            ((y % 400 == 0) ||
            (y % 4 == 0 && y % 100 != 0))) ? 1 : 0);
        if (d > gioiHan) {
            d = 1;
            ++m;
            if (m > 12) {
                m = 1;
                ++y;}}}
    char ngay[11];
    ngay[0] = char('0' + (y / 1000) % 10);
    ngay[1] = char('0' + (y / 100) % 10);
    ngay[2] = char('0' + (y / 10) % 10);
    ngay[3] = char('0' + y % 10);
    ngay[4] = '-';
    ngay[5] = char('0' + m / 10);
    ngay[6] = char('0' + m % 10);
    ngay[7] = '-';
    ngay[8] = char('0' + d / 10);
    ngay[9] = char('0' + d % 10);
    ngay[10] = '\0';
    mocCuoi = ngay;
    int tongLo = 0;
    for (int i = 0; i < tongSP; ++i) {
        if (tatCa[i])
            tongLo += tatCa[i]->cacLo.demSoLo();}
    Batch** tam = (tongLo > 0)
        ? new Batch*[tongLo]
        : nullptr;
    int demTam = 0;
    for (int i = 0; i < tongSP; ++i) {
        if (!tatCa[i]) continue;
        int soLo = tatCa[i]->cacLo.demSoLo();
        for (int j = 0; j < soLo; ++j) {
            Batch* lo = tatCa[i]->cacLo.layLoThu(j);
            if (lo &&
                lo->remainingQuantity > 0 &&
                lo->expiryDate >= ngayHienTai &&
                lo->expiryDate <= mocCuoi) {
                tam[demTam++] = lo;}}}
    if (demTam > 1)
        QuickSort(tam, 0, demTam - 1);
    int lay = demTam < sucChua ? demTam : sucChua;
    for (int i = 0; i < lay; ++i)
        ketQua[i] = tam[i];
    delete[] tam;
    delete[] tatCa;
    return lay;
}

int AlertManager::layLoDaHetHan(
    const string& ngayHienTai,
    Batch** ketQua,
    int sucChua
) const {
    if (ngayHienTai.size() != 10 ||
        !ketQua ||
        sucChua <= 0) {
        return 0;
    }

    int n = cay.demSoSanPham();
    if (n <= 0) return 0;

    MucSanPham** tatCa = new MucSanPham*[n];

    int tongSP = cay.layTatCaSanPham(tatCa, n);
    int dem = 0;

    for (int i = 0; i < tongSP && dem < sucChua; ++i) {
        if (!tatCa[i]) continue;

        int soLo = tatCa[i]->cacLo.demSoLo();

        for (int j = 0; j < soLo && dem < sucChua; ++j) {
            Batch* lo = tatCa[i]->cacLo.layLoThu(j);

            if (lo &&
                lo->remainingQuantity > 0 &&
                lo->expiryDate < ngayHienTai) {
                ketQua[dem++] = lo;
            }
        }
    }

    delete[] tatCa;
    return dem;
}