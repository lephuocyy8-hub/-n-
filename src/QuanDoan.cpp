#include "QuanDoan.h"
#include "NgoaiLe.h"
#include <algorithm>
#include <set>
int PhienChoi::mauToiDa(int i) const {
    return tuong_.at(i)->layMauGoc() * (100 + 10 * capDo_[1]) / 100;
}
int PhienChoi::satThuong(int i) const {
    return tuong_.at(i)->layCongGoc() * (100 + 10 * capDo_[0]) / 100;
}

int PhienChoi::soTuongRaTran() const {
    return std::count_if(doi_.begin(), doi_.end(), [](int x) { return x != -1; });
}
int PhienChoi::soTuongSong() const {
    return std::count_if(tuong_.begin(), tuong_.end(),
                    [](const auto& t) { return t->conSong(); });
}
int PhienChoi::soTuongLoai(int loai) const {
    return std::count_if(tuong_.begin(), tuong_.end(),
                    [loai](const auto& t) { return t->layLoai() == loai; });
}
bool PhienChoi::coTuongTrenSan() const {
    for (int i : doi_)
        if (i >= 0 && tuong_[i]->conSong()) return true;
    return false;
}
void PhienChoi::tuyen(int loai) {
    if ((int)tuong_.size() >= SO_O || soTuongLoai(loai) >= 3)
        throw LoiTroChoi("Toi da 8 tuong, moi loai toi da 3");
    tuong_.push_back(taoNhanVat(loai));
}
void PhienChoi::datTuong(int o, int i) {
    if (o < 0 || o >= SO_O || i < 0 || i >= (int)tuong_.size())
        throw LoiDoiHinh("O hoac tuong khong hop le");
    if (!tuong_[i]->conSong()) throw LoiDoiHinh("Tuong da nga");

    // Tuong nay da dung trong doi hinh chua?
    bool dangRaTran = false;
    for (int x : doi_)
        if (x == i) dangRaTran = true;

    if (!dangRaTran && doi_[o] == -1 && soTuongRaTran() >= tang_ + 3)
        throw LoiDoiHinh("Vuot so tuong ra tran");

    // Kiem tra xong moi sua: go tuong khoi o cu roi dat vao o moi.
    for (int& x : doi_)
        if (x == i) x = -1;
    doi_[o] = i;
}
void PhienChoi::goTuong(int o) {
    if (o < 0 || o >= SO_O || doi_[o] == -1) throw LoiDoiHinh("O dang trong");
    doi_[o] = -1;
}
void PhienChoi::doiCho(int a, int b) {
    if (a < 0 || a >= SO_O || b < 0 || b >= SO_O || doi_[a] < 0 || doi_[b] < 0)
        throw LoiDoiHinh("Can chon hai o co tuong");
    int tam = doi_[a];
    doi_[a] = doi_[b];
    doi_[b] = tam;
}
void PhienChoi::xoaDoiHinh() {
    for (int& x : doi_)
        x = -1;
}
void PhienChoi::nangCap(int mon) {
    if (mon < 0 || mon >= 4 || luotNang_ == 0 || capDo_[mon] >= 3)
        throw LoiTrangBi("Khong the nang cap");
    int giapCu = capDo_[1];
    capDo_[mon]++;
    luotNang_--;
    if (mon == 1) {
        for (int i = 0; i < (int)tuong_.size(); i++) {
            int mauCu = tuong_[i]->layMauGoc() * (100 + 10 * giapCu) / 100;
            if (tuong_[i]->conSong())
                tuong_[i]->tangMau(mauToiDa(i) - mauCu, mauToiDa(i));
        }
    }
}
void PhienChoi::dungBinh(int i) {
    if (i < 0 || i >= (int)tuong_.size() || binhMau_ == 0 ||
        !tuong_[i]->conSong() || tuong_[i]->layMau() >= mauToiDa(i))
        throw LoiVatPham("Khong the dung binh mau");
    tuong_[i]->tangMau(lamTronLen(mauToiDa(i) * 0.5), mauToiDa(i));
    binhMau_--;
}
void PhienChoi::hoiSinh(int i) {
    if (i < 0 || i >= (int)tuong_.size() || thuocSinh_ == 0 ||
        tuong_[i]->conSong() || tuong_[i]->daDungHoiSinh())
        throw LoiVatPham("Khong the hoi sinh");
    tuong_[i]->datMau(lamTronLen(tuong_[i]->layMauGoc() * 0.5), mauToiDa(i));
    tuong_[i]->danhDauHoiSinh();
    thuocSinh_--;
}

// ----- Ghi du lieu co kiem tra rang buoc -----
void PhienChoi::datTen(const std::string& t) {
    if (!tenHopLe(t)) throw LoiTroChoi("Ten khong hop le");
    ten_ = t;
}
void PhienChoi::congLuot(int n) {
    if (n < 0) throw LoiTroChoi("So luot khong hop le");
    tongLuot_ += n;
}
void PhienChoi::diemDanh() {
    daThamGia_.assign(tuong_.size(), false);
    for (int i : doi_)
        if (i != -1) daThamGia_[i] = true;
}
void PhienChoi::nhanThuongTang() {
    if (tang_ >= SO_TANG) throw LoiTroChoi("Da het tang");
    luotNang_ += 2;
    binhMau_ = std::min(8, binhMau_ + 2);
    if (tang_ == 3) thuocSinh_ = std::min(4, thuocSinh_ + 2);
    if (tang_ == 4) thuocSinh_ = std::min(4, thuocSinh_ + 3);
    tang_++;
}
void PhienChoi::napChiSo(int tang, int luotNang, int binhMau, int thuocSinh,
                         int tongLuot) {
    if (tang < 1 || tang > SO_TANG || luotNang < 0 || luotNang > 10 ||
        binhMau < 0 || binhMau > 8 || thuocSinh < 0 || thuocSinh > 4 ||
        tongLuot < 0)
        throw LoiTroChoi("Chi so khong hop le");
    tang_ = tang;
    luotNang_ = luotNang;
    binhMau_ = binhMau;
    thuocSinh_ = thuocSinh;
    tongLuot_ = tongLuot;
}
void PhienChoi::napCapDo(const std::array<int, 4>& capDo) {
    for (int x : capDo)
        if (x < 0 || x > 3) throw LoiTrangBi("Cap trang bi sai");
    capDo_ = capDo;
}
// Doi hinh nap vao phai hop le: tuong ton tai, con song, khong trung, khong qua gioi han.
void PhienChoi::napDoiHinh(const std::array<int, SO_O>& doi) {
    std::set<int> daDung; // Moi tuong chi duoc xuat hien 1 lan
    for (int x : doi) {
        if (x == -1) continue;
        if (x < 0 || x >= (int)tuong_.size() || !tuong_[x]->conSong() ||
            !daDung.insert(x).second)
            throw LoiDoiHinh("Doi hinh sai");
    }
    if ((int)daDung.size() > tang_ + 3) throw LoiDoiHinh("Doi hinh qua so luong");
    doi_ = doi;
}
