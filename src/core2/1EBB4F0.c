// Sprite renderer: draws distance-culled 3D billboard sprites and 2D screen sprites using a global
// block of current render settings (scale, colors, alpha, combine mode, roll, draw distance).
#include "core2/1EBB4F0.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4[3];
    s32 unk10[3];
    s16 unk1C;
    u8 unk1E;
    u8 unk1F;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
    s32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    MtxF unk38;
    void (*unk78)(s32);
    Actor *unk7C;
    ImageStruct* unk80;
    ImageStruct* unk84;
}D_8012D470UNK;

// Current sprite render settings.
extern D_8012D470UNK D_8012D470;

extern s32 func_800AF5D8(ImageStruct*);
extern s32 func_800AF5E4(ImageStruct*);
extern Gfx* func_800AF5F0(ImageStruct*);
extern void func_800F26B0(MtxF*, f32, f32, f32);

void func_800E23A4(void);
void func_800E32CC(GraphicsBuffers* draw, s32 frame_idx, s32* pos, s32 alpha);

// TU-NOTE: former .data of this file, defined here in C; values taken from the ROM.
Gfx D_801231B0[] = {
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_SHADE | G_SHADING_SMOOTH),
    gsSPTexture(0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON),
    gsDPPipeSync(),
    gsDPSetCombineLERP(PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0,
                       PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPEndDisplayList(),
};

// Returns 0 if the sprite is culled by distance or size.
s32 func_800E1C00(ImageStruct* sprite, f32 pos[3], f32 scale_x, f32 scale_y, f32 out_pos[3])
{
    f32 dist;
    s8 _sfpad[8]; // Matching: pad local reserves stack space.
    f32 max_dist;
    f32 fade_start;
    f32 height;
    f32 size;
    max_dist = (f32) D_8012D470.unk24 * func_800E42C0();
    dist = func_800E3928(pos, out_pos);
    ml_vec3f_copy(out_pos, pos);
    if ((dist < 0.0f) || (max_dist < dist)) {
        return 0;
    }
    if ((D_8012D470.unk21 == 0) && (D_8012D470.unk24 == 0x4E20)) {
        size = (f32) sprite->unk4 * scale_x;
        height = (f32) sprite->unk6 * scale_y;
        if (size < height) {
            size = height;
        }
        if (((max_dist * 0.15f) < dist) && ((size / dist) < 0.1f)) {
            return 0;
        }
    }
    if ((D_8012D470.unk80 == NULL) && (D_8012D470.unk78 != NULL)) {
        D_8012D470.unk78(D_8012D470.unk7C);
    }

    if (D_8012D470.unk22 != 0) {
        fade_start = max_dist - 500.0f;
        if (fade_start < dist) {
            D_8012D470.unk1C = (s16) ((s32) (D_8012D470.unk1C *
                                       (s32) ((1.0f - ((dist - fade_start) / 500.0f)) * 256.0f)) /
                                256);
        }
    }
    return 1;
}

// Emits the GBI setup (colors, render mode) for a sprite draw.
void func_800E1DF4(GraphicsBuffers* draw, ImageStruct* sprite)
{
    Gfx *gfx = draw->gfx;
    gSPDisplayList(gfx++, OS_K0_TO_PHYSICAL(D_801231B0));

    if (!D_8012D470.unk1F) {
        gDPSetColorDither(gfx++, G_CD_DISABLE);
    }

    gDPSetPrimColor(gfx++, 0, 0, D_8012D470.unk10[0], D_8012D470.unk10[1], D_8012D470.unk10[2],
                    D_8012D470.unk1C);
    gDPSetEnvColor(gfx++, D_8012D470.unk4[0], D_8012D470.unk4[1], D_8012D470.unk4[2], 0xFF);

    if (D_8012D470.unk1E > 0 && D_8012D470.unk1E < 5) {
        gSPSetGeometryMode(gfx++, G_ZBUFFER);
        switch (D_8012D470.unk1E) {
            case 1:
                gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
                break;
            case 2:
                gDPSetRenderMode(gfx++, 0x504250, 0);
                break;
            case 3:
                gDPSetRenderMode(gfx++, Z_UPD | G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
                D_8012D470.unk20 = 0x80;
                break;
            case 4:
                gDPSetRenderMode(gfx++, Z_UPD | G_RM_ZB_CLD_SURF, G_RM_ZB_CLD_SURF2);
                break;
        }
    } else if (D_8012D470.unk1E == 5) {
        gDPSetRenderMode(gfx++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
    } else {
        gDPSetRenderMode(gfx++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    }
    if (D_8012D470.unk20) {
        gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
        gDPSetBlendColor(gfx++, 0, 0, 0, D_8012D470.unk20);
    }
    draw->gfx = gfx;
}

void func_800E204C(GraphicsBuffers* draw, ImageStruct* sprite)
{
    if ((sprite->unk4 != D_8012D470.unk0 && D_8012D470.unk0) ||
        (sprite->unk6 != D_8012D470.unk2 && D_8012D470.unk2) ||
        (f32) D_8012D470.unk2C != 1.0f ||
        (f32) D_8012D470.unk30 != 1.0f) {
        func_800F26B0(
            &D_8012D470.unk38,
            (f32) D_8012D470.unk2C * D_8012D470.unk0 / sprite->unk4,
            (f32) D_8012D470.unk30 * D_8012D470.unk2 / sprite->unk6,
            1.0f);

        guMtxF2L(&D_8012D470.unk38, draw->mtx);
        gSPMatrix(draw->gfx++, draw->mtx, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);

        draw->mtx++;
    }
}

void func_800E2180(GraphicsBuffers* draw, ImageStruct* sprite, s32 frame_idx)
{
    s16 *frame;
    Gfx *frame_dl;
    gSPSegment(draw->gfx++, 2, osVirtualToPhysical(func_800AF5D8(sprite)));
    gSPSegment(draw->gfx++, 1, osVirtualToPhysical(func_800AF5E4(sprite)));
    frame = func_800AF5FC(sprite, frame_idx);
    frame_dl = func_800AF5F0(sprite);
    frame_dl += frame[2];
    gSPDisplayList(draw->gfx++, osVirtualToPhysical(frame_dl));
}

void func_800E2260(GraphicsBuffers* draw, ImageStruct* sprite)
{
    if ((sprite->unk4 != D_8012D470.unk0 && D_8012D470.unk0) ||
        (sprite->unk6 != D_8012D470.unk2 && D_8012D470.unk2) ||
        D_8012D470.unk2C != 1.0f || D_8012D470.unk30 != 1.0f) {
        gSPPopMatrix(draw->gfx++, G_MTX_MODELVIEW);
    }
}

void func_800E22F0(GraphicsBuffers *arg0, ImageStruct *arg1)
{
    GraphicsBuffers* draw = arg0;

    if ((D_8012D470.unk1F == 0) || (D_8012D470.unk20 != 0)) {
        gDPPipeSync(draw->gfx++);

        if (D_8012D470.unk1F == 0) {
            gDPSetColorDither(draw->gfx++, G_CD_MAGICSQ);
        }

        if (D_8012D470.unk20 != 0) {
            gDPSetAlphaCompare(draw->gfx++, G_AC_NONE);
        }
    }
    func_800E8078(&draw->gfx, &D_8012D470);
    func_800E23A4();
}

// Reset the render settings to their defaults.
void func_800E23A4(void)
{
    D_8012D470.unk0 = D_8012D470.unk2 = 0;
    D_8012D470.unk4[2] = 0;
    D_8012D470.unk4[1] = 0;
    D_8012D470.unk4[0] = 0;
    D_8012D470.unk1E = D_8012D470.unk21 = D_8012D470.unk20 =
        D_8012D470.unk22 = D_8012D470.unk23 = 0;
    D_8012D470.unk10[0] = D_8012D470.unk10[1] = D_8012D470.unk10[2] =
        D_8012D470.unk1C = D_8012D470.unk1F = 255;
    D_8012D470.unk78 = D_8012D470.unk7C = 0;
    D_8012D470.unk24 = 20000;
    D_8012D470.unk28 = 0.0f;
    D_8012D470.unk2C = D_8012D470.unk30 = 1.0f;
    D_8012D470.unk34 = -10.0f;
}

void func_800E2434(s32 arg0) {
    D_8012D470.unk20 = arg0;
}

void func_800E2440(s32 arg0, s32 arg1, s32 arg2)
{
    func_800F31DC(D_8012D470.unk4, arg0, arg1, arg2);
}

void func_800E2478(s32 arg0) {
    func_800E24F8(arg0, arg0, arg0);
}

void func_800E249C(s32 arg0) {
    D_8012D470.unk24 = arg0;
}

void func_800E24A8(f32 arg0) {
    D_8012D470.unk34 = arg0;
}

void func_800E24B4(s32 arg0)
{
    D_8012D470.unk1F = arg0;
}

void func_800E24C0(s32 arg0) {
    D_8012D470.unk22 = arg0;
}

void func_800E24CC(s32 arg0) {
    D_8012D470.unk23 = arg0;
}

void func_800E24D8(s32 arg0) {
    D_8012D470.unk21 = arg0;
}

void func_800E24E4(s32 arg0, Actor *arg1) {
    D_8012D470.unk78 = arg0;
    D_8012D470.unk7C = arg1;
}

void func_800E24F8(s32 arg0, s32 arg1, s32 arg2) {
    func_800F31DC(D_8012D470.unk10, arg0, arg1, arg2);
}

void func_800E2530(f32 arg0) {
    D_8012D470.unk28 = arg0;
}

void func_800E253C(f32 arg0) {
    D_8012D470.unk30 = arg0;
    D_8012D470.unk2C = (f32)D_8012D470.unk30;
}

void func_800E2554(f32 arg0, f32 arg1) {
    D_8012D470.unk2C = arg0;
    D_8012D470.unk30 = arg1;
}

void func_800E2568(s32 arg0, s32 arg1) {
    D_8012D470.unk0 = arg0;
    D_8012D470.unk2 = arg1;
}

void func_800E257C(s32 arg0) {
    D_8012D470.unk1C = arg0;
}

void func_800E2588(u32 arg0) {
    D_8012D470.unk1E = arg0;
}

// Begins a batch of 3D sprite draws.
void func_800E2594(u32 draw, void* sprite)
{
    func_800E1DF4(draw, sprite);
    gSPSegment(((GraphicsBuffers*)draw)->gfx++, 2, osVirtualToPhysical(func_800AF5D8(sprite)));
    gSPSegment(((GraphicsBuffers*)draw)->gfx++, 1, osVirtualToPhysical(func_800AF5E4(sprite)));
    D_8012D470.unk80 = sprite;
}

void func_800E2630(GraphicsBuffers* draw, s32 frame_idx, s32 alpha)
{
    s16 *frame;
    Gfx *frame_dl;
    if (alpha != D_8012D470.unk1C) {
        D_8012D470.unk1C = alpha;
        gDPSetPrimColor(draw->gfx++, 0, 0, D_8012D470.unk10[0], D_8012D470.unk10[1],
                        D_8012D470.unk10[2], D_8012D470.unk1C);
    }
    func_800E204C(draw, D_8012D470.unk80);
    frame = func_800AF5FC(D_8012D470.unk80, frame_idx);
    frame_dl = func_800AF5F0(D_8012D470.unk80);
    frame_dl += frame[2];
    gSPDisplayList(draw->gfx++, osVirtualToPhysical(frame_dl));
    func_800E2260(draw, D_8012D470.unk80);
}

// Matching: the redundant (f32) casts on D_8012D470.unk28 are needed for the match.
s32 func_800E2720(GraphicsBuffers* draw, s32 frame_idx, s32 flip, f32 pos[3], f32 scale[3], s32 alpha)
{
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    f32 view_pos[3];
    if (scale) {
        scale_x = scale[0];
        scale_y = scale[1];
        scale_z = scale[2];
    } else {
        scale_x = scale_y = scale_z = 1.0f;
    }
    if (!func_800E1C00(D_8012D470.unk80, pos, scale_x, scale_y, view_pos))
        return 0;
    mlMtxSet(func_800E401C());
    if (((f32) D_8012D470.unk28) != 0.0f)
        mlMtxRotRoll(((f32) D_8012D470.unk28));
    func_800191F8(view_pos[0], view_pos[1], view_pos[2]);
    if (scale || flip)
        mlMtxScale_xyz(flip ? -scale_x : scale_x, scale_y, scale_z);
    mlMtxApply(draw->mtx);
    gSPMatrix(draw->gfx++, draw->mtx, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_PUSH);
    draw->mtx++;
    func_800E2630(draw, frame_idx, alpha);
    gSPPopMatrix(draw->gfx++, G_MTX_MODELVIEW);
    return 1;
}

s32 func_800E28A4(GraphicsBuffers* draw, s32 frame_idx, s32 flip, f32 pos[3], f32 rot[3], f32 scale[3], s32 alpha)
{
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    f32 view_pos[3];
    if (scale) {
        scale_x = scale[0];
        scale_y = scale[1];
        scale_z = scale[2];
    } else {
        scale_x = scale_y = scale_z = 1.0f;
    }
    if (!func_800E1C00(D_8012D470.unk80, pos, scale_x, scale_y, view_pos))
        return 0;
    func_80019CD4();
    func_800191F8(view_pos[0], view_pos[1], view_pos[2]);
    if (rot)
        mlMtxRotatePYR(rot[0], rot[1], rot[2]);
    if (scale || flip)
        mlMtxScale_xyz(flip ? -scale_x : scale_x, scale_y, scale_z);
    mlMtxApply(draw->mtx);
    gSPMatrix(draw->gfx++, draw->mtx, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_PUSH);
    draw->mtx++;
    func_800E2630(draw, frame_idx, alpha);
    gSPPopMatrix(draw->gfx++, G_MTX_MODELVIEW);
    return 1;
}

// Ends the batch of 3D sprite draws.
void func_800E2A14(s32 arg0) {
    func_800E22F0(arg0, D_8012D470.unk80);
    D_8012D470.unk80 = 0;
}

void func_800E2A3C(GraphicsBuffers* draw, ImageStruct* sprite, s32 frame_idx)
{
    func_800E1DF4(draw, sprite);
    func_800E204C(draw, sprite);
    func_800E2180(draw, sprite, frame_idx);
    func_800E2260(draw, sprite);
    func_800E22F0(draw, sprite);
}

// Matching: the redundant (f32) casts on D_8012D470.unk28 are needed for the match.
void func_800E2AA4(GraphicsBuffers* draw, ImageStruct* sprite, s32 frame_idx, s32 flip, f32 pos[3], f32 scale[3])
{
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    f32 view_pos[3];
    if (scale) {
        scale_x = scale[0];
        scale_y = scale[1];
        scale_z = scale[2];
    } else {
        scale_x = scale_y = scale_z = 1.0f;
    }
    if (!func_800E1C00(sprite, pos, scale_x, scale_y, view_pos)) {
        func_800E23A4();
        return;
    }
    func_800E1DF4(draw, sprite);
    mlMtxSet(func_800E401C());
    if (((f32) D_8012D470.unk28) != 0.0f)
        mlMtxRotRoll(((f32) D_8012D470.unk28));
    func_800191F8(view_pos[0], view_pos[1], view_pos[2]);
    if (scale || flip)
        mlMtxScale_xyz(flip ? -scale_x : scale_x, scale_y, scale_z);
    mlMtxApply(draw->mtx);
    gSPMatrix(draw->gfx++, draw->mtx, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_PUSH);
    draw->mtx++;
    func_800E204C(draw, sprite);
    func_800E2180(draw, sprite, frame_idx);
    func_800E2260(draw, sprite);
    gSPPopMatrix(draw->gfx++, G_MTX_MODELVIEW);
    func_800E22F0(draw, sprite);
}

void func_800E2C54(GraphicsBuffers* draw, ImageStruct* sprite, s32 frame_idx, s32 flip, f32 pos[3], f32 rot[3], f32 scale[3])
{
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    f32 view_pos[3];
    if (scale) {
        scale_x = scale[0];
        scale_y = scale[1];
        scale_z = scale[2];
    } else {
        scale_x = scale_y = scale_z = 1.0f;
    }
    if (!func_800E1C00(sprite, pos, scale_x, scale_y, view_pos)) {
        func_800E23A4();
        return;
    }
    func_800E1DF4(draw, sprite);
    func_80019CD4();
    func_800191F8(view_pos[0], view_pos[1], view_pos[2]);
    if (rot)
        mlMtxRotatePYR(rot[0], rot[1], rot[2]);
    if (scale || flip)
        mlMtxScale_xyz(flip ? -scale_x : scale_x, scale_y, scale_z);
    mlMtxApply(draw->mtx);
    gSPMatrix(draw->gfx++, draw->mtx, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_PUSH);
    draw->mtx++;
    func_800E204C(draw, sprite);
    func_800E2180(draw, sprite, frame_idx);
    func_800E2260(draw, sprite);
    gSPPopMatrix(draw->gfx++, G_MTX_MODELVIEW);
    func_800E22F0(draw, sprite);
}

// Scale x, aspect-corrected when enabled.
f32 func_800E2DF0(void)
{
    f32 scale_x;
    scale_x = D_8012D470.unk2C;
    if (D_8012D470.unk23 != 0) {
        {
            scale_x *= 1.3333334f / func_800A8AF0(func_800A89F8());
        }
    }
    return scale_x;
}

// Draws a 2D screen sprite.
void func_800E2E48(GraphicsBuffers* draw, ImageStruct* sprite, s32 frame_idx, s32* pos)
{
    f32 screen_pos[3];
    f32 scaled_w, scaled_h;
    s32 width, height;
    f32 scale_x;
    func_800E42F0(draw, 0);
    func_800E1DF4(draw, sprite);
    width = D_8012D470.unk0 ? D_8012D470.unk0 : sprite->unk8 * 4;
    height = D_8012D470.unk2 ? D_8012D470.unk2 : sprite->unkA * 4;
    scale_x = func_800E2DF0();
    scaled_w = (f32) scale_x * width / sprite->unk8;
    scaled_h = (f32) D_8012D470.unk30 * height / sprite->unkA;
    ml_vec3f_assign_value(screen_pos, pos[0] - 0x260, 0x1C8 - pos[1],
    D_8012D470.unk34);
    func_80019CD4();
    func_800191F8(screen_pos[0], screen_pos[1], screen_pos[2]);
    if (D_8012D470.unk28 != 0.0f)
        mlMtxRotRoll(D_8012D470.unk28);
    if (width != sprite->unk4 || height != sprite->unk6 || scale_x != 1.0f ||
        D_8012D470.unk30 != 1.0f) {
        mlMtxScale_xyz((f32) scaled_w * sprite->unk8 / sprite->unk4,
        (f32) scaled_h * sprite->unkA / sprite->unk6, 1.0f);
    }
    mlMtxApply(draw->mtx);
    gSPMatrix(draw->gfx++, draw->mtx, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_PUSH);
    draw->mtx++;

    func_800E2180(draw, sprite, frame_idx);
    gSPPopMatrix(draw->gfx++, G_MTX_MODELVIEW);

    func_800E22F0(draw, sprite);
    func_800E4640(&draw->gfx);
}

void draw_2D_Image(GraphicsBuffers* arg0, ImageStruct* arg1, s32 arg2, s32* arg3)
{
    s32 pad;
    s32 coords[2];
    f32 temp_f0;
    s32 var_a0;
    s32 var_v1;
    s16* temp_v0;

    temp_v0 = func_800AF5FC(arg1, arg2);
    if ((temp_v0[0] == 0) && (temp_v0[1] == 0))
    {
        temp_f0 = func_800E2DF0();
        if (D_8012D470.unk0 != 0)
        {
            var_a0 = D_8012D470.unk0; //Width
        }
        else
        {
            var_a0 = arg1->unk8 * 4;
        }
        if (D_8012D470.unk2 != 0)
        {
            var_v1 = D_8012D470.unk2; //Height
        }
        else
        {
            var_v1 = arg1->unkA * 4;
        }
        coords[0] = (arg3[0] - ((temp_f0 * var_a0) / 2));
        coords[1] = (arg3[1] - ((D_8012D470.unk30 * var_v1) / 2));
    }
    else
    {
        coords[0] = arg3[0];
        coords[1] = arg3[1];
    }
    func_800E2E48(arg0, arg1, arg2, coords);
}

// Begins a batch of 2D sprite draws.
void func_800E3220(GraphicsBuffers* draw, ImageStruct* sprite)
{
    func_800E1DF4(draw, sprite);
    gSPSegment(draw->gfx++, 2, osVirtualToPhysical(func_800AF5D8(sprite)));
    gSPSegment(draw->gfx++, 1, osVirtualToPhysical(func_800AF5E4(sprite)));
    D_8012D470.unk84 = sprite;
    func_800E42F0(draw, 0);
}

void func_800E32CC(GraphicsBuffers* draw, s32 frame_idx, s32* pos, s32 alpha)
{
    s16 *frame;
    f32 screen_pos[3];
    f32 scaled_w, scaled_h;
    s32 width, height;
    Gfx *frame_dl;
    frame = func_800AF5FC(D_8012D470.unk84, frame_idx);
    if (alpha != D_8012D470.unk1C) {
        D_8012D470.unk1C = alpha;
        gDPSetPrimColor(draw->gfx++, 0, 0, D_8012D470.unk10[0], D_8012D470.unk10[1],
                        D_8012D470.unk10[2], D_8012D470.unk1C);
    }
    width = D_8012D470.unk0 ? D_8012D470.unk0 : D_8012D470.unk84->unk8 * 4;
    height = D_8012D470.unk2 ? D_8012D470.unk2 : D_8012D470.unk84->unkA * 4;
    scaled_w = (f32) D_8012D470.unk2C * width / D_8012D470.unk84->unk8;
    scaled_h = (f32) D_8012D470.unk30 * height / D_8012D470.unk84->unkA;
    ml_vec3f_assign_value(screen_pos, (pos[0] - 0x260) + frame[0] * scaled_w,
                  (0x1C8 - pos[1]) - frame[1] * scaled_h, -10.0f);
    func_80019CD4();
    func_800191F8(screen_pos[0], screen_pos[1], screen_pos[2]);
    if (D_8012D470.unk28 != 0.0f)
        mlMtxRotRoll(D_8012D470.unk28);
    if (width != D_8012D470.unk84->unk4 ||
        height != D_8012D470.unk84->unk6 ||
        (f32) D_8012D470.unk2C != 1.0f ||
        (f32) D_8012D470.unk30 != 1.0f) {
        mlMtxScale_xyz((f32) scaled_w * D_8012D470.unk84->unk8 / D_8012D470.unk84->unk4,
                       (f32) scaled_h * D_8012D470.unk84->unkA / D_8012D470.unk84->unk6,
                       1.0f);
    }
    mlMtxApply(draw->mtx);
    gSPMatrix(draw->gfx++, draw->mtx, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_PUSH);
    draw->mtx++;
    frame_dl = func_800AF5F0(D_8012D470.unk84);
    frame_dl += frame[2];
    gSPDisplayList(draw->gfx++, osVirtualToPhysical(frame_dl));
    gSPPopMatrix(draw->gfx++, G_MTX_MODELVIEW);
}

void func_800E35E0(GraphicsBuffers* draw, s32 frame_idx, s32* pos, s32 alpha)
{
    s32 width;
    s32 top_left[3];
    s32 height;
    width = D_8012D470.unk0 ? D_8012D470.unk0 : D_8012D470.unk84->unk8 * 4;
    height = D_8012D470.unk2 ? D_8012D470.unk2 : D_8012D470.unk84->unkA * 4;
    top_left[0] = pos[0] - width / 2;
    top_left[1] = pos[1] - height / 2;
    func_800E32CC(draw, frame_idx, top_left, alpha);
}

// Ends the batch of 2D sprite draws.
void func_800E368C(s32 arg0) {
    func_800E22F0(arg0, D_8012D470.unk84);
    D_8012D470.unk84 = 0;
    func_800E4640(arg0);
}
