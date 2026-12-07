//
// Created by dede on 12/7/26.
//

#include "day6.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <set>
#include <queue>
void day6() {
    std::fstream fin("day6/input.txt");
    std::vector<std::vector<int>>G ;
    std::string line;
    int N{};
    std::set<int> s;
    while (std::getline(fin,line)) {
        std::istringstream ss(line);
        std::string node;
        std::getline(ss, node,'-');
        int n = std::stoi(node);
        if (n >= G.size())
            G.resize(n+1);
        s.insert(n);
        while (std::getline(ss,node,',')) {
            int x = std::stoi(node);
            if (x >= G.size())
                G.resize(x+1);
            G[n].push_back(x);
            G[x].push_back(n);
            N = std::max(N, n);
            N = std::max(N, x);
            s.insert(x);
        }
    }
    while (true) {
        int A{-1};
        for (int i{1}; i <= N; ++i) {
            if (static_cast<int>(G[i].size()) == 2) {
                A = i;
                break;
            }
        }
        if (A == -1) {
            break;
        }
        std::vector<int> to_remove;
        std::vector<int> vis(N+1 ,-1);
        std::queue<int> q;
        q.push(A);
        vis[A] = 1;
        while (!q.empty()) {
            auto front = q.front();
            q.pop();
            to_remove.push_back(front);
            for (auto x : G[front]) {
                if (vis[x] == -1 && static_cast<int>(G[x].size()) <= 3) {
                    q.push(x);
                    vis[x] = 1;
                }
            }
        }
        for (auto x: to_remove) {
            for (auto child : G[x]) {
                std::erase(G[child], x);
            }
            G[x].clear();
            s.erase(x);
        }
    }
    if (s.empty()) {
        std::cout<<"teaca";
    }
    else {
        std::cout<<*s.begin();
    }
}
