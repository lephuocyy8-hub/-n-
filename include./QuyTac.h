#pragma once
#include <string>

constexpr int SO_O = 8;
constexpr int SO_TANG = 5;
constexpr int MAX_LUOT = 30;
extern const int MAU_BOSS[SO_TANG];
extern const int CONG_BOSS[SO_TANG];
extern const std::string TEN_TUONG[4];
extern const std::string TEN_DO[4];

int nhapSo(const std::string& loiMoi, int nhoNhat, int lonNhat);
int lamTronLen(double x);
int gioiHan(int x, int a, int b);
bool tenHopLe(const std::string& s);
