#include "gl/introsyncDll.h"

extern IntroSyncState D_801275D0;

u32 func_808000BC_glintrosyncDll(u32 start);
void glintrosyncDll_entrypoint_1(void);
void glintrosyncDll_entrypoint_4(f32 delta);
void glintrosyncDll_entrypoint_6(s32 map_id);

IntroSyncEntry D_808004A0_glintrosyncDll[11] = {{168, 64.6f}, {162, 118.0f}, {169, 152.0f}, {163, 180.25f}, {170, 252.0f}, {164,
    292.15f}, {171, 435.25f}, {165, 4.6e+02f}, {172, 473.5f}, {166, 508.0f}, {167,
    566.0f}};
IntroSyncEntry D_808004F8_glintrosyncDll[27] = {{161, 1.02f}, {168, 0.94f}, {162, 0.98f}, {169, 0.98f}, {163, 0.88f}, {170, 0.9f},
    {164, 0.92f}, {171, 1.0f}, {165, 0.95f}, {172, 1.0f}, {166, 0.89f}, {167, 0.97f},
    {398, 1.0f}, {396, 1.0f}, {399, 0.95f}, {400, 0.8f}, {382, 0.95f}, {397, 0.95f},
    {404, 0.95f}, {407, 0.95f}, {408, 0.95f}, {409, 0.95f}, {405, 0.95f}, {403, 0.9f},
    {402, 0.94f}, {401, 1.0f}, {406, 1.0f}};

s32 func_80800000_glintrosyncDll(s32 map)
{
    s32 i;

    for (i = 0; i < 11; i++) {
        if (map == D_808004A0_glintrosyncDll[i].map) {
            return i;
        }
    }
    return -1;
}

u32 func_808000BC_glintrosyncDll(u32 start)
{
    u32 now;
    s32 diff;

    now = osGetCount();
    if (now >= D_801275D0.startCount) {
        diff = now - D_801275D0.startCount;
    } else {
        diff = now - D_801275D0.startCount;
    }
    return diff * 0.021333333f;
}

void glintrosyncDll_entrypoint_0(s32 map)
{
    D_801275D0.startCount = osGetCount();
    D_801275D0.cue = func_80800000_glintrosyncDll(map);
}

// Busy-waits until real time catches up with the scripted time of the current step.
void glintrosyncDll_entrypoint_1(void)
{
    s32 step = D_801275D0.cue;
    if (step >= 0) {
        f32 target_time;
        u32 target_us;
        target_time = D_808004A0_glintrosyncDll[step].value - D_801275D0.time;
        target_time = target_time * 1000000.0f;
        target_us = target_time < 0.0f ? 0 : (u32) target_time;
        while (func_808000BC_glintrosyncDll(D_801275D0.startCount) < target_us) {
        }
        D_801275D0.time += (f32) func_808000BC_glintrosyncDll(D_801275D0.startCount) / 1000000.0f;
    }
}

void glintrosyncDll_entrypoint_2(f32 time)
{
    D_801275D0.time = time;
}

f32 glintrosyncDll_entrypoint_3(void)
{
    return D_801275D0.time;
}

// Advances the intro clock; the speed factor drops to 0.86 from 364.5 s on.
void glintrosyncDll_entrypoint_4(f32 delta)
{
    f32 time = D_801275D0.time;
    if (time < 364.5f && time + delta >= 364.5f) {
        D_801275D0.speed = 0.86f;
    }
    D_801275D0.time = time + delta;
}

f32 glintrosyncDll_entrypoint_5(void)
{
    if (func_800C954C()) {
        return time_getDelta() * D_801275D0.speed;
    }
    return func_800D9004() * D_801275D0.speed;
}

void glintrosyncDll_entrypoint_6(s32 map_id)
{
    s32 i;

    if (_gcsectionDll_entrypoint_4(map_id) == 0xD) {
        D_801275D0.active = 1;
    } else {
        D_801275D0.active = 0;
    }
    D_801275D0.speed = 1.0f;
    if (D_801275D0.active) {
        for (i = 0; i < 27; i++) {
            if (map_id == D_808004F8_glintrosyncDll[i].map) {
                D_801275D0.speed = D_808004F8_glintrosyncDll[i].value;
                break;
            }
        }
    }
}
