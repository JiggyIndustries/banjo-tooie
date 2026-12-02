#include "ch/hellterskeltermouth.h"

typedef struct {
    /* 0x00 */ f32 open[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 closed[3];
} HellterSkelterMouthData;

#define MOUTH_DATA(a) ((HellterSkelterMouthData*)(a)->actorData)

void func_808002E4_chhellterskeltermouth(Actor* arg0);

void func_8080000C_chhellterskeltermouth(Actor* arg0);
void func_808001BC_chhellterskeltermouth(Actor* arg0);
s32 func_80800258_chhellterskeltermouth(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800330_chhellterskeltermouth = {MARKER_1AA_HELLTER_SKELTER_MOUTH, PROP_340_HELLTER_SKELTER_MOUTH, ASSET_77E_MODEL_WW_INFERNO_MOUTH, 1, NULL, func_8080000C_chhellterskeltermouth, func_80105834, actor_draw,
    0xDAC, 0, 0.0f, 0, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_808001BC_chhellterskeltermouth,
    actor_new, {{-32768, 9218}}, func_80800258_chhellterskeltermouth, NULL};
s16 D_80800378_chhellterskeltermouth[6] = {19, SFX_4CC_MOVE_STOP, 13, 166, 192, 0};
s16 D_80800384_chhellterskeltermouth[14] = {19, SFX_4AD_MOVE_LOOP, 1, 1500, 3000, 14, 148, 158, 25, 22, 28000, 0, 0, 0};

ActorData* chhellterskeltermouth_entrypoint_0(void)
{
    return &D_80800330_chhellterskeltermouth;
}
void func_8080000C_chhellterskeltermouth(Actor* arg0)
{
    s32 closed;
    s32 pad;
    s32 opened;

    switch (arg0->unk70_10) {
        case 1:
            break;

        case 2:
            closed = timer_reachedZero(&arg0->unk58);
            ml_vec3f_interpolate(arg0->position, MOUTH_DATA(arg0)->closed, MOUTH_DATA(arg0)->open, func_800F12D4(arg0->unk58, 0.0f, 2.5f, 1.0f, 0.0f));
            if (closed) {
                arg0->unk58 = 0.7f;
                func_80101FDC(arg0, 3);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800378_chhellterskeltermouth);
            }
            func_808002E4_chhellterskeltermouth(arg0);
            break;

        case 3:
            if (timer_reachedZero(&arg0->unk58)) {
                arg0->unk58 = 2.5f;
                func_80101FDC(arg0, 4);
            }
            break;

        case 4:
            opened = timer_reachedZero(&arg0->unk58);
            ml_vec3f_interpolate(arg0->position, MOUTH_DATA(arg0)->closed, MOUTH_DATA(arg0)->open, func_800F12D4(arg0->unk58, 0.0f, 2.5f, 0.0f, 1.0f));
            if (opened) {
                arg0->unk58 = 0.7f;
                func_80101FDC(arg0, 5);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800378_chhellterskeltermouth);
            }
            func_808002E4_chhellterskeltermouth(arg0);
            break;

        case 5:
            if (timer_reachedZero(&arg0->unk58)) {
                arg0->unk58 = 2.5f;
                func_80101FDC(arg0, 2);
            }
            break;
    }
}

void func_808001BC_chhellterskeltermouth(Actor* arg0)
{
    ml_vec3f_copy(MOUTH_DATA(arg0)->open, arg0->position);
    ml_vec3f_copy(MOUTH_DATA(arg0)->closed, arg0->position);
    MOUTH_DATA(arg0)->closed[1] -= 350.0f;
    if (flag_getValue(FLAG_0A4_WW_INFERNO_PAID)) {
        actor_enableCollision(arg0);
        func_80102FE8(arg0, 0);
        func_80101FDC(arg0, 4);
        arg0->unk58 = 2.5f;
    } else {
        func_80103110(arg0, 0);
    }
}

s32 func_80800258_chhellterskeltermouth(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_0A_TRIGGER:
            _capod_entrypoint_13(arg0->unk0, NULL, 0x1A, 0x2010);
            actor_enableCollision(arg0);
            func_80103110(arg0, 1);
            func_80102FE8(arg0, 0);
            func_80101FDC(arg0, 4);
            arg0->unk58 = 2.5f;
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808002E4_chhellterskeltermouth(Actor* arg0)
{
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800384_chhellterskeltermouth);
}
