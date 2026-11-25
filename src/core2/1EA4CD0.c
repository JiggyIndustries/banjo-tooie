#include "core2/1EA4CD0.h"

typedef struct {
    /* 0x0 */ s32 (*unk0)(s32, f32*, f32*);
    /* 0x4 */ void (*unk4)(s32, s32, f32, s32);
} Struct_8012AB70_Funcs;

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ Struct_8012AB70_Funcs* (*unk4)(void);
    /* 0x08 */ f32 unk8[3];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ f32 unk1C[3];
    /* 0x28 */ f32 unk28;
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 unk2E;
} Struct_8012AB70;

extern Struct_8012AB70 D_8012AB70[0x10];

s32 func_800CB3E0(s32 arg0)
{
    return D_8012AB70[arg0].unk1;
}

f32 func_800CB3FC(s32 arg0, f32* arg1, s32* arg2)
{
    ml_vec3f_copy(arg1, D_8012AB70[arg0].unk1C);
    *arg2 = D_8012AB70[arg0].unk2C;
    return D_8012AB70[arg0].unk28;
}

f32 func_800CB45C(s32 arg0, f32* arg1, s32* arg2, s32* arg3)
{
    ml_vec3f_copy(arg1, D_8012AB70[arg0].unk8);
    *arg2 = D_8012AB70[arg0].unk18;
    *arg3 = D_8012AB70[arg0].unk1A;
    return D_8012AB70[arg0].unk14;
}

s32 func_800CB4D0(s32 arg0, void* arg1, s32 arg2)
{
    Struct_8012AB70* ptr = &D_8012AB70[arg0];

    if (ptr->unk1 == 0)
    {
        ptr->unk1 = 1;
        ptr->unk4 = arg1;
        ptr->unk2 = arg2;
        return TRUE;
    }
    return FALSE;
}

s32 func_800CB518(s32 arg0)
{
    return D_8012AB70[arg0].unk2;
}

void func_800CB534(s32 arg0, f32 *arg1, f32 arg2)
{
    D_8012AB70[arg0].unk4()->unk4(arg0, arg1, arg2, D_8012AB70[arg0].unk1A);
}

void func_800CB598(s32 arg0, f32 *arg1, f32 arg2)
{
    func_800CB698(arg0, 4);
    func_800CB534(arg0, arg1, arg2);
}

void func_800CB5D4(s32 arg0, f32 *arg1, f32 arg2)
{
    func_800CB698(arg0, 3);
    func_800CB534(arg0, arg1, arg2);
}

void func_800CB610(void) {
}

void func_800CB618()
{
    s32 i;

    for (i = 0; i < 0x10; i++)
    {
        D_8012AB70[i].unk0 = i;
        D_8012AB70[i].unk1 = 0;
        D_8012AB70[i].unk4 = NULL;
        D_8012AB70[i].unk14 = 0.0f;
        ml_vec3f_clear(D_8012AB70[i].unk8);
    }
}

void func_800CB698(s32 arg0, s32 arg1)
{
    D_8012AB70[arg0].unk1 = arg1;
}

void func_800CB6B4(s32 arg0, f32* arg1, f32 arg2, s32 arg3)
{
    ml_vec3f_copy(D_8012AB70[arg0].unk1C, arg1);
    D_8012AB70[arg0].unk28 = arg2;
    D_8012AB70[arg0].unk2C = arg3;
}

void func_800CB70C(s32 arg0)
{
    ml_vec3f_copy(D_8012AB70[arg0].unk1C, D_8012AB70[arg0].unk8);
    D_8012AB70[arg0].unk28 = D_8012AB70[arg0].unk14;
    D_8012AB70[arg0].unk2C = D_8012AB70[arg0].unk18;
    D_8012AB70[arg0].unk2E = D_8012AB70[arg0].unk1A;
}

void func_800CB764(s32 arg0, f32* arg1, f32 arg2, s32 arg3, s32 arg4)
{
    ml_vec3f_copy(D_8012AB70[arg0].unk8, arg1);
    D_8012AB70[arg0].unk14 = arg2;
    D_8012AB70[arg0].unk18 = arg3;
    D_8012AB70[arg0].unk1A = arg4;
}

s32 func_800CB7C4(s32 arg0, f32* arg1, f32* arg2)
{
    s32 ret = D_8012AB70[arg0].unk4()->unk0(arg0, arg1, arg2);

    if (ret == 2)
    {
        func_800FC63C(0xE, 0x7FFF);
    }
    return ret;
}
