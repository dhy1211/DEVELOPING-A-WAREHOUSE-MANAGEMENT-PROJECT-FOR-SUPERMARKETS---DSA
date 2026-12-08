#pragma once

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QDate>
#include <QLabel>

#include "../Services/AlertManager.h"

class AlertWidget : public QWidget {
private:
    AlertManager& manager;

    QTableWidget* bangTonThap;
    QTableWidget* bangSapHetHan;
    QTableWidget* bangDaHetHan;

    void lamMoi() {
        string homNay =
            QDate::currentDate()
                .toString("yyyy-MM-dd")
                .toStdString();

        // --------------------------
        // Cảnh báo tồn kho thấp
        // --------------------------

        MucSanPham** dsSP =
            new MucSanPham*[100000];

        int demSP =
            manager.layCanhBaoTonThap(dsSP, 100000);

        bangTonThap->setRowCount(0);

        for (int i = 0; i < demSP; ++i) {
            if (!dsSP[i]) continue;

            int row = bangTonThap->rowCount();
            bangTonThap->insertRow(row);

            bangTonThap->setItem(row, 0,
                new QTableWidgetItem(
                    QString::fromStdString(
                        dsSP[i]->sanPham.barcode)));

            bangTonThap->setItem(row, 1,
                new QTableWidgetItem(
                    QString::fromStdString(
                        dsSP[i]->sanPham.name)));

            bangTonThap->setItem(row, 2,
                new QTableWidgetItem(
                    QString::number(
                        dsSP[i]->cacLo.tongSoLuongTon())));
        }

        delete[] dsSP;

        // --------------------------
        // Lô sắp hết hạn
        // --------------------------

        Batch** dsSapHetHan =
            new Batch*[100000];

        int demSapHetHan =
            manager.layLoSapHetHan(
                homNay, dsSapHetHan, 100000
            );

        bangSapHetHan->setRowCount(0);

        for (int i = 0; i < demSapHetHan; ++i) {
            Batch* lo = dsSapHetHan[i];

            int row = bangSapHetHan->rowCount();
            bangSapHetHan->insertRow(row);

            bangSapHetHan->setItem(row, 0,
                new QTableWidgetItem(
                    QString::fromStdString(lo->batchID)));

            bangSapHetHan->setItem(row, 1,
                new QTableWidgetItem(
                    QString::fromStdString(lo->barcode)));

            bangSapHetHan->setItem(row, 2,
                new QTableWidgetItem(
                    QString::number(lo->remainingQuantity)));

            bangSapHetHan->setItem(row, 3,
                new QTableWidgetItem(
                    QString::fromStdString(lo->expiryDate)));
        }

        delete[] dsSapHetHan;

        // --------------------------
        // Lô đã hết hạn
        // --------------------------

        Batch** dsDaHetHan =
            new Batch*[100000];

        int demDaHetHan =
            manager.layLoDaHetHan(
                homNay, dsDaHetHan, 100000
            );

        bangDaHetHan->setRowCount(0);

        for (int i = 0; i < demDaHetHan; ++i) {
            Batch* lo = dsDaHetHan[i];

            int row = bangDaHetHan->rowCount();
            bangDaHetHan->insertRow(row);

            bangDaHetHan->setItem(row, 0,
                new QTableWidgetItem(
                    QString::fromStdString(lo->batchID)));

            bangDaHetHan->setItem(row, 1,
                new QTableWidgetItem(
                    QString::fromStdString(lo->barcode)));

            bangDaHetHan->setItem(row, 2,
                new QTableWidgetItem(
                    QString::number(lo->remainingQuantity)));

            bangDaHetHan->setItem(row, 3,
                new QTableWidgetItem(
                    QString::fromStdString(lo->expiryDate)));
        }

        delete[] dsDaHetHan;

        bangTonThap->resizeColumnsToContents();
        bangSapHetHan->resizeColumnsToContents();
        bangDaHetHan->resizeColumnsToContents();
    }

public:
    explicit AlertWidget(
        AlertManager& alertManager,
        QWidget* parent = nullptr
    ) : QWidget(parent), manager(alertManager) {

        bangTonThap = new QTableWidget(0, 3);
        bangTonThap->setHorizontalHeaderLabels({
            "Ma vach", "Ten san pham", "Ton kho"
        });

        bangSapHetHan = new QTableWidget(0, 4);
        bangSapHetHan->setHorizontalHeaderLabels({
            "Ma lo", "Ma vach", "So luong", "Ngay het han"
        });

        bangDaHetHan = new QTableWidget(0, 4);
        bangDaHetHan->setHorizontalHeaderLabels({
            "Ma lo", "Ma vach", "So luong", "Ngay het han"
        });

        QPushButton* lamMoiBang =
            new QPushButton("Cap nhat canh bao");

        QVBoxLayout* layout = new QVBoxLayout(this);

        layout->addWidget(new QLabel("CANH BAO TON KHO THAP"));
        layout->addWidget(bangTonThap);

        layout->addWidget(new QLabel("LO SAP HET HAN"));
        layout->addWidget(bangSapHetHan);

        layout->addWidget(new QLabel("LO DA HET HAN"));
        layout->addWidget(bangDaHetHan);

        layout->addWidget(lamMoiBang);

        connect(
            lamMoiBang,
            &QPushButton::clicked,
            this,
            [this]() { lamMoi(); }
        );

        lamMoi();
    }
};