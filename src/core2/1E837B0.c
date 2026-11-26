#include "core2/1E837B0.h"
#include "gc/frontend.h"

typedef struct {
    s16 id;
    s16 value;
} Struct_8011A480;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ s16 unk4[2];
    /* 0x08 */ s16 unk8[2];
    /* 0x0C */ s16 unkC[2];
    /* 0x10 */ s16 unk10[2];
} Struct_80127780;


void func_800AA1A0(void);

s32 D_80127770;
u8 D_80127774[0x4];
u8 D_80127778[0x8];
Struct_80127780 D_80127780;
Struct_8011A480 D_8011A480[6] = {{423, 350}, {424, 350}, {425, 350}, {274, 350}, {310, 350}, {214, 350}};
s32 D_8011A498[2] = {0x0, 0x0};

void func_800A9EC0(s32 arg0)
{
    s32 i;

    D_80127770 = 0x3E800;
    for (i = 0; i < 6; i++)
    {
        if (arg0 == D_8011A480[i].id)
        {
            D_80127770 = D_8011A480[i].value << 10;
            break;
        }
    }
}

s32 func_800A9F14(s32 arg0)
{
    if (arg0 == 2)
    {
        return 3;
    }
    return 0x12;
}

s32 func_800A9F30(void)
{
    s32 size;

    func_8001BDAC(&size, 1);
    return D_80127770 < size;
}

void func_800A9F60(s32 arg0, s32 arg1)
{
    flag_setValue(arg0 + 0xD1B, arg1);
}

s32 func_800A9F80(s32 arg0)
{
    return flag_getValue(arg0 + 0xD1B);
}

s32 func_800A9FA0(s32 arg0)
{
    s32 count;
    s32 i;

    count = 0;
    for (i = 0x40; i < 0x4E; i++)
    {
        if (func_800A9F80(i))
        {
            if (count++ == arg0)
            {
                break;
            }
        }
    }
    return i;
}

void func_800AA00C(void)
{
    s32 i;
    D_80127780.unk0 = -1;
    D_80127780.unk3 = 0;
    D_80127780.unk2 = 0;
    for (i = 0; i < 4; i++) {
        D_80127780.unk4[i] = D_80127780.unkC[i] = 0;
    }
}

void func_800AA054(s32 arg0)
{
    func_800A9F60(arg0,1);
}

void func_800AA074(void)
{
    s32 i;

    for (i = 0x40; i < 0x4E; i++)
    {
        func_800A9F60(i, 0);
    }
}

s32 func_800AA0B8(void)
{
    return D_80127780.unk3;
}

s32 func_800AA0C4(void)
{
    return D_80127780.unk0;
}

s32 func_800AA0D0(void)
{
    s32 count;
    s32 i;

    count = 0;
    for (i = 0x40; i < 0x4E; i++)
    {
        count += func_800A9F80(i);
    }
    return count;
}

s32 func_800AA120(void)
{
    return func_800A9FA0(D_80127780.unk0 + 1);
}

s32 func_800AA148(void)
{
    return func_800A9FA0(D_80127780.unk0);
}

s16 func_800AA16C(s32 arg0)
{
    return D_80127780.unk4[arg0];
}

s16 func_800AA180(s32 arg0)
{
    return D_80127780.unkC[arg0];
}

u8 func_800AA194(void)
{
    return D_80127780.unk2;
}

// Starts the next round through the gcfrontend overlay.
void func_800AA1A0(void)
{
    s32 i;
    D_80127780.unk3 = 1;
    D_80127780.unk0++;
    D_80127780.unk2 = 0;
    for (i = 0; i < 4; i++) {
        D_80127780.unkC[i] = 0;
    }
    _gcfrontend_entrypoint_7(func_800AA148(), 1);
}

void func_800AA200(s32 arg0)
{
    D_80127780.unk2 = arg0;
}

void func_800AA20C(s32 arg0, s32 arg1)
{
    D_80127780.unkC[arg0] = arg1;
}

void func_800AA220(s32 arg0, s32 arg1)
{
    D_80127780.unk4[arg0] += arg1;
}

s32 func_800AA240(void)
{
    return func_800AA0C4() >= func_800AA0D0() - 1;
}

s32 func_800AA274(s32 arg0)
{
    return func_800A9F80(arg0);
}
