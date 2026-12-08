#pragma once

#include <QMainWindow>

#include "../Services/InventoryManager.h"
#include "../Services/ImportManager.h"
#include "../Services/ExportManager.h"
#include "../Services/AlertManager.h"
#include "../Services/ReportManager.h"

class MainWindow : public QMainWindow {
public:
    MainWindow(
        InventoryManager& inventory,
        ImportManager& importManager,
        ExportManager& exportManager,
        AlertManager& alertManager,
        ReportManager& reportManager,
        QWidget* parent = nullptr
    );
};