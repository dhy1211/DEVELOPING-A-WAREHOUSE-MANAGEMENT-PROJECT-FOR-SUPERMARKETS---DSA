#pragma once

#include <QWidget>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QTableWidget>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>

#include "../Services/InventoryManager.h"

class ProductWidget : public QWidget {
private:
    InventoryManager& manager;

    QLineEdit* maVach;
    QLineEdit* ten;
    QLineEdit* danhMuc;
    QLineEdit* timKiem;

    QDoubleSpinBox* donGia;

    QTableWidget* bang;

    void lamMoiBang() {
        int n = 100000;
        MucSanPham** ds = new MucSanPham*[n];

        int dem = manager.layTatCa(ds, n);

        bang->setRowCount(0);

        for (int i = 0; i < dem; ++i) {
            if (!ds[i]) continue;

            const Product& sp = ds[i]->sanPham;

            int row = bang->rowCount();
            bang->insertRow(row);

            bang->setItem(row, 0,
                new QTableWidgetItem(
                    QString::fromStdString(sp.barcode)));

            bang->setItem(row, 1,
                new QTableWidgetItem(
                    QString::fromStdString(sp.name)));

            bang->setItem(row, 2,
                new QTableWidgetItem(
                    QString::fromStdString(sp.category)));

            bang->setItem(row, 3,
                new QTableWidgetItem(
                    QString::number(sp.unitPrice, 'f', 0)));

            bang->setItem(row, 4,
                new QTableWidgetItem(
                    sp.isActive ? "Dang kinh doanh" : "Ngung kinh doanh"));

            bang->setItem(row, 5,
                new QTableWidgetItem(
                    QString::number(ds[i]->cacLo.tongSoLuongTon())));
            
            bang->setItem(row, 6,
                new QTableWidgetItem(layHanGanNhat(ds[i])));
        }

        delete[] ds;
        bang->resizeColumnsToContents();
    }

    QString layHanGanNhat(MucSanPham* muc) const {
    if (!muc) return "—";

    std::string hanGanNhat;

    for (int i = 0; i < muc->cacLo.demSoLo(); ++i) {
        Batch* lo = muc->cacLo.layLoThu(i);

        if (!lo || lo->remainingQuantity <= 0 || lo->expiryDate.empty())
            continue;

        if (hanGanNhat.empty() || lo->expiryDate < hanGanNhat)
            hanGanNhat = lo->expiryDate;
    }

    return hanGanNhat.empty()
        ? QStringLiteral("—")
        : QString::fromStdString(hanGanNhat);
}
public:
    explicit ProductWidget(
        InventoryManager& inventory,
        QWidget* parent = nullptr
    ) : QWidget(parent), manager(inventory) {

        maVach = new QLineEdit;
        ten = new QLineEdit;
        danhMuc = new QLineEdit;
        timKiem = new QLineEdit;

        donGia = new QDoubleSpinBox;
        donGia->setRange(0, 1000000000);
        donGia->setDecimals(0);

        QPushButton* them = new QPushButton("Them san pham");
        QPushButton* xoa = new QPushButton("Xoa san pham");
        QPushButton* ngung = new QPushButton("Ngung kinh doanh");
        QPushButton* mo = new QPushButton("Mo kinh doanh lai");
        QPushButton* tim = new QPushButton("Tim theo ma vach");
        QPushButton* hienTatCa = new QPushButton("Hien thi tat ca");

        bang = new QTableWidget(0, 7);
        bang->setHorizontalHeaderLabels({
            "Ma vach",
            "Ten",
            "Danh muc",
            "Don gia",
            "Trang thai",
            "Ton kho",
            "Han su dung"
        });

        bang->horizontalHeader()->setSectionResizeMode(
            QHeaderView::ResizeToContents
        );

        QFormLayout* form = new QFormLayout;

        form->addRow("Ma vach:", maVach);
        form->addRow("Ten san pham:", ten);
        form->addRow("Danh muc:", danhMuc);
        form->addRow("Don gia:", donGia);

        QHBoxLayout* nut = new QHBoxLayout;
        nut->addWidget(them);
        nut->addWidget(xoa);
        nut->addWidget(ngung);
        nut->addWidget(mo);
        nut->addWidget(hienTatCa);

        QHBoxLayout* timLayout = new QHBoxLayout;
        timLayout->addWidget(timKiem);
        timLayout->addWidget(tim);

        QVBoxLayout* layout = new QVBoxLayout(this);

        layout->addLayout(form);
        layout->addLayout(nut);
        layout->addLayout(timLayout);
        layout->addWidget(bang);

        connect(them, &QPushButton::clicked, this, [this]() {
            Product sp{
                maVach->text().trimmed().toStdString(),
                ten->text().trimmed().toStdString(),
                danhMuc->text().trimmed().toStdString(),
                donGia->value(),
                true
            };

            if (manager.themSanPham(sp)) {
                QMessageBox::information(
                    this, "Thong bao", "Them san pham thanh cong."
                );

                lamMoiBang();
            } else {
                QMessageBox::warning(
                    this, "Loi",
                    "Du lieu khong hop le hoac ma vach da ton tai."
                );
            }
        });
        connect(xoa, &QPushButton::clicked, this, [this]() {
    QString ma = maVach->text().trimmed();
    if (ma.isEmpty()) {
        QMessageBox::warning(
            this, "Thieu ma vach",
            "Hay nhap ma vach san pham can xoa."
        );
        return;
    }
    MucSanPham* muc =
        manager.timTheoMaVach(ma.toStdString());
    if (muc == nullptr) {
        QMessageBox::warning(
            this, "Loi",
            "Khong tim thay san pham can xoa."
        );
        return;
    }
    QString noiDung =
        "Ban co chac muon xoa san pham: " +
        QString::fromStdString(muc->sanPham.name) +
        "?\nThao tac nay se xoa ca cac lo hang va ton kho.";
    if (QMessageBox::question(
            this,
            "Xac nhan xoa",
            noiDung,
            QMessageBox::Yes | QMessageBox::No,
            QMessageBox::No
        ) != QMessageBox::Yes) {
        return;
    }
    if (manager.xoaSanPham(ma.toStdString())) {
        QMessageBox::information(
            this, "Thong bao",
            "Da xoa san pham thanh cong."
        );
        maVach->clear();
        ten->clear();
        danhMuc->clear();
        donGia->setValue(0);
        lamMoiBang();
    }
    else {
        QMessageBox::warning(
            this, "Loi",
            "Xoa san pham that bai."
        );
    }
});

        connect(ngung, &QPushButton::clicked, this, [this]() {
            QString ma = timKiem->text().trimmed();

            if (manager.ngungKinhDoanh(ma.toStdString())) {
                QMessageBox::information(
                    this, "Thong bao",
                    "Da ngung kinh doanh san pham."
                );

                lamMoiBang();
            } else {
                QMessageBox::warning(
                    this, "Loi",
                    "Khong tim thay san pham hoac san pham da ngung."
                );
            }
        });
        connect(mo, &QPushButton::clicked, this, [this]() {
            QString ma = timKiem->text().trimmed();
            if (manager.moKinhDoanh(ma.toStdString())) {
                QMessageBox::information(
                        this, "Thong bao","Da mo kinh doanh lai san pham.");
                lamMoiBang();}
            else {
                QMessageBox::warning(
                    this, "Loi","Khong tim thay san pham hoac san pham dang kinh doanh.");
                }
        });
        connect(tim, &QPushButton::clicked, this, [this]() {
            MucSanPham* muc =
                manager.timTheoMaVach(
                    timKiem->text().trimmed().toStdString()
                );

            bang->setRowCount(0);

            if (!muc) {
                QMessageBox::information(
                    this, "Ket qua", "Khong tim thay san pham."
                );
                return;
            }

            const Product& sp = muc->sanPham;

            bang->insertRow(0);

            bang->setItem(0, 0,
                new QTableWidgetItem(QString::fromStdString(sp.barcode)));

            bang->setItem(0, 1,
                new QTableWidgetItem(QString::fromStdString(sp.name)));

            bang->setItem(0, 2,
                new QTableWidgetItem(QString::fromStdString(sp.category)));

            bang->setItem(0, 3,
                new QTableWidgetItem(QString::number(sp.unitPrice)));

            bang->setItem(0, 4,
                new QTableWidgetItem(
                    sp.isActive ? "Dang kinh doanh" : "Ngung kinh doanh"));

            bang->setItem(0, 5,
                new QTableWidgetItem(
                    QString::number(muc->cacLo.tongSoLuongTon())));
            bang->setItem(0, 6,
                new QTableWidgetItem(layHanGanNhat(muc)));
        });

        connect(hienTatCa, &QPushButton::clicked,
                this, [this]() {
            lamMoiBang();
        });

        lamMoiBang();
    }
};