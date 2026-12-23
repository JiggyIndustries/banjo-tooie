#include "ch/attract.h"

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ u8 unk18;
} AttractInfo;

void chattract_entrypoint_2(s32);

void func_80800014_chattract(Actor* arg0);
void func_80800204_chattract(Actor* arg0, GraphicsBuffers* arg1);
void func_8080000C_chattract(Actor *arg0);
s32 func_808002AC_chattract(Actor* arg0, s32 msg, s32 arg2);

s32 B_80800540_chattract[3];
ActorAnimation D_80800440_chattract[5] = {{0.0f, 0, 0}, {0.0f, 0, 0}, {1.6f, ASSET_284_ANIM_PRESS_START_SIGN_SPAWN, 74}, {0.0f, 0, 0}, {1.1f, ASSET_286_ANIM_NO_CONTROLLER_SIGN_SPAWN, 74}};
AttractInfo D_80800468_chattract[5] = {{0, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0.0f, 0}, {ASSET_8A8_MODEL_BANJO_TOOIE_SIGN, 1, 1, 2.5f, 0.0f, 0.14f, 152,
    94, 0.0f, 1}, {ASSET_85A_MODEL_PRESS_START_SIGN, 0, 1, 5.0f, 2.0f, 0.2f, 152, 171, 0.0f, 0}, {ASSET_859_MODEL_ATTRACT_MODE_RAREWARE_LOGO, 1,
    0, 0.0f, 0.0f, 0.1f, 274, 198, 2.8e+02f, 0}, {ASSET_85B_MODEL_NO_CONTROLLER_SIGN, 0, 1, 5.0f, 2.0f, 0.2f,
    152, 171, 0.0f, 0}};
ActorData D_808004F4_chattract = {MARKER_158_GENERIC, PROP_4B5_ATTRACT, 0, 2, D_80800440_chattract, func_80800014_chattract, func_80102EC0, func_80800204_chattract,
    0, 0, 0.0f, 0, 0, {{2112, 1028}}, NULL, NULL, 0, 0, func_8080000C_chattract,
    actor_new, {{-32768, 2}}, func_808002AC_chattract, NULL};

ActorData* chattract_entrypoint_0(void)
{
    return &D_808004F4_chattract;
}
void func_8080000C_chattract(Actor *arg0) 
{
}
void func_80800014_chattract(Actor* arg0)
{
    if (arg0->unk54 != 0.0f) {
        arg0->rotation[1] += arg0->unk54 * time_getDelta();
    }
    if (arg0->unk79_4) {
        if (!arg0->unk79_0 && timer_reachedZero(&arg0->unk58)) {
            if (D_80800468_chattract[arg0->unk74_7].unk2) {
                _subaddiefade_entrypoint_2(arg0);
            } else {
                _subaddiefade_entrypoint_1(arg0, 0xFF);
            }
            arg0->unk58 = D_80800468_chattract[arg0->unk74_7].unk4;
            arg0->unk79_4 = 0;
            func_80102424(arg0, arg0->unk70_10);
        }
    } else {
        if (!arg0->unk79_0 && timer_reachedZero(&arg0->unk58)) {
            if (D_80800468_chattract[arg0->unk74_7].unk8 != 0.0f) {
                if (D_80800468_chattract[arg0->unk74_7].unk3) {
                    _subaddiefade_entrypoint_5(arg0);
                } else {
                    _subaddiefade_entrypoint_1(arg0, 0);
                }
                arg0->unk58 = D_80800468_chattract[arg0->unk74_7].unk8;
                arg0->unk79_4 = 1;
            } else if (D_80800468_chattract[arg0->unk74_7].unk3) {
                _subaddiefade_entrypoint_3(arg0);
            } else {
                actor_mark_delete(arg0);
            }
        }
    }
}

void func_80800204_chattract(Actor* arg0, GraphicsBuffers* arg1)
{
    f32 rotation[3];

    if (arg0->rotation[1] != 0.0f) {
        ml_vec3f_assign_value(rotation, 0, arg0->rotation[1], 0);
        func_800DF4CC(rotation);
    }
    modelRender_setAlpha(arg0->alpha);
    modelRender_setPreDrawCallback((void (*)(void *)) actor_predrawMethod, arg0);
    modelRender_drawOnScreen(arg1, arg0->position, 0.0f, arg0->scale, 0, 1, func_8010347C(arg0->unk0));
}

s32 func_808002AC_chattract(Actor* arg0, s32 msg, s32 arg2)
{
    AttractInfo* info;

    if (msg == EVENT_95_ACTOR_SPAWNED) {
        info = &D_80800468_chattract[arg0->unk74_7];
        func_80103140(arg0, info->unk0, 0);
        func_80102424(arg0, arg0->unk74_7);
        arg0->unk58 = info->unk4;
        arg0->scale = info->unkC;
        arg0->unk7A_14 = info->unk18;
        if (info->unk2) {
            _subaddiefade_entrypoint_2(arg0);
        }
        arg0->position[0] = info->unk10;
        arg0->position[1] = info->unk12;
        arg0->unk54 = info->unk14;
        arg0->unk79_4 = 0;
        return TRUE;
    }
    return FALSE;
}

void chattract_entrypoint_1(s32 arg0) {
    _chbaddiesetup_entrypoint_1(&_chattract_entrypoint_2, arg0);
}

void chattract_entrypoint_2(s32 arg0)
{
    Actor* temp_v0;

    temp_v0 = actor_spawnWithYaw_s32(PROP_4B5_ATTRACT, B_80800540_chattract, 0);
    if (temp_v0 != 0)
    {
        temp_v0->unk74_7 = arg0 + 1;
        temp_v0->unk0->unk12_1 = 1;
        func_800EC828();
    }
}