#pragma once
#include <ostream>

// Lop gia tri (value type) cho diem so: nap chong toan tu de dung nhu so thuong.
// Rang buoc: diem khong bao gio am (am se duoc dua ve 0).
class Diem {
    int giaTri_{0};
public:
    explicit Diem(int v = 0) : giaTri_{v < 0 ? 0 : v} {}
    int giaTri() const { return giaTri_; }

    Diem operator+(const Diem& o) const { return Diem{giaTri_ + o.giaTri_}; }
    Diem operator-(const Diem& o) const { return Diem{giaTri_ - o.giaTri_}; }
    Diem operator*(int k) const { return Diem{giaTri_ * k}; }

    bool operator==(const Diem& o) const { return giaTri_ == o.giaTri_; }
    bool operator!=(const Diem& o) const { return !(*this == o); }
    bool operator<(const Diem& o) const { return giaTri_ < o.giaTri_; }
    bool operator>(const Diem& o) const { return o < *this; }
    bool operator<=(const Diem& o) const { return !(o < *this); }
    bool operator>=(const Diem& o) const { return !(*this < o); }

    // Ham ban (friend): ve trai la ostream nen khong the la ham thanh vien.
    friend std::ostream& operator<<(std::ostream& os, const Diem& d) {
        return os << d.giaTri_;
    }
};
