//
// Created by dede on 12/5/26.
//
#include <day5.h>
#include <regex>
#include <sstream>
#include <functional>
#include<fstream>
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
using Handler = std::function<void(const std::smatch&)>;
/*

 */
struct Route {
    std::regex pattern;
    Handler handler;
};
class button {
public:
    virtual int operator*(int value) const = 0;
    virtual ~button() = default;
};

class append_button: public button {
private:
    int value_;
public:
    explicit append_button(int val) noexcept : value_(val){}
    int operator*(int value) const override {
        int mult = 10;
        while (mult <= value_) {
            mult *= 10;
        }
        return value * mult + value_;
    }
};

class multiply_button: public button {
private:
    int value_;
public:
    explicit multiply_button(int val) noexcept : value_(val){}
    int operator*(int value) const override {
        return value * value_;
    }
};

class divide_button: public button {
private:
    int value_;
public:
    explicit divide_button(int val) noexcept : value_(val){}
    int operator*(int value) const override {
        return value / value_;
    }
};

class swap_button: public button {
private:
    int from_, to_;
public:
    explicit swap_button(int from, int to) noexcept: from_(from), to_(to){}
    int operator*(int value) const override {
        int result{};
        int mult = 1;
        while (value) {
            int digit = value % 10;
            result += (digit == from_ ? to_ : digit) * mult;
            mult *= 10;
            value /= 10;
        }
        if (result == 0) {
            result = to_;
        }
        return result;
    }
    int get_from() const {return from_;}
    int get_to() const {return to_;}
};


class oct_button: public button {
public:
    explicit oct_button() noexcept = default;
    int operator*(int value) const override {
        int result{};
        int mult = 1;
        while (value) {
            result += (value % 8) * mult;
            mult *= 10;
            value /= 8;
        }
        return result;
    }
};

class remove_button: public button {
public:
    explicit remove_button() noexcept = default;
    int operator*(int value) const override {
        return value / 10;
    }
};
void day5() {
    std::vector<std::unique_ptr<button>> buttons;
    std::vector<Route> routes{
        {
            std::regex(R"(\[(\d+)\])") , [&](const std::smatch& m) {
                int val = std::stoi(m[1].str());
                buttons.push_back(std::make_unique<append_button>(val));
            }
        },
        {
            std::regex(R"(\[\*(\d+)\])"), [&](const std::smatch& m) {
                int val = std::stoi(m[1].str());
                buttons.push_back(std::make_unique<multiply_button>(val));
            }
        },
        {
            std::regex(R"(\[/(\d+)\])"), [&](const std::smatch& m) {
                int val = std::stoi(m[1].str());
                buttons.push_back(std::make_unique<divide_button>(val));
            }
        },
        {
            std::regex(R"(\[(\d+)->(\d+)\])"), [&](const std::smatch& m) {
                int from = std::stoi(m[1].str());
                int to = std::stoi(m[2].str());
                buttons.push_back(std::make_unique<swap_button>(from, to));
            }
        },
        {
            std::regex(R"(\[oct\])"), [&](const std::smatch& m) {
                // int val = std::stoi(m[1].str());
                buttons.push_back(std::make_unique<oct_button>());
            }
        },
        {
            std::regex(R"(\[bksp\])"), [&](const std::smatch& m) {
                buttons.push_back(std::make_unique<remove_button>());
            }
        }
    };
    std::ifstream fin("day5/input.txt");
    std::string line;
    getline(fin, line);
    std::istringstream str(line);
    std::string btn;
    while (str >> btn) {
        std::smatch m;
        for (const auto& route :routes) {
            if (std::regex_match(btn, m, route.pattern)) {
                route.handler(m);
                break;
            }
        }
    }


    std::vector<int> indexs;
    int sum{};
    std::unordered_map<int,int>frq;

    auto check =[&](const button& b) {
        if (!indexs.empty()) {
            return true;
        }
        if (indexs.empty() && typeid(b) != typeid(append_button)
            && typeid(b) != typeid(swap_button))
            return false;
        if (indexs.empty() && typeid(b) == typeid(swap_button)) {
            const auto& aux = dynamic_cast<const swap_button&>(b);
            if (aux.get_from() == 0 && aux.get_to() == 0) {
                return false;
            }
            if (aux.get_from() != 0) {
                return false;
            }
        }
        return true;
    };

    std::function<void(int)> dfs=[&](int contor) {

        int value = 0;
        for (const auto& index : indexs) {
            value = *buttons[index] * value;
        }
        if (value >= 10000) return;
        if (frq.contains(value)) return;
        if (!frq.contains(value)) {
            sum += value;
            frq[value] = 1;
        }

        if (value == 0 && !indexs.empty()) return;
        for (int i{}; i < buttons.size(); ++i) {
            if (!check(*buttons[i])) continue;
            indexs.push_back(i);
            dfs(contor + 1);
            indexs.pop_back();
        }
        return;
    };
    dfs(0);
    std::cout<<sum;
}
