#include "core2/font/text.h"

TextState D_801282C0;

typedef struct {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 size[2]; // Width and height.
    /* 0x4 */ s32 offset;
} FontGlyph;

Gfx D_8011A630[] = {
	gsDPPipeSync(),
	gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
	gsSPSetGeometryMode(G_SHADE | G_SHADING_SMOOTH),
	gsSPTexture(0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON),
	gsDPSetTexturePersp(G_TP_NONE),
	gsDPSetTextureLUT(G_TT_NONE),
	gsSPEndDisplayList(),
};

Gfx D_8011A668[5] = {
	gsDPPipeSync(),
	gsDPSetTexturePersp(G_TP_PERSP),
	gsDPSetTextureFilter(G_TF_BILERP),
	gsSPEndDisplayList(),
};

void func_800B7EA0(GraphicsBuffers* gfx, s32 arg1)
{
	s32 sp3C;
	s32 sp38;
	s32 sp34;

	func_800AF614(&gfx->gfx, asset_load(arg1), 0, 0x100, 1, 2, 2, &sp38, &sp34);
	D_801282C0.unkA = sp38;
	D_801282C0.unkB = sp34;
}

void func_800B7F14(GraphicsBuffers* gfx)
{
	gSPDisplayList(gfx->gfx++, OS_K0_TO_PHYSICAL(D_8011A630));
	gDPSetTextureFilter(gfx->gfx++, (D_801282C0.font == 1) ? G_TF_BILERP : G_TF_POINT);
	gDPSetPrimColor(gfx->gfx++, 0, 0, D_801282C0.red, D_801282C0.green, D_801282C0.blue, D_801282C0.alpha);
	if (D_801282C0.pattern) {
		gDPSetCycleType(gfx->gfx++, G_CYC_2CYCLE);
		gDPSetCombineLERP(gfx->gfx++, TEXEL0, 0, TEXEL1, 0, 0, 0, 0, TEXEL0, COMBINED, 0, PRIMITIVE, 0, COMBINED, 0, PRIMITIVE, 0);
		gDPSetRenderMode(gfx->gfx++, G_RM_PASS, G_RM_XLU_SURF2 | ZMODE_XLU);
		func_800B7EA0(gfx, D_801282C0.pattern + 0xC24);
	} else {
		gDPSetCycleType(gfx->gfx++, G_CYC_1CYCLE);
		gDPSetCombineMode(gfx->gfx++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
		gDPSetRenderMode(gfx->gfx++, G_RM_XLU_SURF | ZMODE_XLU, G_RM_XLU_SURF2 | ZMODE_XLU);
	}
	D_801282C0.unk5 = 1;
	D_801282C0.unkC = func_800D3724(D_801282C0.font);
}

void func_800B80D0(GraphicsBuffers* gfx)
{
	gDPSetPrimColor(gfx->gfx++, 0, 0, D_801282C0.red, D_801282C0.green, D_801282C0.blue, D_801282C0.alpha);
}

void func_800B811C(GraphicsBuffers* arg0) {
	gSPDisplayList(arg0->gfx++, OS_K0_TO_PHYSICAL(D_8011A668));

	D_801282C0.unk5 = 0;
}

unkStruct800B0D58* func_800B8148(char* letter)
{
	s32 glyph;
	unkStruct800B0D58* font;

	glyph = func_800D35D0(D_801282C0.font, *letter);
	if (glyph == -1) {
		return NULL;
	}
	font = func_800D3524(D_801282C0.font);
	if (font == NULL) {
		return NULL;
	}
	D_801282C0.unk10 = func_800B0D58(font);
	*letter = glyph;
	return font;
}

// Matching: the line breaks in this function are needed for the match.
// func_800B81CC
s32 graphics_drawGlyph(GraphicsBuffers *gfx, s32 x, s32 y, char letter)
{
    unkStruct800B0D58 *font;
    FontGlyph *glyph;
    Gfx *g;
    u8 *data;
    f32 posX;
    f32 posY;
    f32 width;
    f32 height;

    font = func_800B8148(&letter);
    if (font == NULL) {
        return 0;
    }
    glyph = (FontGlyph *) func_800B0D6C(font, letter);
    data = glyph->offset + func_800B0D60(font);
    g = gfx->gfx;
    if (D_801282C0.unk10 == 0x800) {
        gDPSetTextureImage(g++, G_IM_FMT_RGBA, G_IM_SIZ_32b, glyph->unk0, OS_K0_TO_PHYSICAL(data));
        gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_32b, (glyph->size[0] * G_IM_SIZ_32b_TILE_BYTES + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPLoadSync(g++); gDPLoadTile(g++, G_TX_LOADTILE, 0, 0, (glyph->size[0] - 1) << G_TEXTURE_IMAGE_FRAC, (glyph->size[1] - 1) << G_TEXTURE_IMAGE_FRAC); gDPPipeSync(g++);
        gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_32b, (glyph->size[0] * G_IM_SIZ_32b_TILE_BYTES + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPSetTileSize(g++, G_TX_RENDERTILE, 0, 0, (glyph->size[0] - 1) << G_TEXTURE_IMAGE_FRAC, (glyph->size[1] - 1) << G_TEXTURE_IMAGE_FRAC);
    } else if (D_801282C0.unk10 == 0x200) {
        gDPSetTextureImage(g++, G_IM_FMT_IA, G_IM_SIZ_16b, glyph->unk0, OS_K0_TO_PHYSICAL(data));
        gDPSetTile(g++, G_IM_FMT_IA, G_IM_SIZ_16b, (glyph->size[0] * G_IM_SIZ_16b_TILE_BYTES + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPLoadSync(g++); gDPLoadTile(g++, G_TX_LOADTILE, 0, 0, (glyph->size[0] - 1) << G_TEXTURE_IMAGE_FRAC, (glyph->size[1] - 1) << G_TEXTURE_IMAGE_FRAC); gDPPipeSync(g++);
        gDPSetTile(g++, G_IM_FMT_IA, G_IM_SIZ_16b, (glyph->size[0] * G_IM_SIZ_16b_TILE_BYTES + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPSetTileSize(g++, G_TX_RENDERTILE, 0, 0, (glyph->size[0] - 1) << G_TEXTURE_IMAGE_FRAC, (glyph->size[1] - 1) << G_TEXTURE_IMAGE_FRAC);
    } else if (D_801282C0.unk10 == 0x100) {
        gDPSetTextureImage(g++, G_IM_FMT_IA, G_IM_SIZ_8b, glyph->unk0, OS_K0_TO_PHYSICAL(data));
        gDPSetTile(g++, G_IM_FMT_IA, G_IM_SIZ_8b, (glyph->size[0] * G_IM_SIZ_8b_TILE_BYTES + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPLoadSync(g++); gDPLoadTile(g++, G_TX_LOADTILE, 0, 0, (glyph->size[0] - 1) << G_TEXTURE_IMAGE_FRAC, (glyph->size[1] - 1) << G_TEXTURE_IMAGE_FRAC); gDPPipeSync(g++);
        gDPSetTile(g++, G_IM_FMT_IA, G_IM_SIZ_8b, (glyph->size[0] * G_IM_SIZ_8b_TILE_BYTES + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPSetTileSize(g++, G_TX_RENDERTILE, 0, 0, (glyph->size[0] - 1) << G_TEXTURE_IMAGE_FRAC, (glyph->size[1] - 1) << G_TEXTURE_IMAGE_FRAC);
    } else if (D_801282C0.unk10 == 0x40) {
        gDPSetTextureImage(g++, G_IM_FMT_I, G_IM_SIZ_8b, glyph->unk0, OS_K0_TO_PHYSICAL(data));
        gDPSetTile(g++, G_IM_FMT_I, G_IM_SIZ_8b, (glyph->size[0] * G_IM_SIZ_8b_TILE_BYTES + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPLoadSync(g++); gDPLoadTile(g++, G_TX_LOADTILE, 0, 0, (glyph->size[0] - 1) << G_TEXTURE_IMAGE_FRAC, (glyph->size[1] - 1) << G_TEXTURE_IMAGE_FRAC); gDPPipeSync(g++);
        gDPSetTile(g++, G_IM_FMT_I, G_IM_SIZ_8b, (glyph->size[0] * G_IM_SIZ_8b_TILE_BYTES + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPSetTileSize(g++, G_TX_RENDERTILE, 0, 0, (glyph->size[0] - 1) << G_TEXTURE_IMAGE_FRAC, (glyph->size[1] - 1) << G_TEXTURE_IMAGE_FRAC);
    } else if (D_801282C0.unk10 == 0x20) {
        gDPSetTextureImage(g++, G_IM_FMT_I, G_IM_SIZ_8b, glyph->unk0 >> 1, OS_K0_TO_PHYSICAL(data));
        gDPSetTile(g++, G_IM_FMT_I, G_IM_SIZ_8b, ((glyph->size[0] >> 1) + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPLoadSync(g++); gDPLoadTile(g++, G_TX_LOADTILE, 0, 0, (glyph->size[0] - 1) << (G_TEXTURE_IMAGE_FRAC - 1), (glyph->size[1] - 1) << G_TEXTURE_IMAGE_FRAC); gDPPipeSync(g++);
        gDPSetTile(g++, G_IM_FMT_I, G_IM_SIZ_4b, ((glyph->size[0] >> 1) + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPSetTileSize(g++, G_TX_RENDERTILE, 0, 0, (glyph->size[0] - 1) << G_TEXTURE_IMAGE_FRAC, (glyph->size[1] - 1) << G_TEXTURE_IMAGE_FRAC);
    } else {
        return 0;
    }
    posX = x;
    width = glyph->size[0] * D_801282C0.size;
    height = glyph->size[1] * D_801282C0.size;
    if (!D_801282C0.unk7 || !D_801282C0.unk8) {
        posX = x - width * 0.5f;
    }
    posY = y - glyph->unk1 * 0.5f;
    if (D_801282C0.shaky) {
        posX += rand_fBounded(-2.0f, 2.0f);
        posY += rand_fBounded(-2.0f, 2.0f);
    }
    {
        Gfx *_g = g++;
        _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(MAX((s16) (s32) ((posX + width) * 4.0f), 0), 12, 12) | _SHIFTL(MAX((s16) (s32) ((posY + height) * 4.0f), 0), 0, 12));
        _g->words.w1 = (_SHIFTL(0, 24, 3) | _SHIFTL(MAX((s16) (s32) (posX * 4.0f), 0), 12, 12) | _SHIFTL(MAX((s16) (s32) (posY * 4.0f), 0), 0, 12));
        gImmp1(g++, G_RDPHALF_1,
               (_SHIFTL((0 - (((s16) (s32) (posX * 4.0f) < 0) ? (((s16) (s32) (1024.0f / D_801282C0.size) < 0) ? (MAX((((s16) (s32) (posX * 4.0f) * (s16) (s32) (1024.0f / D_801282C0.size)) >> 7), 0)) : (MIN((((s16) (s32) (posX * 4.0f) * (s16) (s32) (1024.0f / D_801282C0.size)) >> 7), 0))) : 0)), 16, 16) |
                _SHIFTL((0 - (((s32) (posY * 4.0f) < 0) ? (((s16) (s32) (1024.0f / D_801282C0.size) < 0) ? (MAX((((s16) (s32) (posY * 4.0f) * (s16) (s32) (1024.0f / D_801282C0.size)) >> 7), 0)) : (MIN((((s16) (s32) (posY * 4.0f) * (s16) (s32) (1024.0f / D_801282C0.size)) >> 7), 0))) : 0)), 0, 16)));
        gImmp1(g++, G_RDPHALF_2, (_SHIFTL((s32) (1024.0f / D_801282C0.size), 16, 16) | _SHIFTL((s32) (1024.0f / D_801282C0.size), 0, 16)));
    }
    gfx->gfx = g;
    return width;
}

void graphics_resetTextParams(void)
{
	D_801282C0.alpha = D_801282C0.red = D_801282C0.green = D_801282C0.blue = 255;
	D_801282C0.pattern = 0;
	D_801282C0.unk7 = 0;
	D_801282C0.shaky = 0; //Shakiness
	D_801282C0.font = 0; //Font
	D_801282C0.size = 1.0f; //Size
}

//Set Text Transparency
void graphics_setTextAlpha(s32 Transparency)
{
	D_801282C0.alpha = Transparency;
}

//Set Text Font
void graphics_setTextFont(s32 Font)
{
	D_801282C0.font = Font;
}

//Set Text Shakiness
void graphics_setTextShaky(s32 shakiness)
{
	D_801282C0.shaky = shakiness;
}

void func_800B8CB0(s32 unk)
{
	D_801282C0.unk7 = unk;
}

void graphics_setTextColors(u8 arg0, u8 arg1, u8 arg2)
{
	D_801282C0.red = arg0;
	D_801282C0.green = arg1;
	D_801282C0.blue = arg2;
}

//Set Text Pattern
void graphics_setTextPattern(s32 pattern)
{
	D_801282C0.pattern = pattern -0xC24;
}

//Set Text Size
void graphics_setTextScale(f32 size)
{
	D_801282C0.size = size;
}

s32 func_800B8CFC(char* str)
{
	s32 i;
	s32 width;
	s32 prev;
	s32 glyphWidth;

	width = 0;
	prev = 0;
	for (i = 0; i < string_length(str); i++) {
		glyphWidth = func_800D36C4(D_801282C0.font, str[i]);
		width = width + (glyphWidth + prev) * 0.5f;
		prev = glyphWidth;
	}
	return width * D_801282C0.size;
}

void graphics_drawChar(GraphicsBuffers* arg0, s32 coordX, s32 coordY, char charToPrint)
{
	if (D_801282C0.unkC != 0)
	{
		D_801282C0.unk8 = 0;
		graphics_drawGlyph(arg0, coordX, coordY, charToPrint);
	}

}

// func_800B8E28
void graphics_drawString(GraphicsBuffers* gfx, s32 x, s32 y, char* str)
{
	s32 fixedWidth;
	s32 spaceWidth;
	s32 advance;

	if (D_801282C0.unkC != 0) {
		if (D_801282C0.unk7) {
			spaceWidth = func_800D3574(D_801282C0.font) * D_801282C0.size;
		} else {
			fixedWidth = func_800D35BC(D_801282C0.font) * D_801282C0.size;
		}
		D_801282C0.unk8 = 0;
		while (*str != 0) {
			advance = graphics_drawGlyph(gfx, x, y, *str);
			str++;
			if (D_801282C0.unk7 && !D_801282C0.unk8) {
				x += advance / 2;
				D_801282C0.unk8 = 1;
			} else {
				x += D_801282C0.unk7 ? (advance ? advance : spaceWidth) : fixedWidth;
			}
		}
	}
}

// func_800B8F88
void graphics_drawStringHorizCentered(GraphicsBuffers* gfx, s32 y, char* str)
{
	graphics_drawString(gfx, (0x130 - func_800B8CFC(str)) / 2, y, str);
}
