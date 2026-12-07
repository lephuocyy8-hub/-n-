#include "GiaoDien.h"
#include "QuanDoan.h"
#include "QuyTac.h"
#include "LuuDuLieu.h"
#include "BangDiem.h"
#include "Boss.h"
#include "ChienDau.h"
#include <ctime>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
void xemQuanDoan(const PhienChoi& p) {
    std::cout << "\n--- QUAN DOAN (" << p.tuong().size() << "/8) ---\n";
    for (int i = 0; i < (int)p.tuong().size(); i++) {
        const NhanVat& t = *p.tuong()[i];
        std::cout << i + 1 << ". " << TEN_TUONG[t.layLoai() - 1]
             << " | HP " << t.layMau() << "/" << p.mauToiDa(i)
             << " | ATK " << p.satThuong(i)
             << " | Hoi sinh " << t.daDungHoiSinh() << "/1"
             << " | No: " << t.kyNangNo() << '\n';
    }
}


std::string moTaO(const PhienChoi& p, int o) {
    std::string s = "O " + std::to_string(o + 1) + ": ";
    int i = p.doi()[o];
    if (i == -1) s += "Trong";
    else s += TEN_TUONG[p.tuong()[i]->layLoai() - 1] + " #" + std::to_string(i + 1);
    return s;
}

void xemDoiHinh(const PhienChoi& p) {
    std::cout << "\n--- DOI HINH (toi da " << p.tang() + 3 << " tuong) ---\n";
    for (int hang = 0; hang < 2; hang++) {
        std::cout << "Hang " << hang + 1 << ": ";
        for (int cot = 0; cot < 4; cot++) {
            int o = hang * 4 + cot;
            std::cout << std::left << std::setw(18) << moTaO(p, o);
        }
        std::cout << '\n';
    }
}

void menuDoiHinh(PhienChoi& p) {
    while (true) {
        xemDoiHinh(p);
        int c = nhapSo("1 Dat/thay | 2 Go | 3 Doi cho | 4 Xoa het | 0 Ve: ", 0, 4);
        if (c == 0) return;
        try {
            if (c == 1) {
                xemQuanDoan(p);
                int o = nhapSo("Chon o (1-8, 0 Huy): ", 0, 8);
                if (o == 0) continue;
                int i = nhapSo("Chon tuong (0 Huy): ", 0, (int)p.tuong().size());
                if (i == 0) continue;
                p.datTuong(o - 1, i - 1);
            } else if (c == 2) {
                int o = nhapSo("Chon o can go (0 Huy): ", 0, 8);
                if (o == 0) continue;
                p.goTuong(o - 1);
            } else if (c == 3) {
                int a = nhapSo("O thu nhat (0 Huy): ", 0, 8);
                if (a == 0) continue;
                int b = nhapSo("O thu hai (0 Huy): ", 0, 8);
                if (b == 0) continue;
                p.doiCho(a - 1, b - 1);
            } else {
                p.xoaDoiHinh();
            }
            std::cout << "Da cap nhat doi hinh.\n";
        } catch (const std::exception& e) { std::cout << "Loi: " << e.what() << '\n'; }
    }
}

void menuVatPham(PhienChoi& p) {
    while (true) {
        std::cout << "\nBinh mau: " << p.binhMau() << "/8 | Thuoc hoi sinh: " << p.thuocSinh() << "/4\n";
        int c = nhapSo("1 Hoi mau | 2 Hoi sinh | 0 Ve: ", 0, 2);
        if (c == 0) return;
        xemQuanDoan(p);
        int i = nhapSo("Chon tuong (0 Huy): ", 0, (int)p.tuong().size());
        if (i == 0) continue;
        i--;
        try {
            if (c == 1) p.dungBinh(i);
            else p.hoiSinh(i);
            std::cout << "Dung vat pham thanh cong!\n";
        } catch (const std::exception& e) { std::cout << "Loi: " << e.what() << '\n'; }
    }
}

void menuTrangBi(PhienChoi& p) {
    while (true) {
        std::cout << "\n--- TRANG BI | Luot nang con: " << p.luotNang() << " ---\n";
        for (int i = 0; i < 4; i++)
            std::cout << i + 1 << ". " << TEN_DO[i] << " - cap " << p.capDo(i) << "/3\n";
        int mon = nhapSo("Chon mon (0 Ve): ", 0, 4);
        if (mon == 0) return;
        if (!nhapSo("Xac nhan nang? (1 Co/0 Khong): ", 0, 1)) continue;
        try {
            p.nangCap(mon - 1);
            std::cout << "Nang cap thanh cong!\n";
        } catch (const std::exception& e) { std::cout << "Loi: " << e.what() << '\n'; }
    }
}

void chuanBi(PhienChoi& p) {
    LogConsole log;
    while (true) {
        try { luuGame(p, 4); }
        catch (const std::exception& e) { std::cout << "Canh bao auto save: " << e.what() << '\n'; }
        std::cout << "\n========== CHUAN BI TANG " << p.tang() << "/5 ==========\n";
        std::cout << "1 Quan doan | 2 Doi hinh | 3 Tu do | 4 Trang bi\n";
        std::cout << "5 Luu | 6 SAN SANG | 0 Thoat\n";
        int c = nhapSo("Chon: ", 0, 6);
        if (c == 0) return;
        try {
            if (c == 1) xemQuanDoan(p);
            else if (c == 2) menuDoiHinh(p);
            else if (c == 3) menuVatPham(p);
            else if (c == 4) menuTrangBi(p);
            else if (c == 5) {
                int slot = nhapSo("Luu slot (1-3, 0 Huy): ", 0, 3);
                if (slot == 0) continue;
                luuGame(p, slot);
                std::cout << "Da luu vao slot " << slot << '\n';
            } else if (c == 6) {
                if (!p.coTuongTrenSan()) {
                    std::cout << "Can xep it nhat mot tuong con song!\n";
                    continue;
                }
                Boss boss = layBoss(p.tang());
                xemDoiHinh(p);
                std::cout << "Boss: " << boss.mau() << " HP, " << boss.cong() << " ATK\n";
                bool yeu = false;
                for (int i : p.doi())
                    if (i >= 0 && p.tuong()[i]->layMau() * 2 < p.mauToiDa(i)) yeu = true;
                if (yeu && !nhapSo("Co tuong duoi 50% mau. Van danh? (1/0): ", 0, 1))
                    continue;
                if (!nhapSo("Vao tran? (1 Co/0 Khong): ", 0, 1)) continue;
                if (!chienDau(p, log)) return;
                if (p.tang() == 5) {
                    Diem diem = tinhDiem(p);
                    std::cout << "\nHOAN THANH GAME! Diem: " << diem
                         << " | Hang " << xepHang(diem) << '\n';
                    if (nhapSo("Luu bang xep hang? (1 Co/0 Khong): ", 0, 1))
                        themBangDiem(p);
                    return;
                }
                thuongQuaTang(p);
                std::cout << "Nhan +2 luot nang, +2 binh mau. Sang tang " << p.tang() << "!\n";
            }
        } catch (const std::exception& e) { std::cout << "Loi: " << e.what() << '\n'; }
    }
}

bool taoGameMoi(PhienChoi& p) {
    std::string ten;
    do {
        std::cout << "Nhap ten chi huy (1-20 ky tu): ";
        if (!std::getline(std::cin, ten)) throw std::runtime_error("Dong dau vao");
        if (!tenHopLe(ten)) std::cout << "Ten khong hop le!\n";
    } while (!tenHopLe(ten));
    p.datTen(ten);
    p.datMa((unsigned long long)time(nullptr));
    while (true) {
        std::cout << "\n1 Dau si (120 HP, 22 ATK) | 2 Sat thu (75 HP, 40 ATK)\n";
        std::cout << "3 Do don (190 HP, 12 ATK) | 4 Hoi mau (95 HP, 10 ATK)\n";
        std::cout << "Da tuyen " << p.tuong().size() << "/8 tuong.\n";
        int loai = nhapSo("Chon tuong (0 Xong, 5 Huy ve menu): ", 0, 5);
        if (loai == 5) return false;
        if (loai == 0) {
            if (!p.tuong().empty()) break;
            std::cout << "Phai tuyen it nhat 1 tuong!\n";
            continue;
        }
        try { p.tuyen(loai); std::cout << "Da tuyen " << TEN_TUONG[loai - 1] << '\n'; }
        catch (const std::exception& e) { std::cout << "Loi: " << e.what() << '\n'; }
        if ((int)p.tuong().size() == SO_O) break;
    }
    std::cout << "Tuyen xong! Hay vao muc 2 (Doi hinh) de tu xep tuong ra tran.\n";
    return true;
}

void cachChoi() {
    std::cout << "\n===== CACH CHOI =====\n";
    std::cout << "Tuyen toi da 8 tuong, moi loai toi da 3.\n";
    std::cout << "Tang 1 xep duoc 4 tuong, tang 5 duoc 8.\n";
    std::cout << "Danh 5 boss, moi tran toi da 30 luot. No o luot 3, 6, 9, ...\n";
    std::cout << "Co 4 trang bi, binh mau, thuoc hoi sinh va 3 slot save.\n";
    std::cout << "Thang tang 5 duoc cham diem va ghi bang xep hang.\n";
}

void chayGiaoDien() {
    std::cout << "===== CHI HUY QUAN DOAN =====\n";
    try {
        while (true) {
            std::cout << "\n1 Game moi | 2 Tai game | 3 Xep hang | 4 Cach choi | 0 Thoat\n";
            int c = nhapSo("Chon: ", 0, 4);
            if (c == 0) break;
            try {
                if (c == 1) {
                    PhienChoi p;
                    if (taoGameMoi(p)) chuanBi(p);
                } else if (c == 2) {
                    int slot = nhapSo("Tai slot 1-3, 4 Auto (0 Ve): ", 0, 4);
                    if (slot != 0) {
                        PhienChoi p = taiGame(slot);
                        std::cout << "Tai game thanh cong!\n";
                        chuanBi(p);
                    }
                } else if (c == 3) xemBangDiem();
                else cachChoi();
            } catch (const std::exception& e) { std::cout << "Loi: " << e.what() << '\n'; }
        }
    } catch (const std::exception&) { std::cout << "Ket thuc chuong trinh.\n"; }
    std::cout << "Tam biet!\n";
}
