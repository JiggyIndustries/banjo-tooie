#include "ba/mum.h"

s16 D_80800280_bamum[24] = {
    29, ASSET_9E9_SPRITE_DARK_PURPLE_SPARKLE, 21, 0, 102, 12, 2, 34, 20, 20, 51, 51, 39, 0, 400, 0, 440, 22, 4096, 43, 76, 84, 0, 0
};

s32 bamum_entrypoint_0(void) 
{
    return 0x8;
}

void func_80800008_bamum(PlayerState* self)
{
    self->mum->unk4 = 0.0f;
}

void func_80800018_bamum(PlayerState* self)
{
    f32 offset[3];
    f32 diff[3];
    f32 pos[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    f32 angles[2];
    Emitter *particle;

    particle = func_800B5BE4(0xD);
    if (self->mum->unk4 != 0.0f) {
        player_getCoords(self, pos);
        player_getPrevCoords(self, sp60);
        ml_getdiff_vec3f(diff, pos, sp60);
        func_80092C6C(self, sp54);
        func_80092C48(self, sp48);
        ml_vec3f_add(sp54, diff);
        ml_vec3f_add(sp48, diff);
        ml_getdiff_vec3f(diff, sp48, sp54);
        func_800F1A88(diff, angles);
        angles[0] = -angles[0];
        ml_vec3f_clear(offset);
        ml_vec3f_sum(sp3C, sp48, offset);
        func_800BA994(particle, angles[0] - 20.0f, angles[1] - 40.0f, 400, angles[0] + 20.0f, angles[1] + 40.0f, 400);
        func_800BABB8(particle, sp3C, NULL, 1.0f, D_80800280_bamum);
        func_800BA22C(particle, self->mum->unk4 * 3.0f + 0.5f);
    }
}

void bamum_entrypoint_1(PlayerState *arg0) 
{
}

void bamum_entrypoint_2(PlayerState* self)
{
    func_80800008_bamum(self);
    func_8009ADF0(self, 5, 0);
}

void bamum_entrypoint_3(PlayerState* self)
{
    func_80800018_bamum(self);
}

void bamum_entrypoint_4(PlayerState* self, s32 arg1)
{
    if (arg1) {
        func_8009ADF0(self, 5, 1);
        func_80800008_bamum(self);
    } else {
        func_8009ADF0(self, 5, 0);
    }
}

void bamum_entrypoint_5(PlayerState* self, f32 arg1)
{
    self->mum->unk4 = arg1;
}
