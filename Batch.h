#pragma once
#include <string>
using namespace std;
struct Batch {
    string batchID;
    string barcode;
    int remainingQuantity;
    string importDate;
    string expiryDate;
};