#include "ch/dummyjigsaw.h"

void func_80800000_chdummyjigsaw(Actor* arg0);
s32 func_80800128_chdummyjigsaw(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800190_chdummyjigsaw = {MARKER_12F_DUMMY_JIGSAW, PROP_298_DUMMY_JIGSAW, ASSET_610_MODEL_JIGGY, 1, NULL, func_80800000_chdummyjigsaw, func_80105834, actor_draw,
    0x9C4, 0, 0.0f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, NULL, actor_new,
    {{-32768, 16384}}, func_80800128_chdummyjigsaw, NULL};

void func_80800000_chdummyjigsaw(Actor* arg0)
{
    f32 position[3];
    s32 i;
    f32 yaw;

    if (arg0->unk7C_12) {
        for (i = 0; i < 4; i++) {
            if (rand_f() < 0.015f) {
                func_80103DFC(arg0, position);
                yaw = rand_fBounded(0.0f, 360.0f);
                ml_translateAngleDist_3D(position, yaw, rand_fBounded(0.0f, 360.0f), 40.0f);
                _fxtwinkle_entrypoint_2(position, ASSET_9E2_SPRITE_GOLD_SPARKLE);
            }
        }
    }
    arg0->rotation[1] += time_getDelta() * 230.0f;
    arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1]);
}

s32 func_80800128_chdummyjigsaw(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_3E_ACTOR_TOUCHED && arg0->unk64_20) {
        actorMarker_mark_delete(arg0->unk0);
        return TRUE;
    }
    return FALSE;
}

ActorData* chdummyjigsaw_entrypoint_0(void)
{
    return &D_80800190_chdummyjigsaw;
}
