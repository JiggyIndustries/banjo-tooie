#include "id/twinklea.h"

void idtwinklea_entrypoint_0(IdTwinklea* twinkle, s32 arg1, GlIdMake *arg2, s32 arg3)
{
    twinkle->begin = NULL;
    twinkle->end = NULL;
}

void idtwinklea_entrypoint_1(void *arg0) 
{
}
void idtwinklea_entrypoint_2(IdTwinklea* twinkle, GlIdMake *arg1, s32 arg2)
{
    IdTwinkle *src;

    src = _idworld_entrypoint_2(arg2 - 200);
    if (src != NULL) {
        _idtwinkle_entrypoint_6(src, &twinkle->begin, &twinkle->end);
        _glid_entrypoint_0(arg1, arg2, (GlIdRunFunc) _idtwinklea_entrypoint_3, twinkle);
    }
}

void idtwinklea_entrypoint_3(s32 arg0, Vtx* src, Vtx* dst, s32 count, IdTwinklea* twinkle)
{
    Vtx* end;
    IdTwinklePoint* it;
    IdTwinklePoint* last;
    f32 alpha;

    for (end = src + count; src < end; src++, dst++) {
        it = twinkle->begin;
        last = twinkle->end;
        for (; it < last; it++) {
            if (src->v.ob[0] == it->pos[0] && src->v.ob[1] == it->pos[1] && src->v.ob[2] == it->pos[2]) {
                break;
            }
        }
        if (it == last) {
            alpha = 0.0f;
        } else {
            alpha = 1.0f;
        }
        if (alpha > 1.0f) {
            alpha = 1.0f;
        }
        dst->v.cn[3] = alpha * 255.0f;
    }
}
