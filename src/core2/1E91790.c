#include "core2/1E91790.h"

typedef struct {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 size[2]; // Width and height.
    /* 0x4 */ s32 offset;
} FontGlyph;

typedef struct {
	/* 0x00 */ f32 unk0[3];
	/* 0x0C */ f32 unkC[3];
} Struct_80127128_1;

typedef struct {
	/* 0x00 */ f32 unk0[3];
	/* 0x0C */ f32 unkC[3];
	/* 0x18 */ u8 unk18;
	/* 0x1C */ Struct_80127128_1* unk1C;
} Struct_80127128_0;

typedef struct {
	/* 0x00 */ u8 pad0[0xC];
	/* 0x0C */ f32 unkC[3];
} Struct_80127128_2;

typedef struct {
	/* 0x00 */ Struct_80127128_0* unk0;
	/* 0x04 */ s32 unk4;
	/* 0x08 */ u8 pad8[4];
	/* 0x0C */ s32 unkC;
	/* 0x10 */ f32 unk10[3];
	/* 0x1C */ f32 unk1C;
	/* 0x20 */ f32 unk20[3];
	/* 0x2C */ f32 unk2C[3];
	/* 0x38 */ f32 unk38[3];
	/* 0x44 */ f32 unk44[3];
	/* 0x50 */ f32 unk50;
	/* 0x54 */ Gfx* unk54;
	/* 0x58 */ Struct_80127128_2* unk58;
} Struct_80127128;

extern Struct_80127128 D_80127128;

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

Gfx D_8011A690[] = {
	gsDPPipeSync(),
	gsDPPipelineMode(G_PM_1PRIMITIVE),
	gsDPSetCycleType(G_CYC_2CYCLE),
	gsSPEndDisplayList(),
};

Gfx D_8011A6B0[] = {
	gsDPSetRenderMode(G_RM_OPA_SURF, G_RM_OPA_SURF2 | Z_CMP),
	gsSPEndDisplayList(),
	gsDPSetRenderMode(G_RM_PASS, AA_EN | Z_CMP | IM_RD | CVG_DST_CLAMP | ZMODE_OPA | ALPHA_CVG_SEL | GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM)),
	gsSPEndDisplayList(),
	gsDPSetRenderMode(G_RM_PASS, Z_CMP | IM_RD | CVG_DST_FULL | FORCE_BL | ZMODE_OPA | GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA)),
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
s32 func_800B81CC(GraphicsBuffers* gfx, s32 x, s32 y, char letter)
{
	unkStruct800B0D58* font;
	FontGlyph* glyph;
	Gfx* g;
	u8* data;
	f32 posX;
	f32 posY;
	f32 width;
	f32 height;

	font = func_800B8148(&letter);
	if (font == NULL) {
		return 0;
	}
	glyph = (FontGlyph*)func_800B0D6C(font, letter);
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
	{ Gfx* _g = g++; _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(MAX((s16)(s32)((posX + width) * 4.0f), 0), 12, 12) | _SHIFTL(MAX((s16)(s32)((posY + height) * 4.0f), 0), 0, 12));
		_g->words.w1 = (_SHIFTL(0, 24, 3) | _SHIFTL(MAX((s16)(s32)(posX * 4.0f), 0), 12, 12) | _SHIFTL(MAX((s16)(s32)(posY * 4.0f), 0), 0, 12));
		gImmp1(g++, G_RDPHALF_1, (_SHIFTL((0 - (((s16)(s32)(posX * 4.0f) < 0) ? (((s16)(s32)(1024.0f / D_801282C0.size) < 0) ? (MAX((((s16)(s32)(posX * 4.0f) * (s16)(s32)(1024.0f / D_801282C0.size)) >> 7), 0)) : (MIN((((s16)(s32)(posX * 4.0f) * (s16)(s32)(1024.0f / D_801282C0.size)) >> 7), 0))) : 0)), 16, 16) | _SHIFTL((0 - (((s32)(posY * 4.0f) < 0) ? (((s16)(s32)(1024.0f / D_801282C0.size) < 0) ? (MAX((((s16)(s32)(posY * 4.0f) * (s16)(s32)(1024.0f / D_801282C0.size)) >> 7), 0)) : (MIN((((s16)(s32)(posY * 4.0f) * (s16)(s32)(1024.0f / D_801282C0.size)) >> 7), 0))) : 0)), 0, 16))); gImmp1(g++, G_RDPHALF_2, (_SHIFTL((s32)(1024.0f / D_801282C0.size), 16, 16) | _SHIFTL((s32)(1024.0f / D_801282C0.size), 0, 16))); }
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
		func_800B81CC(arg0, coordX, coordY, charToPrint);
	}

}

void func_800B8E28(GraphicsBuffers* gfx, s32 x, s32 y, char* str)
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
			advance = func_800B81CC(gfx, x, y, *str);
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

void func_800B8F88(GraphicsBuffers* gfx, s32 y, char* str)
{
	func_800B8E28(gfx, (0x130 - func_800B8CFC(str)) / 2, y, str);
}

void func_800B8FE0(void)
{
	D_80127128.unk4 = 0;
}

void func_800B8FEC(void)
{
	if (D_80127128.unk0 != NULL) {
		heap_free(D_80127128.unk0->unk1C);
		heap_free(D_80127128.unk0);
		D_80127128.unk0 = NULL;
		D_80127128.unk4 = 0;
	}
}

void func_800B9038(void)
{
	func_800B8FEC();
	D_80127128.unk0 = heap_alloc(sizeof(Struct_80127128_0));
	D_80127128.unk0->unk0[0] = D_80127128.unk0->unk0[1] = D_80127128.unk0->unk0[2] = 0.0f;
	D_80127128.unk0->unkC[0] = D_80127128.unk0->unkC[1] = D_80127128.unk0->unkC[2] = 0.0f;
	D_80127128.unkC = 0;
	D_80127128.unk0->unk1C = heap_alloc(100 * sizeof(Struct_80127128_1));
	D_80127128.unk0->unk18 = 0;
}

void func_800B90C8(void)
{
	if (D_80127128.unk0 != NULL) {
		D_80127128.unk0->unk18 = 1;
	}
}

void func_800B90E8(void)
{
	if (D_80127128.unk0 != NULL) {
		D_80127128.unk0->unk18 = 2;
	}
}

void func_800B9108(s32 index)
{
	D_80127128.unk4 = D_80127128.unk4 - 1;
	if (index < D_80127128.unk4) {
		aligned4_memcpy(D_80127128.unk0->unk1C + index, D_80127128.unk0->unk1C + D_80127128.unk4, sizeof(Struct_80127128_1));
	}
}

void func_800B9170(void)
{
	f32 dt;
	s32 i;
	s32 j;
	s32 axis;
	Struct_80127128_1* entry;
	f32 dist;
	f32 pos[3];
	f32 spread;
	s32 k;
	Struct_80127128_1* new;

	if (D_80127128.unk0 != NULL) {
		if (func_800A5490()) {
			D_80127128.unk4 = 0;
			return;
		}
		dt = time_getDelta();
		axis = (func_8001211C() & 1) * 2;
		activePlayer_getCoords(D_80127128.unk10);
		D_80127128.unk0->unkC[0] = D_80127128.unk10[0] - D_80127128.unk0->unk0[0];
		D_80127128.unk0->unkC[1] = D_80127128.unk10[1] - D_80127128.unk0->unk0[1];
		D_80127128.unk0->unkC[2] = D_80127128.unk10[2] - D_80127128.unk0->unk0[2];
		D_80127128.unk0->unk0[0] = D_80127128.unk10[0];
		D_80127128.unk0->unk0[1] = D_80127128.unk10[1];
		D_80127128.unk0->unk0[2] = D_80127128.unk10[2];
		D_80127128.unk1C = D_80127128.unk10[1] - 300.0f;
		for (i = 0; i < D_80127128.unk4; i++) {
			entry = D_80127128.unk0->unk1C + i;
			for (j = 0; j < 3; j++) {
				entry->unk0[j] += entry->unkC[j] * dt;
			}
			entry->unkC[axis] += rand_f() * 30.0f - 15.0f;
		}
		D_80127128.unkC++;
		if (D_80127128.unkC < D_80127128.unk4) {
			entry = &D_80127128.unk0->unk1C[D_80127128.unkC];
			if (ml_vec3f_distance(entry->unk0, D_80127128.unk10) > 1300.0f) {
				func_800B9108(D_80127128.unkC);
			}
		} else {
			D_80127128.unkC = 0;
		}
		if (D_80127128.unk0->unk18 == 1) {
			if (D_80127128.unk4 < 100) {
				new = D_80127128.unk0->unk1C + D_80127128.unk4;
				D_80127128.unk4++;
				dist = rand_fBounded(100.0f, 1300.0f);
				ml_vec3f_assign_value(pos, 0.0f, rand_f() * 200.0f + 200.0f, -dist);
				if (ml_vec3f_magnitude_sq(D_80127128.unk0->unkC) < 25.0f) {
					spread = 100.0f;
				} else {
					spread = 70.0f;
				}
				func_800EF934(pos, pos, func_800E3A80() + rand_fBounded(-spread, spread));
				ml_vec3f_add(pos, D_80127128.unk10);
				if (dist < 650.0f) {
					for (k = 0; k < 5 && func_800E3F8C(pos[0], pos[1] - 10.0f, pos[2]); k++) {
						pos[1] += 200.0f;
					}
				}
				ml_vec3f_copy(new->unk0, pos);
				ml_vec3f_assign_value(new->unkC, 0.0f, rand_fBounded(-150.0f, -50.0f), 0.0f);
			}
		}
	}
}

void func_800B956C(void)
{
	GraphicsBuffers* gfx;
	ModelBin* model;
	void* vtx;
	Gfx* g;
	Struct_80127128_1* entry;

	if (D_80127128.unk0 != NULL && D_80127128.unk4 != 0) {
		gfx = graphics_getGraphicsBuffer();
		model = asset_load(0x9F4);
		func_800E39A8(D_80127128.unk20, D_80127128.unk2C);
		D_80127128.unk54 = (Gfx*)((u8*)model + model->unkC + 8);
		vtx = (u8*)model + model->unk10;
		D_80127128.unk50 = func_800B2354(vtx);
		g = gfx->gfx;
		gSPSegment(g++, 0x01, osVirtualToPhysical((u8*)vtx + 0x18));
		gSPSegment(g++, 0x02, osVirtualToPhysical((u8*)model + model->unk8 + 0x10));
		gSPSetGeometryMode(g++, G_ZBUFFER);
		gSPDisplayList(g++, OS_K0_TO_PHYSICAL(D_8011A690));
		gSPSegment(g++, 0x03, osVirtualToPhysical(D_8011A6B0));
		gfx->gfx = g;
		D_80127128.unk58 = (Struct_80127128_2*)((u8*)model + model->unk4);
		for (entry = D_80127128.unk0->unk1C; entry < D_80127128.unk0->unk1C + D_80127128.unk4; entry++) {
			if (!func_800B97A4(&gfx->gfx, &gfx->mtx, entry->unk0) && entry->unk0[1] < D_80127128.unk1C) {
				func_800B9108(entry - D_80127128.unk0->unk1C);
				entry--;
			}
		}
	}
}

s32 func_800B97A4(Gfx** gfx, Mtx** mtx, f32 pos[3])
{
	ml_getdiff_vec3f(D_80127128.unk38, pos, D_80127128.unk20);
	if ((-17000.0f < D_80127128.unk38[0]) && (D_80127128.unk38[0] < 17000.0f)
		&& (-200.0f < pos[1])
		&& (-17000.0f < D_80127128.unk38[2]) && (D_80127128.unk38[2] < 17000.0f)
		&& func_800E3E8C(pos, D_80127128.unk50)) {
		mlMtx_set_translation(pos[0], pos[1], pos[2]);
		mlMtxApply(*mtx);
		func_800193C4(D_80127128.unk44, D_80127128.unk58->unkC);
		mlMtx_set_translation(D_80127128.unk44[0], D_80127128.unk44[1], D_80127128.unk44[2]);
		mlMtxRotYaw(D_80127128.unk2C[1]);
		mlMtxRotPitch(D_80127128.unk2C[0]);
		mlMtxTranslate(-D_80127128.unk58->unkC[0], -D_80127128.unk58->unkC[1], -D_80127128.unk58->unkC[2]);
		mlMtxApply(*mtx);
		gSPMatrix((*gfx)++, (*mtx)++, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
		gSPDisplayList((*gfx)++, osVirtualToPhysical(D_80127128.unk54));
		gSPPopMatrix((*gfx)++, G_MTX_MODELVIEW);
		return TRUE;
	}
	return FALSE;
}
