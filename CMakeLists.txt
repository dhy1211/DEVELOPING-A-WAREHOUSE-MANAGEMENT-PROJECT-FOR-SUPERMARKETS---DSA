cmake_minimum_required(VERSION 3.16)

project(SupermarketWarehouse LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(SupermarketWarehouse
    main.cpp

    Models/Product.h
    Models/Batch.h
    Models/ImportReceipt.h
    Models/ExportReceipt.h

    DataStructures/BTree.h
    DataStructures/BTree.cpp
    DataStructures/BatchQueue.h
    DataStructures/BatchQueue.cpp

    Algorithms/QuickSort.h
    Algorithms/Sorted.cpp

    Services/InventoryManager.h
    Services/InventoryManager.cpp
    Services/ImportManager.h
    Services/ImportManager.cpp
    Services/ExportManager.h
    Services/ExportManager.cpp
    Services/AlertManager.h
    Services/AlertManager.cpp
    Services/ReportManager.h
    Services/ReportManager.cpp
    Services/ReceiptStore.h
    Services/ReceiptStore.cpp

    Storage/FileManager.h
    Storage/FileManager.cpp

    Experiments/ExperimentManager.h
    Experiments/ExperimentManager.cpp

    GUI/MainWindow.h
    GUI/MainWindow.cpp
    GUI/ProductWidget.h
    GUI/ImportWidget.h
    GUI/ExportWidget.h
    GUI/AlertWidget.h
    GUI/ReportWidget.h
)

target_link_libraries(SupermarketWarehouse
    PRIVATE Qt6::Widgets
)