//
// Created by dede on 12/5/26.
//
#include <day4.h>
#include <fstream>
#include <iostream>
#include <vector>
#include <string>
void day4() {
    std::ifstream fin("day4/input.txt");
    std::vector<std::string> barcodes;
    std::string line;
    barcodes.push_back("");
    while (getline(fin, line)) {
        barcodes[0] += line;
    }
    auto solve =[](const std::string& barcode) {
        int len{};
        const int N = static_cast<int>(barcode.size());
        for (int l{1}; l <= N; ++l) {
            bool good = true;
            std::vector<int> last(l, -1);
            for (int i{}; i < N; ++i) {
                if (barcode[i] == '?') continue;
                if (last[i % l] == -1) {
                    last[i % l] = barcode[i] - 'a';
                }
                else if (last[i % l] != (barcode[i] - 'a')) {
                    good = false;
                    break;
                }
            }
            if (good) {
                len = l;
                break;
            }
        }
        return len;
    };
    long long ans{};
    for (const auto& barcode : barcodes) {
        ans += solve(barcode);
    }
    std::cout<<ans;
}
