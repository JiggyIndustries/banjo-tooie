// Warp routing inside Targitzan's temple: decides whether a warp leads to the boss room or to
// the Slightly Sacred Chamber, depending on the map and exit used.
#include "common.h"

extern f32 ml_vec3f_distance_sq(f32 *, f32 *);
extern void flag_setValue();
extern void ml_vec3s_to_vec3f();

// Picks the warp target map and entrance inside Targitzan's temple.
void sutempleboss_entrypoint_0(void *actor, s32 *out_map, s32 *out_entrance)
{
    s32 use_boss;
    s32 exit_idx;
    f32 dist_b;
    f32 pos[3];
    f32 exit_pos[3];
    f32 dist_a;

    if (!func_800F4BE4(character_getActiveIndex())) {
        *out_entrance = 0;
        *out_map = 0;
        return;
    }
    switch (map_getCurrent()) {
        case 0x177:
            *out_map = 0x178;
            if (flag_getValue(0x9D2))
                *out_entrance = 2;
            else
                *out_entrance = 1;
            return;
        case 0x17A:
            *out_map = 0x178;
            if (flag_getValue(0x9D2))
                *out_entrance = 1;
            else
                *out_entrance = 2;
            return;
        case 0x178:
            ml_vec3s_to_vec3f(pos, actor);
            ml_vec3s_to_vec3f(exit_pos, _gccubesearch_entrypoint_15(1, 0, pos));
            dist_a = ml_vec3f_distance_sq(pos, exit_pos);
            ml_vec3s_to_vec3f(exit_pos, _gccubesearch_entrypoint_15(2, 0, pos));
            dist_b = ml_vec3f_distance_sq(pos, exit_pos);
            exit_idx = dist_a < dist_b ? 0 : 1;
            // Flag 0x9D2 swaps the two doors; chosen once on first use.
            if (collectable_isCollected(2, 1, exit_idx)) {
                if (flag_getValue(0x9D2))
                    use_boss = exit_idx ^ 1;
                else
                    use_boss = exit_idx;
            } else {
                use_boss = 0;
                flag_setValue(0x9D2, exit_idx);
            }
            if (use_boss)
                *out_map = 0x17A;
            else
                *out_map = 0x177;
            *out_entrance = 1;
    }
}
