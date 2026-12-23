#include "ba/move/ledge.h"

s32 bamoveledge_entrypoint_0(void) 
{
    return 0x4;
}

void bamoveledge_entrypoint_1(PlayerState *arg0) {}

void bamoveledge_entrypoint_2(PlayerState *arg0) {}

void bamoveledge_entrypoint_3(PlayerState *self) {
    f32 velocity[3];
    f32 position[3];

    baphysics_get_target_coords(self, position);
    baphysics_get_velocity_vec3f(self, velocity);
    ml_vec3f_apply_scale(velocity, time_getDelta());
    ml_vec3f_add(position, velocity);
    baphysics_set_target_coords(self, position);
}
