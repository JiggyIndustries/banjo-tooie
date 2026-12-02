#include "ch/gobi/common.h"

void func_80800070_chgobicommon(Actor* arg0);
void func_808000EC_chgobicommon(Actor* arg0);
void func_808001AC_chgobicommon(Actor* arg0);

s16 D_80800200_chgobicommon[8] = {19, SFX_402_BANJO_LANDING_02, 22, 14000, 10, 230, 0, 0};
s16 D_80800210_chgobicommon[6] = {19, SFX_402_BANJO_LANDING_02, 22, 14000, 0, 0};
s16 D_8080021C_chgobicommon[8] = {19, SFX_49C_CROC_BITE, 22, 14000, 13, 217, 243, 0};
s16 D_8080022C_chgobicommon[6] = {19, SFX_5BB_UNKNOWN, 13, 243, 268, 0};
s16 D_80800238_chgobicommon[6] = {19, SFX_4CA_GOBI_CRYING, 13, 294, 320, 0};
f32 D_80800244_chgobicommon[4] = {0.43f, 0.48f, 0.56f, -1.0f};
f32 D_80800254_chgobicommon[4] = {0.65f, 0.775f, 0.9f, -1.0f};
s16 D_80800264_chgobicommon[6] = {19, SFX_4CA_GOBI_CRYING, 13, 294, 320, 0};
f32 D_80800270_chgobicommon[4] = {0.17f, 0.32f, 0.48f, -1.0f};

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
    if (!gcdialog_hasCurrentTextId()) {
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800238_chgobicommon, 0.03f);
    }
}

void func_808000EC_chgobicommon(Actor* arg0)
{
    if (!gcdialog_hasCurrentTextId()) {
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
