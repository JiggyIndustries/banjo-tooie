#include "su/baddiepallette.h"

typedef struct {
    u16 asset;
    u16 prevAsset;
    s16 state;
    s16 dirty;
    f32 timer;
    f32 duration;
    u8 colors[0x800];
} BaddiePalette;

void subaddiepalette_entrypoint_4(Actor* arg0, BaddiePalette* palette);

void subaddiepalette_entrypoint_0(Actor* arg0, BaddiePalette* palette, u16 asset)
{
    rare_memcpy(palette->colors, asset_load(asset), 0x800);
    func_800D6CEC(asset);
    palette->asset = asset;
    palette->state = 0;
    subaddiepalette_entrypoint_4(arg0, palette);
    func_801032B0(arg0, arg0->unk0->unk14, asset);
}

void subaddiepalette_entrypoint_1(Actor* arg0, BaddiePalette* palette)
{
    s32 from[4];
    s32 to[4];
    s32 color[4];
    f32 t;
    s32 done;
    void* prev;
    void* current;
    s32 i;

    switch (palette->state) {
        case 0:
            break;
        case 1:
            done = timer_reachedZero(&palette->timer);
            t = func_800F12D4(palette->timer, 0.0f, palette->duration, 1.0f, 0.0f);
            prev = asset_load(palette->prevAsset);
            current = asset_load(palette->asset);
            for (i = 0; i < 0x200; i++) {
                _dbpalette_entrypoint_0(prev, i, from);
                _dbpalette_entrypoint_0(current, i, to);
                func_800F3214(color, from, to, t);
                _dbpalette_entrypoint_1(palette->colors, i, color);
            }
            subaddiepalette_entrypoint_4(arg0, palette);
            if (done) {
                palette->state = 0;
            }
            break;
    }
}

s32 subaddiepalette_entrypoint_2(Actor* arg0, BaddiePalette* palette, u16 asset, f32 duration)
{
    if (palette->asset == asset) {
        return FALSE;
    }
    palette->state = 1;
    palette->timer = palette->duration = duration;
    palette->prevAsset = palette->asset;
    palette->asset = asset;
    arg0->unk0->unk16 = asset;
    return TRUE;
}

void subaddiepalette_entrypoint_3(Actor* arg0, BaddiePalette* palette, void* arg2)
{
    s32 pad[2];
    s32 sp24;

    if (palette->dirty != 0) {
        if (arg0->unk60 != 0 && arg0->unk7A_6 != 0) {
            func_80100F0C(arg0->unk60, palette->colors);
            func_800DF720(func_80100AC4(arg0->unk60));
        } else {
            sp24 = func_80103C94(arg0);
            func_800B25D8(sp24, func_800B2840(arg2), palette->colors);
        }
    }
    if (palette->dirty != 0) {
        palette->dirty--;
    }
}

void subaddiepalette_entrypoint_4(Actor* arg0, BaddiePalette* palette)
{
    palette->dirty = 1;
    if ((arg0->unk60 == 0 || arg0->unk7A_6 == 0) && arg0->unk70_24) {
        palette->dirty++;
    }
}
