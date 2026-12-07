#pragma once
#include "NhanVat.h"
#include "QuyTac.h"
#include <array>
#include <memory>
#include <string>
#include <vector>

// Du lieu phien choi de private; ben ngoai doc qua getter,
// con viec sua doi phai di qua cac ham co kiem tra.
class PhienChoi {
    std::string ten_;
    unsigned long long ma_{0};
    int tang_{1}, luotNang_{2}, binhMau_{5}, thuocSinh_{2}, tongLuot_{0};
    std::vector<std::unique_ptr<NhanVat>> tuong_;
    std::array<int, SO_O> doi_{-1, -1, -1, -1, -1, -1, -1, -1};
    std::array<int, 4> capDo_{0, 0, 0, 0};
    std::vector<bool> daThamGia_;

public:
    // --- Doc du lieu ---
    const std::string& ten() const { return ten_; }
    unsigned long long ma() const { return ma_; }
    int tang() const { return tang_; }
    int luotNang() const { return luotNang_; }
    int binhMau() const { return binhMau_; }
    int thuocSinh() const { return thuocSinh_; }
    int tongLuot() const { return tongLuot_; }
    const std::vector<std::unique_ptr<NhanVat>>& tuong() const { return tuong_; }
    const std::array<int, SO_O>& doi() const { return doi_; }
    int capDo(int mon) const { return capDo_.at(mon); }
    bool daThamGia(int i) const {
        return i >= 0 && i < (int)daThamGia_.size() && daThamGia_[i];
    }

    // --- Ghi du lieu co kiem tra rang buoc ---
    void datTen(const std::string& t);
    void datMa(unsigned long long m) { ma_ = m; }
    void congLuot(int n);
    void diemDanh();           // Ghi nhan tuong dang trong doi hinh truoc tran
    void nhanThuongTang();     // +luot nang, +binh mau, +thuoc hoi sinh, sang tang
    // Dung khi tai game: kiem tra roi moi nhan du lieu.
    void napChiSo(int tang, int luotNang, int binhMau, int thuocSinh, int tongLuot);
    void napCapDo(const std::array<int, 4>& capDo);
    void napDoiHinh(const std::array<int, SO_O>& doi);

    int mauToiDa(int i) const;
    int satThuong(int i) const;
    int soTuongRaTran() const;
    int soTuongSong() const;
    int soTuongLoai(int loai) const;
    bool coTuongTrenSan() const;
    void tuyen(int loai);
    void datTuong(int o, int i);
    void goTuong(int o);
    void doiCho(int a, int b);
    void xoaDoiHinh();
    void nangCap(int mon);
    void dungBinh(int i);
    void hoiSinh(int i);
};
