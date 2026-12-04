//
// Created by dede on 12/4/26.
//
#include <bitset>
#include <day3.h>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
void day3() {
    std::fstream fin("day3/input.txt");

    std::string line;
    std::vector<std::string> matrix;
    while (getline(fin,line)) {
        matrix.push_back(line);
    }
    const int N = static_cast<const int>(matrix.size());
    const int M = static_cast<const int>(matrix[0].size());
    int ans{};
    for (int rotate{}; rotate < N; ++rotate) {

    }
    std::vector<std::bitset<2000>> row(N);
    for (int i{}; i < N; ++i) {
        for (int j{}; j < M; ++j) {
            if (matrix[i][j] == '#') {
                row[i][j] = true;
            }
        }
    }
    // ======== First Part ==========
    // for (int row1{}; row1 < N; ++row1) {
    //     for (int row2{row1 + 1}; row2 < M; ++row2) {
    //         int L = row2 - row1 + 1;
    //         auto combine_row = row[row1] & row[row2];
    //         combine_row &= (combine_row >> (L - 1));
    //         ans += static_cast<int>(combine_row.count());
    //     }
    // }

    // ======== Second Part ============
    for (int Lr{0}; Lr < N; ++Lr) {
        for (int Lc{1}; Lc < N; ++Lc) {
            for (int row1{}; row1 < N; ++row1) {
                if (row1 + Lr + Lc >= N) continue;
                auto r1 = row[row1] >> Lr;
                auto r2 = row[row1 + Lr] >> (Lr + Lc);
                auto r3 = row[row1 + Lc];
                auto r4 = row[row1 + Lr + Lc] >> Lc;
                auto res = r1 & r2 & r3 & r4;
                ans += static_cast<int>(res.count());
            }
        }
    }
    std::cout<<ans;
}
