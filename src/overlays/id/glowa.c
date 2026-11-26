#include "id/glowa.h"

void idglowa_entrypoint_0(s32 arg0, Vtx* src, Vtx* dst, s32 count, IdGlowa* glow)
{
    Vtx* end;
    f32 alpha;

    alpha = glow->alpha;
    for (end = src + count; src < end; src++, dst++) {
        dst->v.cn[3] = (u32)src->v.cn[3] * alpha;
    }
}

f32 idglowa_entrypoint_1(IdGlowa* glow)
{
    return glow->alpha;
}

void func_808000E8_idglowa(IdGlowa* glow, s32 state)
{
    if (state == 2) {
        glow->timer = 1.0f;
    }
    glow->state = state;
}

void idglowa_entrypoint_2(void *arg0) 
{
}
void idglowa_entrypoint_3(IdGlowa* glow, s32 speed, GlIdMake *arg2, s32 arg3)
{
    glow->state = 0;
    glow->alpha = 0.5f;
    glow->speed = (speed + 1) * 0.01f;
    func_808000E8_idglowa(glow, 1);
}

void idglowa_entrypoint_4(IdGlowa* glow, GlIdMake *arg1, s32 arg2)
{
    f32 dt;

    dt = time_getDelta();
    if (glow->state == 1) {
        glow->alpha += glow->speed * dt;
        if (glow->alpha >= 1.0f) {
            glow->alpha = 1.0f;
            glow->speed = -glow->speed;
        } else if (glow->alpha < 0.0f) {
            glow->alpha = 0.0f;
            glow->speed = -glow->speed;
            func_808000E8_idglowa(glow, 2);
            return;
        }
    }
    if (glow->state == 2) {
        if (ml_timer_update(&glow->timer, dt)) {
            func_808000E8_idglowa(glow, 1);
        }
    }
    _glid_entrypoint_0(arg1, arg2, (GlIdRunFunc) _idglowa_entrypoint_0, glow);
}
