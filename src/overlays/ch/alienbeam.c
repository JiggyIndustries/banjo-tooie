#include "ch/alienbeam.h"

typedef struct {
    /* 0x00 */ f32 start[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 end[3];
} AlienBeamData;

#define ALIENBEAM_DATA(a) ((AlienBeamData*)(a)->actorData)

void func_80800088_chalienbeam(Actor* arg0);
void func_8080015C_chalienbeam(Actor* arg0, GraphicsBuffers *arg1);
void func_8080000C_chalienbeam(Actor* arg0);
s32 func_80800110_chalienbeam(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808001A0_chalienbeam = {MARKER_158_GENERIC, PROP_466_ALIEN_BEAM, ASSET_81B_MODEL_BEAM, 1, NULL, func_80800088_chalienbeam, func_80105834, func_8080015C_chalienbeam,
    0, 0, 0.0f, 0, 0, {{2, 5124}}, NULL, NULL, 0, 0, func_8080000C_chalienbeam, actor_new,
    {{-32768, 2}}, func_80800110_chalienbeam, NULL};

ActorData* chalienbeam_entrypoint_0(void)
{
    return &D_808001A0_chalienbeam;
}

void func_8080000C_chalienbeam(Actor* arg0)
{
    ml_vec3f_copy(ALIENBEAM_DATA(arg0)->start, arg0->position);
    arg0->position[1] += 600.0f;
    ml_vec3f_copy(ALIENBEAM_DATA(arg0)->end, arg0->position);
    arg0->unk58 = 3.0f;
    arg0->unk7A_14 = 2;
    _subaddiefade_entrypoint_1(arg0, 0xC0);
}

void func_80800088_chalienbeam(Actor* arg0)
{
    s32 done;

    if (arg0->unk70_10 == 1) {
        done = timer_reachedZero(&arg0->unk58);
        ml_vec3f_interpolate(arg0->position, ALIENBEAM_DATA(arg0)->end, ALIENBEAM_DATA(arg0)->start, func_800F12D4(arg0->unk58, 0.0f, 3.0f, 1.0f, 0.0f));
        if (done) {
            func_80102424(arg0, 2);
        }
    }
}

s32 func_80800110_chalienbeam(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_4F_FINISHED:
            _subaddiefade_entrypoint_3(arg0);
            func_80102424(arg0, 3);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080015C_chalienbeam(Actor* arg0, GraphicsBuffers *arg1)
{
    f32 rotation[3];

    viewport_getRotation_vec3f(rotation);
    arg0->rotation[1] = rotation[1];
    actor_draw(arg0, arg1);
}
