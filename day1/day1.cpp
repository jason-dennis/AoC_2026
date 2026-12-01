//
// Created by dede on 12/1/26.
//
#include <day1.h>
#include <fstream>
#include <queue>
#include <unordered_map>
#include <iostream>
#include <functional>
void solve_day1() {
    using pii = std::pair<int,int>;
    std::ifstream fin("day1/input1.txt");
    std::unordered_map<int,int> frq_id;
    std::priority_queue<pii,std::vector<pii>,std::greater<pii>> pq;
    int id{};
    while (fin>> id) {
        frq_id[id] ++;
    }

    for (const auto& [key, value] : frq_id) {
        pq.push({value,key});
        // std::cout<<value<<" "<<key<<"\n";
    }
    int top{3};
    long long ans{1};
    while (!pq.empty() && top) {
        ans = ans * pq.top().second;
        top --;
        pq.pop();
    }
    std::cout<<ans<<"\n";
}