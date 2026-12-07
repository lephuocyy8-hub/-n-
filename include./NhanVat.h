#pragma once
#include <memory>
#include <random>
#include <string>

// Ket qua mot luot hanh dong cua tuong (chienDau chi doc ket qua nay).
struct HanhDong {
    int satThuong = 0;       // Sat thuong len boss
    bool chiMang = false;    // Danh chi mang
    bool dungKhien = false;  // Dung khien giam sat thuong cho ca doi
    int hoiDoi = 0;          // % mau toi da hoi cho ca doi (0 = khong hoi)
};

// Lop cha truu tuong: 4 loai tuong dung chung mau, cong.
class NhanVat {
protected:
    int loai, mau, mauGoc, congGoc;
    bool daHoiSinh{false};
public:
    NhanVat(int l, int hp, int atk);
    virtual ~NhanVat() = default;
    int layLoai() const { return loai; }
    int layMau() const { return mau; }
    int layMauGoc() const { return mauGoc; }
    int layCongGoc() const { return congGoc; }
    bool conSong() const { return mau > 0; }
    bool daDungHoiSinh() const { return daHoiSinh; }
    void datMau(int m, int mauToiDa);
    void tangMau(int them, int mauToiDa);
    void danhDauHoiSinh() { daHoiSinh = true; }
    // Da hinh thuc su: moi tuong tu quyet dinh hanh dong cua minh trong luot.
    // Mac dinh: danh thuong, den luot no thi dung satThuongNo().
    virtual HanhDong hanhDong(bool no, int cong, int xacSuatChiMang,
                              std::mt19937& mayNgauNhien) const;
    virtual int satThuongNo(int cong) const = 0;
    virtual std::string kyNangNo() const = 0;
};

class DauSi : public NhanVat {
public:
    DauSi() : NhanVat(1, 120, 22) {}
    int satThuongNo(int cong) const override;
    std::string kyNangNo() const override { return "Danh x1.5"; }
};
class SatThu : public NhanVat {
public:
    SatThu() : NhanVat(2, 75, 40) {}
    HanhDong hanhDong(bool no, int cong, int xacSuatChiMang,
                      std::mt19937& mayNgauNhien) const override;
    int satThuongNo(int cong) const override { return cong * 2; }
    std::string kyNangNo() const override { return "Chi mang x2"; }
};
class DoDon : public NhanVat {
public:
    DoDon() : NhanVat(3, 190, 12) {}
    HanhDong hanhDong(bool no, int cong, int xacSuatChiMang,
                      std::mt19937& mayNgauNhien) const override;
    int satThuongNo(int) const override { return 0; } // Dung khien
    std::string kyNangNo() const override { return "Khien giam 40%"; }
};
class HoiMau : public NhanVat {
public:
    HoiMau() : NhanVat(4, 95, 10) {}
    HanhDong hanhDong(bool no, int cong, int xacSuatChiMang,
                      std::mt19937& mayNgauNhien) const override;
    int satThuongNo(int) const override { return 0; } // Hoi mau
    std::string kyNangNo() const override { return "Hoi 25% mau"; }
};

// Factory: nhap loai tuong, tra ve dung doi tuong lop con.
std::unique_ptr<NhanVat> taoNhanVat(int loai);
