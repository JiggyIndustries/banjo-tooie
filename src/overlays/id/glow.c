#include "id/glow.h"

void idglow_entrypoint_0(s32 arg0, Vtx* src, Vtx* dst, s32 count, IdGlow* glow)
{
    Vtx* end;
    f32 brightness;

    brightness = glow->brightness;
    for (end = src + count; src < end; src++, dst++) {
        dst->v.cn[0] = (u32)src->v.cn[0] * brightness;
        dst->v.cn[1] = (u32)src->v.cn[1] * brightness;
        dst->v.cn[2] = (u32)src->v.cn[2] * brightness;
    }
}

void idglow_entrypoint_1(void *arg0) 
{
}
void idglow_entrypoint_2(IdGlow* glow, s32 speed, GlIdMake *arg2, s32 arg3)
{
    glow->brightness = 0.5f;
    glow->speed = (speed + 1.0f) * 0.01f;
}

void idglow_entrypoint_3(IdGlow* glow, GlIdMake *arg1, s32 arg2)
{
    f32 dt;

    dt = time_getDelta();
    glow->brightness += glow->speed * dt;
    if (glow->brightness >= 1.0f) {
        glow->brightness = 1.0f;
        glow->speed = -glow->speed;
    } else if (glow->brightness < 0.3f) {
        glow->brightness = 0.3f;
        glow->speed = -glow->speed;
    }
    _glid_entrypoint_0(arg1, arg2, (GlIdRunFunc) _idglow_entrypoint_0, glow);
}
