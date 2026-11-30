#include "core2/frame/framesetup.h"

extern s16 gColorImageWidth;
extern s16 gColorImageHeight;

typedef struct {
    s16 x;
    s16 y;
    s16 width;
    s16 height;
} ScissorRect;

typedef struct {
    // Scissor of the frame as a whole.
    ScissorRect frame_scissor;
    // Current active scissor.
    ScissorRect active_scissor;
} ScissorState;


u16 *colorImage_getTarget(void);



Gfx D_80123340[27] = {{{0xDB060000, 0}}, {{0xD9C0F9FA, 0}}, {{0xDB040004, 1}}, {{0xDB04000C, 1}}, {{0xDB040014,
    0xFFFF}}, {{0xDB04001C, 0xFFFF}}, {{0xE7000000, 0}}, {{0xE2001E01, 0}}, {{0xE3001801,
    0}}, {{0xE3001402, 0xC00}}, {{0xE3000D01, 0}}, {{0xE3001201, 0x2000}}, {{0xE3000F00,
    0}}, {{0xE3001001, 0}}, {{0xE3000C00, 0x80000}}, {{0xDF000000, 0}}, {{0xD9C0F9FA,
    0}}, {{0xD9FFFFFF, 0x200005}}, {{0xD7000000, 0}}, {{0xE7000000, 0}}, {{0xE3000A01,
    0}}, {{0xE3000800, 0}}, {{0xFCFFFFFF, 0xFFFE793C}}, {{0xE2001E01, 0}}, {{0xE3001801,
    0xC0}}, {{0xE200001C, 0x507858}}, {{0xDF000000, 0}}};
// backface_culling_dl
Gfx D_80123418[2] = {{{0xD9FFFFFF, 0x400}}, {{0xDF000000, 0}}};
// frontface_culling_dl
Gfx D_80123428[19] = {{{0xD9FFFFFF, 0x200}}, {{0xDF000000, 0}}, {{0, 0}}, {{0xE7000000, 0}}, {{0xD9C0FFFA,
    0}}, {{0xD9FFFFFF, 0x200004}}, {{0xD7000002, 0xFFFFFFFF}}, {{0xE200001C, 0xF0A4000}},
    {{0xE3000A01, 0}}, {{0xFC157E2A, 0xFFFFF3F9}}, {{0xE3001201, 0}}, {{0xE3000C00,
    0}}, {{0xFA000000, 0x78}}, {{0xDF000000, 0}}, {{0xE7000000, 0}}, {{0xE3001201,
    0x2000}}, {{0xE3000C00, 0x80000}}, {{0xDF000000, 0}}, {{0, 0}}};

GlRecord D_8012D5B0;
u8 D_8012D5C8[0x8];
ScissorState D_8012D5D0;
u32 D_8012D5E0;
void func_800E7A90(Gfx** gfx, s32 x, s32 y, s32 width, s32 height) {
    if ((x != D_8012D5D0.active_scissor.x) || (y != D_8012D5D0.active_scissor.y) || (width != D_8012D5D0.active_scissor.width) || (height != D_8012D5D0.active_scissor.height)) {
        gDPSetScissor((*gfx)++, G_SC_NON_INTERLACE, x, y, x + width, y + height);
        D_8012D5D0.active_scissor.x = x;
        D_8012D5D0.active_scissor.y = y;
        D_8012D5D0.active_scissor.width = width;
        D_8012D5D0.active_scissor.height = height;
    }
}

void func_800E7B88(Gfx** gfx) {
    gSPDisplayList((*gfx)++, OS_K0_TO_PHYSICAL(D_80123340));
    func_800E7FF8(gfx, G_CULL_BACK);
}

void func_800E7BC8(Gfx** gfx) {
    void* depth_buffer = depthbuffer_getDataPtr();
    if (depth_buffer != NULL && getGameMode() != 4) {
        gDPSetDepthImage((*gfx)++, OS_K0_TO_PHYSICAL(depth_buffer));
    }
}

// Clears the depth buffer over the whole target, except while paused with the world not drawn.
// func_800E7C28
void depthbuffer_clear(Gfx** gfx) {
    void* depth_buffer = depthbuffer_getDataPtr();
    if (depth_buffer != NULL && (getGameMode() != 4 || gsworld_getEnableDraw() != 0)) {
        gDPSetColorImage((*gfx)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, gColorImageWidth, OS_K0_TO_PHYSICAL(depth_buffer));
        func_800E7A90(gfx, 0, 0, gColorImageWidth, gColorImageHeight);
        func_800BC5B0(gfx, 0, 0, gColorImageWidth, gColorImageHeight);
    }
}

// func_800E7CF4
void gfx_setColorImageToTarget(Gfx** gfx) {
    gDPSetColorImage((*gfx)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, gColorImageWidth, OS_K0_TO_PHYSICAL(colorImage_getTarget()));
}

void func_800E7D4C(Gfx** gfx) {
    func_800E7A90(gfx, 0, 0, gColorImageWidth, gColorImageHeight);
    func_800BC580(gfx, 0, 0, gColorImageWidth, gColorImageHeight);
}

// apply_frame_scissor_impl
void func_800E7DAC(Gfx** gfx) {
    func_800E7A90(gfx, D_8012D5D0.frame_scissor.x, D_8012D5D0.frame_scissor.y, D_8012D5D0.frame_scissor.width, D_8012D5D0.frame_scissor.height);
}

// func_800E7DE4
void depthbuffer_clearRegion(Gfx** gfx, s32 x, s32 y, s32 w, s32 h) {
    void* depth_buffer = depthbuffer_getDataPtr();
    if (depth_buffer != NULL) {
        gDPSetColorImage((*gfx)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, gColorImageWidth, OS_K0_TO_PHYSICAL(depth_buffer));
        func_800BC5B0(gfx, x, y, w, h);
        gfx_setColorImageToTarget(gfx);
    }
}

void func_800E7E70(Gfx** gfx) {
    func_800E7B88(gfx);
    func_800E7BC8(gfx);
    depthbuffer_clear(gfx);
    gfx_setColorImageToTarget(gfx);
    func_800E7D4C(gfx);
    func_800E7DAC(gfx);
}

// apply_frame_scissor
void func_800E7EC0(Gfx** gfx) {
    gDPPipeSync((*gfx)++);
    func_800E7DAC(gfx);
}

// end_frame_displaylist
void func_800E7EF4(Gfx** gfx) {
    gDPFullSync((*gfx)++);
    gSPEndDisplayList((*gfx)++);
    colorImage_resetTarget();
}

void func_800E7F40(Gfx** gfx) {
    thread5_finishDList(gfx);
}

// reset_scissor
void func_800E7F60(void) {
    // Seems like a chained assignment for x and y from the codegen, but doesn't work as one.
    D_8012D5D0.active_scissor.width = D_8012D5D0.active_scissor.height = 0;
    D_8012D5D0.active_scissor.y = D_8012D5D0.active_scissor.height;
    D_8012D5D0.active_scissor.x = D_8012D5D0.active_scissor.height;
    func_800E7FB0(0, 0, gColorImageWidth, gColorImageHeight);
}

// set_frame_scissor
void func_800E7FB0(s32 x, s32 y, s32 width, s32 height) {
    D_8012D5D0.frame_scissor.x = x;
    D_8012D5D0.frame_scissor.y = y;
    D_8012D5D0.frame_scissor.width = width;
    D_8012D5D0.frame_scissor.height = height;
}

// get_active_scissor
void func_800E7FCC(s32* arg0) {
    arg0[0] = D_8012D5D0.active_scissor.x;
    arg0[1] = D_8012D5D0.active_scissor.y;
    arg0[2] = D_8012D5D0.active_scissor.width;
    arg0[3] = D_8012D5D0.active_scissor.height;
}

// set_face_culling_mode
void func_800E7FF8(Gfx** gfx, u32 geometry_mode) {
    D_8012D5E0 = geometry_mode;
    gSPSetGeometryMode((*gfx)++, geometry_mode);
    gSPSegment((*gfx)++, RSP_SEGMENT_FACE_CULLING, osVirtualToPhysical(geometry_mode == G_CULL_BACK ? D_80123418 : D_80123428));
}

// restore_face_culling_mode
void func_800E8078(Gfx** gfx) {
    gSPDisplayList((*gfx)++, RSP_SEGMENT_FACE_CULLING << 24);
}
