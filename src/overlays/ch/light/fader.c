#include "ch/light/fader.h"

typedef struct {
    /* 0x00 */ f32 range[2];
    /* 0x08 */ s32 color[3];
} LightFaderState;

typedef struct {
    /* 0x00 */ s32 light;
    /* 0x04 */ f32 duration;
    /* 0x08 */ s32 flags;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ LightFaderState state[2];
} LightFaderData;

void chlightfader_update(Actor* arg0);
void func_8080000C_chlightfader(Actor *arg0);

ActorData D_808003A0_chlightfader = {MARKER_334_LIGHT_FADER, PROP_33C_LIGHT_FADER, 0, 1, NULL, chlightfader_update, func_80105834, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0x3C, 0, func_8080000C_chlightfader,
    actor_new, {{-32768, 8706}}, NULL, NULL};

ActorData* chlightfader_entrypoint_0(void)
{
    return &D_808003A0_chlightfader;
}
void func_8080000C_chlightfader(Actor *arg0) 
{
}

// func_80800014_chlightfader
void chlightfader_update(Actor* arg0)
{
    s32 done;
    LightFaderData* data;
    f32 t;
    f32 inv;
    s32 i;
    s32 color[3];
    s32 changeRange;
    s32 visible;
    s32 j;

    data = actor_getAdditionalMem(arg0, 0);
    changeRange = FALSE;
    done = timer_reachedZero(&arg0->unk58);
    t = ml_map_f(arg0->unk58, 0.0f, data->duration, 1.0f, 0.1f);
    inv = 1.0f - t;
    if (data->flags & 1) {
        for (j = 0; j < 2; j++) {
            data->state[1].range[j] = data->state[0].range[j] * inv;
        }
        changeRange = TRUE;
    }
    if (data->flags & 2) {
        func_800F2F60(data->state[1].color, data->state[0].color, 1.0f - t);
    }
    ml_vec3i_copy_dupe(color, data->state[1].color);
    if (data->flags & 4) {
        func_800F2F60(color, color, globalTimer_getTimeMasked(1) ? 1.0f : 0.6f);
    }
    if (func_800A946C() >= 2) {
        visible = FALSE;
        for (i = 0; i < 8; i++) {
            if (func_800F6438(i) && func_800A9420(i)) {
                View *camera = func_800A93F8(i);

                if (camera != NULL && func_800CACEC(camera, arg0->position, data->unk10)) {
                    visible = TRUE;
                    break;
                }
            }
        }
    } else {
        visible = func_800E3E8C(arg0->position, data->unk10);
    }
    if (visible) {
        data->unk10 = data->state[1].range[1];
        light_setColors(data->light, color);
        if (changeRange) {
            func_800C8D4C(data->light, data->state[1].range);
        }
    }
    if (done) {
        func_800C8B84(data->light);
        actorMarker_mark_delete(arg0->unk0);
    }
}

s32 chlightfader_entrypoint_1(s32 light, f32 duration, s32 flags)
{
    if (!func_800C954C()) {
        _chbaddiesetup_entrypoint_3(_chlightfader_entrypoint_2, light, *(s32*)&duration, flags);
    } else {
        func_800C8B84(light);
    }
    return 0;
}

void chlightfader_entrypoint_2(s32 light, s32 duration, s32 flags)
{
    Actor* actor;
    LightFaderData* data;
    f32 time;
    f32 position[3];
    s32 i;

    time = *(f32*)&duration;
    func_800C8800(light, position);
    actor = actor_spawnWithYaw_f32(PROP_33C_LIGHT_FADER, position, 0);
    data = actor_getAdditionalMem(actor, 0);
    data->unkC = func_800C89A8(light);
    for (i = 0; i < 2; i++) {
        func_800C8900(light, data->state[i].color);
        func_800C883C(light, data->state[i].range);
    }
    data->light = light;
    data->duration = time;
    data->flags = flags;
    data->unk10 = data->state[1].range[1];
    actor->unk58 = time;
}
