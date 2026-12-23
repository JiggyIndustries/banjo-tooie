#include "su/templeboss.h"

void sutempleboss_entrypoint_0(Prop* arg0, s32* map, s32* exit)
{
    s32 boss;
    s32 side;
    s32 pad;
    f32 pos[3];
    f32 other[3];
    f32 dist;

    if (!func_800F4BE4(character_getActiveIndex())) {
        *exit = 0;
        *map = 0;
        return;
    }
    switch (map_getCurrent()) {
        case MAP_177_MT_SLIGHTLY_SACRED_CHAMBER:
            *map = MAP_178_MT_INSIDE_TARGITZAN_TEMPLE;
            if (flag_getValue(FLAG3_9D2_MT_SLIGHTLY_SACRED_CHAMBER_VIA_EXIT_2)) {
                *exit = 2;
            } else {
                *exit = 1;
            }
            break;
        case MAP_17A_MT_TARGITZAN_BOSS:
            *map = MAP_178_MT_INSIDE_TARGITZAN_TEMPLE;
            if (flag_getValue(FLAG3_9D2_MT_SLIGHTLY_SACRED_CHAMBER_VIA_EXIT_2)) {
                *exit = 1;
            } else {
                *exit = 2;
            }
            break;
        case MAP_178_MT_INSIDE_TARGITZAN_TEMPLE:
            ml_vec3s_to_vec3f(pos, arg0->position);
            ml_vec3s_to_vec3f(other, _gccubesearch_entrypoint_15(PROP_001_EXIT_1, 0, pos)->position);
            dist = ml_vec3f_distance_sq(pos, other);
            ml_vec3s_to_vec3f(other, _gccubesearch_entrypoint_15(PROP_002_EXIT_2, 0, pos)->position);
            side = (dist < ml_vec3f_distance_sq(pos, other)) ? 0 : 1;
            if (collectable_isCollected(JIGGY_2_MT_TARGITZAN_SLIGHTLY_SACRED_CHAMBER, TYPE_1_JIGGY)) {
                if (flag_getValue(FLAG3_9D2_MT_SLIGHTLY_SACRED_CHAMBER_VIA_EXIT_2)) {
                    boss = side ^ 1;
                } else {
                    boss = side;
                }
            } else {
                boss = 0;
                flag_setValue(FLAG3_9D2_MT_SLIGHTLY_SACRED_CHAMBER_VIA_EXIT_2, side);
            }
            if (boss) {
                *map = MAP_17A_MT_TARGITZAN_BOSS;
            } else {
                *map = MAP_177_MT_SLIGHTLY_SACRED_CHAMBER;
            }
            *exit = 1;
            break;
    }
}
