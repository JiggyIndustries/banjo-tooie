#include "core2/sprite/sprite.h"

#define AF614_SPRITE_RGBA32 0x800
#define AF614_SPRITE_RGBA16 0x400
#define AF614_SPRITE_IA16 0x200
#define AF614_SPRITE_CI8 4
#define AF614_SPRITE_IA8 0x100
#define AF614_SPRITE_I8 0x40
#define AF614_SPRITE_CI4 1
#define AF614_SPRITE_IA4 0x80
#define AF614_SPRITE_I4 0x20
// Sprite asset accessors and the RDP texture-load emitter.
typedef struct {
    /* 0x0 */ s16 unk0[3];
    /* 0x6 */ s16 unk6; // Palette offset from the image.
    /* 0x8 */ s32 unk8; // Image offset from the data base.
} SpriteFrame;

void func_800AF5C4(ImageStruct *sprite, s32 *width, s32 *height);

// Sprite header and frame directory accessors.
// Frame count.
s32 func_800AF5A0(ImageStruct* sprite)
{
    return sprite->unk0;
}

// Format flags (see AF614_SPRITE_*).
s32 func_800AF5A8(ImageStruct* sprite)
{
    return sprite->unk2;
}

// Outputs the s16 header fields at +4 and +6.
void func_800AF5B0(ImageStruct *sprite, s32 *width, s32 *height)
{
    s16 *field;
#ifdef AVOID_UB
    field = (s16 *) sprite + 1;
#else
    // Matching: the pointer stepping is needed for the match.
    field = &(field = (s16 *) sprite)[1];
#endif
    field++;
    *width = *field;
    field--;
    *height = field[2];
}

// Outputs width and height from the sprite header.
void func_800AF5C4(ImageStruct *sprite, s32 *width, s32 *height)
{
    *width = sprite->unk8;
    *height = sprite->unkA;
}

// Sprite base + offset in the low half of +0x10 (image data base).
u8 *func_800AF5D8(ImageStruct *sprite)
{
    return (u8 *) sprite + (s16) sprite->unk10;
}

// Sprite base + offset stored at +0x14.
u8 *func_800AF5E4(ImageStruct *sprite)
{
    return (u8 *) sprite + sprite->unk14;
}

// Sprite base + offset stored at +0x18.
u8 *func_800AF5F0(ImageStruct *sprite)
{
    return (u8 *) sprite + sprite->unk18;
}

s16* func_800AF5FC(ImageStruct* arg0, s32 arg1) {
    return arg0->unk1C[arg1];
}

// Builds the texture-load display list for one sprite frame.
// Emits the RDP commands that load one sprite frame as a texture (TLUT first for CI4/CI8).
// Frame entry +8: image offset from the data base; +6: palette offset from the image.
// Width and height come from the sprite header. Masks are ceil(log2(size)) for sizes
// divisible by 8, else 0. Each format branch emits: set image, load tile, load sync,
// load block, pipe sync, render tile, tile size (BK: rare_gDPLoadMultiBlock[_4b]).
// Matching: the texture image and the pipe sync have to be several lines.
void func_800AF614(Gfx **gfx, ImageStruct *sprite, s32 frame, s32 tmem, s32 rtile, s32 cms, s32 cmt, s32 *width, s32 *height)
{
    SpriteFrame *sprite_frame;
    s32 masks;
    s32 maskt;
    u8 *timg;
    s32 remaining;
    sprite_frame = (SpriteFrame *) func_800AF5FC(sprite, frame);
    timg = func_800AF5D8(sprite);
    timg += sprite_frame->unk8;
    *width = sprite->unk8;
    *height = sprite->unkA;
    if (sprite->unk2 & AF614_SPRITE_CI4) {
        gDPSetTextureLUT((*gfx)++, G_TT_RGBA16);
        gDPLoadTLUT_pal16((*gfx)++, 0, timg + sprite_frame->unk6);
    } else if (sprite->unk2 & AF614_SPRITE_CI8) {
        gDPSetTextureLUT((*gfx)++, G_TT_RGBA16);
        gDPLoadTLUT_pal256((*gfx)++, timg + sprite_frame->unk6);
    }
    if ((*width & 7) == 0) {
        masks = 0;
        remaining = *width - 1;
        while (remaining != 0) {
            masks++;
            remaining >>= 1;
        }
    } else {
        masks = 0;
    }
    if ((*height & 7) == 0) {
        maskt = 0;
        remaining = *height - 1;
        while (remaining != 0) {
            maskt++;
            remaining >>= 1;
        }
    } else {
        maskt = 0;
    }
    if (sprite->unk2 & AF614_SPRITE_RGBA32) {
        {
            Gfx *_g = (*gfx)++;
            _g->words.w0 = _SHIFTL(G_SETTIMG, 24, 8) | _SHIFTL(G_IM_FMT_RGBA, 21, 3) | _SHIFTL(G_IM_SIZ_32b, 19, 2);
            _g->words.w1 = (uintptr_t) timg;
        }
        gDPSetTile((*gfx)++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 0, tmem, G_TX_LOADTILE, 0, cmt, maskt, 0, cms, masks, 0);
        gDPLoadSync((*gfx)++);
        gDPLoadBlock((*gfx)++, G_TX_LOADTILE, 0, 0, ((*width * *height + G_IM_SIZ_32b_INCR) >> G_IM_SIZ_32b_SHIFT) - 1, CALC_DXT(*width, G_IM_SIZ_32b_BYTES));
        {
            Gfx *sync = (*gfx)++;
            gDPPipeSync(sync);
        }
        gDPSetTile((*gfx)++, G_IM_FMT_RGBA, G_IM_SIZ_32b, (*width * G_IM_SIZ_32b_LINE_BYTES + 7) >> 3, tmem, rtile, 0, cmt, maskt, 0, cms, masks, 0);
        gDPSetTileSize((*gfx)++, rtile, 0, 0, (*width - 1) << G_TEXTURE_IMAGE_FRAC, (*height - 1) << G_TEXTURE_IMAGE_FRAC);
    } else if (sprite->unk2 & AF614_SPRITE_RGBA16) {
        {
            Gfx *_g = (*gfx)++;
            _g->words.w0 = _SHIFTL(G_SETTIMG, 24, 8) | _SHIFTL(G_IM_FMT_RGBA, 21, 3) | _SHIFTL(G_IM_SIZ_16b, 19, 2);
            _g->words.w1 = (uintptr_t) timg;
        }
        gDPSetTile((*gfx)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, tmem, G_TX_LOADTILE, 0, cmt, maskt, 0, cms, masks, 0);
        gDPLoadSync((*gfx)++);
        gDPLoadBlock((*gfx)++, G_TX_LOADTILE, 0, 0, ((*width * *height + G_IM_SIZ_16b_INCR) >> G_IM_SIZ_16b_SHIFT) - 1, CALC_DXT(*width, G_IM_SIZ_16b_BYTES));
        {
            Gfx *sync = (*gfx)++;
            gDPPipeSync(sync);
        }
        gDPSetTile((*gfx)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, (*width * G_IM_SIZ_16b_LINE_BYTES + 7) >> 3, tmem, rtile, 0, cmt, maskt, 0, cms, masks, 0);
        gDPSetTileSize((*gfx)++, rtile, 0, 0, (*width - 1) << G_TEXTURE_IMAGE_FRAC, (*height - 1) << G_TEXTURE_IMAGE_FRAC);
    } else if (sprite->unk2 & AF614_SPRITE_IA16) {
        {
            Gfx *_g = (*gfx)++;
            _g->words.w0 = _SHIFTL(G_SETTIMG, 24, 8) | _SHIFTL(G_IM_FMT_IA, 21, 3) | _SHIFTL(G_IM_SIZ_16b, 19, 2);
            _g->words.w1 = (uintptr_t) timg;
        }
        gDPSetTile((*gfx)++, G_IM_FMT_IA, G_IM_SIZ_16b, 0, tmem, G_TX_LOADTILE, 0, cmt, maskt, 0, cms, masks, 0);
        gDPLoadSync((*gfx)++);
        gDPLoadBlock((*gfx)++, G_TX_LOADTILE, 0, 0, ((*width * *height + G_IM_SIZ_16b_INCR) >> G_IM_SIZ_16b_SHIFT) - 1, CALC_DXT(*width, G_IM_SIZ_16b_BYTES));
        {
            Gfx *sync = (*gfx)++;
            gDPPipeSync(sync);
        }
        gDPSetTile((*gfx)++, G_IM_FMT_IA, G_IM_SIZ_16b, (*width * G_IM_SIZ_16b_LINE_BYTES + 7) >> 3, tmem, rtile, 0, cmt, maskt, 0, cms, masks, 0);
        gDPSetTileSize((*gfx)++, rtile, 0, 0, (*width - 1) << G_TEXTURE_IMAGE_FRAC, (*height - 1) << G_TEXTURE_IMAGE_FRAC);
    } else if (sprite->unk2 & AF614_SPRITE_CI8) {
        {
            Gfx *_g = (*gfx)++;
            _g->words.w0 = _SHIFTL(G_SETTIMG, 24, 8) | _SHIFTL(G_IM_FMT_CI, 21, 3) | _SHIFTL(G_IM_SIZ_16b, 19, 2);
            _g->words.w1 = (uintptr_t) timg;
        }
        gDPSetTile((*gfx)++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, tmem, G_TX_LOADTILE, 0, cmt, maskt, 0, cms, masks, 0);
        gDPLoadSync((*gfx)++);
        gDPLoadBlock((*gfx)++, G_TX_LOADTILE, 0, 0, ((*width * *height + G_IM_SIZ_8b_INCR) >> G_IM_SIZ_8b_SHIFT) - 1, CALC_DXT(*width, G_IM_SIZ_8b_BYTES));
        {
            Gfx *sync = (*gfx)++;
            gDPPipeSync(sync);
        }
        gDPSetTile((*gfx)++, G_IM_FMT_CI, G_IM_SIZ_8b, (*width * G_IM_SIZ_8b_LINE_BYTES + 7) >> 3, tmem, rtile, 0, cmt, maskt, 0, cms, masks, 0);
        gDPSetTileSize((*gfx)++, rtile, 0, 0, (*width - 1) << G_TEXTURE_IMAGE_FRAC, (*height - 1) << G_TEXTURE_IMAGE_FRAC);
    } else if (sprite->unk2 & AF614_SPRITE_IA8) {
        {
            Gfx *_g = (*gfx)++;
            _g->words.w0 = _SHIFTL(G_SETTIMG, 24, 8) | _SHIFTL(G_IM_FMT_IA, 21, 3) | _SHIFTL(G_IM_SIZ_16b, 19, 2);
            _g->words.w1 = (uintptr_t) timg;
        }
        gDPSetTile((*gfx)++, G_IM_FMT_IA, G_IM_SIZ_16b, 0, tmem, G_TX_LOADTILE, 0, cmt, maskt, 0, cms, masks, 0);
        gDPLoadSync((*gfx)++);
        gDPLoadBlock((*gfx)++, G_TX_LOADTILE, 0, 0, ((*width * *height + G_IM_SIZ_8b_INCR) >> G_IM_SIZ_8b_SHIFT) - 1, CALC_DXT(*width, G_IM_SIZ_8b_BYTES));
        {
            Gfx *sync = (*gfx)++;
            gDPPipeSync(sync);
        }
        gDPSetTile((*gfx)++, G_IM_FMT_IA, G_IM_SIZ_8b, (*width * G_IM_SIZ_8b_LINE_BYTES + 7) >> 3, tmem, rtile, 0, cmt, maskt, 0, cms, masks, 0);
        gDPSetTileSize((*gfx)++, rtile, 0, 0, (*width - 1) << G_TEXTURE_IMAGE_FRAC, (*height - 1) << G_TEXTURE_IMAGE_FRAC);
    } else if (sprite->unk2 & AF614_SPRITE_I8) {
        {
            Gfx *_g = (*gfx)++;
            _g->words.w0 = _SHIFTL(G_SETTIMG, 24, 8) | _SHIFTL(G_IM_FMT_I, 21, 3) | _SHIFTL(G_IM_SIZ_16b, 19, 2);
            _g->words.w1 = (uintptr_t) timg;
        }
        gDPSetTile((*gfx)++, G_IM_FMT_I, G_IM_SIZ_16b, 0, tmem, G_TX_LOADTILE, 0, cmt, maskt, 0, cms, masks, 0);
        gDPLoadSync((*gfx)++);
        gDPLoadBlock((*gfx)++, G_TX_LOADTILE, 0, 0, ((*width * *height + G_IM_SIZ_8b_INCR) >> G_IM_SIZ_8b_SHIFT) - 1, CALC_DXT(*width, G_IM_SIZ_8b_BYTES));
        {
            Gfx *sync = (*gfx)++;
            gDPPipeSync(sync);
        }
        gDPSetTile((*gfx)++, G_IM_FMT_I, G_IM_SIZ_8b, (*width * G_IM_SIZ_8b_LINE_BYTES + 7) >> 3, tmem, rtile, 0, cmt, maskt, 0, cms, masks, 0);
        gDPSetTileSize((*gfx)++, rtile, 0, 0, (*width - 1) << G_TEXTURE_IMAGE_FRAC, (*height - 1) << G_TEXTURE_IMAGE_FRAC);
    } else if (sprite->unk2 & AF614_SPRITE_CI4) {
        {
            Gfx *_g = (*gfx)++;
            _g->words.w0 = _SHIFTL(G_SETTIMG, 24, 8) | _SHIFTL(G_IM_FMT_RGBA, 21, 3) | _SHIFTL(G_IM_SIZ_16b, 19, 2);
            _g->words.w1 = (uintptr_t) timg;
        }
        gDPSetTile((*gfx)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, tmem, G_TX_LOADTILE, 0, cmt, maskt, 0, cms, masks, 0);
        gDPLoadSync((*gfx)++);
        gDPLoadBlock((*gfx)++, G_TX_LOADTILE, 0, 0, ((*width * *height + 3) >> 2) - 1, CALC_DXT_4b(*width));
        {
            Gfx *sync = (*gfx)++;
            gDPPipeSync(sync);
        }
        gDPSetTile((*gfx)++, G_IM_FMT_RGBA, G_IM_SIZ_4b, ((*width >> 1) + 7) >> 3, tmem, rtile, 0, cmt, maskt, 0, cms, masks, 0);
        gDPSetTileSize((*gfx)++, rtile, 0, 0, (*width - 1) << G_TEXTURE_IMAGE_FRAC, (*height - 1) << G_TEXTURE_IMAGE_FRAC);
    } else if (sprite->unk2 & AF614_SPRITE_IA4) {
        {
            Gfx *_g = (*gfx)++;
            _g->words.w0 = _SHIFTL(G_SETTIMG, 24, 8) | _SHIFTL(G_IM_FMT_IA, 21, 3) | _SHIFTL(G_IM_SIZ_16b, 19, 2);
            _g->words.w1 = (uintptr_t) timg;
        }
        gDPSetTile((*gfx)++, G_IM_FMT_IA, G_IM_SIZ_16b, 0, tmem, G_TX_LOADTILE, 0, cmt, maskt, 0, cms, masks, 0);
        gDPLoadSync((*gfx)++);
        gDPLoadBlock((*gfx)++, G_TX_LOADTILE, 0, 0, ((*width * *height + 3) >> 2) - 1, CALC_DXT_4b(*width));
        {
            Gfx *sync = (*gfx)++;
            gDPPipeSync(sync);
        }
        gDPSetTile((*gfx)++, G_IM_FMT_IA, G_IM_SIZ_4b, ((*width >> 1) + 7) >> 3, tmem, rtile, 0, cmt, maskt, 0, cms, masks, 0);
        gDPSetTileSize((*gfx)++, rtile, 0, 0, (*width - 1) << G_TEXTURE_IMAGE_FRAC, (*height - 1) << G_TEXTURE_IMAGE_FRAC);
    } else if (sprite->unk2 & AF614_SPRITE_I4) {
        {
            Gfx *_g = (*gfx)++;
            _g->words.w0 = _SHIFTL(G_SETTIMG, 24, 8) | _SHIFTL(G_IM_FMT_I, 21, 3) | _SHIFTL(G_IM_SIZ_16b, 19, 2);
            _g->words.w1 = (uintptr_t) timg;
        }
        gDPSetTile((*gfx)++, G_IM_FMT_I, G_IM_SIZ_16b, 0, tmem, G_TX_LOADTILE, 0, cmt, maskt, 0, cms, masks, 0);
        gDPLoadSync((*gfx)++);
        gDPLoadBlock((*gfx)++, G_TX_LOADTILE, 0, 0, ((*width * *height + 3) >> 2) - 1, CALC_DXT_4b(*width));
        {
            Gfx *sync = (*gfx)++;
            gDPPipeSync(sync);
        }
        gDPSetTile((*gfx)++, G_IM_FMT_I, G_IM_SIZ_4b, ((*width >> 1) + 7) >> 3, tmem, rtile, 0, cmt, maskt, 0, cms, masks, 0);
        gDPSetTileSize((*gfx)++, rtile, 0, 0, (*width - 1) << G_TEXTURE_IMAGE_FRAC, (*height - 1) << G_TEXTURE_IMAGE_FRAC);
    }
}

// Larger of the two header dimensions (at least 1); 1 if sprite is NULL.
s32 func_800B0CFC(ImageStruct* sprite)
{
    s32 size;

    if (((s16 *)sprite) == 0) {
        return 1;
    }
    size = (sprite->unkE < sprite->unkC) ? sprite->unkC : sprite->unkE;
    return (size <= 0) ? 1 : size;
}
