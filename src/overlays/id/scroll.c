#include "id/scroll.h"

void idscroll_entrypoint_0(s32 arg0, Vtx* src, Vtx* dst, s32 count, IdScroll* scroll)
{
    Vtx* end;
    s16 scrollT;
    s32 tc;

    scrollT = scroll->scrollT;
    for (end = src + count; src < end; src++, dst++) {
        tc = src->v.tc[1] + scrollT;
        tc -= 0x2000;
        dst->v.tc[1] = tc;
    }
}

void idscroll_entrypoint_1(void *arg0) 
{
}
void idscroll_entrypoint_2(IdScroll* scroll, s32 speed, GlIdMake *arg2, s32 arg3)
{
    scroll->offset = 0.0f;
    scroll->speed = speed;
}

void idscroll_entrypoint_3(IdScroll* scroll, GlIdMake *arg1, s32 arg2)
{
    f32 dt;
    s32 scrollT;

    dt = time_getDelta();
    scroll->offset += scroll->speed * 64.0f * dt;
    scrollT = scroll->offset;
    if (scrollT > 0x2000) {
        scroll->offset -= 8192.0f;
        scrollT = scroll->offset;
    }
    scroll->scrollT = scrollT;
    _glid_entrypoint_0(arg1, arg2, (GlIdRunFunc) _idscroll_entrypoint_0, scroll);
}
