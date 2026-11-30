#include "core2/baddiemem.h"
#include "ba/playerstate.h"
#include "su/baddiefx.h"
#include "su/baddietaxi.h"

BoneTransformList D_80135AB0;
BoneTransform D_80135AB8[109];
TaxiFlight D_80136BC0;
SuBaddieFxSound D_80136BE8;
UNKfunc_800DBEB0_ARG0 D_80136BF8;
Actor* D_80136D10[30];
Unk80136D88 D_80136D88[11];


CustomHitRecord D_80124400[1] = {{{0.0f, 0.0f, 0.0f}, 0.0f, -1}};

BoneTransformList *func_801040D0(void)
{
    D_80135AB0.ptr = D_80135AB8;
    D_80135AB0.count = 0x6D;
    boneTransformList_reset(&D_80135AB0);
    return &D_80135AB0;
}

struct TaxiFlight *func_8010410C(void)
{
    return &D_80136BC0;
}

struct su_baddie_fx_sound_s* func_80104118(void)
{
    return &D_80136BE8;
}

CustomHitRecord *func_80104124(void)
{
    return D_80124400;
}

struct UNKfunc_800DBEB0_ARG0 *func_80104130(void)
{
    return &D_80136BF8;
}

Actor** func_8010413C(void)
{
    return D_80136D10;
}

Unk80136D88* func_80104148(s32 index)
{
    return &D_80136D88[index];
}
