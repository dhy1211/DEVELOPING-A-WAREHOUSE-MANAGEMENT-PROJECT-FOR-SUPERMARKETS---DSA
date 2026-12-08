#include "QuickSort.h"
#include <string>

void QuickSort(Batch* danhSachLo[], int left, int right) {
    if (left >= right) {
        return;
    }

    string chot = danhSachLo[(left + right) / 2]->expiryDate;

    int i = left;
    int j = right;

    do {

        while (danhSachLo[i]->expiryDate < chot) {
            i++;
        }

        
        while (danhSachLo[j]->expiryDate > chot) {
            j--;
        }

        if (i <= j) {
            Batch* tam = danhSachLo[i];
            danhSachLo[i] = danhSachLo[j];
            danhSachLo[j] = tam;

            i++;
            j--;
        }
    } while (i <= j);

    
    if (left < j) {
        QuickSort(danhSachLo, left, j);
    }

    if (i < right) {
        QuickSort(danhSachLo, i, right);
    }
}