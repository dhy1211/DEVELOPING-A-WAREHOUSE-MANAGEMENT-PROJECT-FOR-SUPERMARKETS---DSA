#pragma once

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QHeaderView>
#include <QLabel>

#include "../Services/ReportManager.h"

class ReportWidget : public QWidget {
private:
    ReportManager& manager;

    QTableWidget* bangDanhMuc;
    QTableWidget* bangTop10;

    QSpinBox* thang;
    QSpinBox* nam;

    void hienThiGiaTriTonKho() {
        int sucChua = 1000;

        CategoryValue* ds =
            new CategoryValue[sucChua];

        int dem =
            manager.thongKeGiaTriTonTheoDanhMuc(
                ds, sucChua
            );

        bangDanhMuc->setRowCount(0);

        for (int i = 0; i < dem; ++i) {
            int row = bangDanhMuc->rowCount();
            bangDanhMuc->insertRow(row);

            bangDanhMuc->setItem(row, 0,
                new QTableWidgetItem(
                    QString::fromStdString(ds[i].category)));

            bangDanhMuc->setItem(row, 1,
                new QTableWidgetItem(
                    QString::number(ds[i].totalValue, 'f', 0)));
        }

        delete[] ds;

        bangDanhMuc->resizeColumnsToContents();
    }

    void hienThiTop10() {
        TopSellingProduct ds[10];

        int dem = manager.top10BanChay(
            thang->value(),
            nam->value(),
            ds
        );

        bangTop10->setRowCount(0);

        for (int i = 0; i < dem; ++i) {
            int row = bangTop10->rowCount();
            bangTop10->insertRow(row);

            bangTop10->setItem(row, 0,
                new QTableWidgetItem(
                    QString::number(i + 1)));

            bangTop10->setItem(row, 1,
                new QTableWidgetItem(
                    QString::fromStdString(ds[i].barcode)));

            bangTop10->setItem(row, 2,
                new QTableWidgetItem(
                    QString::fromStdString(ds[i].name)));

            bangTop10->setItem(row, 3,
                new QTableWidgetItem(
                    QString::number(ds[i].totalExported)));
        }

        bangTop10->resizeColumnsToContents();
    }

public:
    explicit ReportWidget(
        ReportManager& reportManager,
        QWidget* parent = nullptr
    ) : QWidget(parent), manager(reportManager) {

        bangDanhMuc = new QTableWidget(0, 2);
        bangDanhMuc->setHorizontalHeaderLabels({
            "Danh muc", "Gia tri ton kho"
        });

        bangTop10 = new QTableWidget(0, 4);
        bangTop10->setHorizontalHeaderLabels({
            "Hang", "Ma vach", "San pham", "So luong da ban"
        });

        thang = new QSpinBox;
        thang->setRange(1, 12);
        thang->setValue(QDate::currentDate().month());

        nam = new QSpinBox;
        nam->setRange(2000, 2100);
        nam->setValue(QDate::currentDate().year());

        QPushButton* xemTop10 =
            new QPushButton("Thong ke Top 10");

        QPushButton* xemTonKho =
            new QPushButton("Thong ke ton kho");

        QHBoxLayout* chonThoiGian = new QHBoxLayout;

        chonThoiGian->addWidget(new QLabel("Thang:"));
        chonThoiGian->addWidget(thang);
        chonThoiGian->addWidget(new QLabel("Nam:"));
        chonThoiGian->addWidget(nam);
        chonThoiGian->addWidget(xemTop10);

        QVBoxLayout* layout = new QVBoxLayout(this);

        layout->addWidget(new QLabel("GIA TRI TON KHO THEO DANH MUC"));
        layout->addWidget(bangDanhMuc);
        layout->addWidget(xemTonKho);

        layout->addWidget(new QLabel("TOP 10 SAN PHAM BAN CHAY"));
        layout->addLayout(chonThoiGian);
        layout->addWidget(bangTop10);

        connect(
            xemTonKho,
            &QPushButton::clicked,
            this,
            [this]() { hienThiGiaTriTonKho(); }
        );

        connect(
            xemTop10,
            &QPushButton::clicked,
            this,
            [this]() { hienThiTop10(); }
        );

        hienThiGiaTriTonKho();
        hienThiTop10();
    }
};