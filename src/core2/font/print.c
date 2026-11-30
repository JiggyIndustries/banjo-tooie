#include "core2/font/print.h"
#include "core2/fx/weather_snow.h"


typedef struct {
    /* 0x0 */   s16 coordX;
    /* 0x2 */   s16 coordY;
    /* 0x4 */   s16 unk4;
    /* 0x6 */   u8 unk6_4 : 4;
    /* 0x6 */   u8 unk6_3 : 1;
    /* 0x6 */   u8 unk6_2 : 1;
    /* 0x6 */   u8 unk6_1 : 1;
    /* 0x6 */   u8 unk6_0 : 1;
    /* 0x7 */   u8 unk7;
    /* 0x8 */   f32 unk8;
    /* 0xC */   char* text;
    /* 0x10 */  u8 unk10;
    /* 0x11 */  u8 unk11;
    /* 0x12 */  u8 unk12;
    /* 0x13 */  u8 unk13;
} UNKTEXTSTRUCT;

typedef struct {
    Vector* unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    s16 unk14;
    f32 unk18;
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ u8 unk1E;
    /* 0x1F */ u8 unk1F;
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 unk21;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ u8 unk24[4];
    /* 0x28 */ s16 unk28;
    /* 0x2A */ s16 unk2A;
} UNK80128180;
u8 D_80128150[48]; // by kind, from 1
UNK80128180 D_80128180;
s8 D_801281B0[0x100];
void *D_801282B0[2];

extern Struct_80127128 D_80127128;


u8 D_8011A5C0[48][2] = {
    {0x0, 0x0}, {0x1, 0x1E}, {0x2, 0x50}, {0x3, 0x19}, {0x4, 0x3}, {0x5, 0x14}, {0x6, 0x32}, {0x7, 0x1E},
    {0x8, 0x1E}, {0x9, 0x28}, {0xA, 0x1E}, {0xB, 0xF}, {0xC, 0xF}, {0xD, 0x23}, {0xE, 0x32}, {0xF, 0x1E},
    {0x10, 0xF}, {0x11, 0x28}, {0x12, 0x32}, {0x13, 0x28}, {0x14, 0x1E}, {0x15, 0x1E}, {0x16, 0x1E}, {0x17, 0x1E},
    {0x18, 0x50}, {0x19, 0x1E}, {0x1A, 0x28}, {0x1B, 0x1E}, {0x1C, 0x14}, {0x1D, 0x14}, {0x1E, 0x14}, {0x1F, 0x14},
    {0x20, 0x14}, {0x21, 0x1E}, {0x22, 0x28}, {0x23, 0x32}, {0x24, 0x32}, {0x25, 0x14}, {0x26, 0x14}, {0x27, 0x14},
    {0x28, 0x14},
};
u8 D_8011A620[4] = {0, 0, 0, 0x64};

// Hand-expanded SDK texture-tile and TEXRECT commands for func_800B62CC.
// Matching: their statement boundaries steer IDO's scheduling.
#define B62CC_RDPHALF_1 0xE1
#define B62CC_RDPHALF_2 0xF1

#define B62CC_UPLOAD_TILE(pkt, c, tile, uls, ult, lrs, lrt)                                        \
    {                                                                                              \
        Gfx *_g = (Gfx *) pkt;                                                                     \
        _g->words.w0 = _SHIFTL(c, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12);             \
        _g->words.w1 = _SHIFTL(lrt, 0, 12) | _SHIFTL(tile, 24, 3) | _SHIFTL(lrs, 12, 12);          \
    }

#define B62CC_GRAD_TILE(pkt, c, tile, uls, ult, lrs, lrt)                                          \
    {                                                                                              \
        Gfx *_g = (Gfx *) pkt;                                                                     \
        _g->words.w0 = _SHIFTL(c, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12);             \
        _g->words.w1 = _SHIFTL(lrs, 12, 12) | _SHIFTL(tile, 24, 3) | _SHIFTL(lrt, 0, 12);          \
    }

#define B62CC_RECT_W0(xh, yh)                                                                      \
    (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(MAX((s16) (xh), 0), 12, 12) |                             \
     _SHIFTL(MAX((s16) (yh), 0), 0, 12))
#define B62CC_RECT_W1(xl, yl)                                                                      \
    (_SHIFTL(0, 24, 3) | _SHIFTL(MAX((s16) (xl), 0), 12, 12) | _SHIFTL(MAX((s16) (yl), 0), 0, 12))
#define B62CC_CLIP_DELTA(v, step)                                                                  \
    (((s16) (step) < 0) ? MAX(((s16) (v) * (s16) (step)) >> 7, 0)                                  \
                        : MIN(((s16) (v) * (s16) (step)) >> 7, 0))
#define B62CC_RECT_ST(xl, yl, step)                                                                \
    (_SHIFTL(0 - (((s16) (xl) < 0) ? B62CC_CLIP_DELTA(xl, step) : 0), 16, 16) |                    \
     _SHIFTL(0 - (((yl) < 0) ? B62CC_CLIP_DELTA(yl, step) : 0), 0, 16))

void func_800B5B40(void)
{
    int index;
    for (index = 1; index < 0x29; index++)
    {
        pem_free(D_80128150[index]);
        D_80128150[index] = 0;
    }
}

void func_800B5B88(void)
{
    int index;
    for (index = 1; index < 0x29; index++)
    {
        D_80128150[index] = pem_newEmitter(D_8011A5C0[index][1]);
    }
}

Emitter *func_800B5BE4(s32 arg0) {
    return pem_getEmitterByIndex(D_80128150[arg0]);
}

B62CCGlyph *func_800B5C10(s32 arg0, s32 arg1, s32* arg2, u8** arg3)
{
    unkStruct800B0D58 *temp_v0;
    B62CCGlyph* sp18;

    temp_v0 = func_800D3524(arg0);
    sp18 = func_800B0D6C(temp_v0, arg1);
    *arg2 = func_800B0D58(temp_v0);
    *arg3 = sp18->offset + func_800B0D60(temp_v0);
    return sp18;
}

void func_800B5C7C(s32 arg0)
{
    s8* ptr;
    s32 i;
    s32 j;
    s32 offset;

    D_80128180.unk8 = arg0 - 1;
    i = 0;
    offset = 0;
    while (i < arg0) {
        ptr = offset + D_801281B0;
        for (j = 0; j < 0x20; j++) {
            ptr[j] = (i * 0xFF) / D_80128180.unk8;
        }
        i++;
        offset += 0x20;
    }
    osWritebackDCache(D_801281B0, arg0 * 0x20);
}

void func_800B5DD4(void)
{
    func_800B5C7C(0x8);
}

void func_800B5DF4(void) {
}

void func_800B5DFC(void) {
}

// func_800B5E04
void graphics_freeSimpleText(void) {
    if (D_80128180.unk0 != NULL) {
        vector_free(D_80128180.unk0);
        D_80128180.unk0 = NULL;
    }
}

// func_800B5E3C
void graphics_defragSimpleText(void) {
    if (D_80128180.unk0 != 0) {
        D_80128180.unk0 = vector_defrag(D_80128180.unk0);
    }
}

// Print control codes: 0xFD starts an escape ('l','h','j','a','c','i','p'), 0xFE/0xFF set a flag.
// Returns 1 when consumed, 0x21 for an ordinary character.
s32 func_800B5E74(char letter)
{
    s32 mode;

    mode = D_80128180.unk1C;
    D_80128180.unk1C = 0;
    switch (mode) {
        case 2:
            D_80128180.unk24[0] = letter;
            D_80128180.unk1C = 3;
            break;
        case 3:
            D_80128180.unk24[1] = letter;
            D_80128180.unk1C = 4;
            break;
        case 4:
            D_80128180.unk24[2] = letter;
            break;
        case 5:
            D_80128180.unk24[3] = letter;
            break;
        case 6:
            D_80128180.unk28 = letter;
            D_80128180.unk1C = 7;
            break;
        case 7:
            D_80128180.unk28 |= letter << 8;
            D_80128180.unk1C = 8;
            break;
        case 8:
            D_80128180.unk2A = letter;
            break;
        case 1:
            switch (letter) {
                case 'l':
                    D_80128180.unk1E = 0;
                    break;
                case 'h':
                    D_80128180.unk1E = 1;
                    break;
                case 'j':
                    D_80128180.unk20 = 2;
                    D_80128180.unk1D = 0;
                    break;
                case 'a':
                    D_80128180.unk1C = 5;
                    break;
                case 'c':
                    D_80128180.unk1C = 2;
                    break;
                case 'i':
                    D_80128180.unk1C = 6;
                case 'p':
                    break;
                default:
                    return 0;
            }
            break;
        default:
            switch (letter) {
                case 0xFD:
                    D_80128180.unk1C = 1;
                    break;
                case 0xFE:
                    D_80128180.unk1D = 1;
                    break;
                case 0xFF:
                    D_80128180.unk1D = 2;
                    break;
                default:
                    return 0x21;
            }
    }
    return 1;
}

s32 func_800B5FE4(char letter, f32* x, f32* y, f32 scale)
{
    s32 glyph;
    s32 width;

    if (D_80128180.unk1C == 0) {
        glyph = func_800D35D0(D_80128180.unk20, letter);
        if (glyph != -1) {
            return glyph;
        }
        if (letter == ' ') {
            if (D_80128180.unk21) {
                width = func_800D35BC(D_80128180.unk20);
            } else {
                width = func_800D3574(D_80128180.unk20);
            }
            *x += width * scale;
            return -1;
        }
    }
    if (func_800B5E74(letter)) {
        return -1;
    }
    return -1;
}

void func_800B60C0(GraphicsBuffers* gfx, f32* x, f32* y, f32 scale)
{
    f32 posX;
    f32 posY;
    s32 width;
    s32 height;
    s32 w;
    s32 h;
    ImageStruct* image;
    s32 coords[2];

    image = asset_load(D_80128180.unk28);
    func_800AF5B0(image, &w, &h);
    width = w / 4;
    height = h / 4;
    if (D_80128180.unk1F == 0) {
        *x -= width * 0.5f * scale;
        D_80128180.unk1F = 1;
    }
    posX = *x;
    posY = *y;
    if (D_80128180.unk1E) {
        posX += rand_fBounded(-1.0f, 1.0f) * scale;
        posY += rand_fBounded(-1.0f, 1.0f) * scale;
    }
    posY -= height * 0.5f * scale;
    coords[0] = posX * 4.0f;
    coords[1] = posY * 4.0f;
    func_800E257C(D_80128180.unk24[3]);
    func_800E24F8(D_80128180.unk24[0], D_80128180.unk24[1], D_80128180.unk24[2]);
    func_800E2568(w, h);
    func_800E253C(scale);
    func_800E7988(&gfx->gfx, G_TP_PERSP);
    func_800E2E48(gfx, image, D_80128180.unk2A - 1, coords);
    *x += width * scale;
    func_800E7A2C(&gfx->gfx);
    func_800E7988(&gfx->gfx, G_TP_NONE);
    D_80128180.unk28 = D_80128180.unk2A = 0;
}

// Matching: the line breaks in this function are needed for the match.
// Matching: the local declaration order reproduces the target's stack homes.
// Draw one character (glyph rectangle or inline icon) at the cursor and advance it.
void func_800B62CC(GraphicsBuffers *gfx, char ch, f32 *cursor_x, f32 *cursor_y, f32 scale)
{
    B62CCGlyph *glyph;
    s32 glyph_id;
    s32 format;
    u8 *image;
    f32 draw_x;
    f32 draw_y;
    f32 base_y;
    f32 advance;
    Gfx *dl;

    glyph_id = func_800B5FE4(ch, cursor_x, cursor_y, scale);
    if (D_80128180.unk28 != 0 && D_80128180.unk2A != 0) {
        func_800B60C0(gfx, cursor_x, cursor_y, scale);
        D_80128180.unk4 = func_800D3724(D_80128180.unk20);
        return;
    }
    if (glyph_id >= 0) {
        func_800E7828(&gfx->gfx, D_80128180.unk24);
        dl = gfx->gfx;
        glyph = func_800B5C10(D_80128180.unk20, glyph_id, &format, &image);
        if (D_80128180.unk21 != 0) {
            advance = func_800D35BC(D_80128180.unk20);
        } else {
            advance = glyph->x;
        }
        if (D_80128180.unk1F == 0) {
            *cursor_x -= advance * 0.5f * scale;
            D_80128180.unk1F = 1;
        }
        draw_x = *cursor_x;
        draw_y = *cursor_y;
        if (D_80128180.unk1E != 0) {
            draw_x += rand_fBounded(-1.0f, 1.0f) * scale;
            draw_y += rand_fBounded(-1.0f, 1.0f) * scale;
        }
        base_y = draw_y; // jittered baseline, used for the gradient
        draw_x += (advance - glyph->x) * 0.5f * scale;
        draw_y -= glyph->h * 0.5f * scale;

        if (format == 0x800) {
            gDPSetTextureImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_32b, glyph->w, OS_K0_TO_PHYSICAL(image));
            gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_32b, (glyph->x * 2 + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            gDPLoadSync(dl++); B62CC_UPLOAD_TILE(dl++, G_LOADTILE, G_TX_LOADTILE, 0, 0, (glyph->x - 1) << 2, (glyph->y - 1) << 2);
            gDPPipeSync(dl++);
            gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_32b, (glyph->x * 2 + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            B62CC_UPLOAD_TILE(dl++, G_SETTILESIZE, G_TX_RENDERTILE, 0, 0, (glyph->x - 1) << 2, (glyph->y - 1) << 2);
        } else if (format == 0x200) {
            gDPSetTextureImage(dl++, G_IM_FMT_IA, G_IM_SIZ_16b, glyph->w, OS_K0_TO_PHYSICAL(image));
            gDPSetTile(dl++, G_IM_FMT_IA, G_IM_SIZ_16b, (glyph->x * 2 + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            gDPLoadSync(dl++); B62CC_UPLOAD_TILE(dl++, G_LOADTILE, G_TX_LOADTILE, 0, 0, (glyph->x - 1) << 2, (glyph->y - 1) << 2);
            gDPPipeSync(dl++);
            gDPSetTile(dl++, G_IM_FMT_IA, G_IM_SIZ_16b, (glyph->x * 2 + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            B62CC_UPLOAD_TILE(dl++, G_SETTILESIZE, G_TX_RENDERTILE, 0, 0, (glyph->x - 1) << 2, (glyph->y - 1) << 2);
        } else if (format == 0x100) {
            gDPSetTextureImage(dl++, G_IM_FMT_IA, G_IM_SIZ_8b, glyph->w, OS_K0_TO_PHYSICAL(image));
            gDPSetTile(dl++, G_IM_FMT_IA, G_IM_SIZ_8b, (glyph->x * 1 + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            gDPLoadSync(dl++); B62CC_UPLOAD_TILE(dl++, G_LOADTILE, G_TX_LOADTILE, 0, 0, (glyph->x - 1) << 2, (glyph->y - 1) << 2);
            gDPPipeSync(dl++);
            gDPSetTile(dl++, G_IM_FMT_IA, G_IM_SIZ_8b, (glyph->x * 1 + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            B62CC_UPLOAD_TILE(dl++, G_SETTILESIZE, G_TX_RENDERTILE, 0, 0, (glyph->x - 1) << 2, (glyph->y - 1) << 2);
        } else if (format == 0x40) {
            gDPSetTextureImage(dl++, G_IM_FMT_I, G_IM_SIZ_8b, glyph->w, OS_K0_TO_PHYSICAL(image));
            gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_8b, (glyph->x * 1 + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            gDPLoadSync(dl++); B62CC_UPLOAD_TILE(dl++, G_LOADTILE, G_TX_LOADTILE, 0, 0, (glyph->x - 1) << 2, (glyph->y - 1) << 2);
            gDPPipeSync(dl++);
            gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_8b, (glyph->x * 1 + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            B62CC_UPLOAD_TILE(dl++, G_SETTILESIZE, G_TX_RENDERTILE, 0, 0, (glyph->x - 1) << 2, (glyph->y - 1) << 2);
        } else if (format == 0x20) {
            gDPSetTextureImage(dl++, G_IM_FMT_I, G_IM_SIZ_8b, (glyph->w >> 1), OS_K0_TO_PHYSICAL(image));
            gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_8b, ((glyph->x >> 1) + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            gDPLoadSync(dl++); B62CC_UPLOAD_TILE(dl++, G_LOADTILE, G_TX_LOADTILE, 0, 0, (glyph->x - 1) << 1, (glyph->y - 1) << 2);
            gDPPipeSync(dl++);
            gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_4b, ((glyph->x >> 1) + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            B62CC_UPLOAD_TILE(dl++, G_SETTILESIZE, G_TX_RENDERTILE, 0, 0, (glyph->x - 1) << 2, (glyph->y - 1) << 2);
        } else if (format == 4) {
            gDPSetTextureImage(dl++, G_IM_FMT_CI, G_IM_SIZ_8b, glyph->w, OS_K0_TO_PHYSICAL(image));
            gDPSetTile(dl++, G_IM_FMT_CI, G_IM_SIZ_8b, (glyph->x * 1 + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            gDPLoadSync(dl++); B62CC_UPLOAD_TILE(dl++, G_LOADTILE, G_TX_LOADTILE, 0, 0, (glyph->x - 1) << 2, (glyph->y - 1) << 2);
            gDPPipeSync(dl++);
            gDPSetTile(dl++, G_IM_FMT_CI, G_IM_SIZ_8b, (glyph->x * 1 + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            B62CC_UPLOAD_TILE(dl++, G_SETTILESIZE, G_TX_RENDERTILE, 0, 0, (glyph->x - 1) << 2, (glyph->y - 1) << 2);
        }
        if (D_80128180.unk22 != -0x7FFF) { // load a strip of the gradient texture at TMEM 0x100
            s32 dst_offset;
            s32 src_start;
            dst_offset = (D_80128180.unk22 - base_y) - D_80128180.unk8;
            src_start = -dst_offset;
            if (src_start < 0)
                src_start = 0;
            if (D_80128180.unk8 < src_start)
                src_start = D_80128180.unk8;
            if (dst_offset < 0)
                dst_offset = 0;
            gDPSetTextureImage(dl++, G_IM_FMT_I, G_IM_SIZ_8b, 32, OS_K0_TO_PHYSICAL(D_801281B0));
            gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_8b, (glyph->x + 8) >> 3, 0x100, 7, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            gDPLoadSync(dl++); B62CC_GRAD_TILE(dl++, G_LOADTILE, 7, 0, src_start << 2, glyph->x << 2, D_80128180.unk8 << 2);
            gDPPipeSync(dl++);
            gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_8b, (glyph->x + 8) >> 3, 0x100, 1, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0); B62CC_GRAD_TILE(dl++, G_SETTILESIZE, 1, 0, (src_start + dst_offset) << 2, glyph->x << 2, (D_80128180.unk8 + dst_offset) << 2);
        }
        {
            Gfx *_g = dl++;
            _g->words.w0 = B62CC_RECT_W0((s32) ((draw_x + glyph->x * scale) * 4.0f), (s32) ((draw_y + glyph->y * scale) * 4.0f));
            _g->words.w1 = B62CC_RECT_W1((s32) (draw_x * 4.0f), (s32) (draw_y * 4.0f));
            {
                Gfx *_g = dl++;
                _g->words.w0 = _SHIFTL(B62CC_RDPHALF_1, 24, 8);
                _g->words.w1 = B62CC_RECT_ST((s32) (draw_x * 4.0f), (s32) (draw_y * 4.0f), (s32) (1024.0f / scale));
            }
            {
                Gfx *_g = dl++;
                _g->words.w0 = _SHIFTL(B62CC_RDPHALF_2, 24, 8); _g->words.w1 = _SHIFTL((s32) (1024.0f / scale), 16, 16) | _SHIFTL((s32) (1024.0f / scale), 0, 16);
            }
        }
        *cursor_x += advance * scale;
        gfx->gfx = dl;
        func_800E7694();
    }
}

void func_800B7174(UNKTEXTSTRUCT* text)
{
    D_80128180.unk1F = D_80128180.unk1C = D_80128180.unk1D = 0;
    D_80128180.unk20 = text->unk6_4;
    D_80128180.unk22 = text->unk4;
    D_80128180.unk21 = text->unk6_3;
    D_80128180.unk1E = text->unk6_1;
    D_80128180.unk28 = D_80128180.unk2A = 0;
    func_800F2EBC(D_80128180.unk24, &text->unk10);
}

void func_800B71F4(GraphicsBuffers* gfx, UNKTEXTSTRUCT* text)
{
    unkStruct800B0D58* font;
    s32 flags;
    u8* palette;

    func_800E78C8(&gfx->gfx, (text->unk6_4 == 1) ? G_TF_BILERP : G_TF_POINT);
    if (text->unk4 != -0x7FFF) {
        func_800E7778(&gfx->gfx, G_CYC_2CYCLE);
        func_800E76A4(&gfx->gfx, 1);
    } else {
        func_800E7778(&gfx->gfx, G_CYC_1CYCLE);
        func_800E76A4(&gfx->gfx, 0);
    }
    func_800E7828(&gfx->gfx, &text->unk10);
    font = func_800D3524(text->unk6_4);
    flags = func_800B0D58(font);
    if (flags & 5) {
        palette = func_800B0D60(font);
        func_800E7928(&gfx->gfx, G_TT_RGBA16);
        if (flags & 1) {
            gDPLoadTLUT_pal16(gfx->gfx++, 0, palette);
        } else {
            gDPLoadTLUT_pal256(gfx->gfx++, palette);
        }
    } else {
        func_800E7928(&gfx->gfx, G_TT_NONE);
    }
}

void func_800B7448(GraphicsBuffers* gfx)
{
    s32 pad;
    f32 x;
    f32 y;
    UNKTEXTSTRUCT* begin;
    UNKTEXTSTRUCT* text;
    UNKTEXTSTRUCT* end;
    s32 i;
    s32 width;
    f32 length;

    if (D_80128180.unk0 != NULL && vector_size(D_80128180.unk0) > 0) {
        func_800E79E8(&gfx->gfx);
        func_800E7988(&gfx->gfx, G_TP_NONE);
        begin = vector_begin(D_80128180.unk0);
        end = vector_end(D_80128180.unk0);
        for (text = begin; text < end; text++) {
            D_80128180.unk4 = func_800D3724(text->unk6_4);
            if (D_80128180.unk4 == 0) {
                continue;
            }
            x = text->coordX;
            y = text->coordY;
            if (text->unk6_2) {
                width = func_800D35BC(text->unk6_4);
                length = (string_length(text->text) - 1) * width;
                func_800E7828(&gfx->gfx, D_8011A620);
                func_800E7778(&gfx->gfx, G_CYC_1CYCLE);
                func_800E76A4(&gfx->gfx, 2);
                gDPScisFillRectangle(gfx->gfx++, x - width / 2 - 1.0f, y - width / 2 - 1.0f, x + length + width / 2, y + width / 2 + 1.0f);
                func_800E7694();
            }
            func_800B71F4(gfx, text);
            func_800B7174(text);
            for (i = 0; text->text[i] != 0 || D_80128180.unk1D != 0 || D_80128180.unk1C != 0; i++) {
                func_800B62CC(gfx, text->text[i], &x, &y, text->unk8);
                if (D_80128180.unk4 == 0) {
                    break;
                }
            }
        }
        func_800E7A4C(&gfx->gfx);
        vector_clear(D_80128180.unk0);
    }
    func_800B7A98();
}

// func_800B798C
void graphics_addSimpleText(s32 coordX, s32 coordY, char* text)
{
    UNKTEXTSTRUCT* textStruct;

    if (text != 0)
    {
        if (D_80128180.unk0 == NULL)
        {
            D_80128180.unk0 = vector_new(sizeof(UNKTEXTSTRUCT), 8U);
        }
        textStruct = vector_push_back(&D_80128180.unk0);
        textStruct->coordX = coordX;
        textStruct->coordY = coordY;
        textStruct->text = text;
        textStruct->unk6_4 = D_80128180.unk11;
        textStruct->unk6_3 = D_80128180.unk12;
        textStruct->unk6_2 = D_80128180.unk10;
        textStruct->unk6_1 = D_80128180.unk13;
        textStruct->unk4 = D_80128180.unk14;
        textStruct->unk8 = D_80128180.unk18;
        textStruct->unk10 = D_80128180.unkC;
        textStruct->unk11 = D_80128180.unkD;
        textStruct->unk12 = D_80128180.unkE;
        textStruct->unk13 = D_80128180.unkF;
    }
}

// Reset the style defaults: white, font 0, no jitter, no gradient, scale 1.
void func_800B7A98(void)
{
    UNK80128180* p = &D_80128180;

    p->unkC = p->unkD = p->unkE = p->unkF = 0xFF;
    p->unk10 = p->unk13 = 0;
    p->unk11 = p->unk12 = 0;
    p->unk14 = -0x7FFF;
    p->unk18 = 1.0f;
}

// func_800B7ADC
void graphics_setSimpleTextAlpha(s32 arg0) {
    D_80128180.unkF = arg0;
}

// func_800B7AE8
void graphics_setSimpleTextBackground(s32 arg0) {
    if (arg0 != 0) {
        D_80128180.unk10 = 1;
    }
    else {
        D_80128180.unk10 = 0;
    }
    if (arg0 != 0) {
        graphics_setSimpleTextKern(1);
    }
}

void func_800B7B2C(s32 arg0) {
    D_80128180.unk14 = arg0;
}

// func_800B7B38
void graphics_setSimpleTextFont(s32 arg0) {
    D_80128180.unk11 = arg0;
}

// func_800B7B44
void graphics_setSimpleTextShaky(s32 arg0)
{
    if (arg0 != 0)
    {
        D_80128180.unk13 = 1;
        return;
    }
    D_80128180.unk13 = 0;
}

// func_800B7B68
void graphics_setSimpleTextKern(s32 arg0)
{
    if (arg0 != 0)
    {
        D_80128180.unk12 = 1;
        return;
    }
    D_80128180.unk12 = 0;
}

//Set Text Colors
// func_800B7B8C
void graphics_setSimpleTextColors(s32 arg0, s32 arg1, s32 arg2) {
    D_80128180.unkC = arg0;
    D_80128180.unkD = arg1;
    D_80128180.unkE = arg2;
}

// func_800B7BA4
void graphics_setSimpleTextScale(f32 arg0) {
    D_80128180.unk18 = arg0;
}

void func_800B7BB0(void) {
    if (D_801282B0[0] != 0) {
        _fxleaves_entrypoint_1(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_entrypoint_1(D_801282B0[1]);
    }
    if (D_80127128.unk0 != NULL) {
        func_800B956C();
    }
}

FxLeaves *func_800B7C10(void)
{
    if (D_801282B0[0] == 0) {
        D_801282B0[0] = _fxleaves_entrypoint_4(0x32);
    }
    return D_801282B0[0];
}

FxRain *func_800B7C54(void) {
    if (D_801282B0[1] == 0) {
        D_801282B0[1] = _fxrain_entrypoint_5(0x1E);
    }
    return D_801282B0[1];
}

FxRain *func_800B7C98(void)
{
    return D_801282B0[1];
}

void func_800B7CA4(void)
{
    func_800B9038();
}

void func_800B7CC4(void) {
    if (D_801282B0[0] != 0) {
        _fxleaves_entrypoint_3(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_entrypoint_4(D_801282B0[1]);
    }
    func_800B8FEC();
}

void func_800B7D14(void) {
    D_801282B0[0] = 0;
    D_801282B0[1] = 0;
}

void func_800B7D28(void) {
    if (D_801282B0[0] != 0) {
        _fxleaves_entrypoint_5(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_entrypoint_7(D_801282B0[1]);
    }
    func_800B90C8();
}

void func_800B7D78(void) {
    if (D_801282B0[0] != 0) {
        _fxleaves_entrypoint_6(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_entrypoint_8(D_801282B0[1]);
    }
    func_800B90E8();
}

void func_800B7DC8(void) {
    if (D_801282B0[0] != 0) {
        _fxleaves_entrypoint_0(D_801282B0[0]);
        _fxleaves_entrypoint_6(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_entrypoint_0(D_801282B0[1]);
        _fxrain_entrypoint_8(D_801282B0[1]);
    }
    func_800B8FE0();
    func_800B90E8();
}

void func_800B7E38(void)
{
    if (D_801282B0[0] != 0) {
        _fxleaves_entrypoint_7(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_entrypoint_9(D_801282B0[1]);
    }
    if (D_80127128.unk0 != NULL) {
        func_800B9170();
    }
}
