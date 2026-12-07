#include "QuyTac.h"
#include <iostream>
#include <cmath>
#include <algorithm>
#include <stdexcept>
const int MAU_BOSS[SO_TANG] = {240, 380, 540, 720, 950};
const int CONG_BOSS[SO_TANG] = {28, 32, 36, 40, 45};
const std::string TEN_TUONG[4] = {"Dau si", "Sat thu", "Do don", "Hoi mau"};
const std::string TEN_DO[4] = {"Guom", "Giap", "Khien", "Khan chi mang"};

int nhapSo(const std::string& loiMoi, int a, int b) {
    std::string dong;
    while (true) {
        std::cout << loiMoi;
        if (!std::getline(std::cin, dong)) throw std::runtime_error("Dong dau vao");
        try {
            size_t pos = 0;
            int x = std::stoi(dong, &pos);
            if (pos == dong.size() && x >= a && x <= b) return x;
        } catch (const std::exception&) {}
        std::cout << "Lua chon khong hop le. Nhap lai!\n";
    }
}
int lamTronLen(double x) { return (int)ceil(x - 0.000000001); }
int gioiHan(int x, int a, int b) { return std::max(a, std::min(b, x)); }
bool tenHopLe(const std::string& s) {
    return !s.empty() && s.size() <= 20 && s.find_first_of("=|\n\r") == std::string::npos;
}
