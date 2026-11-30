#include "core2/font.h"

typedef struct {
    /* 0x0 */ s16 assetId;
    /* 0x2 */ u32 unk2 : 8;
    /* 0x4 */ unkStruct800B0D58* asset;
} FontEntry;

s8 D_8012B370[128];

typedef struct {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 width;
    /* 0x3 */ u8 height;
    /* 0x4 */ s32 offset;
} FontGlyph;

FontEntry D_8011B560[4] = {{ASSET_C21_SPRITE_FONT_0, 8, NULL}, {ASSET_C22_SPRITE_FONT_1, 0x10, NULL}, {3104, 0x10, NULL}, {ASSET_C23_SPRITE_FONT_3, 6, NULL}};
// Charset of the custom encoding; the index is the glyph number.
char D_8011B580[] = "0123456789:ABCDEFGHIJKLMNOPQRSTUVWXYZ@%?()<>\".;-!/'";

void func_800D34A0(void)
{
    s32 len;
    s32 i;
    s32 j;

    len = string_length(D_8011B580);
    for (i = 0; i < 0x80; i++) {
        for (j = 0; j < len; j++) {
            if (i == D_8011B580[j]) {
                D_8012B370[i] = j;
                break;
            }
        }
        if (j == len) {
            D_8012B370[i] = -1;
        }
    }
}

unkStruct800B0D58* func_800D3524(s32 arg0)
{
    if (D_8011B560[arg0].asset == NULL) {
        D_8011B560[arg0].asset = asset_load(D_8011B560[arg0].assetId);
    }
    return D_8011B560[arg0].asset;
}

s32 func_800D3574(s32 arg0)
{
    return D_8011B560[arg0].unk2 * 0.8f;
}

s32 func_800D35BC(s32 arg0)
{
    return D_8011B560[arg0].unk2;
}

s32 func_800D35D0(s32 arg0, s32 arg1)
{
    if (arg0 != 2 && arg0 != 0 && arg1 >= 'a' && arg1 <= 'z') {
        arg1 -= 0x20;
    }
    switch (arg0) {
        case 0:
            if (arg1 > 0x20 && arg1 < 0x7B) {
                return arg1 - 0x21;
            }
            break;
        case 1:
            if (arg1 < 0x80 && D_8012B370[arg1] >= 0) {
                return D_8012B370[arg1];
            }
            break;
        case 2:
            if (arg1 > 0 && arg1 < 0xFD) {
                return arg1;
            }
            break;
        case 3:
            if (arg1 >= '0' && arg1 <= ':') {
                return arg1 - '0';
            }
            return 0xB;
    }
    return -1;
}

// Drops the cached font textures.
void func_800D36A8(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        D_8011B560[i].asset = NULL;
    }
}

s32 func_800D36C4(s32 arg0, s32 arg1)
{
    unkStruct800B0D58* font;
    s32 glyph;

    glyph = func_800D35D0(arg0, arg1);
    font = func_800D3524(arg0);
    if (glyph < 0 || font == NULL) {
        return func_800D3574(arg0);
    }
    return ((FontGlyph*)func_800B0D6C(font, glyph))->width;
}

s32 func_800D3724(s32 arg0)
{
    FontEntry* entry = &D_8011B560[arg0];
    s32 ret;

    if (entry->asset != NULL) {
        ret = func_800D6C34(entry->assetId);
    } else {
        ret = TRUE;
    }
    return ret;
}
