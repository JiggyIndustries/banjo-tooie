#include "su/deathmatch.h"

Prop* B_80800300_sudeathmatch[40];
u8 B_808003A0_sudeathmatch[40];
s32 B_808003C8_sudeathmatch;

s32 sudeathmatch_entrypoint_0(s32 player, f32 position[3], f32 rotation[3])
{
    s32 i;
    s32 count;
    f32 others[8][3];
    s32 numProps;
    s32 slot;
    s32 index;
    f32 pos[3];
    Prop* prop;
    s32 radius;
    s32 angle;
    s32 pad;
    f32 offset[3];

    for (i = 0, count = 0; i < character_getMaxCharacters(); i++) {
        if (i != player && func_800F6438(i)) {
            character_getCoords(i, others[count++]);
        }
    }
    numProps = _gccubesearch_entrypoint_9(PROP_2B7_MP_SPAWN_POINT, B_80800300_sudeathmatch, 40);
    if (numProps == 0) {
        return FALSE;
    }
    for (i = 0; i < numProps; i++) {
        B_808003A0_sudeathmatch[i] = i;
    }
    B_808003A0_sudeathmatch[B_808003C8_sudeathmatch] = B_808003A0_sudeathmatch[--numProps];
    while (numProps > 0) {
        slot = rand_f() * (numProps - 0.5f);
        index = B_808003A0_sudeathmatch[slot];
        prop = B_80800300_sudeathmatch[index];
        _gspropctrl_entrypoint_11(prop, pos);
        for (i = 0; i < count; i++) {
            if (ml_vec3f_horizontal_distance_squared_zero_likely(pos, others[i]) < 160000.0f) {
                if (numProps >= 2) {
                    B_808003A0_sudeathmatch[slot] = B_808003A0_sudeathmatch[--numProps];
                } else {
                    i = count;
                }
                break;
            }
        }
        if (i == count) {
            radius = _gspropctrl_entrypoint_8(prop);
            angle = _gspropctrl_entrypoint_12(prop);
            offset[0] = rand_fBounded(-1.0f, 1.0f) * radius;
            offset[1] = 0.0f;
            offset[2] = rand_fBounded(-1.0f, 1.0f) * radius;
            ml_vec3f_sum(position, pos, offset);
            rotation[0] = rotation[2] = 0.0f;
            rotation[1] = angle;
            B_808003C8_sudeathmatch = index;
            return TRUE;
        }
    }
    return FALSE;
}
