#include "ch/blackeye.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} BlackeyeData;

#define BLACKEYE_DATA(a) ((BlackeyeData*)(a)->actorData)

void func_80800838_chblackeye(Actor* arg0);
void func_80800444_chblackeye(Actor* arg0);
void func_808003C0_chblackeye(Actor* arg0);
s32 func_80800BC4_chblackeye(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_80800DE0_chblackeye[4] = {{0.0f, 0, 0}, {17.5f, ASSET_151_ANIM_CAPTAIN_BLACKEYE_IDLE, 65}, {9.0f, ASSET_152_ANIM_CAPTAIN_BLACKEYE_UNKNOWN, 66}, {5.8f, ASSET_153_ANIM_CAPTAIN_BLACKEYE_IDLE_2, 65}};
s16 D_80800E00_chblackeye[8] = {19, SFX_541_CAPTAIN_BLACKEYE_IDLE_1, 13, 243, 268, 24, 0, 0};
s16 D_80800E10_chblackeye[8] = {19, SFX_53D_SECRET_EGG_BOUNCE, 13, 243, 268, 24, 0, 0};
s16 D_80800E20_chblackeye[24] = {
    19, SFX_545_CAPTAIN_BLACKEYE_BREAK, 13, 243, 268, 24, 0, 0, 19, SFX_543_UNKNOWN, 13, 166, 192, 24, 0, 0, 19, SFX_540_BLUBBER_TALK_2, 24, 0, 19, SFX_53E_UNKNOWN,
    24, 0
};
s16 D_80800E50_chblackeye[8] = {19, SFX_542_CAPTAIN_BLACKEYE_IDLE_2, 13, 243, 268, 22, 22000, 0};
s16 D_80800E60_chblackeye[4] = {19, SFX_53F_SECRET_EGG_IDLE, 24, 0};
s16 D_80800E68_chblackeye[12] = {33, 13, 217, 243, 25, 6000, 7000, 1, 100, 250, 0, 0};
s16 D_80800E80_chblackeye[16] = {19, SFX_486_BOILING_AND_BUBBLING, 13, 192, 217, 21, 12, 204, 51, 25, 6000, 7000, 1, 100, 250, 0};
s16 D_80800EA0_chblackeye[6] = {SFX_540_BLUBBER_TALK_2, SFX_42B_POOP_NOISE, SFX_558_BLUBBER_TALKING_3, SFX_559_BLUBBER_TALKING_4, SFX_557_BLUBBER_TALKING_1, 0};
f32 D_80800EAC_chblackeye[3] = {-728.0f, 0.0f, -2621.0f};
s16 D_80800EB8_chblackeye[20] = {29, ASSET_9DA_SPRITE_WATER_DROP, 32, -1, -332, 27, -500, -500, 7, 1, 21, 0, 204, 43, 512, 512, 22, 4096, 1050, 0};
s16 D_80800EE0_chblackeye[28] = {
    29, ASSET_9DA_SPRITE_WATER_DROP, 32, -1, -332, 44, -90, 150, -90, 90, 400, 90, 27, -1300, -1300, 7, 1, 21, 0, 204, 43,
    512, 512, 22, 4096, 2586, 0, 0
};
s16 D_80800F18_chblackeye[42] = {
    29, ASSET_6F4_MODEL_CAPTAIN_BLACKEYE_UNKNOWN, 11, 50, 50, 0, 0, 46, 0, 210, 650, 0, 280, 800, 38, 0, 0, -130, 0, 0, 130, 33, 90, 0,
    0, 34, 115, 153, 115, 153, 21, 0, 204, 43, 512, 512, 48, 204, 22, 28672, 0, 0
};
s16 D_80800F6C_chblackeye[38] = {
    29, ASSET_6F5_MODEL_CAPTAIN_BLACKEYE_UNKNOWN, 11, 50, 50, 0, 0, 46, 0, 60, 650, 0, 150, 800, 38, 0, -130, 0, 0, 130, 0, 34, 115,
    153, 115, 153, 21, 0, 204, 43, 512, 512, 48, 204, 22, 28672, 0, 0
};
f32 D_80800FB8_chblackeye[16] = {0.59f, 0.76f, 0.83f, 0.9f, -1.0f, 0.274f, 0.304f, 0.338f, 0.377f, 0.397f, 0.42f,
    0.465f, 0.504f, 0.65f, 0.67f, -1.0f};
f32 D_80800FF8_chblackeye[3] = {0.43f, 0.53f, -1.0f};
f32 D_80801004_chblackeye[6] = {0.46f, 0.56f, -1.0f, 0.4444f, 0.4905f, -1.0f};
f32 D_8080101C_chblackeye[2] = {0.64f, -1.0f};
f32 D_80801024_chblackeye[2] = {0.73f, -1.0f};
f32 D_8080102C_chblackeye[4] = {825.0f, 3e+01f, 2e+02f, 5e+02f};
f32 D_8080103C_chblackeye[4] = {695.0f, 5e+02f, 3e+02f, 347.5f};
ActorData D_8080104C_chblackeye = {MARKER_2E2_BLACKEYE, PROP_31D_BLACKEYE, ASSET_6D4_MODEL_CAPTAIN_BLACKEYE, 1, D_80800DE0_chblackeye, func_80800838_chblackeye, func_80105834,
    actor_drawWithPreDrawEvent, 0x9C4, 0, 0.0f, 0, 0, {{0, 7528}}, func_80800444_chblackeye, NULL,
    0, 0, func_808003C0_chblackeye, actor_new, {{-32768, 1026}}, func_80800BC4_chblackeye,
    NULL};

void func_80800000_chblackeye(Actor *arg0, s16 *arg1)
{
    if (!flag_getValue(JRL_JOLLYS_SPECIFIC_FLAG_0_JUKEBOX_PLAYING)) {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, arg1);
    }
}

void func_8080003C_chblackeye(Actor* arg0)
{
    f32 dt;

    dt = time_getDelta();
    if (BLACKEYE_DATA(arg0)->unkC > 0.0f) {
        BLACKEYE_DATA(arg0)->unkC -= dt;
    } else {
        func_800C4B7C(D_80800EA0_chblackeye[rand_iBounded(0, 5)]);
        func_80800000_chblackeye(arg0, D_80800E68_chblackeye);
        BLACKEYE_DATA(arg0)->unkC = rand_fBounded(2.5f, 5.0f);
    }
    if (BLACKEYE_DATA(arg0)->unk1C > 0.0f) {
        BLACKEYE_DATA(arg0)->unk1C -= dt;
    } else {
        func_80800000_chblackeye(arg0, D_80800E80_chblackeye);
        BLACKEYE_DATA(arg0)->unk1C = rand_fBounded(2.5f, 5.0f);
    }
}

void func_80800128_chblackeye(Actor* arg0, s32 arg1)
{
    s32 textId;
    s32 sp28;

    sp28 = 4;
    if (!flag_getAndSetValue(FLAG_0E4_DIALOG_JRL_CAPTAIN_BLACKEYE, 1)) {
        textId = ASSET_100C_DIALOG_CAPTAIN_BLACKEYE_MEET;
        sp28 = 0xC;
    } else if (arg1 && !collectable_isCollected(DOUBLOON_19_JRL_CAPTAIN_BLACKEYE_1, TYPE_7_DOUBLOON)) {
        textId = (s16)(arg0->unk6C_0 + 0x1010);
        sp28 = 0xC;
        if (arg0->unk6C_0 < 2) {
            arg0->unk6C_0++;
        } else {
            arg0->unk6C_0 = 0;
        }
    } else {
        textId = (s16)rand_iBounded(ASSET_100D_DIALOG_CAPTAIN_BLACKEYE_IDLE_1, ASSET_100F_DIALOG_CAPTAIN_BLACKEYE_IDLE_3 + 1);
    }
    _subaddiedialog_entrypoint_11(arg0->unk0, textId, sp28, D_80800EAC_chblackeye, ZOOMBOX_SPRITE_6E_BLACKEYE);
    arg0->unk74_30 = TRUE;
}

void func_80800224_chblackeye(Actor* arg0)
{
    s32 i;
    f32 tmp;

    ml_vec3f_assign_value(BLACKEYE_DATA(arg0)->unk0, -250.0f, 0.0f, -200.0f);
    ml_vec3f_assign_value(BLACKEYE_DATA(arg0)->unk10, 250.0f, 450.0f, -950.0f);
    ml_vec3f_apply_scale(BLACKEYE_DATA(arg0)->unk0, arg0->scale);
    ml_vec3f_apply_scale(BLACKEYE_DATA(arg0)->unk10, arg0->scale);
    ml_vec3f_yaw_rotate_copy(BLACKEYE_DATA(arg0)->unk0, BLACKEYE_DATA(arg0)->unk0, arg0->rotation[1]);
    ml_vec3f_yaw_rotate_copy(BLACKEYE_DATA(arg0)->unk10, BLACKEYE_DATA(arg0)->unk10, arg0->rotation[1]);
    ml_vec3f_add(BLACKEYE_DATA(arg0)->unk10, arg0->position);
    ml_vec3f_add(BLACKEYE_DATA(arg0)->unk0, arg0->position);
    for (i = 0; i < 3; i++) {
        if (BLACKEYE_DATA(arg0)->unk0[i] < BLACKEYE_DATA(arg0)->unk10[i]) {
            tmp = BLACKEYE_DATA(arg0)->unk10[i];
            BLACKEYE_DATA(arg0)->unk10[i] = BLACKEYE_DATA(arg0)->unk0[i];
            BLACKEYE_DATA(arg0)->unk0[i] = tmp;
        }
    }
}

void func_80800314_chblackeye(Actor* arg0, s32 arg1)
{
    func_80102424(arg0, arg1);
    switch (arg1) {
        case 1:
            ml_vec3f_copy(BLACKEYE_DATA(arg0)->unk0, arg0->position);
            ml_translateAngleDist(BLACKEYE_DATA(arg0)->unk0, arg0->rotation[1] + 180.0f, arg0->scale * 350.0f);
            break;

        case 2:
        case 3:
            func_80800224_chblackeye(arg0);
            break;
    }
}

void func_808003C0_chblackeye(Actor* arg0)
{
    arg0->unk64_20 = TRUE;
    arg0->unk64_19 = collectable_isCollected(DOUBLOON_19_JRL_CAPTAIN_BLACKEYE_1, TYPE_7_DOUBLOON);
    if (!arg0->unk64_19) {
        func_80800314_chblackeye(arg0, 1);
    } else {
        func_80800314_chblackeye(arg0, 3);
    }
}

void func_80800444_chblackeye(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
void func_80800478_chblackeye(Actor* arg0)
{
    f32 pos[3];
    Emitter* particle;

    particle = func_800B53A4(4);
    func_800BA6B0(particle, arg0->scale * -5.0f, -10, arg0->scale * -5.0f, arg0->scale * 5.0f, -15, arg0->scale * 5.0f);
    func_800BA4D0(particle, (s16)(arg0->scale * 350.0f));
    func_800BA7C4(particle, arg0->scale * 0.06f, arg0->scale * 0.1f);
    func_800BA7FC(particle, arg0->scale * 0.03f, arg0->scale * 0.03f);
    func_800BA994(particle, 0x19, arg0->rotation[1] + 155.0f, 0x19, 0x2D, arg0->rotation[1] + 205.0f, 0x4B);
    func_800DBEFC(arg0->unk0->unk4, 4, pos);
    func_800BABB8(particle, pos, NULL, 1.0f, D_80800EB8_chblackeye);
}

void func_8080061C_chblackeye(Actor* arg0)
{
    f32 pos[3];
    Emitter* particle;

    particle = func_800B53A4(0xA);
    func_800BA6B0(particle, arg0->scale * -30.0f, 0, arg0->scale * -30.0f, arg0->scale * 30.0f, 0, arg0->scale * 30.0f);
    func_800BA4D0(particle, (s16)(arg0->scale * 350.0f));
    func_800BA7C4(particle, arg0->scale * 0.06f, arg0->scale * 0.1f);
    func_800BA7FC(particle, arg0->scale * 0.03f, arg0->scale * 0.03f);
    func_800DBEFC(arg0->unk0->unk4, 4, pos);
    func_800BABB8(particle, pos, NULL, 1.0f, D_80800EE0_chblackeye);
    func_80800000_chblackeye(arg0, D_80800E10_chblackeye);
}

void func_80800774_chblackeye(Actor* arg0)
{
    f32 pos[3];

    ml_vec3f_assign_value(pos, 0.0f, 40.0f, -800.0f);
    ml_vec3f_apply_scale(pos, arg0->scale);
    ml_vec3f_yaw_rotate_copy(pos, pos, arg0->rotation[1]);
    ml_vec3f_add(pos, arg0->position);
    func_800BBCB8(pos, pos, 1.0f, 3, D_80800F18_chblackeye);
    func_800BBCB8(pos, pos, 1.0f, 1, D_80800F6C_chblackeye);
    func_80800000_chblackeye(arg0, D_80800E20_chblackeye);
    arg0->unk64_20 = FALSE;
}

void func_80800838_chblackeye(Actor* arg0)
{
    f32 sp44;
    f32 sp38[3];
    f32 sp2C[3];

    if (!arg0->unk70_3) {
        return;
    }
    _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    func_8080003C_chblackeye(arg0);
    switch (arg0->unk70_10) {
        case 1:
            if (arg0->unk7C_12 && func_80101E4C(arg0, D_80800FB8_chblackeye)) {
                func_8080061C_chblackeye(arg0);
            }
            if (func_80101E4C(arg0, D_80800FF8_chblackeye)) {
                func_80800000_chblackeye(arg0, D_80800E00_chblackeye);
            } else if (func_80101E4C(arg0, D_80801004_chblackeye)) {
                func_80800000_chblackeye(arg0, D_80800E50_chblackeye);
            }
            func_8008FB10(BLACKEYE_DATA(arg0)->unk0, arg0->scale * 600.0f, 0.0f, arg0->scale * 250.0f);
            break;

        case 2:
            sp44 = func_80101F24(arg0);
            if (func_80101E4C(arg0, D_8080101C_chblackeye)) {
                func_80800000_chblackeye(arg0, D_80800E00_chblackeye);
            } else if (func_80101E4C(arg0, D_80801024_chblackeye)) {
                func_80800000_chblackeye(arg0, D_80800E50_chblackeye);
            } else if (func_80101E14(arg0, 0.04f)) {
                func_80800000_chblackeye(arg0, D_80800E60_chblackeye);
            } else if (func_80101DDC(arg0)) {
                func_80800314_chblackeye(arg0, 3);
            } else if (func_80101E14(arg0, 0.815f)) {
                func_80800774_chblackeye(arg0);
            }
            if (arg0->unk7C_12 && sp44 > 0.73f && sp44 < 0.83f) {
                func_80800478_chblackeye(arg0);
            }
            func_8008FA94(BLACKEYE_DATA(arg0)->unk10, BLACKEYE_DATA(arg0)->unk0);
            break;

        case 3:
            func_8008FA94(BLACKEYE_DATA(arg0)->unk10, BLACKEYE_DATA(arg0)->unk0);
            break;
    }
    if (arg0->unk7C_12) {
        func_800DBEFC(arg0->unk0->unk4, 4, sp38);
        func_8008FB10(sp38, 10.0f, -50.0f, 50.0f);
    }
    if (!arg0->unk74_30 && func_8010CAC0(arg0->position, 500) && func_8008FA60(1, 0)) {
        sp2C[0] = arg0->position[0];
        sp2C[1] = arg0->position[1] + 100.0f;
        sp2C[2] = arg0->position[2];
        if (_subaddiedialog_entrypoint_4(sp2C, 500, 0)) {
            func_80800128_chblackeye(arg0, 1);
        } else if (arg0->unk58 <= 0.0f) {
            func_80800128_chblackeye(arg0, 0);
        }
    }
    if (arg0->unk58 > 0.0f && !arg0->unk74_30) {
        arg0->unk58 -= time_getDelta();
    }
}

s32 func_80800BC4_chblackeye(Actor* arg0, s32 msg, s32 arg2)
{
    f32 sp34[3];
    f32 sp28[3];

    switch (msg) {
        case EVENT_29_MODEL_LOADED:
            _suexpression_entrypoint_7(arg0, 1, 0x6E);
            _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 15.0f);
            break;

        case EVENT_2A_MODEL_UNLOADED:
            _suexpression_entrypoint_8(arg0, 1);
            break;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            arg0->unk74_30 = FALSE;
            if (((s16*)&arg2)[0] == ASSET_1012_DIALOG_CAPTAIN_BLACKEYE_GIVE_DOUBLOONS) {
                inventory_addValue(ITEM_4E_DOUBLOON, 2);
                collectable_collectItem(DOUBLOON_19_JRL_CAPTAIN_BLACKEYE_1, TYPE_7_DOUBLOON);
                collectable_collectItem(DOUBLOON_1A_JRL_CAPTAIN_BLACKEYE_2, TYPE_7_DOUBLOON);
                func_800FC660(0xE);
                arg0->unk64_19 = TRUE;
                func_80800314_chblackeye(arg0, 2);
            }
            arg0->unk58 = 25.0f;
            break;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            switch (arg0->unk70_10) {
                case 1:
                case 2:
                    ml_vec3f_copy(sp34, arg0->position);
                    ml_translateAngleDist(sp34, arg0->rotation[1], -150.0f);
                    _gcdialogcamera_entrypoint_3(D_8080102C_chblackeye, arg0->scale);
                    _gcdialogcamera_entrypoint_4(sp34);
                    break;

                case 3:
                    ml_vec3f_copy(sp28, arg0->position);
                    ml_translateAngleDist(sp28, arg0->rotation[1], -450.0f);
                    _gcdialogcamera_entrypoint_3(D_8080103C_chblackeye, arg0->scale);
                    _gcdialogcamera_entrypoint_4(sp28);
                    break;
            }
            break;

        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(arg0);
            modelRender_setAppendageVisibility(3, arg0->unk64_20);
            modelRender_setAppendageVisibility(4, 1);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chblackeye_entrypoint_0(void)
{
    return &D_8080104C_chblackeye;
}
