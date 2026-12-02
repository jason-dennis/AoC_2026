//
// Created by dede on 12/2/26.
//
#include <day2.h>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <algorithm>
void solve() {
    std::ifstream fin("day2/input.txt");
    std::string WAIPOINTS{"roygbv"};
    std::unordered_map<char, int>position;
    for (int i{}; i < 6; ++i) position[WAIPOINTS[i]] = i;
    short waypoint{1};
    std::string program;
    fin>>program;

    auto rearrange =[&WAIPOINTS, &program]() {

        std::string transform ="";
        int frq_r = std::count_if(program.begin(),program.end(),[](char x){return x == 'r';});
        for (const auto waipoint : WAIPOINTS) {
            for (const auto p : program) {
                if (p == waipoint) {
                    transform.push_back(p);
                }
            }
        }
        std::reverse(transform.begin() + frq_r, transform.end());
        program = std::move(transform);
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