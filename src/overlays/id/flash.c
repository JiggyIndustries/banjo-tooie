#include "id/flash.h"

void idflash_entrypoint_0(s32 arg0, Vtx* src, Vtx* dst, s32 count, IdFlash* flash)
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

void idflash_entrypoint_1(void *arg0) 
{
}
void idflash_entrypoint_2(IdFlash* flash, s32 arg1, GlIdMake *arg2, s32 arg3)
{
    flash->intensity = 0.0f;
}

void idflash_entrypoint_3(IdFlash* flash, GlIdMake *arg1, s32 arg2)
{
    IdFlasha* flasha;

    flasha = _idworld_entrypoint_1(arg2 - 100);
    if (flasha != NULL) {
        flash->intensity = _idflasha_entrypoint_1(flasha) * 0.003921569f;
    } else {
        flash->intensity = 0.0f;
    }
    _glid_entrypoint_0(arg1, arg2, (GlIdRunFunc) _idflash_entrypoint_0, flash);
}
