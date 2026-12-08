#include "../Experiments/ExperimentManager.h"
#include <iomanip>
#include <iostream>
using namespace std;

int main() {
    const int sizes[] = {100000};
    ExperimentManager experiment;

    std::cout << "N,bac,chen_ms,tim_1000_ms,nut_trung_binh\n";
    std::cout << std::fixed << std::setprecision(3);

    for (int n : sizes) {
        ExperimentResult results[3];

        // 1.000 sản phẩm trở lên nên đều có thể dùng 1.000 lượt tìm.
        experiment.chayThucNghiem(n, 1000, results);

        for (const auto& r : results) {
            std::cout << r.soSanPham << ","
                      << r.bacBTree << ","
                      << r.thoiGianChenMs << ","
                      << r.thoiGianTimMs << ","
                      << r.trungBinhNutTruyCap << "\n";
        }
    }


}