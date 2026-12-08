#include "ReportManager.h"

ReportManager::ReportManager(
    BTree& cayDuLieu,
    const ReceiptStore& khoLuuPhieu
) : cay(cayDuLieu),
    khoPhieu(khoLuuPhieu) {}

int ReportManager::thongKeGiaTriTonTheoDanhMuc(
    CategoryValue* ketQua,
    int sucChua
) const {
    if (!ketQua || sucChua <= 0)
        return 0;
    int n = cay.demSoSanPham();
    if (n <= 0) return 0;
    MucSanPham** tatCa = new MucSanPham*[n];
    int tong = cay.layTatCaSanPham(tatCa, n);
    int demDanhMuc = 0;
    for (int i = 0; i < tong; ++i) {
        MucSanPham* muc = tatCa[i];
        if (!muc) continue;
        int viTri = -1;
        for (int j = 0; j < demDanhMuc; ++j) {
            if (ketQua[j].category ==
                muc->sanPham.category) {
                viTri = j;
                break;
            }
        }
        double giaTri =
            muc->sanPham.unitPrice *
            muc->cacLo.tongSoLuongTon();

        if (viTri >= 0) {
            ketQua[viTri].totalValue += giaTri;
        }
        else if (demDanhMuc < sucChua) {
            ketQua[demDanhMuc].category =
                muc->sanPham.category;

            ketQua[demDanhMuc].totalValue = giaTri;
            ++demDanhMuc;
        }}
    delete[] tatCa;
    return demDanhMuc;
}

int ReportManager::top10BanChay(
    int thang,
    int nam,
    TopSellingProduct ketQua[10]
) const {
    if (!ketQua ||
        thang < 1 ||
        thang > 12 ||
        nam < 1) {
        return 0;
    }
    for (int i = 0; i < 10; ++i) {
        ketQua[i].barcode.clear();
        ketQua[i].name.clear();
        ketQua[i].totalExported = 0;
    }
    int n = cay.demSoSanPham();
    if (n <= 0) return 0;

    MucSanPham** tatCa = new MucSanPham*[n];

    int tongSP = cay.layTatCaSanPham(tatCa, n);

    TopSellingProduct* tatCaTop =
        new TopSellingProduct[tongSP];

    int dem = 0;

    for (int i = 0; i < tongSP; ++i) {
        if (!tatCa[i]) continue;

        int tongBan = 0;

        for (int j = 0;
             j < khoPhieu.demPhieuXuat();
             ++j) {
            const ExportReceipt* p =
                khoPhieu.layPhieuXuat(j);

            if (!p ||
                p->barcode != tatCa[i]->sanPham.barcode ||
                p->exportDate.size() < 7) {
                continue;
            }

            int thangPhieu =
                (p->exportDate[5] - '0') * 10
                + p->exportDate[6] - '0';

            int namPhieu = 0;

            for (int k = 0; k < 4; ++k) {
                if (p->exportDate[k] < '0' ||
                    p->exportDate[k] > '9') {
                    namPhieu = -1;
                    break;
                }

                namPhieu =
                    namPhieu * 10 +
                    p->exportDate[k] - '0';
            }

            if (thangPhieu == thang &&
                namPhieu == nam) {
                tongBan += p->quantity;
            }
        }
        if (tongBan > 0) {
            tatCaTop[dem].barcode =
                tatCa[i]->sanPham.barcode;

            tatCaTop[dem].name =
                tatCa[i]->sanPham.name;

            tatCaTop[dem].totalExported = tongBan;
            ++dem;
        }
    }
    int soLay = dem < 10 ? dem : 10;
    for (int i = 0; i < soLay; ++i) {
        int viTriMax = i;

        for (int j = i + 1; j < dem; ++j) {
            if (tatCaTop[j].totalExported >
                tatCaTop[viTriMax].totalExported) {
                viTriMax = j;
            }
        }
        if (viTriMax != i) {
            TopSellingProduct tam = tatCaTop[i];
            tatCaTop[i] = tatCaTop[viTriMax];
            tatCaTop[viTriMax] = tam;
        }
        ketQua[i] = tatCaTop[i];
    }
    delete[] tatCaTop;
    delete[] tatCa;
    return soLay;
}