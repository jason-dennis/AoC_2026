//
// Created by dede on 12/2/26.
//
#include <day2.h>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <array>
void solve() {
    std::ifstream fin("day2/input.txt");
    std::string WAIPOINTS{"roygbv"};
    std::unordered_map<char, int>position;
    for (int i{}; i < 6; ++i) position[WAIPOINTS[i]] = i;
    short waypoint{1};
    std::string program;
    fin>>program;

    auto rearrange = [&WAIPOINTS, &program]() {
        std::array<std::size_t, 256> cnt{};
        for (unsigned char c : program) ++cnt[c];

        std::size_t pos = 0;
        auto put = [&](char c) {
            std::size_t k = cnt[static_cast<unsigned char>(c)];
            std::fill_n(program.begin() + pos, k, c);
            pos += k;
        };

        if (!WAIPOINTS.empty()) {
            put(WAIPOINTS[0]);
            for (std::size_t i = WAIPOINTS.size() - 1; i > 0; --i)
                put(WAIPOINTS[i]);
        }

        program.resize(pos);
    };
    rearrange();
    int ans{};
    for (const auto& current : program) {
        int distance = waypoint > position[current] ? position[current] + (6 - waypoint + 1) : position[current] - waypoint + 1;
        ans += distance;
        waypoint = (position[current] + 1) % 6;
    }
    std::cout<<ans;
}