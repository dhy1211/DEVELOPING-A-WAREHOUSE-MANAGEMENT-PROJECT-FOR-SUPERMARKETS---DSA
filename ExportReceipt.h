#pragma once
#include <string>
using namespace std;
struct ExportReceipt {
    string receiptID;
    string barcode;
    int quantity;
    string exportDate;
};