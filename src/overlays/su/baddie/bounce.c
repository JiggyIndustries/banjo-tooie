#include "su/baddiebounce.h"

#define BOUNCE_DATA(a) ((BounceData*)(a)->actorData)

typedef struct {
    f32 target[3];
    f32 launchSpeed;
    f32 velocity[3];
    f32 gravity;
} BounceData;

void subaddiebounce_entrypoint_0(Actor* arg0)
{
    f32 speed;
    f32 time;
    f32 y;
    s32 pad[2];

    time = 0.0f;
    speed = BOUNCE_DATA(arg0)->launchSpeed;
    y = arg0->position[1];
    while (speed > 0.0f || BOUNCE_DATA(arg0)->target[1] < y) {
        y += speed * 0.016666668f;
        time += 0.016666668f;
        speed += BOUNCE_DATA(arg0)->gravity * 0.016666668f;
    }
    ml_getdiff_vec3f(BOUNCE_DATA(arg0)->velocity, BOUNCE_DATA(arg0)->target, arg0->position);
    ml_vec3f_apply_scale(BOUNCE_DATA(arg0)->velocity, 1.0f / time);
    BOUNCE_DATA(arg0)->velocity[1] = BOUNCE_DATA(arg0)->launchSpeed;
}

s32 subaddiebounce_entrypoint_1(Actor* arg0)
{
    f32 dt;
    f32 step[3];

    dt = time_getDelta();
    if (BOUNCE_DATA(arg0)->target[1] < arg0->position[1] || BOUNCE_DATA(arg0)->velocity[1] > 0.0f) {
        ml_getScaledVec3f(step, BOUNCE_DATA(arg0)->velocity, dt);
        ml_vec3f_add(arg0->position, step);
        if (arg0->position[1] < BOUNCE_DATA(arg0)->target[1]) {
            arg0->position[1] = BOUNCE_DATA(arg0)->target[1];
            BOUNCE_DATA(arg0)->velocity[0] = 0.0f;
            BOUNCE_DATA(arg0)->velocity[2] = 0.0f;
            BOUNCE_DATA(arg0)->velocity[1] *= -0.5f;
            return TRUE;
        }
        BOUNCE_DATA(arg0)->velocity[1] += BOUNCE_DATA(arg0)->gravity * dt;
        return FALSE;
    }
    return TRUE;
}

s32 subaddiebounce_entrypoint_2(Actor* arg0)
{
    f32 dt;

    dt = time_getDelta();
    if (BOUNCE_DATA(arg0)->target[1] < arg0->position[1] || BOUNCE_DATA(arg0)->velocity[1] > 0.0f) {
        arg0->position[1] += BOUNCE_DATA(arg0)->velocity[1] * dt;
        if (arg0->position[1] < BOUNCE_DATA(arg0)->target[1]) {
            arg0->position[1] = BOUNCE_DATA(arg0)->target[1];
            BOUNCE_DATA(arg0)->velocity[1] *= -0.5f;
            return TRUE;
        }
        BOUNCE_DATA(arg0)->velocity[1] += BOUNCE_DATA(arg0)->gravity * dt;
        return FALSE;
    }
    return TRUE;
}
