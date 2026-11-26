#include "sc/custom_big.h"

char *func_80800044_sccustom_big(Infobar *infobar, u8 sep);

char B_808003F0_sccustom_big[0x10];
char B_80800400_sccustom_big[0x10];

char* func_80800000_sccustom_big(Infobar *id)
{
    string_setNull(B_808003F0_sccustom_big);
    string_IToA(B_808003F0_sccustom_big, _scinfobar_entrypoint_19(id));
    return B_808003F0_sccustom_big;
}

char *func_80800044_sccustom_big(Infobar *infobar, u8 sep)
{
    string_setNull(B_80800400_sccustom_big);
    string_IToA(B_80800400_sccustom_big, _scinfobar_entrypoint_19(infobar));
    string_concatChar(B_80800400_sccustom_big, sep);
    string_IToA(B_80800400_sccustom_big, _scinfobar_entrypoint_20(infobar));
    return B_80800400_sccustom_big;
}

void func_808000B4_sccustom_big(GraphicsBuffers* gfx, Infobar *id, s32 x, s32 y, char* str)
{
    s32 width;
    f32 scale;
    s32 align;
    f32 limit;
    f32 extent;
    s32 alpha;
    s32 last;
    s32 i;
    f32 offset;
    char c;

    width = _scinfobar_entrypoint_11(id);
    scale = _scinfobar_entrypoint_18(id);
    align = _scinfobar_entrypoint_15(id);
    graphics_resetTextParams();
    graphics_setTextFont(1);
    graphics_setTextPattern(0xC26);
    limit = width;
    extent = 24.0f * scale + 8.0f;
    if (limit < extent)
    {
        alpha = (1.0f - (extent - limit) / extent) * 255.0f;
    }
    else
    {
        alpha = 0xFF;
    }
    last = string_length(str) - 1;
    graphics_setTextAlpha(alpha);
    func_800B7F14(gfx);
    for (i = last; i >= 0; i--)
    {
        offset = extent;
        offset += 16.0f * i;
        if (limit < offset)
        {
            offset = limit;
        }
        if (align == 2)
        {
            offset = -offset;
            c = str[last - i];
        }
        else
        {
            c = str[i];
        }
        graphics_drawChar(gfx, x + offset, y, c);
    }
    func_800B811C(gfx);
}

void sccustom_big_entrypoint_0(GraphicsBuffers* gfx, Infobar *id, s32 x, s32 y)
{
    func_808000B4_sccustom_big(gfx, id, x, y, func_80800000_sccustom_big(id));
}

void sccustom_big_entrypoint_1(GraphicsBuffers* gfx, Infobar *id, s32 x, s32 y)
{
    func_808000B4_sccustom_big(gfx, id, x, y, func_80800044_sccustom_big(id, '/'));
}

s32 func_80800314_sccustom_big(Infobar *id, char* str)
{
    s32 len;
    f32 scale;

    len = string_length(str);
    scale = _scinfobar_entrypoint_18(id);
    if (len < 2)
    {
        len = 2;
    }
    len--;
    return 24.0f * scale + 8.0f + 16.0f * len;
}

s32 sccustom_big_entrypoint_2(Infobar *id)
{
    return func_80800314_sccustom_big(id, func_80800000_sccustom_big(id));
}

s32 sccustom_big_entrypoint_3(Infobar *id)
{
    return func_80800314_sccustom_big(id, func_80800044_sccustom_big(id, '/'));
}
