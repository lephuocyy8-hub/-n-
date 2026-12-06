#include "QuanDoan.h"
#include "ChienDau.h"
#include "LuuDuLieu.h"
#include "BangDiem.h"
#include "Diem.h"
#include "Boss.h"
#include "NgoaiLe.h"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <sstream>
int main() {
    int dat{0};
    auto kt = [&](bool dung, const std::string& ten) {
        if (!dung) throw std::runtime_error("FAIL: " + ten);
        std::cout << "PASS: " << ten << '\n'; ++dat;
    };
    // Test ghi file trong thu muc rieng, khong anh huong save cua nguoi choi.
    auto cu = std::filesystem::current_path();
    auto thu = std::filesystem::temp_directory_path() / "kiem_thu_quan_doan_2026";
    std::filesystem::create_directories(thu);
    std::filesystem::current_path(thu);
    try {
        PhienChoi p; p.datTen("Test"); p.datMa(12345);
        p.tuyen(1); p.tuyen(2); p.tuyen(3); p.tuyen(4);
        kt(p.tuong().size() == 4 && p.tuong()[2]->layMau() == 190, "tao 4 lop tuong");
        kt(p.tuong()[0]->satThuongNo(22) == 33 &&
           p.tuong()[1]->satThuongNo(40) == 80, "da hinh ky nang no");
        p.datTuong(0, 0); p.datTuong(1, 1);
        kt(p.soTuongRaTran() == 2, "dat doi hinh");
        try { p.datTuong(8, 0); } catch (const LoiDoiHinh&) {}
        kt(p.doi()[0] == 0 && p.doi()[1] == 1, "dat sai khong mat doi");
        p.tuyen(2); p.tuyen(2);
        bool tuChoi = false;
        try { p.tuyen(2); } catch (const LoiTroChoi&) { tuChoi = true; }
        kt(tuChoi, "moi loai toi da 3");
        p.nangCap(1);
        kt(p.capDo(1) == 1 && p.luotNang() == 1 && p.tuong()[0]->layMau() == 132,
           "nang giap tang mau");
        p.nangCap(0);
        try { p.nangCap(0); } catch (const LoiTrangBi&) {}
        kt(p.luotNang() == 0 && p.capDo(0) == 1, "nang sai khong mat luot");
        p.tuong()[0]->datMau(40, p.mauToiDa(0));
        p.dungBinh(0);
        kt(p.binhMau() == 4 && p.tuong()[0]->layMau() == 106, "binh hoi 50% max");
        p.tuong()[2]->datMau(0, p.mauToiDa(2));
        p.hoiSinh(2);
        kt(p.thuocSinh() == 1 && p.tuong()[2]->layMau() == 95, "hoi sinh 50% mau goc");
        luuGame(p, 1);
        PhienChoi q = taiGame(1);
        kt(q.tuong().size() == 6 && q.capDo(1) == 1, "luu va tai file");
        bool thieu = false;
        try { taiGame(2); } catch (const LoiTepLuu&) { thieu = true; }
        kt(thieu, "thieu file bao loi");
        { std::ofstream f(tenTep(2)); f << "bad data"; }
        bool fileSai = false;
        try { taiGame(2); } catch (const LoiTepLuu&) { fileSai = true; }
        kt(fileSai, "save hong bi tu choi");
        kt(layBoss(5).mau() == 950 && layBoss(1).cong() == 28, "5 tang boss");
        kt(xepHang(Diem{1100}) == "S" && xepHang(Diem{549}) == "C", "moc xep hang");
        // Hai tran cung ma hanh trinh phai ra ket qua giong nhau.
        PhienChoi a; a.datTen("A"); a.datMa(19);
        for (int l : {3, 1, 2, 4}) a.tuyen(l);
        for (int i = 0; i < 4; ++i) a.datTuong(i, i);
        luuGame(a, 3);
        PhienChoi b = taiGame(3);
        LogThuThap logA, logB;
        bool thangA = chienDau(a, logA, true);
        bool thangB = chienDau(b, logB, true);
        kt(thangA && thangB && a.tongLuot() == 3, "boss tang 1 thang sau 3 luot");
        kt(logA.cacDong == logB.cacDong, "cung seed, ket qua giong nhau");
        thuongQuaTang(a);
        kt(a.tang() == 2 && a.luotNang() == 4 && a.binhMau() == 7, "thuong qua tang");
        // ---- Lop Diem (nap chong toan tu) ----
        kt(Diem{300} + Diem{50} == Diem{350} && Diem{10} < Diem{20} &&
           Diem{5} - Diem{9} == Diem{0} && Diem{15} * 3 == Diem{45}, "Diem: + - * == <");
        std::ostringstream os;
        os << Diem{42};
        kt(os.str() == "42" && Diem{-7}.giaTri() == 0, "Diem: operator<< va khong am");
        // ---- Da hinh: moi tuong tu quyet dinh hanh dong ----
        {
            std::mt19937 rng{1};
            DoDon dd; HoiMau hm; SatThu st; DauSi ds;
            kt(dd.hanhDong(true, 12, 10, rng).dungKhien &&
               hm.hanhDong(true, 10, 10, rng).hoiDoi == 25 &&
               st.hanhDong(true, 40, 10, rng).satThuong == 80 &&
               ds.hanhDong(true, 22, 10, rng).satThuong == 33 &&
               dd.hanhDong(false, 12, 10, rng).satThuong == 12, "hanhDong da hinh");
        }
        // ---- Dong goi: rang buoc nam trong lop ----
        bool tenSai = false;
        try { PhienChoi x; x.datTen("a|b"); } catch (const LoiTroChoi&) { tenSai = true; }
        kt(tenSai, "datTen tu choi ten khong hop le");
        {
            PhienChoi x;
            x.tuyen(1); x.tuyen(2);
            bool trung = false;
            try { x.napDoiHinh({0, 0, -1, -1, -1, -1, -1, -1}); }
            catch (const LoiDoiHinh&) { trung = true; }
            kt(trung && x.soTuongRaTran() == 0, "napDoiHinh tu choi tuong trung");
            Boss b{100, 10};
            b.chiuSatThuong(150);
            kt(b.mau() == 0 && !b.conSong(), "Boss khong am mau");
        }
        std::filesystem::current_path(cu);
        std::filesystem::remove_all(thu);
        std::cout << "\nTONG CONG: " << dat << " bai PASS.\n";
    } catch (...) {
        std::filesystem::current_path(cu);
        throw;
    }
}
