#include "su/baddieaudioquick.h"

s16 D_808001D0_subaddieaudioquick[8] = {262, 1, 200, 3000, 7, 0, 0, 0};

void subaddieaudioquick_entrypoint_0(u8 id, s32 arg1)
{
    if (arg1) {
        func_800C3418(id, 1);
        func_800C32C4(id, 0x40);
    } else {
        func_800C3418(id, 2);
    }
}

u8 subaddieaudioquick_entrypoint_1(Actor* arg0, f32* position)
{
    u8 id;

    id = sfxsource_runCommandList(0, position, D_808001D0_subaddieaudioquick);
    subaddieaudioquick_entrypoint_0(id, arg0->unk70_0);
    return id;
}

void subaddieaudioquick_entrypoint_2(Actor* arg0, f32* position, s16* arg2)
{
    u8 id;

    id = subaddieaudioquick_entrypoint_1(arg0, position);
    sfxsource_runCommandList(id, position, arg2);
    func_800C3BDC(id);
}

s32 subaddieaudioquick_entrypoint_3(Actor* arg0, f32* position, s16* arg2, f32 arg3)
{
    if (func_80101E14(arg0, arg3)) {
        subaddieaudioquick_entrypoint_2(arg0, position, arg2);
        return TRUE;
    }
    return FALSE;
}

s32 subaddieaudioquick_entrypoint_4(Actor* arg0, f32* position, s16* arg2, f32* arg3)
{
    while (*arg3 != -1.0f) {
        if (func_80101E14(arg0, *arg3)) {
            subaddieaudioquick_entrypoint_2(arg0, position, arg2);
            return TRUE;
        }
        arg3++;
    }
    return FALSE;
}
