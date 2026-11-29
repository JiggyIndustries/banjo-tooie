#include "ch/bubble.h"

typedef struct {
    s16 pos[3];
    u16 flag;
    s16 tex[2];
    u32 color;
} BubbleVertex;

// Draws a refractive bubble at world_pos; returns 0 when it is culled.
s32 chbubble_entrypoint_0(GraphicsBuffers *ctx, f32 *world_pos, f32 *size, f32 scale,
                          f32 max_dist)
{
    u16 *framebuffer;
    f32 cam_pos[3];
    f32 translate[3];
    f32 screen[2];
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 tex_w;
    s32 tex_h;
    Gfx *gfx;
    BubbleVertex *verts;

    gfx = ctx->gfx;
    verts = (BubbleVertex *) ctx->vtx;
    viewport_getPosition_vec3f(cam_pos);
    // Cull when farther than max_dist.
    if (max_dist > 0.0f) {
        if (max_dist * max_dist < ml_vec3f_distance_sq(world_pos, cam_pos)) {
            return 0;
        }
    }
    // Move to the bubble position.
    ml_vec3f_copy(translate, world_pos);
    mlMtxSet(viewport_getMatrix());
    func_800191F8(translate[0], translate[1], translate[2]);
    mlMtxApply(ctx->mtx);
    gSPMatrix(gfx++, OS_K0_TO_PHYSICAL(ctx->mtx++), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_PUSH);
    width = (s32) (size[0] * 200.0f * scale);
    height = (s32) (size[1] * 200.0f * scale);
    func_800E4140(world_pos, screen);
    x = (s32) (screen[0] + size[0] * 25.0f);
    y = (s32) (screen[1] + size[1] * 25.0f);
    // Keep the framebuffer copy area on screen.
    if (x < 0) {
        x = 0;
    } else if (x > 272) {
        x = 272;
    }
    if (y < 0) {
        y = 0;
    } else if (y > 196) {
        y = 196;
    }
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTextureLOD(gfx++, G_TL_TILE);
    gDPSetCycleType(gfx++, G_CYC_2CYCLE);
    gDPSetCombineLERP(gfx++, TEXEL1, 0, SHADE, 0, TEXEL0, 0, SHADE, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
    gDPSetRenderMode(gfx++, G_RM_PASS, G_RM_ZB_XLU_SURF2);
    // Bubble texture asset 0x9CC.
    func_800AF614(&gfx, asset_load(ASSET_9CC_SPRITE_REFRACTIVE_BUBBLE_MASK), 0, 0, 0, 0, 0, &tex_w, &tex_h);
    // Copy 32x32 of the framebuffer behind the bubble.
    framebuffer = framebuffer_getCurrent();
    gDPSetTextureImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 304, OS_K0_TO_PHYSICAL((u8 *) framebuffer + ((y * 304) << 1) + ((x & 0xFFFC) << 1)));
    // Matching: the next tile commands set their two words in separate statements.
    {
        Gfx *_g = gfx++;
        _g->words.w0 = 0xF5101280;
        _g->words.w1 = 0x07080200;
    }
    gDPLoadSync(gfx++);
    {
        Gfx *_g = gfx++;
        _g->words.w0 = 0xF4000000;
        _g->words.w1 = 0x0708C07C;
    }
    gDPPipeSync(gfx++);
    {
        Gfx *_g = gfx++;
        _g->words.w0 = 0xF5101280;
        _g->words.w1 = 0x01080200;
    }
    gDPSetTileSize(gfx++, 1, (3 - x % 4) << 2, 0, ((3 - x % 4) + 31) << 2, 31 << 2);
    gSPVertex(gfx++, verts, 8, 0);
    gSP2Triangles(gfx++, 0, 1, 3, 0, 0, 3, 2, 0);
    // Bubble texture asset 0x9CB.
    func_800AF614(&gfx, asset_load(ASSET_9CB_SPRITE_REFRACTIVE_BUBBLE), 0, 0, 0, 2, 2, &tex_w, &tex_h);
    gDPPipeSync(gfx++);
    gDPSetCombineLERP(gfx++, TEXEL0, PRIMITIVE, TEXEL0, PRIMITIVE, TEXEL0, 0, SHADE, 0, COMBINED, 0, SHADE, 0, 0, 0, 0, COMBINED);
    gDPSetPrimColor(gfx++, 0, 0, 0x50, 0xF0, 0xFF, 0xFF);
    gSP2Triangles(gfx++, 7, 4, 5, 0, 6, 4, 7, 0);
    gDPPipeSync(gfx++);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    for (y = 0; y < 2; y++) {
        for (x = 0; x < 2; x++) {
            verts->pos[0] = (width >> 1) - x * width;
            verts->pos[1] = (height >> 1) - y * height;
            verts->pos[2] = 0;
            verts->tex[0] = (31 - x * 31) << 6;
            verts->tex[1] = (y * 31) << 6;
            verts->color = 0xB4F0FFA0;
            verts++;
        }
    }
    for (y = 0; y < 2; y++) {
        for (x = 0; x < 2; x++) {
            verts->pos[0] = (width >> 1) - x * width;
            verts->pos[1] = (height >> 1) - y * height;
            verts->pos[2] = 0;
            verts->tex[0] = ((x ^ 1) * (tex_w - 1)) << 6;
            verts->tex[1] = ((tex_h - 1) * y) << 6;
            verts->color = 0xFFFFFFFF;
            verts++;
        }
    }
    ctx->gfx = gfx;
    ctx->vtx = (Vtx *) verts;
    return 1;
}
