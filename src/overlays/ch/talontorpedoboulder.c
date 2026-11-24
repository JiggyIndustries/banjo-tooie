#include "ch/talontorpedoboulder.h"

typedef struct {
    /* 0x0 */ s16 index;
    /* 0x2 */ s16 value;
} TalonTorpedoBoulderEntry;

s32 func_808001CC_chtalontorpedoboulder(Actor* arg0);
s32 func_808001F8_chtalontorpedoboulder(Actor* arg0);

typedef struct {
    s16 id;
    s16 val;
} TalonEntry;

void func_80800194_chtalontorpedoboulder(Actor* arg0, void* arg1);
void func_8080000C_chtalontorpedoboulder(Actor* arg0);
s32 func_80800070_chtalontorpedoboulder(Actor* arg0, s32 msg, s32 arg2);

s32 D_80800240_chtalontorpedoboulder[29] = {0x4100016, 0x8000001D, 0x9DD002B, 0x8000A00, 0x220180, 0x2000480, 0x6000015, 38,
    0x190000, 0x7002D, 0x320064, 0x20DEA7, 0x71C0000A, 0xFF9C0019, 0xFF9C0064, 0x4B0064,
    0x41A0F10, 0x1D092F, 0x140016, 0x8586002D, 0x1900258, 0x1BFCE0, 0xFDA80022, 0xB300CC,
    0xB300B3, 0x1E0032, 0x32000D, 0x4B0F1A, 0};
ActorData D_808002B4_chtalontorpedoboulder = {267, 1138, 0x92A, 1, NULL, func_80102EC0, func_80105834, func_80800194_chtalontorpedoboulder,
    0, 0, 0.0f, 0, 0, {{16384, 2048}}, NULL, func_80108ED0, 0, 0, func_8080000C_chtalontorpedoboulder,
    func_80107C2C, {{-32760, 3088}}, func_80800070_chtalontorpedoboulder, 0, 0};
s32 D_808002FC_chtalontorpedoboulder[6] = {0x1B0013, 0x413000A, 0xE60016, 0x6D600001, 0x4E209C4, 0};
TalonTorpedoBoulderEntry D_80800314_chtalontorpedoboulder[1] = {{0, 2}};
TalonEntry D_80800318_chtalontorpedoboulder[2] = {0x0, 0x0, 0x0, 0x0};

ActorData* chtalontorpedoboulder_entrypoint_0()
{
    return &D_808002B4_chtalontorpedoboulder;
}

void func_8080000C_chtalontorpedoboulder(Actor* arg0)
{
    s32 flag;

    flag = func_808001CC_chtalontorpedoboulder(arg0);
    if (flag && flag_getValue(flag)) {
        actor_mark_delete(arg0);
    } else {
        func_80102FDC(arg0, arg0->scale + arg0->scale);
    }
}

s32 func_80800070_chtalontorpedoboulder(Actor* arg0, s32 msg, s32 arg2)
{
    s32 flag;
    s32 value;
    Actor* actor;

    switch (msg) {
        case 0x40:
            flag = func_808001CC_chtalontorpedoboulder(arg0);
            value = func_808001F8_chtalontorpedoboulder(arg0);
            _chexploder_entrypoint_3(arg0, arg0->position, 0xF);
            func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800240_chtalontorpedoboulder);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808002FC_chtalontorpedoboulder);
            if (flag) {
                flag_setValueTrue(flag);
            }
            if (value != -1) {
                _capod_entrypoint_13(arg0->unk0, NULL, value, 0x10);
            }
            break;

        case 0x90:
            actor = func_80106790(func_80101080());
            _chexploder_entrypoint_9(actor, 1, 2);
            _chexploder_entrypoint_9(actor, 2, 0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800194_chtalontorpedoboulder(Actor* arg0, void* arg1)
{
    func_800DF744(2, 1);
    func_80101870(arg0, arg1);
}

s32 func_808001CC_chtalontorpedoboulder(Actor* arg0)
{
    s32 index;

    index = arg0->unk74_7 - 0x32;
    if (index < 0 || index >= 5) {
        return 0;
    }
    return index + 0x3EF;
}

s32 func_808001F8_chtalontorpedoboulder(Actor* arg0)
{
    s32 i;

    for (i = 0; i < 1; i++) {
        if (arg0->unk74_7 - 0x32 == D_80800314_chtalontorpedoboulder[i].index) {
            return D_80800314_chtalontorpedoboulder[i].value;
        }
    }
    return -1;
}
