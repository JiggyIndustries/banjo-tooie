#include "ch/wallsnakebaddy.h"

void func_80800000_chwallsnakebaddy(Actor* arg0);
void func_8080027C_chwallsnakebaddy(Actor* arg0, GraphicsBuffers* gfx);
void func_80800650_chwallsnakebaddy(Actor* arg0);
s32 func_808005D8_chwallsnakebaddy(Actor* arg0, s32 msg, s32 arg2);

u32 D_808006A0_chwallsnakebaddy[16] = {
    0x0,        0x0,       0x400CCCCD, 0x1A50044, 0x400CCCCD, 0x1A50002, 0x400CCCCD, 0x1A60002,
    0x402CCCCD, 0x1A40002, 0x402CCCCD, 0x1AB0002, 0x0,        0x0,       0x0,        0x0};
u32 D_808006E0_chwallsnakebaddy[5] = {0x10000, 0x0, 0x0, 0x60004, 0x70000};
s32 D_808006F4_chwallsnakebaddy[3] = {0x1304B7, 0x167D00, 0};
s32 D_80800700_chwallsnakebaddy[4] = {0x1304B6, 0x167D00, 0xD00F3, 0x10C0000};
s32 D_80800710_chwallsnakebaddy[4] = {0x1304B7, 0x167FF8, 0xA00CC, 0};
s32 D_80800720_chwallsnakebaddy[12] = {0x1D09DD, 0x2B0199, 0x1CC0022, 0x1800200, 0x2000280, 0x150000, 0x260019, 7, 0x2CFFCE,
    0xAFFCE, 0x320032, 0x320000};
s16 D_80800750_chwallsnakebaddy[6] = {1760, 1761, 1762, 1764, 1763, 0};
u8 D_8080075C_chwallsnakebaddy[8] = {8, 2, 2, 2, 1, 0, 0, 0};
s32 D_80800764_chwallsnakebaddy[10] = {0x2B0200, 0x280002D, 0x15E01C2, 0x2700C8, 0xC80190, 0x190001B, 0xFC18FCE0, 0x2300CC, 0xC0014, 0};
s32 D_8080078C_chwallsnakebaddy[3] = {0xC0064, 0x20468E, 0xBE0000};
s32 D_80800798_chwallsnakebaddy[1] = {0x5F960AE6};
s32 D_8080079C_chwallsnakebaddy[3] = {0x13041F, 0x164268, 0};
s32 D_808007A8_chwallsnakebaddy[3] = {0x130415, 0x164268, 0};
void *D_808007B4_chwallsnakebaddy = (void *) 0x01590111;
static u32 D_808007B4_chwallsnakebaddy_rest[18] = {0x6660001,
                                                   (u32) &D_808006A0_chwallsnakebaddy,
                                                   (u32) func_80800000_chwallsnakebaddy,
                                                   (u32) func_80105834,
                                                   (u32) func_8080027C_chwallsnakebaddy,
                                                   0x7D00000,
                                                   0x0,
                                                   0x0,
                                                   0x22,
                                                   0x0,
                                                   (u32) func_80108ED0,
                                                   0x0,
                                                   (u32) func_80800650_chwallsnakebaddy,
                                                   (u32) func_80107C2C,
                                                   0x80302411,
                                                   (u32) func_808005D8_chwallsnakebaddy,
                                                   (u32) &D_808006E0_chwallsnakebaddy,
                                                   0x0};

void func_80800000_chwallsnakebaddy(Actor* arg0)
{
    f32 playerY;

    switch (arg0->unk70_10) {
        case 1:
            if (arg0->unk58 > 0.0f) {
                arg0->unk58 -= time_getDelta();
                break;
            }
            playerY = func_800F5F7C(character_getActiveIndex());
            if ((arg0->unk64_29 && _subaddiejoy_entrypoint_6(arg0, 1) == 1) || (!arg0->unk64_29 && func_8010CA74(arg0->position, arg0->unk74_7))) {
                if ((playerY <= arg0->position[1]) ? (arg0->position[1] - 500.0f <= playerY) : (playerY <= arg0->position[1] + 360.0f)) {
                    func_80102424(arg0, (playerY <= arg0->position[1]) ? 2 : 3);
                    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808006F4_chwallsnakebaddy);
                }
            }
            break;

        case 2:
        case 3:
            if (func_80101E14(arg0, 0.18f) || func_80101E14(arg0, 0.31f)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800700_chwallsnakebaddy);
            }
            if (func_80101E14(arg0, 0.6f)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800710_chwallsnakebaddy);
            }
            if (func_80101E14(arg0, 0.999f)) {
                func_80102424(arg0, 1);
                arg0->unk58 = 0.4f;
            }
            break;

        case 4:
        case 5:
            if (func_80101DDC(arg0)) {
                func_80107070(arg0, 3);
            }
            if (func_80101F24(arg0) > 0.7f) {
                arg0->unk64_19 = FALSE;
            }
            break;
    }
}

void func_8080027C_chwallsnakebaddy(Actor* arg0, GraphicsBuffers* gfx)
{
    s32 handle2;
    s32 state;
    f32 pos[3];
    s32 i;
    s32 handle;
    s32 hit;

    state = arg0->unk70_10;
    hit = (state == 4 || state == 5) ? TRUE : FALSE;
    func_800DF744(3, (state == 1 || func_801072A8(arg0)) ? FALSE : TRUE);
    func_800DF744(4, hit ^ 1);
    func_800DF744(5, hit);
    func_80101870(arg0, gfx);
    if (arg0->unk7C_12) {
        if (arg0->unk64_20) {
            arg0->unk64_20 = FALSE;
            arg0->unk64_19 = TRUE;
            func_800DBEFC((void*)func_80104130(), 4, pos);
            for (i = 0; i < 5; i++) {
                handle = func_800B53A4(D_8080075C_chwallsnakebaddy[i]);
                func_800BA670((unkStruct800BA198*)handle, D_80800750_chwallsnakebaddy[i]);
                func_800BABB8(handle, pos, pos, arg0->scale, D_80800764_chwallsnakebaddy);
                func_800BA22C(handle, D_8080075C_chwallsnakebaddy[i]);
            }
            handle = func_800B53A4(5);
            func_800BABB8(handle, pos, NULL, arg0->scale, D_80800720_chwallsnakebaddy);
            func_800BABB8(handle, pos, NULL, arg0->scale, D_8080078C_chwallsnakebaddy);
            func_800BA22C(handle, 5);
        }
        if (arg0->unk64_19) {
            if (func_801072A8(arg0)) {
                arg0->unk64_19 = FALSE;
            }
            func_800DBEFC((void*)func_80104130(), 4, pos);
            if ((func_8001211C() & 1) == 1) {
                handle2 = func_800B53A4(1);
                func_800BABB8(handle2, pos, NULL, arg0->scale * 0.35f, D_80800720_chwallsnakebaddy);
                func_800BAB80(handle2, D_80800798_chwallsnakebaddy);
                func_800BA22C(handle2, 1);
            }
        }
    }
}

void func_808004FC_chwallsnakebaddy(Actor* arg0, s32 arg1)
{
    s32 pos[3];

    arg0->unk64_20 = TRUE;
    actor_disableCollision(arg0);
    func_80102424(arg0, (arg0->unk70_10 == 2) ? 4 : 5);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_8080079C_chwallsnakebaddy);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808007A8_chwallsnakebaddy);
    if (func_8010A430(arg0)) {
        ml_vec3f_copy((f32*)pos, arg0->position);
        ml_translateAngleDist((f32*)pos, arg0->rotation[1], 60.0f);
        _chbaddiesetup_entrypoint_5((s32)_chbaddiesetup_entrypoint_10, 3, pos[0], pos[1], pos[2], *(s32*)&arg0->rotation[1]);
    }
}

s32 func_808005D8_chwallsnakebaddy(Actor* arg0, s32 msg, s32 arg2)
{
    f32 vec[3];

    switch (msg) {
        case 0x40:
            func_808004FC_chwallsnakebaddy(arg0, *(s32*)&arg2);
            break;

        case 0x97:
            ml_vec3f_getVecFromYaw(vec, arg0->rotation[1], 150.0f);
            func_80101010(vec);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800650_chwallsnakebaddy(Actor* arg0)
{
    func_80105010(arg0);
}

ActorData* chwallsnakebaddy_entrypoint_0()
{
    return &D_808007B4_chwallsnakebaddy;
}
