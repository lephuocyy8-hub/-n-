#include "NhanVat.h"
#include "QuyTac.h"
#include "NgoaiLe.h"
#include <memory>
NhanVat::NhanVat(int l, int hp, int atk)
    : loai{l}, mau{hp}, mauGoc{hp}, congGoc{atk} {}
void NhanVat::datMau(int m, int maxMau) { mau = gioiHan(m, 0, maxMau); }
void NhanVat::tangMau(int x, int maxMau) { datMau(mau + x, maxMau); }
int DauSi::satThuongNo(int cong) const { return lamTronLen(cong * 1.5); }

// Mac dinh (Dau si): danh thuong, luot no thi dung ky nang no.
HanhDong NhanVat::hanhDong(bool no, int cong, int, std::mt19937&) const {
    HanhDong h;
    h.satThuong = no ? satThuongNo(cong) : cong;
    return h;
}
// Sat thu: luot thuong co xac suat chi mang x2, luot no chi mang chac chan.
HanhDong SatThu::hanhDong(bool no, int cong, int xacSuatChiMang,
                          std::mt19937& mayNgauNhien) const {
    HanhDong h;
    if (no) {
        h.chiMang = true;
        h.satThuong = satThuongNo(cong);
    } else {
        h.chiMang = (int)(mayNgauNhien() % 100) < xacSuatChiMang;
        h.satThuong = h.chiMang ? cong * 2 : cong;
    }
    return h;
}
// Do don: luot no dung khien (khong tan cong), luot thuong danh binh thuong.
HanhDong DoDon::hanhDong(bool no, int cong, int, std::mt19937&) const {
    HanhDong h;
    if (no) h.dungKhien = true;
    else h.satThuong = cong;
    return h;
}
// Hoi mau: luot no hoi 25% mau cho ca doi, luot thuong danh binh thuong.
HanhDong HoiMau::hanhDong(bool no, int cong, int, std::mt19937&) const {
    HanhDong h;
    if (no) h.hoiDoi = 25;
    else h.satThuong = cong;
    return h;
}

std::unique_ptr<NhanVat> taoNhanVat(int loai) {
    if (loai == 1) return std::make_unique<DauSi>();
    if (loai == 2) return std::make_unique<SatThu>();
    if (loai == 3) return std::make_unique<DoDon>();
    if (loai == 4) return std::make_unique<HoiMau>();
    throw LoiTroChoi("Loai tuong khong hop le");
}
