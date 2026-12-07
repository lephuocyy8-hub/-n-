#include "ChienDau.h"
#include "Boss.h"
#include "QuyTac.h"
#include <algorithm>
#include <iostream>
#include <random>
void LogConsole::ghiSuKien(const std::string& s) { std::cout << s << '\n'; }

namespace {

// Hoi mau cho moi tuong dang song trong doi hinh (phanTram % mau toi da).
void hoiMauCaDoi(PhienChoi& p, int phanTram) {
    for (int j : p.doi()) {
        if (j != -1 && p.tuong()[j]->conSong())
            p.tuong()[j]->tangMau(lamTronLen(p.mauToiDa(j) * (phanTram / 100.0)),
                                  p.mauToiDa(j));
    }
}

// Buoc A: moi tuong con song tan cong theo thu tu o 1 -> 8.
// Chien dau khong can biet tuong thuoc loai nao: moi tuong tu hanhDong().
// Tra ve true neu co Do don dung khien trong luot nay.
bool tuongTanCong(PhienChoi& p, Boss& boss, LangNgheChienDau& log,
                  std::mt19937& mayNgauNhien, bool no) {
    bool coKhienDoi = false;
    for (int i : p.doi()) {
        if (i == -1 || !p.tuong()[i]->conSong() || !boss.conSong()) continue;
        HanhDong h = p.tuong()[i]->hanhDong(no, p.satThuong(i), 10 + p.capDo(3) * 10,
                                            mayNgauNhien); // Goi ham ao cua lop con.
        if (h.dungKhien) {
            coKhienDoi = true;
            log.ghiSuKien("Do don dung no: dung khien!");
            continue;
        }
        if (h.hoiDoi > 0) {
            hoiMauCaDoi(p, h.hoiDoi);
            log.ghiSuKien("Hoi mau dung no: hoi " + std::to_string(h.hoiDoi) + "% mau cho doi!");
            continue;
        }
        boss.chiuSatThuong(h.satThuong);
        std::string dong = "Tuong #" + std::to_string(i + 1) + " gay " + std::to_string(h.satThuong);
        if (h.chiMang) dong += " (CHI MANG)";
        log.ghiSuKien(dong + ", Boss con " + std::to_string(boss.mau()) + " HP");
    }
    return coKhienDoi;
}

// Sat thuong boss gay ra o luot nay (da tinh no cua boss, giap va khien).
int tinhSatThuongBoss(const PhienChoi& p, const Boss& boss, int luot, bool coKhienDoi) {
    int mucNo = luot < 6 ? 0 : (luot - 4) / 2;
    double cong = boss.cong() * (1.0 + mucNo * 0.1);
    double heSo = luot % 2 ? 1.2 : 0.7;
    int donGoc = lamTronLen(cong * heSo);
    double giam = std::min(0.75, p.capDo(2) * 0.05 + (coKhienDoi ? 0.4 : 0.0));
    return std::max(1, lamTronLen(donGoc * (1.0 - giam)));
}

// Buoc C: boss danh don luot le, danh ca doi luot chan.
void bossTanCong(PhienChoi& p, const Boss& boss, LangNgheChienDau& log, int luot,
                 bool coKhienDoi) {
    int donThuc = tinhSatThuongBoss(p, boss, luot, coKhienDoi);
    log.ghiSuKien("Boss danh " + std::string(luot % 2 ? "mot tuong" : "ca doi") +
                 ": " + std::to_string(donThuc) + " sat thuong");
    for (int o = 0; o < SO_O; o++) { // Duyet theo o, tuong nga thi go khoi o.
        int i = p.doi()[o];
        if (i == -1 || !p.tuong()[i]->conSong()) continue;
        p.tuong()[i]->datMau(p.tuong()[i]->layMau() - donThuc, p.mauToiDa(i));
        if (!p.tuong()[i]->conSong()) {
            log.ghiSuKien("Tuong #" + std::to_string(i + 1) + " da nga!");
            p.goTuong(o); // Tuong nga thi o do tro thanh trong (ghi log xong moi go).
        }
        if (luot % 2) break; // Luot le: chi danh 1 tuong.
    }
}

// Buoc D: hoi nguoi choi co muon chay nhanh khong (het dau vao cung tinh la chay nhanh).
bool hoiChayNhanh() {
    std::cout << "[Enter] Luot tiep / [f] Chay nhanh: ";
    std::string dong;
    if (!std::getline(std::cin, dong)) return true;
    return dong == "f" || dong == "F";
}

// Tong ket tran: ghi so luot, bao thang/thua.
bool tongKetTran(PhienChoi& p, const Boss& boss, LangNgheChienDau& log, int soLuot) {
    p.congLuot(soLuot);
    if (boss.conSong()) {
        log.ghiSuKien("GAME OVER tai tang " + std::to_string(p.tang()));
        return false;
    }
    log.ghiSuKien("CHIEN THANG TANG " + std::to_string(p.tang()) +
                 " sau " + std::to_string(soLuot) + " luot!");
    return true;
}

} // namespace

// Danh boss: tuong ra don truoc, boss tan cong sau.
bool chienDau(PhienChoi& p, LangNgheChienDau& log, bool chayNhanh) {
    Boss boss = layBoss(p.tang());
    std::mt19937 mayNgauNhien((unsigned int)(p.ma() + p.tang() * 10007ULL));

    // Diem danh: tuong nao dung trong doi hinh thi da tham gia.
    p.diemDanh();

    int soLuot = 0;
    for (int luot = 1; luot <= MAX_LUOT; luot++) {
        soLuot = luot;
        bool no = luot % 3 == 0; // Luot 3, 6, 9, ...
        log.ghiSuKien("--- Luot " + std::to_string(luot) + "/30 - Boss: " +
                     std::to_string(boss.mau()) + " HP ---");

        bool coKhienDoi = tuongTanCong(p, boss, log, mayNgauNhien, no); // A
        if (!boss.conSong()) break;                                      // B. Boss chet thi khong danh nua
        bossTanCong(p, boss, log, luot, coKhienDoi);                     // C
        if (!p.coTuongTrenSan()) break;                                  // D. Het tuong thi thua
        if (!chayNhanh) chayNhanh = hoiChayNhanh();
    }
    return tongKetTran(p, boss, log, soLuot);
}

void thuongQuaTang(PhienChoi& p) {
    // Tuong du bi con song duoc hoi 20% mau.
    for (int i = 0; i < (int)p.tuong().size(); i++)
        if (!p.daThamGia(i) && p.tuong()[i]->conSong())
            p.tuong()[i]->tangMau(lamTronLen(p.mauToiDa(i) * 0.2), p.mauToiDa(i));
    p.nhanThuongTang(); // +2 luot nang, +2 binh mau, thuoc hoi sinh, sang tang moi
}
