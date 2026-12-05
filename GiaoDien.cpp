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
