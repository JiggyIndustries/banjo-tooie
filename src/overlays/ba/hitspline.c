// Collision mode 10 ("hit spline") for the player: sweeps a sphere from the player's centre
// and, on a hit, pushes the player out along the hit normal.
#include "common.h"

extern void func_80095870(void *, f32 *, f32 *);
extern s32 func_8009588C(void *);
extern void *func_800C6C94(f32 *, f32, f32 *, u32);
extern void ml_vec3f_assign_value(f32 *, f32, f32, f32);
extern void ml_getScaledVec3f(f32 *, f32 *, f32);
extern s32 func_800FAB50(f32 *, f32 *, f32 *, u32, f32);

// Sweeps a sphere from the player's centre; on a hit, pushes the player out along the hit normal.
void bahitspline_entrypoint_0(void *player)
{
    void *hit;
    f32 center_height;
    f32 radius;
    f32 pos[3];
    f32 center[3];
    f32 normal[3];
    f32 sweep_from[3];
    f32 sweep_to[3];
    u32 flags;
    f32 offset[3];

    func_80095870(player, &center_height, &radius);
    player_getCoords(player, pos);
    ml_vec3f_assign_value(center, pos[0], pos[1] + center_height, pos[2]);
    ml_vec3f_copy(sweep_to, center);
    flags = func_8009588C(player);
    hit = func_800C6C94(sweep_to, radius, normal, flags);
    if (hit) {
        ml_getScaledVec3f(offset, normal, radius * 1.01f);
        ml_vec3f_sum(sweep_from, sweep_to, offset);
        if (func_800FAB50(sweep_from, sweep_to, normal, flags, radius)) {
            ml_getdiff_vec3f(offset, sweep_to, center);
            ml_vec3f_add(pos, offset);
            player_setCoords(player, pos);
            func_8009C21C(player);
        }
    }
}

void bahitspline_entrypoint_1(s32 arg0)
{
}

void bahitspline_entrypoint_2(void *player)
{
}
