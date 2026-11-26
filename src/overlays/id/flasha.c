#include "id/flasha.h"

void idflasha_entrypoint_0(s32 arg0, Vtx* src, Vtx* dst, s32 count, IdFlasha* flash)
{
    Vtx* end;
    s32 alpha;

    alpha = flash->alpha;
    for (end = src + count; src < end; src++, dst++) {
        dst->v.cn[3] = alpha;
    }
}

void func_80800038_idflasha(IdFlasha* flash, s32 state)
{
    if (state == 1) {
        flash->alpha = 0;
        flash->peak = rand2_iBounded(200, 255);
        flash->count++;
        flash->duration = flash->timer = rand2_fBounded(0.08f, 0.12f);
    }
    if (state == 0) {
        flash->alpha = 0;
        if (flash->count > 0 && flash->count < flash->maxCount) {
            flash->timer = rand2_fBounded(0.1f, 0.2f);
        } else {
            flash->count = 0;
            flash->maxCount = rand2_iBounded(1, 4);
            flash->timer = rand2_fBounded(4.0f, 6.0f);
        }
    }
    flash->state = state;
}

s32 idflasha_entrypoint_1(IdFlasha* flash)
{
    return flash->alpha;
}

void idflasha_entrypoint_2(void *arg0) 
{
}
void idflasha_entrypoint_3(IdFlasha* flash, s32 arg1, GlIdMake *arg2, s32 arg3)
{
    flash->alpha = 0;
    flash->count = 0;
    flash->maxCount = 2;
    flash->state = 0;
    func_80800038_idflasha(flash, 0);
}

void idflasha_entrypoint_4(IdFlasha* flash, GlIdMake *arg1, s32 arg2)
{
    f32 dt;

    dt = time_getDelta();
    if (flash->state == 0) {
        if (ml_timer_update(&flash->timer, dt)) {
            func_80800038_idflasha(flash, 1);
        }
    }
    if (flash->state == 1) {
        if (flash->timer <= 0.04f) {
            flash->alpha = flash->timer / 0.04f * flash->peak;
        } else if (flash->timer < flash->duration - 0.04f) {
            flash->alpha = flash->peak;
        } else {
            flash->alpha = (flash->duration - flash->timer) / 0.04f * flash->peak;
        }
        if (ml_timer_update(&flash->timer, dt)) {
            func_80800038_idflasha(flash, 0);
        }
    }
    _glid_entrypoint_0(arg1, arg2, (GlIdRunFunc) _idflasha_entrypoint_0, flash);
}
