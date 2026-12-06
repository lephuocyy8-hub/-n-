#pragma once
#include "QuanDoan.h"
#include <string>
#include <vector>

// Giao dien thong bao: co the in ra hoac thu lai de kiem thu.
class LangNgheChienDau {
public:
    virtual ~LangNgheChienDau() = default;
    virtual void ghiSuKien(const std::string& s) = 0;
};
class LogConsole : public LangNgheChienDau {
public:
    void ghiSuKien(const std::string& s) override;
};
class LogThuThap : public LangNgheChienDau {
public:
    std::vector<std::string> cacDong;
    void ghiSuKien(const std::string& s) override { cacDong.push_back(s); }
};

bool chienDau(PhienChoi& p, LangNgheChienDau& log, bool chayNhanh = false);
void thuongQuaTang(PhienChoi& p);
