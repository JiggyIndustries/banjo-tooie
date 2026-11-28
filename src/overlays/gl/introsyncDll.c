#include "gl/introsyncDll.h"

extern IntroSyncState gIntroSyncState;

u32 __glintrosyncDll_elapsedMicroseconds(u32 start);
void glintrosyncDll_entrypoint_1(void);
void glintrosyncDll_entrypoint_4(f32 delta);
void glintrosyncDll_entrypoint_6(s32 map_id);

// The story cutscenes and their start times on the intro clock, in seconds.
// D_808004A0_glintrosyncDll
IntroSyncEntry sIntroSyncCues[11] = {
    {MAP_A8_CS_POKER, 64.6f},
    {MAP_A2_CS_DRILL_START, 118.0f},
    {MAP_A9_CS_EARTHQUAKE, 152.0f},
    {MAP_A3_CS_DRILL_BOULDER, 180.25f},
    {MAP_AA_CS_IT_STOPPED, 252.0f},
    {MAP_A4_CS_MAGIC_LIFT_BOULDER, 292.15f},
    {MAP_AB_CS_EVACUATE_HOUSE, 435.25f},
    {MAP_A5_CS_REVENGE, 4.6e+02f},
    {MAP_AC_CS_COME_ON, 473.5f},
    {MAP_A6_CS_WITCHES_LEAVE, 508.0f},
    {MAP_A7_CS_HOUSE_DESTROYED, 566.0f},
};
// D_808004F8_glintrosyncDll
IntroSyncEntry sIntroSyncSpeeds[27] = {
    {MAP_A1_CS_INTRO, 1.02f},
    {MAP_A8_CS_POKER, 0.94f},
    {MAP_A2_CS_DRILL_START, 0.98f},
    {MAP_A9_CS_EARTHQUAKE, 0.98f},
    {MAP_A3_CS_DRILL_BOULDER, 0.88f},
    {MAP_AA_CS_IT_STOPPED, 0.9f},
    {MAP_A4_CS_MAGIC_LIFT_BOULDER, 0.92f},
    {MAP_AB_CS_EVACUATE_HOUSE, 1.0f},
    {MAP_A5_CS_REVENGE, 0.95f},
    {MAP_AC_CS_COME_ON, 1.0f},
    {MAP_A6_CS_WITCHES_LEAVE, 0.89f},
    {MAP_A7_CS_HOUSE_DESTROYED, 0.97f},
    {MAP_18E_CS_MEANWHILE, 1.0f},
    {MAP_18C_CS_BOB_EXPLANATION, 1.0f},
    {MAP_18F_CS_BOB_FIRING_AT_JV, 0.95f},
    {MAP_190_CS_JINGALING_PALACE_DRAIN, 0.8f},
    {MAP_17E_CS_ZOMBIE_JINGALING, 0.95f},
    {MAP_18D_CS_ENERGY_GAINED_BOB, 0.95f},
    {MAP_194_CS_ABOUT_TO_BOB, 0.95f},
    {MAP_197_CS_JINGALING_REVIVE, 0.95f},
    {MAP_198_CS_JINGALING_PALACE_FIX, 0.95f},
    {MAP_199_CS_JINGALING_CELEBRATE, 0.95f},
    {MAP_195_CS_LETS_FIX_BOTTLES, 0.95f},
    {MAP_193_CS_BOTTLES_REVIVED, 0.9f},
    {MAP_192_CS_BOTTLES_GETS_HOME, 0.94f},
    {MAP_191_CS_PARTY_ENDED, 1.0f},
    {MAP_196_CS_GRUNTY_HEAD_PLAYING, 1.0f},
};

// func_80800000_glintrosyncDll
s32 __glintrosyncDll_findCue(s32 map)
{
    s32 i;

    for (i = 0; i < 11; i++) {
        if (map == sIntroSyncCues[i].map) {
            return i;
        }
    }
    return -1;
}

// func_808000BC_glintrosyncDll
u32 __glintrosyncDll_elapsedMicroseconds(u32 start)
{
    u32 now;
    s32 diff;

    now = osGetCount();
    if (now >= gIntroSyncState.startCount) {
        diff = now - gIntroSyncState.startCount;
    } else {
        diff = now - gIntroSyncState.startCount;
    }
    return diff * 0.021333333f;
}

// Starts the real-time reference and picks map's cue.
void glintrosyncDll_entrypoint_0(s32 map)
{
    gIntroSyncState.startCount = osGetCount();
    gIntroSyncState.cue = __glintrosyncDll_findCue(map);
}

// Busy-waits until real time catches up with the scripted time of the current step.
void glintrosyncDll_entrypoint_1(void)
{
    s32 step = gIntroSyncState.cue;
    if (step >= 0) {
        f32 target_time;
        u32 target_us;
        target_time = sIntroSyncCues[step].value - gIntroSyncState.time;
        target_time = target_time * 1000000.0f;
        target_us = target_time < 0.0f ? 0 : (u32) target_time;
        while (__glintrosyncDll_elapsedMicroseconds(gIntroSyncState.startCount) < target_us) {
        }
        gIntroSyncState.time += (f32) __glintrosyncDll_elapsedMicroseconds(gIntroSyncState.startCount) / 1000000.0f;
    }
}

// Sets the intro clock, in seconds.
void glintrosyncDll_entrypoint_2(f32 time)
{
    gIntroSyncState.time = time;
}

// The intro clock, in seconds.
f32 glintrosyncDll_entrypoint_3(void)
{
    return gIntroSyncState.time;
}

// Advances the intro clock; the speed factor drops to 0.86 from 364.5 s on.
void glintrosyncDll_entrypoint_4(f32 delta)
{
    f32 time = gIntroSyncState.time;
    if (time < 364.5f && time + delta >= 364.5f) {
        gIntroSyncState.speed = 0.86f;
    }
    gIntroSyncState.time = time + delta;
}

// The frame's time step times the intro speed.
f32 glintrosyncDll_entrypoint_5(void)
{
    if (func_800C954C()) {
        return time_getDelta() * gIntroSyncState.speed;
    }
    return func_800D9004() * gIntroSyncState.speed;
}

// Sets the intro speed for map_id.
void glintrosyncDll_entrypoint_6(s32 map_id)
{
    s32 i;

    if (_gcsectionDll_entrypoint_4(map_id) == LEVEL_D_CUTSCENE) {
        gIntroSyncState.active = 1;
    } else {
        gIntroSyncState.active = 0;
    }
    gIntroSyncState.speed = 1.0f;
    if (gIntroSyncState.active) {
        for (i = 0; i < 27; i++) {
            if (map_id == sIntroSyncSpeeds[i].map) {
                gIntroSyncState.speed = sIntroSyncSpeeds[i].value;
                break;
            }
        }
    }
}
