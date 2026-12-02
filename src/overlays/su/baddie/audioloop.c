#include "su/baddieaudioloop.h"

s16 D_808003C0_subaddieaudioloop[6] = {518, 1, 200, 3000, 7, 0};
s16 D_808003CC_subaddieaudioloop[18] = {774, 7, 19, SFX_560_ALARM, 1, 1000, 4000, 22, 25000, 17, 0, 0, 0, 0, 0, 0, 0, 0};

void subaddieaudioloop_entrypoint_0(Actor* arg0, f32 arg1)
{
    if (arg0->unk5F) {
        sfxsource_setPitch(arg0->unk5F, arg1);
    }
}

void subaddieaudioloop_entrypoint_1(Actor* arg0, s32 arg1)
{
    if (arg0->unk5F) {
        sfxsource_setVolume(arg0->unk5F, arg1);
    }
}

void subaddieaudioloop_entrypoint_2(Actor* arg0)
{
    arg0->unk5F = subaddieaudioloop_entrypoint_3(arg0->unk5F);
}

u8 subaddieaudioloop_entrypoint_3(u8 id)
{
    if (id) {
        sfxsource_freeSfxsourceByIndex(id);
        id = 0;
    }
    return id;
}

s32 subaddieaudioloop_entrypoint_4(Actor* arg0, f32* position, s32 arg2, s16* arg3)
{
    arg0->unk5F = subaddieaudioloop_entrypoint_7(arg0->unk5F, position, arg2, arg3, arg0->unk70_0);
    return arg0->unk5F != 0;
}

void subaddieaudioloop_entrypoint_5(Actor* arg0, f32* position, s32 arg2, s32 range, s16* arg4)
{
    f32 playerPos[3];

    if (arg2) {
        func_8010D640(playerPos);
        if (range == -1) {
            range = 3000;
        }
        if (ml_vec3f_distance_sq(playerPos, position) > range * range) {
            arg2 = FALSE;
        }
    }
    subaddieaudioloop_entrypoint_4(arg0, position, arg2, arg4);
}

s32 subaddieaudioloop_entrypoint_6(u8 id, f32* position, s32 arg2, s32 range, s16* arg4, s32 arg5)
{
    f32 playerPos[3];

    if (arg2) {
        func_8010D640(playerPos);
        if (range == -1) {
            range = 3000;
        }
        if (ml_vec3f_distance_sq(playerPos, position) > range * range) {
            arg2 = FALSE;
        }
    }
    return subaddieaudioloop_entrypoint_7(id, position, arg2, arg4, arg5);
}

s32 subaddieaudioloop_entrypoint_7(u8 id, f32* position, s32 arg2, s16* arg3, s32 arg4)
{
    if (arg2) {
        if (!id) {
            id = sfxsource_runCommandList(id, position, D_808003C0_subaddieaudioloop);
            sfxsource_runCommandList(id, position, arg3);
        }
        if (id) {
            _subaddieaudioquick_entrypoint_0(id, arg4);
            sfxsource_runCommandList(id, position, NULL);
            func_800C3BDC(id);
        }
    } else if (id) {
        sfxsource_freeSfxsourceByIndex(id);
        id = 0;
    }
    return id;
}

f32 subaddieaudioloop_entrypoint_8(Actor* arg0, f32* position, s32 arg2, f32 arg3)
{
    if (arg2) {
        if (!arg0->unk5F) {
            arg0->unk5F = sfxsource_runCommandList(0, arg0->position, D_808003CC_subaddieaudioloop);
            arg3 = 0.7f;
        } else if (timer_reachedZeroRepeating(&arg3, 0.7f)) {
            if (arg0->unk5F) {
                func_800C3BDC(arg0->unk5F);
            }
        }
    } else if (arg0->unk5F) {
        sfxsource_freeSfxsourceByIndex(arg0->unk5F);
        arg0->unk5F = 0;
    }
    return arg3;
}
