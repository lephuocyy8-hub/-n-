#pragma once
#include <stdexcept>
#include <string>

// Cac loi rieng giup biet thao tac nao khong hop le.
class LoiTroChoi : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};
class LoiDoiHinh : public LoiTroChoi {
public:
    using LoiTroChoi::LoiTroChoi;
};
class LoiVatPham : public LoiTroChoi {
public:
    using LoiTroChoi::LoiTroChoi;
};
class LoiTrangBi : public LoiTroChoi {
public:
    using LoiTroChoi::LoiTroChoi;
};
class LoiTepLuu : public LoiTroChoi {
public:
    using LoiTroChoi::LoiTroChoi;
};
