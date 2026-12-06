#include "BangDiem.h"
#include "NgoaiLe.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <vector>
struct KetQua { std::string ten, hang; Diem diem; int luot; };
Diem tinhDiem(const PhienChoi& p) {
    int hp = 0, maxHp = 0;
    for (int i = 0; i < (int)p.tuong().size(); ++i) {
        hp += p.tuong()[i]->layMau();
        maxHp += p.mauToiDa(i);
    }
    int diemMau = maxHp ? 800 * hp / maxHp : 0;
    // Dung toan tu cua Diem; phep tru tu dong chan o 0.
    return Diem{150} * p.soTuongSong() + Diem{diemMau} - Diem{15} * p.tongLuot();
}
std::string xepHang(const Diem& diem) {
    if (diem >= Diem{1100}) return "S";
    if (diem >= Diem{850}) return "A";
    if (diem >= Diem{550}) return "B";
    return "C";
}
std::vector<KetQua> docBangDiem() {
    std::ifstream f("data/leaderboard.txt");
    std::vector<KetQua> ds;
    std::string dong;
    while (std::getline(f, dong)) {
        std::stringstream ss(dong);
        KetQua k;
        std::string diem, luot;
        if (std::getline(ss, k.ten, '|') && std::getline(ss, diem, '|') &&
            std::getline(ss, k.hang, '|') && std::getline(ss, luot)) {
            try { k.diem = Diem{std::stoi(diem)}; k.luot = std::stoi(luot); ds.push_back(k); }
            catch (const std::exception&) {}
        }
    }
    return ds;
}
void sapXep(std::vector<KetQua>& ds) {
    std::sort(ds.begin(), ds.end(), [](const KetQua& a, const KetQua& b) {
        return a.diem == b.diem ? a.luot < b.luot : b.diem < a.diem;
    });
    if (ds.size() > 10) ds.resize(10);
}
void xemBangDiem() {
    auto ds = docBangDiem();
    sapXep(ds);
    std::cout << "\n===== TOP 10 =====\n";
    if (ds.empty()) std::cout << "Chua co thanh tich nao.\n";
    for (int i = 0; i < (int)ds.size(); ++i)
        std::cout << i + 1 << ". " << ds[i].ten << " | " << ds[i].diem
             << " | Hang " << ds[i].hang << " | " << ds[i].luot << " luot\n";
    if (ds.empty()) return;
    std::map<std::string, int> demHang; // Thong ke so thanh tich theo hang S/A/B/C
    for (const auto& k : ds) ++demHang[k.hang];
    std::cout << "Thong ke hang:";
    for (const auto& [hang, so] : demHang) std::cout << ' ' << hang << '=' << so;
    std::cout << '\n';
}
void themBangDiem(const PhienChoi& p) {
    auto ds = docBangDiem();
    Diem diem = tinhDiem(p);
    ds.push_back({p.ten(), xepHang(diem), diem, p.tongLuot()});
    sapXep(ds);
    std::filesystem::create_directories("data");
    std::ofstream f("data/leaderboard.txt");
    if (!f) throw LoiTepLuu("Khong ghi duoc bang diem");
    for (const auto& k : ds)
        f << k.ten << '|' << k.diem << '|' << k.hang << '|' << k.luot << '\n';
    if (!f) throw LoiTepLuu("Loi ghi bang diem");
    std::cout << "Da luu thanh tich!\n";
}
