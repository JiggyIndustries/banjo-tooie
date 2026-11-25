#include "ch/linkpipefan.h"

#define LINKPIPEFAN_DATA(a) ((LinkPipeFanData*)((a)->actorData))

void func_808003B4_chlinkpipefan(Actor* this, s32 state);

void func_80800080_chlinkpipefan(Actor* this);
void func_80800000_chlinkpipefan(Actor* this);
s32 func_80800638_chlinkpipefan(Actor* this, s32 msg, s32 arg2);

s16 D_80800910_chlinkpipefan[2] = {19, 1193};
s32 D_80800914_chlinkpipefan[2] = {0x165DC0, 0x1B0000};
s16 D_8080091C_chlinkpipefan[2] = {29, 2525};
s32 D_80800920_chlinkpipefan[16] = {0x2B0400, 0x6000022, 0x2000280, 0x6000800, 0x150000,
    0x260019, 7, 0x2CFFEC, 0x14FFEC, 0x140028, 0x140020, 0x60606080, 0xAFFEC, 0xFFCEFFEC,
    0x140032, 0x140000};
s16 D_80800960_chlinkpipefan[2] = {29, 2521};
s32 D_80800964_chlinkpipefan[12] = {0x1B00C8, 0x190000E, 0x320096, 0x150000, 0xFD002B,
    0x4000600, 0x20DEDE, 0xFFDE0022, 0xC0019, 0x190026, 0x2D00C8, 0x1900000};
s16 D_80800994_chlinkpipefan[2] = {19, 1224};
s32 D_80800998_chlinkpipefan[2] = {0x166D60, 0x1B0000};
s16 D_808009A0_chlinkpipefan[2] = {19, 1323};
s32 D_808009A4_chlinkpipefan[2] = {0x164E20, 0x1B0000};
s16 D_808009AC_chlinkpipefan[2] = {19, 1184};
s32 D_808009B0_chlinkpipefan[2] = {0x166D60, 0x1B0000};
s16 D_808009B8_chlinkpipefan[2] = {19, 1350};
s32 D_808009BC_chlinkpipefan[3] = {0xA0080, 0x166D60, 0x1B0000};
ActorData D_808009C8_chlinkpipefan = {307, 668, 0x6F1, 2, NULL, func_80800080_chlinkpipefan, func_80105834, func_801018A4,
    0x1770, 0, 0.0f, 0, 0, {{130, 4096}}, NULL, func_80108ED0, 0, 0, func_80800000_chlinkpipefan,
    func_80107C2C, {{-32768, 1024}}, func_80800638_chlinkpipefan, NULL};

void func_80800000_chlinkpipefan(Actor* this)
{
    if ((s32)this->unk74_7 < 0x33 || (s32)this->unk74_7 >= 0x3A) {
        func_800FFA88(this->unk0);
    }
    if (flag_getValue(this->unk74_7 + FLAG_15C_DOUBLOON_NEAR_CAVE_OPPOSITE_ENTRANCE_4)) {
        func_800FFA88(this->unk0);
    }
    LINKPIPEFAN_DATA(this)->timer = 1.5f;
}

void func_80800080_chlinkpipefan(Actor* this)
{
    switch (this->unk70_10) {
        case 1:
            this->rotation[2] = func_800F1FF0(this->rotation[2], 0.0f, 0.1f, 0.1f, 3.0f);
            break;

        case 2:
            if (timer_reachedValueInc(&LINKPIPEFAN_DATA(this)->timer, 1.5f)) {
                this->unk54 = 450.0f;
            } else {
                this->unk54 = ml_map_f(LINKPIPEFAN_DATA(this)->timer, 1.5f, 0, 450.0f, 0);
            }
            break;

        case 3:
            if (timer_reachedValueDec(&LINKPIPEFAN_DATA(this)->timer, 0.75f)) {
                if (timer_reachedZero_dupe(&this->unk58)) {
                    func_808003B4_chlinkpipefan(this, 2);
                }
            } else {
                this->unk54 = ml_map_f(LINKPIPEFAN_DATA(this)->timer, 1.5f, 0, 450.0f, 0);
            }
            break;

        case 4:
            if (timer_reachedZero_dupe(&LINKPIPEFAN_DATA(this)->timer)) {
                this->unk54 = 0.0f;
                if (timer_reachedZero_dupe(&this->unk58)) {
                    func_808003B4_chlinkpipefan(this, 2);
                }
            } else {
                this->unk54 = ml_map_f(LINKPIPEFAN_DATA(this)->timer, 1.5f, 0, 450.0f, 0);
            }
            break;
    }
    LINKPIPEFAN_DATA(this)->prevYaw = this->rotation[2];
    this->rotation[2] = ml_normalizeAngle_f(this->rotation[2] + time_getDelta() * this->unk54);
    if (ml_remainder_f(LINKPIPEFAN_DATA(this)->prevYaw, 90.0f) > ml_remainder_f(this->rotation[2], 90.0f) && this->unk54 > 225.0f) {
        func_800C4208(0x3FF, ml_map_f(this->unk54, 225.0f, 450.0f, 0.3f, 0.6f) + rand_fBounded(-0.05f, 0.05f), 0x4A38, this->position, 200.0f, 1500.0f);
    }
    if (this->unk54 != 0.0f) {
        _subaddieaudioloop_entrypoint_4(this, this->position, 1, D_80800910_chlinkpipefan);
        _subaddieaudioloop_entrypoint_0(this, ml_map_f(this->unk54, 225.0f, 450.0f, 0.4f, 0.8f));
    }
    if (this->unk6C_0) {
        this->unk6C_0--;
    }
    if (func_801065A4(this)) {
        _glid_entrypoint_0(func_801065A4(this), 1, _chlinkpipefan_entrypoint_0, this->unk0);
    }
    func_8010A654(this, this->unk70_10 == 4);
}

void func_808003B4_chlinkpipefan(Actor* this, s32 state)
{
    switch (state) {
        case 1:
            this->rotation[2] = ml_remainder_f(this->rotation[2], 90.0f);
            if (this->rotation[2] > 45.0f) {
                this->rotation[2] = 90.0f - this->rotation[2];
            }
            flag_setValueTrue(this->unk74_7 + FLAG_15C_DOUBLOON_NEAR_CAVE_OPPOSITE_ENTRANCE_4);
            func_800BBCB8(this->position, this->position, 1.0f, 4, D_8080091C_chlinkpipefan);
            func_800BBCB8(this->position, this->position, 1.0f, 10, D_80800960_chlinkpipefan);
            _subaddieaudioquick_entrypoint_2(this, this->position, D_80800994_chlinkpipefan);
            _chskeletonexplode_entrypoint_7(this, this->position);
            break;

        case 2:
            func_80101FDC(this, state);
            break;

        case 3:
            func_80101FDC(this, state);
            this->unk58 = 5.0f;
            break;

        case 4:
            this->unk58 = 5.0f;
            if ((s32)this->unk70_10 != 4) {
                _subaddieaudioquick_entrypoint_2(this, this->position, D_808009A0_chlinkpipefan);
                func_80101FDC(this, state);
            }
            break;
    }
}

void chlinkpipefan_entrypoint_0(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4)
{
    Vtx* end;
    u8 alpha;

    alpha = func_800F12D4(func_80106790(arg4)->unk54, 225.0f, 450.0f, 0.0f, 255.0f);
    for (end = dst + count; dst < end; dst++) {
        dst->v.cn[3] = alpha;
    }
}

s32 func_80800638_chlinkpipefan(Actor* this, s32 msg, s32 arg2)
{
    Actor* other;

    switch (msg) {
        case EVENT_3E_ACTOR_TOUCHED:
            if (this->unk70_10 != 4) {
                if ((s32)this->unk0->unk18_17 == 0xF) {
                    func_800F79DC(character_getActiveIndex(), 6, this->unk0);
                    return TRUE;
                }
                if (this->unk0->unk18_17 == 1) {
                    func_800F79DC(character_getActiveIndex(), 3, this->unk0);
                }
            }
            return TRUE;

        case 0x3F:
            if (func_80106790(*(Unk80132ED0**)&arg2)->unk6C_9 == 0x15C) {
                func_808003B4_chlinkpipefan(this, 4);
            } else if (this->unk0->unk18_17 == 1 && this->unk70_10 != 4) {
                func_808003B4_chlinkpipefan(this, 3);
            }
            if (this->unk6C_0 == 0) {
                if (this->unk70_10 == 4) {
                    _subaddieaudioquick_entrypoint_2(this, this->position, D_808009B8_chlinkpipefan);
                } else {
                    _subaddieaudioquick_entrypoint_2(this, this->position, D_808009AC_chlinkpipefan);
                }
            }
            this->unk6C_0 = 8;
            return TRUE;

        case 0x40:
            if (this->unk70_10 == 4 && this->unk54 <= 45.0f) {
                func_808003B4_chlinkpipefan(this, 1);
            }
            return TRUE;

        case EVENT_1F_ACTOR_ONSCREEN:
            func_801015D0(this);
            func_800DF6BC(ml_map_f(this->unk54, 0.0f, 225.0f, 255.0f, 0.0f), 0xFF);
            func_800DF744(1, 1);
            return TRUE;

        case 0xF:
            other = func_80106790(func_80101080());
            _chskeletonexplode_entrypoint_3(other, 1, 0);
            _chskeletonexplode_entrypoint_4(other, 7);
            _chskeletonexplode_entrypoint_5(other, ml_map_f(this->unk54, 0.0f, 225.0f, 255.0f, 0.0f));
            func_800FFA88(this->unk0);
            return TRUE;
    }
    return FALSE;
}

ActorData* chlinkpipefan_entrypoint_1()
{
    return &D_808009C8_chlinkpipefan;
}
