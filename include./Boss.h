#pragma once

// Boss: du lieu private, chi doi mau qua chiuSatThuong().
class Boss {
    int mau_, cong_;
public:
    Boss(int mau, int cong);
    int mau() const { return mau_; }
    int cong() const { return cong_; }
    bool conSong() const { return mau_ > 0; }
    void chiuSatThuong(int st) { mau_ = (st >= mau_) ? 0 : mau_ - st; }
};
Boss layBoss(int tang);
