#include "ch/gobi/common.h"

void func_80800070_chgobicommon(Actor* arg0);
void func_808000EC_chgobicommon(Actor* arg0);
void func_808001AC_chgobicommon(Actor* arg0);

u32 D_80800200_chgobicommon[4] = {0x130402, 0x1636B0, 0xA00E6, 0};
u32 D_80800210_chgobicommon[3] = {0x130402, 0x1636B0, 0};
u32 D_8080021C_chgobicommon[4] = {0x13049C, 0x1636B0, 0xD00D9, 0xF30000};
u32 D_8080022C_chgobicommon[3] = {0x1305BB, 0xD00F3, 0x10C0000};
u32 D_80800238_chgobicommon[3] = {0x1304CA, 0xD0126, 0x1400000};
u32 D_80800244_chgobicommon[4] = {0x3EDC28F6, 0x3EF5C28F, 0x3F0F5C29, 0xBF800000};
u32 D_80800254_chgobicommon[4] = {0x3F266666, 0x3F466666, 0x3F666666, 0xBF800000};
u32 D_80800264_chgobicommon[3] = {0x1304CA, 0xD0126, 0x1400000};
u32 D_80800270_chgobicommon[4] = {0x3E2E147B, 0x3EA3D70A, 0x3EF5C28F, 0xBF800000};

void chgobicommon_entrypoint_0(Actor* arg0)
{
    switch (func_801022E4(arg0)) {
        case 0x221:
            func_80800070_chgobicommon(arg0);
            break;

        case 0x222:
            func_808000EC_chgobicommon(arg0);
            break;

        case 0x223:
            func_808001AC_chgobicommon(arg0);
            break;
    }
}

void func_80800070_chgobicommon(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_8080021C_chgobicommon, D_80800244_chgobicommon);
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_8080022C_chgobicommon, D_80800254_chgobicommon);
    if (!func_800C0638()) {
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800238_chgobicommon, 0.03f);
    }
}

void func_808000EC_chgobicommon(Actor* arg0)
{
    if (!func_800C0638()) {
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80800264_chgobicommon, D_80800270_chgobicommon);
    }
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800200_chgobicommon, 0.26f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800210_chgobicommon, 0.41f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800200_chgobicommon, 0.55f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800200_chgobicommon, 0.62f);
}

void func_808001AC_chgobicommon(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800200_chgobicommon, 0.65f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800210_chgobicommon, 0.0f);
}
