#include "ch/bottles/party.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
} BottlesPartyData;

#define BOTTLESPARTY_DATA(a) ((BottlesPartyData *) (a)->actorData)

void func_80800138_chbottlesparty(Actor* arg0);
void func_80800170_chbottlesparty(Actor* arg0);
void func_8080022C_chbottlesparty(Actor* arg0);

void func_8080005C_chbottlesparty(Actor* arg0);
void func_80800018_chbottlesparty(Actor* arg0);
s32 func_8080009C_chbottlesparty(Actor* arg0, s32 msg, s32 arg2);
void func_80800330_chbottlesparty(Actor* arg0);
void func_80800234_chbottlesparty(Actor* arg0);
s32 func_808003E4_chbottlesparty(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800410_chbottlesparty = {MARKER_0AC_DOOR, PROP_4F8_BOTTLES_PARTY_GRILL, ASSET_781_MODEL_JV_GRILL, 1, NULL, func_8080005C_chbottlesparty, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2052}}, NULL, NULL, 0, 0, func_80800018_chbottlesparty,
    actor_new, {{-32760, 9218}}, func_8080009C_chbottlesparty, NULL};
ActorData D_80800458_chbottlesparty = {MARKER_158_GENERIC, PROP_4F9_BOTTLES_PARTY_LIGHT, 0, 1, NULL, func_80800330_chbottlesparty, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_80800234_chbottlesparty, actor_new,
    {{-32768, 9218}}, func_808003E4_chbottlesparty, NULL};
f32 D_808004A0_chbottlesparty[4] = {267.0f, 267.0f, 267.0f, 133.5f};
subaddiedialog_UnkStruct0 D_808004B0_chbottlesparty = {FLAG2_67C_DIALOG_JV_BOTTLES_PARTY_REFUSE, 500, ASSET_154E_DIALOG_BOTTLES_PARTY_REFUSE_1, 0, 0x601, 0, 0, ZOOMBOX_SPRITE_0F_BOTTLES, 0, 12, 0, 0, 2};
s32 D_808004CC_chbottlesparty[4][3] = {{255, 0, 0}, {0, 255, 0}, {0, 0, 255}, {255, 255, 0}};
s32 D_808004FC_chbottlesparty[3] = {32, 32, 32};
Vec2f D_80800508_chbottlesparty[3] = {{0.0f, 0.0f}, {0.5f, 1.0f}, {1.0f, 0.0f}};

ActorData* chbottlesparty_entrypoint_0(void)
{
    return &D_80800410_chbottlesparty;
}
ActorData* chbottlesparty_entrypoint_1(void)
{
    return &D_80800458_chbottlesparty;
}
void func_80800018_chbottlesparty(Actor* arg0)
{
    if (!flag_getValue(FLAG_03B_KING_JINGALING_REVIVED)) {
        actor_mark_delete(arg0);
    } else {
        func_8010A800(arg0, 0);
    }
}

void func_8080005C_chbottlesparty(Actor* arg0)
{
    func_8080022C_chbottlesparty(arg0);
    if (arg0->unk70_10 == 1) {
        func_80800170_chbottlesparty(arg0);
    }
}

s32 func_8080009C_chbottlesparty(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            BOTTLESPARTY_DATA(arg0)->unk10 = 6.0f;
            func_80101FDC(arg0, 1);
            break;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_808004A0_chbottlesparty, arg0->scale);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            func_80800138_chbottlesparty(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800138_chbottlesparty(Actor* arg0)
{
    if (arg0->unk74_7 == 0x32) {
        func_80103140(arg0, ASSET_653_MODEL_JV_BOTTLES_PARTY_GRILL, 0);
    }
}

void func_80800170_chbottlesparty(Actor* arg0)
{
    if (!flag_getValue(FLAG_043_CK_HAG_1_DEFEATED)) {
        if (!flag_getValue(FLAG2_67C_DIALOG_JV_BOTTLES_PARTY_REFUSE)) {
            _subaddiedialog_entrypoint_7(arg0, arg0->position, &D_808004B0_chbottlesparty);
        } else if (character_includedInTransformMask(character_getActiveIndex(), 0x601) && func_8010CAC0(arg0->position, 0x1F4) && timer_reachedZero_dupe(&BOTTLESPARTY_DATA(arg0)->unk10)) {
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_154F_DIALOG_BOTTLES_PARTY_REFUSE_2, 4, NULL, ZOOMBOX_SPRITE_0F_BOTTLES);
            func_80101FDC(arg0, 2);
        }
    }
}

void func_8080022C_chbottlesparty(Actor* arg0)
{
}
void func_80800234_chbottlesparty(Actor* arg0)
{
    if (!flag_getValue(FLAG_03B_KING_JINGALING_REVIVED) || flag_getValue(FLAG_043_CK_HAG_1_DEFEATED)) {
        actor_mark_delete(arg0);
    } else {
        BOTTLESPARTY_DATA(arg0)->unk14 = rand_fBounded(0.4f, 0.6f);
        arg0->unk58 = rand_fBounded(0.0f, BOTTLESPARTY_DATA(arg0)->unk14);
        arg0->unk6C_0 = arg0->unk74_7 - 0x32;
        if (arg0->unk6C_0 >= 5) {
            arg0->unk6C_0 = 0;
        }
        arg0->actorData[4] = light_createNew();
        func_800C8E54(arg0->actorData[4], arg0->scale * 300.0f, arg0->scale * 600.0f);
        light_setPosition(arg0->actorData[4], arg0->position);
    }
}

void func_80800330_chbottlesparty(Actor* arg0)
{
    s32 color[3];
    f32 pos[3];
    f32 pad;
    f32 t;

    if (arg0->actorData[4] != 0) {
        t = func_800F3780(ml_quotient_fractional_f(arg0->unk58, BOTTLESPARTY_DATA(arg0)->unk14), D_80800508_chbottlesparty, 3);
        func_80103DFC(arg0, pos);
        func_800F3214(color, D_808004FC_chbottlesparty, D_808004CC_chbottlesparty[arg0->unk6C_0], t);
        light_setColors(arg0->actorData[4], color);
        arg0->unk58 += time_getDelta();
    }
}

s32 func_808003E4_chbottlesparty(Actor* arg0, s32 msg, s32 arg2)
{
    return FALSE;
}
