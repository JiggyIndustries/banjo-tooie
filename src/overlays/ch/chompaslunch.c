#include "ch/chompaslunch.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 pad8[2];
} ChompasLunchVariant;

void func_8080017C_chchompaslunch(Actor* arg0);
void func_80800250_chchompaslunch(Actor* arg0);
void func_8080037C_chchompaslunch(Actor* arg0);

void func_80800070_chchompaslunch(Actor* arg0);
void func_8080000C_chchompaslunch(Actor* arg0);
s32 func_80800118_chchompaslunch(Actor* arg0, s32 msg, s32 arg2);

u32 D_808003C0_chchompaslunch[8] = {0x0,        0x0,       0x40800000, 0x2EE0001,
                                    0x3FB33333, 0x2EF0002, 0x3F28F5C3, 0x2F00001};
ActorData D_808003E0_chchompaslunch = {344, 1281, 0x7EE, 1, D_808003C0_chchompaslunch, func_80800070_chchompaslunch, func_80102EC0,
    func_801018A4, 0, 0, 0.0f, 0, 0, {{0, 296}}, NULL, NULL, 0, 0, func_8080000C_chchompaslunch,
    func_80107C2C, {{-32768, 1026}}, func_80800118_chchompaslunch, 0, 0};
ChompasLunchVariant D_80800428_chchompaslunch[3] = {{1, 1, 1, 3, {0, 0}}, {2, 2, 2, 1, {0, 0}}, {3, 2, 2, 2, {0, 0}}};
u32 D_8080044C_chchompaslunch[3] = {0x130417, 0xD00C0, 0xD90000};
u32 D_80800458_chchompaslunch[4] = {0x3F23D70A, 0x3F3AE148, 0x3F51EB85, 0xBF800000};
f32 D_80800468_chchompaslunch[4] = {0.0f, 0.23f, 0.32f, 0.42f};
f32 D_80800478_chchompaslunch[4] = {0.9f, 1.1f, 1.05f, 1.0f};
s16 D_80800488_chchompaslunch[4] = {1470, 1468, 1469, 1469};
s16 D_80800490_chchompaslunch[4] = {32000, 22000, 22000, 22000};
s16 D_80800498_chchompaslunch[6] = {774, 1, 200, 3000, 7, 0};
u32 D_808004A4_chchompaslunch[7] = {0x1305B6, 0xD00F3, 0x10C0018, 0, 0, 0, 0};

ActorData* chchompaslunch_entrypoint_0()
{
    return &D_808003E0_chchompaslunch;
}

void func_8080000C_chchompaslunch(Actor* arg0)
{
    if (!_glcutDll_entrypoint_20()) {
        actor_mark_delete(arg0);
    }
    arg0->unk58 = 8.0f;
    arg0->unk6C_0 = rand_iBounded(0, 3);
}

void func_80800070_chchompaslunch(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 1:
            func_80800250_chchompaslunch(arg0);
            if (timer_reachedZero(&arg0->unk58)) {
                func_80102424(arg0, 2);
            }
            break;

        case 2:
            func_8080037C_chchompaslunch(arg0);
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 3);
            }
            break;

        case 3:
            func_80105230(arg0, NULL);
            break;
    }
}

s32 func_80800118_chchompaslunch(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x1F:
            func_8080017C_chchompaslunch(arg0);
            break;

        case 0xBC:
            actor_mark_delete(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080017C_chchompaslunch(Actor* arg0)
{
    func_801015D0(arg0);
    func_800DF744(4, D_80800428_chchompaslunch[arg0->unk6C_0].unk0);
    func_800DF744(5, D_80800428_chchompaslunch[arg0->unk6C_0].unk2);
    func_800DF744(6, D_80800428_chchompaslunch[arg0->unk6C_0].unk4);
    func_800DF744(7, 0);
    func_800DF744(8, D_80800428_chchompaslunch[arg0->unk6C_0].unk6);
}

void func_80800250_chchompaslunch(Actor* arg0)
{
    s32 i;

    if (arg0->unk5F == 0) {
        arg0->unk5F = func_800C4350(0, arg0->position, D_80800498_chchompaslunch);
    }
    for (i = 0; i < 4; i++) {
        if (func_80101E14(arg0, D_80800468_chchompaslunch[i])) {
            func_800C301C(arg0->unk5F, D_80800488_chchompaslunch[i]);
            func_800C31DC(arg0->unk5F, D_80800478_chchompaslunch[i] + rand_fBounded(-0.02f, 0.02f));
            func_800C3058(arg0->unk5F, D_80800490_chchompaslunch[i]);
            func_800C3BDC(arg0->unk5F);
            break;
        }
    }
    if (arg0->unk6C_0 == 0) {
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_8080044C_chchompaslunch, D_80800458_chchompaslunch);
    }
}

void func_8080037C_chchompaslunch(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808004A4_chchompaslunch, 0.0f);
}
