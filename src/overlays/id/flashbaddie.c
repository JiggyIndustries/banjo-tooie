#include "id/flashbaddie.h"

void idflashbaddie_entrypoint_0(s32 arg0, Vtx* src, Vtx* dst, s32 count, IdFlashBaddie* flash)
{
    Vtx* end;
    s32 add;
    s32 c;

    add = flash->intensity * 50.0f;
    for (end = src + count; src < end; src++, dst++) {
        c = src->v.cn[0] + add;
        if (c >= 0x100) {
            c = 0xFF;
        }
        dst->v.cn[0] = c;
        c = src->v.cn[1] + add;
        if (c >= 0x100) {
            c = 0xFF;
        }
        dst->v.cn[1] = c;
        c = src->v.cn[2] + add;
        if (c >= 0x100) {
            c = 0xFF;
        }
        dst->v.cn[2] = c;
    }
}

void idflashbaddie_entrypoint_1(s32 arg0) 
{
}
void idflashbaddie_entrypoint_2(IdFlashBaddie* flash, s32 arg1, s32 arg2, s32 arg3)
{
    flash->intensity = 0.0f;
}

void idflashbaddie_entrypoint_3(IdFlashBaddie* flash, GlIdMake *arg1, s32 arg2)
{
    IdFlasha* flasha;

    flasha = func_80106520(arg2 - 100);
    if (flasha != NULL) {
        flash->intensity = _idflasha_entrypoint_1(flasha) * 0.003921569f;
    } else {
        flash->intensity = 0.0f;
    }
    _glid_entrypoint_0(arg1, arg2, (GlIdRunFunc) _idflashbaddie_entrypoint_0, flash);
}
