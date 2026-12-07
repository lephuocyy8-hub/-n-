#include "Boss.h"
#include "QuyTac.h"
#include "NgoaiLe.h"
Boss::Boss(int mau, int cong) : mau_{mau}, cong_{cong} {
    if (mau <= 0 || cong <= 0) throw LoiTroChoi("Chi so boss khong hop le");
}
Boss layBoss(int tang) {
    if (tang < 1 || tang > SO_TANG) throw LoiTroChoi("Tang boss khong hop le");
    return Boss{MAU_BOSS[tang - 1], CONG_BOSS[tang - 1]};
}
