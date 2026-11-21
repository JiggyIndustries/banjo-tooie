// Ledge mover (baphysics): integrates the player's position from velocity while hanging on a ledge.

#include "common.h"
#include "overlays/ba/playerstate.h"

extern void func_8009BC08(PlayerState *, f32 *);
extern void func_8009BB24(PlayerState *, f32 *);
extern f32 time_getDelta(void);
extern void ml_vec3f_apply_scale(f32 *, f32);
extern void ml_vec3f_add(f32 *, f32 *);
extern void func_8009B98C(PlayerState *, f32 *);

s32 bamoveledge_entrypoint_0()
{
    return 0x4;
}

void bamoveledge_entrypoint_1(s32 actor)
{
}

void bamoveledge_entrypoint_2(s32 actor)
{
}

// Integrates position from velocity while hanging on a ledge.
void bamoveledge_entrypoint_3(PlayerState *player)
{
    f32 velocity[3];
    f32 pos[3];

    func_8009BC08(player, pos);
    func_8009BB24(player, velocity);
    ml_vec3f_apply_scale(velocity, time_getDelta());
    ml_vec3f_add(pos, velocity);
    func_8009B98C(player, pos);
}
