#include "core2/1EDD9C0.h"

extern Unk80135AB0 D_80135AB0;
extern u8 D_80135AB8[];
extern u8 D_80136BC0[];
extern struct su_baddie_fx_sound_s D_80136BE8;
extern u8 D_80136BF8[];
extern Actor* D_80136D10[];
extern Unk80136D88 D_80136D88[];

u8 D_80124400[32] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0};

Unk80135AB0 *func_801040D0(void)
{
    D_80135AB0.list = D_80135AB8;
    D_80135AB0.count = 0x6D;
    func_800DFAD0(&D_80135AB0);
    return (s32)&D_80135AB0;
}

void* func_8010410C(void)
{
    return D_80136BC0;
}

struct su_baddie_fx_sound_s* func_80104118(void)
{
    return &D_80136BE8;
}

void* func_80104124(void)
{
    return D_80124400;
}

void *func_80104130()
{
    return (s32)D_80136BF8;
}

Actor** func_8010413C(void)
{
    return D_80136D10;
}

Unk80136D88* func_80104148(s32 index)
{
    return &D_80136D88[index];
}
