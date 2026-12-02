#include "ch/jigsawcollect.h"

typedef struct {
    /* 0x00 */ f32 pitch;
    /* 0x04 */ f32 yaw;
    /* 0x08 */ f32 speed;
    /* 0x0C */ s32 jiggyId;
    /* 0x10 */ s32 light;
} JigsawCollectData;

void func_808005B8_chjigsawcollect(Actor* arg0, f32* position);

void chjigsawcollect_update(Actor* arg0);
void func_80800524_chjigsawcollect(Actor* arg0);
void func_8080000C_chjigsawcollect(Actor* arg0);
s32 func_808005A4_chjigsawcollect(Actor *arg0, s32 arg1, s32 arg2);

ActorData D_80800670_chjigsawcollect = {MARKER_158_GENERIC, PROP_4EF_JIGSAW_COLLECT, ASSET_610_MODEL_JIGGY, 1, NULL, chjigsawcollect_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 4}}, func_80800524_chjigsawcollect, NULL, 0x14, 0, func_8080000C_chjigsawcollect,
    actor_new, {{-32768, 2}}, func_808005A4_chjigsawcollect, NULL};
s16 D_808006B8_chjigsawcollect[6] = {19, SFX_665_JIGGY_COLLECT, 22, 26000, 27, 0};
s16 D_808006C4_chjigsawcollect[6] = {19, SFX_664_SPIN, 29, 27, 0, 0};
s16 D_808006D0_chjigsawcollect[24] = {
    29, ASSET_9E2_SPRITE_GOLD_SPARKLE, 27, -400, -300, 43, 204, 307, 34, 102, 102, 7, 7, 39, 0, 270, 0, 270, 0, 0, 0, 0, 0, 0
};

ActorData* chjigsawcollect_entrypoint_0(void)
{
    return &D_80800670_chjigsawcollect;
}

void func_8080000C_chjigsawcollect(Actor* arg0)
{
    JigsawCollectData* data;

    data = actor_getAdditionalMem(arg0, 0);
    if (collectable_getSpecialColorIdx_DUPE(data->jiggyId, TYPE_1_JIGGY) != -1) {
        data->light = light_createNew();
        func_800CF9E4(data->jiggyId, 1, data->light);
        light_setPosition(data->light, arg0->position);
    } else {
        data->light = 0;
    }
    data->yaw = 0.0f;
    data->pitch = -70.0f;
    data->speed = 500.0f;
    func_800FC660(0x1C);
    func_800FC660(5);
    arg0->unk64_20 = TRUE;
}

// func_808000CC_chjigsawcollect
void chjigsawcollect_update(Actor* arg0)
{
    JigsawCollectData* data;
    f32 playerPos[3];
    f32 pos[3];
    f32 dt;
    f32 prevYaw;
    s32 i;
    f32 dist;
    s32 pad[2];

    data = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    character_getCoords(character_getActiveIndex(), playerPos);
    playerPos[1] += 120.0f;
    switch (arg0->unk70_10) {
        case 1:
            prevYaw = data->yaw;
            data->yaw += 600.0f * dt;
            data->pitch += 60.0f * dt;
            if (90.0f <= data->pitch) {
                data->pitch = 90.0f;
                func_80101FDC(arg0, 2);
                if (arg0->unk64_20) {
                    func_800FCAE0(0x1C, 0, 500);
                    func_800FCA90(0x1C);
                    arg0->unk64_20 = FALSE;
                }
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808006B8_chjigsawcollect);
            } else if (ml_absNormalizeAngle_f(prevYaw) <= 0.0f && 0.0f < ml_absNormalizeAngle_f(data->yaw) && ml_absNormalizeAngle_f(data->pitch) < 70.0f) {
                func_800C4B64(ml_map_f(ml_absNormalizeAngle_f(data->pitch), -70.0f, 70.0f, 1.0f, 1.2f));
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808006C4_chjigsawcollect);
            }
            data->pitch = ml_absNormalizeAngle_f(data->pitch);
            data->yaw = ml_absNormalizeAngle_f(data->yaw);
            arg0->rotation[1] = ml_normalizeAngle_f(func_800F1DF4(arg0->position, playerPos));
            func_80103DFC(arg0, pos);
            ml_translateAngleDist_3D(pos, rand_fBounded(0.0f, 360.0f), rand_fBounded(0.0f, 360.0f), 20.0f);
            func_808005B8_chjigsawcollect(arg0, pos);
            break;

        case 2:
            data->speed = func_800F15F8(data->speed, 1600.0f, dt * 1000.0f);
            arg0->rotation[1] += dt * data->speed;
            for (i = 0; i != 4; i++) {
                if (rand_f() < 0.08f) {
                    func_80103DFC(arg0, pos);
                    ml_translateAngleDist_3D(pos, rand_fBounded(0.0f, 360.0f), rand_fBounded(0.0f, 360.0f), 20.0f);
                    _fxtwinkle_entrypoint_0(pos);
                }
            }
            if (!globalTimer_getTimeMasked(3)) {
                func_80103DFC(arg0, pos);
                func_808005B8_chjigsawcollect(arg0, pos);
            }
            if (data->speed == 1600.0f) {
                _fxsparkle_entrypoint_1(arg0->position, 10);
                if (data->light) {
                    data->light = _chlightfader_entrypoint_1(data->light, 2.2f, 2);
                }
                actor_mark_delete(arg0);
            }
            break;
    }
    ml_vec3f_copy(arg0->position, playerPos);
    dist = ml_map_f(data->pitch, -70.0f, 90.0f, 10.0f, 40.0f);
    ml_translateAngleDist_3D(arg0->position, data->pitch, data->yaw, 120.0f + dist);
    if (data->light) {
        ml_vec3f_copy(pos, arg0->position);
        pos[1] += 100.0f;
        light_setPosition(data->light, pos);
    }
}

void func_80800524_chjigsawcollect(Actor* arg0)
{
    JigsawCollectData* data;

    data = actor_getAdditionalMem(arg0, 0);
    if (data->light) {
        func_800C8B84(data->light);
        data->light = 0;
    }
    if (arg0->unk64_20) {
        func_800FCAE0(0x1C, 0, 500);
        func_800FCA90(0x1C);
        arg0->unk64_20 = FALSE;
    }
}

s32 func_808005A4_chjigsawcollect(Actor *arg0, s32 arg1, s32 arg2)
{
    return 0;
}

void func_808005B8_chjigsawcollect(Actor* arg0, f32* position)
{
    func_800BBCB8(position, NULL, 1.0f, 1, D_808006D0_chjigsawcollect);
}

void chjigsawcollect_entrypoint_1(Actor** arg0, s32 arg1, s32 arg2)
{
    Actor* actor;

    actor = func_80108528(PROP_4EF_JIGSAW_COLLECT, (*arg0)->position, 0, arg0);
    actor->unk70_0 = arg2;
    ((JigsawCollectData*)actor_getAdditionalMem(actor, 0))->jiggyId = arg1;
}
