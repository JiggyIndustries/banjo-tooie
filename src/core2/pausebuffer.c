#include "core2/pausebuffer.h"
#include "gc/zoombox.h"

s32 D_80128B00;

Gfx D_8011A7E0[12] = {{{0xE7000000, 0}}, {{0xD9C0FFFA, 0}}, {{0xD9FFFFFF, 0x200004}}, {{0xD7000002, 0xFFFFFFFF}},
    {{0xE200001C, 0xF0A4000}}, {{0xE3000A01, 0}}, {{0xFC157E2A, 0xFFFFF3F9}}, {{0xE3001201, 0}},
    {{0xE3000C00, 0}}, {{0xFA000000, 0xFF}}, {{0xE3001801, 0xC0}}, {{0xDF000000, 0}}};
Gfx D_8011A840[6] = {{{0xE7000000, 0}}, {{0xE3001201, 0x2000}}, {{0xE3000C00, 0x80000}}, {{0xE3001801, 0}},
    {{0xDF000000, 0}}, {{0, 0}}};

#define ROUND_UP_DIVIDE(x, y) (((x) + (y) - 1) / (y))

// Copies a 304x228 RGBA16 framebuffer to another buffer via 32x32 texture tiles.
// func_800C0BC0
void framebuffer_copy(Gfx **gfx, void *destination, void *source)
{
    s32 row;
    s32 col;
    Gfx *cur_gfx = *gfx;

    gSPDisplayList(cur_gfx++, OS_K0_TO_PHYSICAL(D_8011A7E0));
    gDPSetColorImage(cur_gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, OS_K0_TO_PHYSICAL(destination));

    for (row = 0; row < ROUND_UP_DIVIDE(SCREEN_HEIGHT, 32); row++) {
        for (col = 0; col < ROUND_UP_DIVIDE(SCREEN_WIDTH, 32); col++) {
            gDPLoadTextureTile(
                cur_gfx++, osVirtualToPhysical(source), G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, SCREEN_HEIGHT,
                (col * 32), (row * 32), ((col + 1) * 32 - 1), ((row + 1) * 32 - 1), 0,
                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gSPScisTextureRectangle(
                cur_gfx++,
                (col * 32) * 4, (row * 32) * 4,
                ((col + 1) * 32) * 4, ((row + 1) * 32) * 4,
                0,
                (col * 32) << 5, (row * 32) << 5,
                1 << 10, 1 << 10);
        }
    }

    gSPDisplayList(cur_gfx++, OS_K0_TO_PHYSICAL(D_8011A840));
    gDPSetColorImage(cur_gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, OS_K0_TO_PHYSICAL(framebuffer_getCurrent()));

    *gfx = cur_gfx;
}

// Stops drawing the world and saves the frame buffer into the depth buffer.
// func_800C0F8C
void pauseMenu_captureFrame(GraphicsBuffers* gfx) {
    gsworld_setEnableDraw(0);
    D_80128B00 = 2;
    framebuffer_copy(&gfx->gfx, depthbuffer_getDataPtr(), (void*)framebuffer_getCurrent());
}

// func_800C0FD8
void pauseMenu_restoreFrame(GraphicsBuffers* gfx) {
    if (D_80128B00 == 0) {
        func_800D6E54(2);
        func_800FFD10(2);
    } else {
        D_80128B00--;
    }
    framebuffer_copy(&gfx->gfx, (void*)framebuffer_getCurrent(), depthbuffer_getDataPtr());
}

// func_800C1044
void pauseMenu_resumeWorldDraw(GraphicsBuffers* gfx) {
    gsworld_setEnableDraw(1);
}
