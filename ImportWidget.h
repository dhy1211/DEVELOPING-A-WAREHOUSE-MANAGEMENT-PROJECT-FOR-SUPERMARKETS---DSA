#pragma once

#include <QWidget>
#include <QLineEdit>
#include <QSpinBox>
#include <QDateEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QMessageBox>

#include "../Services/ImportManager.h"

class ImportWidget : public QWidget {
private:
    ImportManager& manager;

    QLineEdit* maVach;
    QLineEdit* maLo;
    QLineEdit* maPhieu;

    QSpinBox* soLuong;

    QDateEdit* ngayNhap;
    QDateEdit* ngayHetHan;

public:
    explicit ImportWidget(
        ImportManager& importManager,
        QWidget* parent = nullptr
    ) : QWidget(parent), manager(importManager) {

        maVach = new QLineEdit;
        maLo = new QLineEdit;
        maPhieu = new QLineEdit;

        soLuong = new QSpinBox;
        soLuong->setRange(1, 100000000);

        ngayNhap = new QDateEdit(QDate::currentDate());
        ngayNhap->setCalendarPopup(true);
        ngayNhap->setDisplayFormat("yyyy-MM-dd");

        ngayHetHan = new QDateEdit(QDate::currentDate().addDays(30));
        ngayHetHan->setCalendarPopup(true);
        ngayHetHan->setDisplayFormat("yyyy-MM-dd");

        QPushButton* nhap = new QPushButton("Xac nhan nhap hang");

        QFormLayout* form = new QFormLayout;

        form->addRow("Ma vach:", maVach);
        form->addRow("Ma lo:", maLo);
        form->addRow("Ma phieu nhap:", maPhieu);
        form->addRow("So luong:", soLuong);
        form->addRow("Ngay nhap:", ngayNhap);
        form->addRow("Ngay het han:", ngayHetHan);

        QVBoxLayout* layout = new QVBoxLayout(this);

        layout->addLayout(form);
        layout->addWidget(nhap);
        layout->addStretch();

        connect(nhap, &QPushButton::clicked, this, [this]() {
            if (ngayHetHan->date() < ngayNhap->date()) {
                QMessageBox::warning(
                    this, "Loi",
                    "Ngay het han khong duoc truoc ngay nhap."
                );
                return;
            }

            bool thanhCong = manager.nhapHang(
                maVach->text().trimmed().toStdString(),
                maLo->text().trimmed().toStdString(),
                soLuong->value(),
                ngayNhap->date().toString("yyyy-MM-dd").toStdString(),
                ngayHetHan->date().toString("yyyy-MM-dd").toStdString(),
                maPhieu->text().trimmed().toStdString()
            );

            if (thanhCong) {
                QMessageBox::information(
                    this, "Thong bao",
                    "Nhap hang thanh cong."
                );
            } else {
                QMessageBox::warning(
                    this, "Loi",
                    "Nhap hang that bai. Hay kiem tra san pham va du lieu."
                );
            }
        });
    }
};