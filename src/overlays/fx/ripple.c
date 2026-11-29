#include "fx/ripple.h"

s32 func_80800000_fxripple(f32*, struct IdWater **, struct CollisionTri *);
Emitter *func_80800094_fxripple(s32, f32[3], struct CollisionTri *);

s16 D_80800280_fxripple[16] = {43, 179, 230, 21, 0, 128, 34, 25, 25, 102, 153, 31, -1, -512, 0, 0};
s16 D_808002A0_fxripple[16] = {43, 204, 307, 21, 0, 128, 34, 25, 25, 230, 460, 31, -1, -512, 0, 0};
s16 D_808002C0_fxripple[16] = {43, 204, 256, 21, 0, 128, 34, 25, 25, 153, 256, 31, -1, -512, 0, 0};
s16 D_808002E0_fxripple[16] = {43, 179, 179, 21, 0, 128, 34, 102, 102, 460, 486, 31, -1, -512, 0, 0};
s16 D_80800300_fxripple[16] = {43, 384, 384, 21, 0, 128, 34, 25, 25, 3072, 3072, 31, -1, -512, 0, 0};
s16 *D_80800320_fxripple[5] = {D_80800280_fxripple, D_808002A0_fxripple, D_808002C0_fxripple, D_808002E0_fxripple,
    D_80800300_fxripple};
s16 D_80800334_fxripple[6] = {29, ASSET_9DB_SPRITE_RIPPLE, 22, 4097, 0, 0};

s32 func_80800000_fxripple(f32* arg0, struct IdWater **arg1, struct CollisionTri *arg2)
{
    f32 sp1C;

    *arg1 = NULL;
    if (arg2 != NULL)
    {
        arg0[1] += 1.0f;
    }
    else
    {
        arg2 = func_800FB2AC(arg0, 50.0f);
        if (arg2 == NULL)
        {
            return 0;
        }
    }
    if (func_800FB338(arg0, arg2, arg1, &sp1C) != 0)
    {
        arg0[1] = sp1C;
    }
    return 1;
}

Emitter *func_80800094_fxripple(s32 arg0, f32* arg1, struct CollisionTri *arg2)
{
    struct IdWater *sp3C;
    f32 sp30[3];
    Emitter *temp_v0;

    ml_vec3f_copy(sp30, arg1);
    if (func_80800000_fxripple(sp30, &sp3C, arg2) == 0)
    {
        return NULL;
    }
    sp30[1] += 3.0f;
    temp_v0 = func_800B5BE4(3);
    if (sp3C != NULL)
    {
        func_800BA660(temp_v0, sp3C, sp30[1]);
    }
    else
    {
        func_800BA660(temp_v0, NULL, 0);
    }
    func_800BABB8(temp_v0, sp30, NULL, 1.0f, D_80800334_fxripple);
    func_800BABB8(temp_v0, NULL, NULL, 1.0f, D_80800320_fxripple[arg0]);
    return temp_v0;
}

void fxripple_entrypoint_0(s32 a0, f32* a1)
{
    Emitter *temp_v0;

    temp_v0 = func_80800094_fxripple(a0, a1, NULL);
    if (temp_v0 != NULL)
    {
        func_800BA22C(temp_v0, 1);
    }
}

void fxripple_entrypoint_1(s32 arg0, f32* arg1, struct CollisionTri *arg2)
{
    Emitter *temp_v0;
    temp_v0 = func_80800094_fxripple(arg0, arg1, arg2);
    if (temp_v0 != NULL)
    {
        func_800BA22C(temp_v0, 1);
    }
}

void fxripple_entrypoint_2(s32 arg0, f32* arg1)
{
    func_80800094_fxripple(arg0, arg1, NULL);
}

void fxripple_entrypoint_3(s32 arg0, f32* arg1, struct CollisionTri *arg2)
{
    func_80800094_fxripple(arg0,arg1,arg2);
}

void fxripple_entrypoint_4(f32 arg0)
{
    func_800BA5D0(func_800B5BE4(3), (s16)(s32)arg0);
}