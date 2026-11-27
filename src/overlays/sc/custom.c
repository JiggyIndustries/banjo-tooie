#include "sc/custom.h"

char *func_8080084C_sccustom(Infobar *infobar);

char B_80800930_sccustom[0x10];
char B_80800940_sccustom[0x10];
char B_80800950_sccustom[0x10];
char* D_80800920_sccustom = "LOTS";

void func_80800000_sccustom(GraphicsBuffers* gfx, Infobar *id, s32 x, s32 y, char* str)
{
    s32 width;
    f32 scale;
    s32 align;
    s32 shade;
    u8 color;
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
    switch (_scinfobar_entrypoint_17(id))
    {
        case 0:
            break;
        case 1:
            graphics_setTextColors(0x80, 0x80, 0x80);
            break;
        case 2:
            shade = (globalTimer_getTime() << 5) & 0x1FF;
            if (shade >= 0x100)
            {
                shade = 0x200 - shade;
            }
            shade = shade * 0.5f;
            color = shade + 0x7F;
            graphics_setTextColors(color, color, color);
            break;
    }
    limit = width;
    extent = 24.0f * scale + 4.0f;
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
        offset += 8.0f * i;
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

void func_80800264_sccustom(GraphicsBuffers* gfx, Infobar *id, s32 x, s32 y, char* str)
{
    s32 width;
    f32 scale;
    s32 align;
    s32 shade;
    u8 color;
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
    switch (_scinfobar_entrypoint_17(id))
    {
        case 0:
            break;
        case 1:
            graphics_setTextColors(0x80, 0x80, 0x80);
            break;
        case 2:
            shade = (globalTimer_getTime() << 5) & 0x1FF;
            if (shade >= 0x100)
            {
                shade = 0x200 - shade;
            }
            shade = shade * 0.5f;
            color = shade + 0x7F;
            graphics_setTextColors(color, color, color);
            break;
    }
    limit = width;
    extent = 24.0f * scale + 4.0f;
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
        offset += 10.0f * i;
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

char* func_808004C8_sccustom(Infobar *id)
{
    string_setNull(B_80800930_sccustom);
    string_IToA(B_80800930_sccustom, _scinfobar_entrypoint_19(id));
    return B_80800930_sccustom;
}

char* func_8080050C_sccustom(Infobar *id, u8 separator)
{
    string_setNull(B_80800940_sccustom);
    string_IToA(B_80800940_sccustom, _scinfobar_entrypoint_19(id));
    string_concatChar(B_80800940_sccustom, separator);
    string_IToA(B_80800940_sccustom, _scinfobar_entrypoint_20(id));
    return B_80800940_sccustom;
}

void sccustom_entrypoint_0(GraphicsBuffers* gfx, Infobar *id, s32 x, s32 y)
{
    func_80800000_sccustom(gfx, id, x, y, func_808004C8_sccustom(id));
}

// 999 is an infinite item's count (inventory_getValue).
void sccustom_entrypoint_1(GraphicsBuffers* gfx, Infobar *id, s32 x, s32 y)
{
    if (_scinfobar_entrypoint_19(id) == 999)
    {
        func_80800264_sccustom(gfx, id, x, y, D_80800920_sccustom);
    }
    else
    {
        func_80800000_sccustom(gfx, id, x, y, func_808004C8_sccustom(id));
    }
}

void sccustom_entrypoint_2(GraphicsBuffers* gfx, Infobar *id, s32 x, s32 y)
{
    if (_scinfobar_entrypoint_19(id) == _scinfobar_entrypoint_20(id))
    {
        _scinfobar_entrypoint_5(id, 1);
    }
    func_80800000_sccustom(gfx, id, x, y, func_8080050C_sccustom(id, '/'));
}

s32 func_808006C4_sccustom(Infobar *id, char* str)
{
    s32 len;
    f32 scale;

    len = string_length(str);
    scale = _scinfobar_entrypoint_18(id);
    if (len < 3)
    {
        len = 3;
    }
    len--;
    return 24.0f * scale + 4.0f + 8.0f * len;
}

s32 sccustom_entrypoint_3(Infobar *id)
{
    return func_808006C4_sccustom(id, func_808004C8_sccustom(id));
}

s32 sccustom_entrypoint_4(Infobar *id)
{
    s32 len;
    f32 scale;

    if (_scinfobar_entrypoint_19(id) == 999)
    {
        len = string_length(D_80800920_sccustom);
        scale = _scinfobar_entrypoint_18(id);
        if (len < 3)
        {
            len = 3;
        }
        len--;
        return 24.0f * scale + 4.0f + 10.0f * len;
    }
    return func_808006C4_sccustom(id, func_808004C8_sccustom(id));
}

s32 sccustom_entrypoint_5(Infobar *id)
{
    return func_808006C4_sccustom(id, func_8080050C_sccustom(id, '/'));
}

char *func_8080084C_sccustom(Infobar *infobar)
{
    string_setNull(B_80800950_sccustom);
    time_to_string(B_80800950_sccustom, _scinfobar_entrypoint_19(infobar));
    return B_80800950_sccustom;
}

void sccustom_entrypoint_6(GraphicsBuffers* gfx, Infobar *id, s32 x, s32 y)
{
    func_80800000_sccustom(gfx, id, x, y, func_8080084C_sccustom(id));
}

s32 sccustom_entrypoint_7(Infobar *id)
{
    return func_808006C4_sccustom(id, func_8080084C_sccustom(id));
}

