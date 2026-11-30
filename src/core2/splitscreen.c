#include "core2/splitscreen.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
} Unk80127670;

typedef struct
{
    Viewport* unk0;
    View *unk4;
    f32 unk8;
} unk_D_80127688;

Unk80127670 D_80127670;
unk_D_80127688 D_80127688[6]; // [5] is never used

s16 D_8011A420[10][4] = {{0, 0, 2, 2}, {0, 0, 2, 1}, {0, 1, 2, 1}, {0, 0, 1, 1}, {1, 0, 1, 1}, {0, 1, 1,
    1}, {1, 1, 1, 1}, {0, 0, 1, 2}, {1, 0, 1, 2}, {0, 0, 0, 0}};

s32 func_800A8380(s32 index)
{
    s32 base;

    if (D_80127670.unk8 == 0)
    {
        base = 1;
    }
    else
    {
        base = 7;
    }
    switch (D_80127670.unk0)
    {
        case 2:
            return base + index;
        case 3:
            if (base == 1)
            {
                return (index != 0) ? index + 4 : base;
            }
            return (index != 0) ? (index + 1) * 2 : base;
        case 4:
            return index + 3;
    }
    return 0;
}

void func_800A8424(s32 layout, s32* x, s32* y, s32* w, s32* h)
{
    *x = D_8011A420[layout][0] * D_80127670.unkC;
    if (D_8011A420[layout][0] == 1)
    {
        *x += 1;
    }
    *y = D_8011A420[layout][1] * D_80127670.unk10;
    if (D_8011A420[layout][1] != 0)
    {
        *y += 1;
    }
    *w = D_8011A420[layout][2] * D_80127670.unkC;
    if (D_8011A420[layout][2] == 1)
    {
        *w -= 1;
    }
    *h = D_8011A420[layout][3] * D_80127670.unk10;
    if (D_8011A420[layout][3] == 1)
    {
        *h -= 1;
    }
}

void func_800A84EC(s32 index, s32 layout)
{
    s32 x;
    s32 y;
    s32 w;
    s32 h;

    if (D_80127688[index].unk0 != NULL)
    {
        func_800158E4(D_80127688[index].unk0);
    }
    func_800A8424(layout, &x, &y, &w, &h);
    D_80127688[index].unk0 = func_8001592C(x, y, w, h);
    D_80127688[index].unk8 = 40.0f;
    if (D_80127688[index].unk4 != NULL)
    {
        func_80015CE8(D_80127688[index].unk0, D_80127688[index].unk4);
    }
    func_800C54CC(index, 40.0f, 1.0f);
}

void func_800A85A8(void)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        if (D_80127688[i].unk0 != NULL)
        {
            func_800A84EC(i, func_800A8380(i));
        }
    }
    func_800A84EC(4, 0);
}

void func_800A861C(void)
{
    D_80127670.unk8 = 0;
    D_80127688[4].unk4 = view_new();
    viewport_setView(D_80127688[4].unk4);
    func_800A84EC(4, 0);
    func_800C5464();
    func_800A89BC(4);
}

void func_800A8670(void)
{
    s32 i;

    for (i = 0; i < 5; i++)
    {
        if (D_80127688[i].unk0 != NULL && D_80127688[i].unk4 != NULL)
        {
            func_800C54F0(i);
        }
    }
}

void func_800A86D8(void)
{
    if (D_80127688[4].unk4 != NULL)
    {
        D_80127688[4].unk4 = view_defrag(D_80127688[4].unk4);
    }
}

void func_800A8710(void)
{
    s32 i;

    view_free(D_80127688[4].unk4);
    D_80127688[4].unk4 = NULL;
    for (i = 0; i < 5; i++)
    {
        if (D_80127688[i].unk0 != NULL)
        {
            func_800158E4(D_80127688[i].unk0);
            D_80127688[i].unk0 = NULL;
        }
    }
}

s32 func_800A877C(s32 index)
{
    if (D_80127688[index].unk0 != NULL)
    {
        return TRUE;
    }
    if (index >= D_80127670.unk0)
    {
        D_80127670.unk0 = index + 1;
        func_800A85A8();
    }
    func_800A84EC(index, func_800A8380(index));
    return TRUE;
}

s32 func_800A87FC(s32 index)
{
    s32 i;

    if (D_80127688[index].unk0 == NULL)
    {
        return FALSE;
    }
    func_800158E4(D_80127688[index].unk0);
    D_80127688[index].unk0 = NULL;
    D_80127688[index].unk4 = NULL;
    if (index + 1 == D_80127670.unk0)
    {
        D_80127670.unk0 = 0;
        for (i = 0; i < 4; i++)
        {
            if (D_80127688[index].unk0 != NULL)
            {
                D_80127670.unk0++;
            }
        }
        func_800A85A8();
    }
    if (D_80127670.unk0 == 0)
    {
        viewport_setView(D_80127688[4].unk4);
    }
    return TRUE;
}

View *func_800A88C4(s32 index, View *arg1)
{
    View *prev;

    if (D_80127688[index].unk0 == NULL)
    {
        return NULL;
    }
    prev = D_80127688[index].unk4;
    D_80127688[index].unk4 = arg1;
    func_80015CE8(D_80127688[index].unk0, arg1);
    if (index == D_80127670.unk4)
    {
        viewport_setView(D_80127688[index].unk4);
    }
    return prev;
}

View *func_800A8948(s32 arg0)
{
    View *temp_v0;

    if (D_80127688[arg0].unk0 == 0)
    {
        return 0;
    }
    temp_v0 = D_80127688[arg0].unk4;
    D_80127688[arg0].unk4 = 0;
    return temp_v0;
}

View *func_800A8984(s32 arg0)
{
    return D_80127688[arg0].unk4;
}

Viewport *func_800A89A0(s32 arg0) 
{
    return D_80127688[arg0].unk0;
}

void func_800A89BC(s32 arg0)
{
    D_80127670.unk4 = arg0;
    viewport_setView(D_80127688[arg0].unk4);
}

s32 func_800A89F8(void)
{
    return D_80127670.unk4;
}

void func_800A8A04(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4)
{
    func_80015CC0(D_80127688[arg0].unk0, arg1, arg2, arg3, arg4);
}

void func_800A8A44(s32 index, s32* x, s32* y, s32* w, s32* h)
{
    func_800A8424(func_800A8380(index), x, y, w, h);
}

void func_800A8A88(s32 index, f32 arg1)
{
    D_80127688[index].unk8 = arg1;
    if (D_80127688[index].unk4 != NULL)
    {
        view_setFOVy(D_80127688[index].unk4, arg1);
    }
}

f32 func_800A8AD4(s32 arg0) 
{
    return D_80127688[arg0].unk8;
}

f32 func_800A8AF0(s32 arg0)
{
    return func_80015D14(D_80127688[arg0].unk0);
}

void func_800A8B24(Gfx** gfx, s32 arg1)
{
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    Viewport* viewport = D_80127688[D_80127670.unk4].unk0;

    func_80015CC0(viewport, &x, &y, &w, &h);
    func_800E7FB0(x, y, w, h);
    func_800E7EC0(gfx);
    func_800157EC(viewport, gfx);
}

void func_800A8BA8(Gfx** arg0, s32 arg1)
{
    D_80127670.unk4 = -1;
    func_800E7E70(arg0);
}

s32 func_800A8BD4(Gfx** gfx, s32 arg1, s32 arg2)
{
    if (arg1 >= 0)
    {
        D_80127670.unk4 = arg1 - 1;
    }
    if (D_80127670.unk4 >= 0 && D_80127688[D_80127670.unk4].unk4 != NULL)
    {
        func_800C5668(D_80127670.unk4, gfx);
    }
    for (D_80127670.unk4++; D_80127670.unk4 < 4; D_80127670.unk4++)
    {
        if (D_80127688[D_80127670.unk4].unk0 != NULL)
        {
            break;
        }
    }
    if (D_80127670.unk4 >= 4)
    {
        return FALSE;
    }
    func_800A89BC(D_80127670.unk4);
    func_800A8B24(gfx, arg2);
    return TRUE;
}

void func_800A8CCC(Gfx** arg0, s32 arg1)
{
    func_800A89BC(4);
    func_800A8B24(arg0, arg1);
}

void func_800A8D00(s32 width, s32 height)
{
    if (width != D_80127670.unkC * 2 || height != D_80127670.unk10 * 2)
    {
        D_80127670.unkC = width / 2;
        D_80127670.unk10 = height / 2;
        func_800A85A8();
    }
}
