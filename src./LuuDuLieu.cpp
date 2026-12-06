#include "LuuDuLieu.h"
#include "NgoaiLe.h"
#include "QuyTac.h"
#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <vector>
std::string tenTep(int slot) {
    if (slot < 1 || slot > 4) throw LoiTepLuu("Slot khong hop le");
    return slot == 4 ? "saves/auto.dat" : "saves/save" + std::to_string(slot) + ".dat";
}

// Ghi du lieu ra tep tam, sau do thay the tep save.
void luuGame(const PhienChoi& p, int slot) {
    std::filesystem::create_directories("saves");
    std::string ten = tenTep(slot), tam = ten + ".tmp";
    std::ofstream f(tam);
    if (!f) throw LoiTepLuu("Khong ghi duoc save");
    f << p.ten() << '\n' << p.ma() << '\n' << p.tang() << '\n' << p.luotNang() << '\n'
      << p.binhMau() << '\n' << p.thuocSinh() << '\n' << p.tongLuot() << '\n'
      << p.tuong().size() << '\n';
    for (const auto& t : p.tuong())
        f << t->layLoai() << ' ' << t->layMau() << ' ' << t->daDungHoiSinh() << '\n';
    for (int x : p.doi()) f << x << ' ';
    f << '\n';
    for (int m = 0; m < 4; ++m) f << p.capDo(m) << ' ';
    f << '\n';
    f.close();
    if (!f) throw LoiTepLuu("Loi khi ghi save");

    std::error_code ec;
    std::filesystem::rename(tam, ten, ec); // Linux: ghi de file cu an toan.
    if (!ec) return;
    // Windows: luu ban sao truoc khi thay file cu.
    std::string saoLuu = ten + ".bak";
    bool coFileCu = std::filesystem::exists(ten);
    if (coFileCu) {
        std::filesystem::copy_file(ten, saoLuu, std::filesystem::copy_options::overwrite_existing, ec);
        if (ec) throw LoiTepLuu("Khong sao luu duoc file cu");
        std::filesystem::remove(ten, ec);
        if (ec) throw LoiTepLuu("Khong thay duoc file cu");
    }
    std::filesystem::rename(tam, ten, ec);
    if (ec) {
        if (coFileCu) {
            std::error_code e2;
            std::filesystem::rename(saoLuu, ten, e2);
        }
        throw LoiTepLuu("Khong hoan thanh luu game");
    }
    if (coFileCu) std::filesystem::remove(saoLuu, ec);
}

// Doc vao bien tam va kiem tra truoc khi cho su dung.
PhienChoi taiGame(int slot) {
    std::ifstream f(tenTep(slot));
    if (!f) throw LoiTepLuu("Khong tim thay save");
    PhienChoi p;
    std::string ten;
    if (!std::getline(f, ten) || !tenHopLe(ten)) throw LoiTepLuu("Ten sai");
    p.datTen(ten);
    unsigned long long ma;
    int tang, luotNang, binhMau, thuocSinh, tongLuot, n;
    if (!(f >> ma >> tang >> luotNang >> binhMau >> thuocSinh >> tongLuot >> n))
        throw LoiTepLuu("Save thieu du lieu");
    if (n < 1 || n > 8) throw LoiTepLuu("Chi so save sai");
    p.datMa(ma);
    try { p.napChiSo(tang, luotNang, binhMau, thuocSinh, tongLuot); }
    catch (const LoiTroChoi&) { throw LoiTepLuu("Chi so save sai"); }
    std::vector<int> mau(n), daHoiSinh(n);
    for (int i = 0; i < n; ++i) {
        int loai;
        if (!(f >> loai >> mau[i] >> daHoiSinh[i]) || loai < 1 || loai > 4 ||
            daHoiSinh[i] < 0 || daHoiSinh[i] > 1) throw LoiTepLuu("Tuong sai");
        if (p.soTuongLoai(loai) >= 3) throw LoiTepLuu("Qua 3 tuong cung loai");
        p.tuyen(loai);
    }
    std::array<int, SO_O> doi;
    for (int& x : doi) if (!(f >> x)) throw LoiTepLuu("Doi hinh thieu");
    std::array<int, 4> capDo;
    for (int& x : capDo)
        if (!(f >> x) || x < 0 || x > 3) throw LoiTepLuu("Cap trang bi sai");
    p.napCapDo(capDo);
    for (int i = 0; i < n; ++i) {
        if (mau[i] < 0 || mau[i] > p.mauToiDa(i)) throw LoiTepLuu("Mau sai");
        p.tuong()[i]->datMau(mau[i], p.mauToiDa(i));
        if (daHoiSinh[i]) p.tuong()[i]->danhDauHoiSinh();
    }
    // Doi hinh duoc kiem tra ngay trong PhienChoi (khong trung, con song, dung gioi han).
    try { p.napDoiHinh(doi); }
    catch (const LoiDoiHinh& e) { throw LoiTepLuu(e.what()); }
    std::string du;
    if (f >> du) throw LoiTepLuu("Save co du lieu thua");
    return p;
}
