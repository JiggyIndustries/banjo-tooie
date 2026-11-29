#include "sc/custom_banjo.h"

void sccustom_banjo_entrypoint_0(GraphicsBuffers* gfx, Infobar *id, s32 x, s32 y)
{
    ImageStruct* sprite;
    s32 width;
    f32 scale;
    s32 total;
    s32 mode;
    s32 extent;
    s32 alpha;
    s32 i;
    s32 offset;
    s32 shade;
    s32 coords[2];
    s32 current;

    sprite = asset_load(ASSET_B4D_SPRITE_HUD_HEALTH);
    width = _scinfobar_entrypoint_11(id);
    scale = _scinfobar_entrypoint_18(id);
    current = _scinfobar_entrypoint_19(id);
    total = _scinfobar_entrypoint_20(id);
    mode = _scinfobar_entrypoint_14(id);
    i = 0;
    extent = (i * 20 + 40) * scale;
    if (width < extent)
    {
        alpha = (1.0f - (f32)(extent - width) / extent) * 256.0f;
    }
    else
    {
        alpha = 0x100;
    }
    for (i = total - 1; i >= 0; i--)
    {
        offset = (i * 20 + 40) * scale;
        if (width < offset)
        {
            offset = width;
        }
        switch (mode)
        {
            case 1:
                shade = (i == current - 1) ? 0xFF : 0x78;
                break;
            case 2:
                shade = 0x78;
                break;
            default:
                shade = (i < current) ? 0xFF : 0x78;
                break;
        }
        func_800E257C((shade * alpha) >> 8);
        func_800E253C(scale);
        coords[0] = (x + offset) * 4;
        coords[1] = y * 4;
        draw_2D_Image(gfx, sprite, 0, coords);
    }
}

void sccustom_banjo_entrypoint_1(GraphicsBuffers* gfx, Infobar *id, s32 x, s32 y)
{
    ImageStruct* sprite;
    s32 width;
    f32 scale;
    s32 total;
    s32 extent;
    s32 alpha;
    s32 i;
    s32 offset;
    s32 shade;
    s32 coords[2];
    s32 filled;

    sprite = asset_load(ASSET_9DA_SPRITE_WATER_DROP);
    width = _scinfobar_entrypoint_11(id);
    scale = _scinfobar_entrypoint_18(id);
    filled = func_800CF6B0();
    total = hudtimer_getAirMaxCount();
    i = 0;
    extent = (i * 20 + 40) * scale;
    if (width < extent)
    {
        alpha = (1.0f - (f32)(extent - width) / extent) * 256.0f;
    }
    else
    {
        alpha = 0x100;
    }
    for (i = total - 1; i >= 0; i--)
    {
        offset = (i * 20 + 40) * scale;
        if (width < offset)
        {
            offset = width;
        }
        if (i < filled)
        {
            func_800E24F8(0x80, 0x80, 0xFF);
            shade = 0xFF;
        }
        else
        {
            shade = 0x78;
        }
        func_800E257C((shade * alpha) >> 8);
        func_800E253C(scale);
        coords[0] = x * 4;
        coords[1] = (y + offset) * 4;
        draw_2D_Image(gfx, sprite, 0, coords);
    }
}

s32 sccustom_banjo_entrypoint_2(Infobar *id)
{
    s32 last;
    f32 scale;

    last = _scinfobar_entrypoint_20(id) - 1;
    scale = _scinfobar_entrypoint_18(id);
    return (last * 20 + 40) * scale;
}

s32 sccustom_banjo_entrypoint_3(Infobar *id)
{
    s32 last;
    f32 scale;

    last = hudtimer_getAirMaxCount() - 1;
    scale = _scinfobar_entrypoint_18(id);
    return (last * 20 + 40) * scale;
}
