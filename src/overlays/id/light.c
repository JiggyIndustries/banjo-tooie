#include "id/light.h"

void idlight_entrypoint_0(s32 arg0, Vtx* src, Vtx* dst, s32 count, IdLight* light)
{
    Vtx* end;
    f32 brightness;

    brightness = light->brightness;
    for (end = src + count; src < end; src++, dst++) {
        dst->v.cn[0] = (u32)src->v.cn[0] * brightness;
        dst->v.cn[1] = (u32)src->v.cn[1] * brightness;
        dst->v.cn[2] = (u32)src->v.cn[2] * brightness;
    }
}

void idlight_entrypoint_1(void *arg0) 
{
}
void idlight_entrypoint_2(IdLight* light, s32 arg1, GlIdMake *arg2, s32 arg3)
{
    light->brightness = 1.0f;
}

void idlight_entrypoint_3(IdLight* light, GlIdMake *arg1, s32 arg2)
{
    light->brightness += rand2_fBounded(-0.04f, 0.04f);
    light->brightness = (light->brightness > 1.0f) ? 1.0f : light->brightness;
    light->brightness = (light->brightness < 0.8f) ? 0.8f : light->brightness;
    _glid_entrypoint_0(arg1, arg2, (GlIdRunFunc) _idlight_entrypoint_0, light);
}
