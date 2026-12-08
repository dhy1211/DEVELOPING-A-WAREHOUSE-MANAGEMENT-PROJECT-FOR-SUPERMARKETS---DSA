#include "MainWindow.h"
#include "ProductWidget.h"
#include "ImportWidget.h"
#include "ExportWidget.h"
#include "AlertWidget.h"
#include "ReportWidget.h"

#include <QTabWidget>
#include <QApplication>

MainWindow::MainWindow(
    InventoryManager& inventory,
    ImportManager& importManager,
    ExportManager& exportManager,
    AlertManager& alertManager,
    ReportManager& reportManager,
    QWidget* parent
) : QMainWindow(parent) {

    setWindowTitle("QUAN LY KHO HANG SIEU THI");
    resize(1100, 700);

    QTabWidget* tabs = new QTabWidget(this);

    tabs->addTab(
        new ProductWidget(inventory, tabs),
        "San pham"
    );

    tabs->addTab(
        new ImportWidget(importManager, tabs),
        "Nhap hang"
    );

    tabs->addTab(
        new ExportWidget(exportManager, tabs),
        "Xuat hang"
    );

    tabs->addTab(
        new AlertWidget(alertManager, tabs),
        "Canh bao"
    );

    tabs->addTab(
        new ReportWidget(reportManager, tabs),
        "Bao cao"
    );

    setCentralWidget(tabs);
}