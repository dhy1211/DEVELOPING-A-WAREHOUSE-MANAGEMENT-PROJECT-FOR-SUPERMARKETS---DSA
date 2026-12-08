#pragma once

#include <QWidget>
#include <QLineEdit>
#include <QSpinBox>
#include <QDateEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QMessageBox>

#include "../Services/ExportManager.h"

class ExportWidget : public QWidget {
private:
    ExportManager& manager;

    QLineEdit* maVach;
    QLineEdit* maPhieu;

    QSpinBox* soLuong;
    QDateEdit* ngayXuat;

public:
    explicit ExportWidget(
        ExportManager& exportManager,
        QWidget* parent = nullptr
    ) : QWidget(parent), manager(exportManager) {

        maVach = new QLineEdit;
        maPhieu = new QLineEdit;

        soLuong = new QSpinBox;
        soLuong->setRange(1, 100000000);

        ngayXuat = new QDateEdit(QDate::currentDate());
        ngayXuat->setCalendarPopup(true);
        ngayXuat->setDisplayFormat("yyyy-MM-dd");

        QPushButton* xuat = new QPushButton("Xac nhan xuat hang");

        QFormLayout* form = new QFormLayout;

        form->addRow("Ma vach:", maVach);
        form->addRow("Ma phieu xuat:", maPhieu);
        form->addRow("So luong:", soLuong);
        form->addRow("Ngay xuat:", ngayXuat);

        QVBoxLayout* layout = new QVBoxLayout(this);

        layout->addLayout(form);
        layout->addWidget(xuat);
        layout->addStretch();

        connect(xuat, &QPushButton::clicked, this, [this]() {
            bool thanhCong = manager.xuatHang(
                maVach->text().trimmed().toStdString(),
                soLuong->value(),
                ngayXuat->date().toString("yyyy-MM-dd").toStdString(),
                maPhieu->text().trimmed().toStdString()
            );

            if (thanhCong) {
                QMessageBox::information(
                    this, "Thong bao",
                    "Xuat hang thanh cong theo FIFO."
                );
            } else {
                QMessageBox::warning(
                    this, "Loi",
                    "Xuat hang that bai. Kiem tra ma vach va ton kho."
                );
            }
        });
    }
};