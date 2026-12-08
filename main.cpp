// TODO: main.cpp (khoi tao Qt, ket noi cac thanh phan) - phan cua nguoi khac
#include <QApplication>
#include <QDir>
#include <QObject>
#include <QMessageBox>
#include "GUI/MainWindow.h"
#include "Storage/FileManager.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    // Thư mục lưu dữ liệu nằm cạnh file chạy chương trình.
    QString dataPath =
        QCoreApplication::applicationDirPath() + "/Data";

    QDir().mkpath(dataPath);

    std::string thuMucData =
        dataPath.toStdString();

    std::string fileSettings =
        (dataPath + "/settings.txt").toStdString();

    // Tạo dữ liệu mẫu nếu chưa có products.txt.
    if (!FileManager::taoDuLieuMau(thuMucData)) {
        QMessageBox::critical(
            nullptr,
            "Loi",
            "Khong the tao cac file du lieu."
        );
        return 1;
    }

    // Đọc bậc trước khi tạo B-Tree.
    int bac = FileManager::docBacCay(
        fileSettings, 5
    );

    BTree cay(bac);
    ReceiptStore khoPhieu;

    // Đọc dữ liệu vào bộ nhớ.
    if (!FileManager::napDuLieu(cay, khoPhieu, thuMucData)) {
        QMessageBox::critical(
            nullptr,
            "Loi",
            "Khong the doc du lieu. Hay kiem tra thu muc Data."
        );
        return 1;
    }

    // Khởi tạo các lớp xử lý nghiệp vụ.
    InventoryManager inventory(cay);
    ImportManager importManager(cay, khoPhieu);
    ExportManager exportManager(cay, khoPhieu);
    AlertManager alertManager(cay, 10);
    ReportManager reportManager(cay, khoPhieu);

    // Tạo giao diện.
    MainWindow window(
        inventory,
        importManager,
        exportManager,
        alertManager,
        reportManager
    );

    // Ghi dữ liệu khi ứng dụng kết thúc.
    QObject::connect(
        &app,
        &QCoreApplication::aboutToQuit,
        [&]() {
            if (!FileManager::ghiDuLieu(
                    cay, khoPhieu, thuMucData)) {
                QMessageBox::warning(
                    nullptr,
                    "Canh bao",
                    "Khong the ghi day du du lieu xuong TXT."
                );
            }
        }
    );

    window.show();

    return app.exec();
}


