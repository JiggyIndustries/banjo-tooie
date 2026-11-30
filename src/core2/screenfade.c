#include "core2/screenfade.h"

Gfx D_8011A6E0[10] = {{{0xE7000000, 0}}, {{0xD9C0FFFA, 0}}, {{0xD7000000, 0}}, {{0xE3000A01, 0}}, {{0xE3000800,
    0}}, {{0xE2001E01, 0}}, {{0xFCFFFFFF, 0xFFFFFFFF}}, {{0xE200001C, 0xF5504340}},
    {{0xDF000000, 0}}, {{0, 0}}};

void func_800B9990(Gfx **gfx) {
    gSPDisplayList((*gfx)++, OS_K0_TO_PHYSICAL(D_8011A6E0));
    func_800D2CC4();
}

// Fills the current scissor rectangle with color at alpha.
void func_800B99CC(GraphicsBuffers *gfx, s32 alpha, s32 *color) {
    s32 scissor[4];

    func_800E7FCC(scissor);
    func_800B9A24((Gfx **)gfx, alpha, color, scissor[0], scissor[1], scissor[2], scissor[3]);
}

void func_800B9A24(Gfx **gfx, s32 alpha, s32 *color, s32 x, s32 y, s32 width, s32 height) {
    gSPDisplayList((*gfx)++, OS_K0_TO_PHYSICAL(D_8011A6E0));
    gDPSetFogColor((*gfx)++, color[0], color[1], color[2], alpha);
    gSPTextureRectangle((*gfx)++, x * 4, y * 4, (x + width) * 4, (y + height) * 4, G_TX_RENDERTILE, 0, 0, 0x100, 0x100);
    func_800D2CC4();
}
