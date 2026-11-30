#include "core2/gc/dialog.h"
#include "gc/zoombox.h"

extern u8 D_8012762C;

// D_801288B0
DialogExec g_Dialog;
u8 D_80128AE4[0x4];
u8 D_80128AE8[0x8];
PauseState *D_80128AF0;
s32 D_80128AF4;
u8 D_80128AF8[0x8];
s32 D_80128B00;

// D_8011A7C0
s8 Y_POSITION_MODIFIERS[16] = {1, 30, 20, 15, 11, 8, 6, 4, 3, 2, -1, -1, 0, 0, 0, 0};
// Set while not paused, so the first paused frame saves the frame.
// D_8011A7D0
s32 sPauseNeedsCapture = TRUE;
static u32 D_8011A7D0_rest[3] = {0, 0, 0};

// Returns TRUE when the marker is the stored caller.
s32 func_800C0090(Unk80132ED0* marker, s32 arg1) {
    return (arg1 == -1) ? 0 : arg1 == marker->unk12_1;
}

void func_800C00BC(void)
{
    _gcdialogDll_entrypoint_0(&g_Dialog);
}

// Closes the dialog and releases the music duck.
void func_800C00E0(void) {
    if (gcdialog_hasCurrentTextId()) {
        func_800FECB8(0);
    }
    func_800C0658();
    _gcdialogexec_entrypoint_7(&g_Dialog);
    g_Dialog.state = 0;
    g_Dialog.unk180 = 0;
}

// func_800C0130
void gcdialog_draw(GraphicsBuffers* gfx) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (g_Dialog.box[i] != NULL) {
            _gczoombox_entrypoint_2(g_Dialog.box[i], gfx);
        }
    }
    if (g_Dialog.unk12C != NULL) {
        _gczoombox_entrypoint_2(g_Dialog.unk12C, gfx);
    }
}

void func_800C01A8(s16 arg0, s32 arg1) {
    _gcdialogcamera_entrypoint_10(&g_Dialog, arg0, arg1);
}

// Matching: the line breaks in this function are needed for the match.
void func_800C01D8(s32 arg0, s32 arg1) { _gcdialogexec_entrypoint_5(&g_Dialog, arg0, arg1); }

Unk80132ED0* func_800C0208(void) {
    if (g_Dialog.caller == NULL) {
        return NULL;
    }
    if (func_800C0090(g_Dialog.caller, g_Dialog.caller_id)) {
        return g_Dialog.caller;
    }
    return NULL;
}

s16 func_800C0258(void) {
    return g_Dialog.command[g_Dialog.selected] + 0xC;
}

void func_800C0284(void) {
    s32 i;

    if (g_Dialog.state != 0) {
        _gcdialogexec_entrypoint_10(&g_Dialog);
    }
    for (i = 0; i < 2; i++) {
        if (g_Dialog.box[i] != NULL) {
            _gczoombox_entrypoint_4(g_Dialog.box[i]);
        }
    }
    if (g_Dialog.unk12C != NULL) {
        _gczoombox_entrypoint_4(g_Dialog.unk12C);
    }
}

// func_800C0308
void updateDialogYPositions(void) {
    s32 delta;

    if (g_Dialog.zoomboxYPositionIndexDecremented) {
        g_Dialog.yPositionModifierIndex++;
        delta = Y_POSITION_MODIFIERS[g_Dialog.yPositionModifierIndex];
        if (g_Dialog.box[0] != NULL) {
            g_Dialog.zoomboxYPosition[0] -= delta;
            _gczoombox_entrypoint_38(g_Dialog.box[0], g_Dialog.zoomboxYPosition[0]);
        }
        if (g_Dialog.box[1] != NULL) {
            g_Dialog.zoomboxYPosition[1] += delta;
            _gczoombox_entrypoint_38(g_Dialog.box[1], g_Dialog.zoomboxYPosition[1]);
        }
        if (g_Dialog.yPositionModifierIndex == 12) {
            g_Dialog.queueZoomboxYPositionModify = FALSE;
        }
    } else {
        g_Dialog.yPositionModifierIndex--;
        delta = Y_POSITION_MODIFIERS[g_Dialog.yPositionModifierIndex];
        if (g_Dialog.box[0] != NULL) {
            g_Dialog.zoomboxYPosition[0] += delta;
            _gczoombox_entrypoint_38(g_Dialog.box[0], g_Dialog.zoomboxYPosition[0]);
        }
        if (g_Dialog.box[1] != NULL) {
            g_Dialog.zoomboxYPosition[1] -= delta;
            _gczoombox_entrypoint_38(g_Dialog.box[1], g_Dialog.zoomboxYPosition[1]);
        }
        if (g_Dialog.yPositionModifierIndex == 0) {
            g_Dialog.queueZoomboxYPositionModify = FALSE;
        }
    }
}

void func_800C0438(void) {
    if (g_Dialog.queueZoomboxYPositionModify) {
        updateDialogYPositions();
    }
    if (func_800A819C()) {
        if (g_Dialog.queueZoomboxYPositionModify) {
            return;
        }
        if (!gcdialog_hasCurrentTextId() && g_Dialog.queue_count > 0) {
            _gcdialogexec_entrypoint_1(&g_Dialog);
        } else {
            func_800C0284();
        }
    }
}

s32 func_800C04C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, void (*arg4)(s32, s32, s32)) {
    s32 ret;

    if (g_Dialog.unk180) {
        ret = _gcdialogexec_entrypoint_3(&g_Dialog, arg0, arg1, arg2, arg3, (DialogValueCallback) arg4);
    } else {
        ret = 0;
    }
    return ret;
}

// func_800C0534
u32 gcdialog_showDialogConditional(u32 arg0, u32 arg1, f32* arg2, Unk80132ED0* arg3, DialogCallback arg4, DialogCallback arg5, DialogValueCallback arg6, s32 arg7) {
    u32 ret;

    if (g_Dialog.unk180) {
        ret = _gcdialogexec_entrypoint_0(&g_Dialog, arg0, arg1, arg2, arg3, arg4, arg5, arg6, (s16)arg7);
    } else {
        ret = 0;
    }
    return ret;
}

// func_800C05B8
s32 gcdialog_showDialog(s32 arg0, s32 arg1, f32* arg2, Unk80132ED0* arg3, DialogCallback arg4, DialogCallback arg5, s32 arg6) {
    s32 ret;

    if (g_Dialog.unk180) {
        ret = _gcdialogexec_entrypoint_0(&g_Dialog, arg0, arg1, arg2, arg3, arg4, arg5, 0, (s16)arg6);
    } else {
        ret = 0;
    }
    return ret;
}

// func_800C0638
s32 gcdialog_hasCurrentTextId(void) {
    return (g_Dialog.text_id + 1) != 0;
}

// func_800C064C
s32 gcdialog_getCurrentTextId(void) {
    return g_Dialog.text_id;
}

// Closes the dialog boxes?
void func_800C0658(void)
{
    _gcdialogexec_entrypoint_2(&g_Dialog);
}

// Closes the dialog if it shows this text.
s32 func_800C067C(s32 textId) {
    if (gcdialog_getCurrentTextId() != textId) {
        return FALSE;
    }
    _gcdialogexec_entrypoint_6(&g_Dialog, 6);
    return TRUE;
}

// func_800C06C4
void gcdialog_incrementYPositionModifier(void) {
    if (!gcdialog_hasCurrentTextId()) {
        return;
    }
    g_Dialog.queueZoomboxYPositionModify = TRUE;
    g_Dialog.zoomboxYPositionIndexDecremented = FALSE;
    g_Dialog.yPositionModifierIndex++;
}

// func_800C0710
void gcdialog_decrementYPositionModifier(void) {
    if (!gcdialog_hasCurrentTextId()) {
        return;
    }
    g_Dialog.queueZoomboxYPositionModify = TRUE;
    g_Dialog.zoomboxYPositionIndexDecremented = TRUE;
    g_Dialog.yPositionModifierIndex--;
}

// func_800C075C
void gcdialog_defrag(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (g_Dialog.box[i] != NULL) {
            g_Dialog.box[i] = func_800C7150(g_Dialog.box[i]);
        }
        if (g_Dialog.unk12C != NULL) {
            g_Dialog.unk12C = func_800C7150(g_Dialog.unk12C);
        }
        if (g_Dialog.lines[i] != NULL) {
            g_Dialog.lines[i] = defrag(g_Dialog.lines[i]);
        }
    }
}

s32 func_800C07F4(void) {
    return g_Dialog.unk15E_2;
}

void func_800C0808(void)
{
    _gcdialogexec_entrypoint_8(&g_Dialog);
}

void func_800C082C(s32 arg0) {
    g_Dialog.unk15E_3 = arg0;
}

void func_800C0850(void) {
    g_Dialog.box_flags[0].available = 0;
    g_Dialog.box_flags[1].available = 0;
    _gcdialogexec_entrypoint_6(&g_Dialog, 6);
}

void func_800C0890(s32 arg0, s32 arg1) {
    _gcdialogexec_entrypoint_9(&g_Dialog, arg0, arg1);
}

void func_800C08C0(void) {
    if (D_80128AF0 != NULL) {
        D_80128AF0 = defrag(D_80128AF0);
    }
}

void func_800C08F8(void) {
    D_80128AF0 = _gcnewpause_entrypoint_0(D_80128AF4);
}

void func_800C0920(void) {
    _gcnewpause_entrypoint_1(D_80128AF0);
    D_80128AF0 = NULL;
}

s32 func_800C0948(void) {
    s32 ret;

    if (D_80128AF0 != NULL) {
        ret = _gcnewpause_entrypoint_2(D_80128AF0);
    } else {
        ret = 0;
    }
    return ret;
}

// While paused, draws the frame saved in the depth buffer and the pause menu over it.
// func_800C0984
void pauseMenu_draw(GraphicsBuffers* gfx) {
    if (getGameMode() != 4) {
        if (!sPauseNeedsCapture) {
            pauseMenu_resumeWorldDraw(gfx);
        }
        sPauseNeedsCapture = TRUE;
        return;
    }
    if (game_is_frozen()) {
        return;
    }
    if (sPauseNeedsCapture) {
        func_800D58CC();
        pauseMenu_captureFrame(gfx);
        sPauseNeedsCapture = FALSE;
    } else {
        pauseMenu_restoreFrame(gfx);
    }
    if (D_80128AF0 != NULL) {
        _gcnewpause_entrypoint_3(gfx, D_80128AF0);
    }
}

void func_800C0A2C(void) {
}

s32 func_800C0A34(void) {
    s32 var_s1;
    s32 var_s0;
    s32 count;
    s32 i;
    s32 player;

    var_s1 = D_8012762C != LEVEL_0_NONE;
    if (var_s1) {
        var_s1 = func_800C95D4() != 0;
        if (var_s1) {
            var_s1 = func_800C9510() == 0;
            if (var_s1) {
                var_s1 = gcdialog_hasCurrentTextId() == 0;
            }
        }
    }
    var_s0 = var_s1;
    if (!game_isMultiplayer()) {
        player = character_getActiveIndex();
        var_s1 = func_800F6438(player) != 0;
        if (var_s1) {
            var_s1 = func_800DB9B0() == 0;
        }
        var_s0 &= var_s1;
        if (var_s0 && func_800F6774(player) && func_80015FA0(0) == 1) {
            D_80128AF4 = 0;
            return TRUE;
        }
    } else if (var_s1) {
        count = _gcstatusDll_entrypoint_11();
        var_s1 = flag_getValue(FLAG2_6B6_TOWER_OF_TRAGEDY_QUIZ_ACTIVE) != 0;
        if (var_s1) {
            var_s1 = flag_getValue(FLAG2_6E3_UNKNOWN) == 0;
        }
        for (i = 0; i < count; i++) {
            if (func_80015FA0(i) == 1 && (var_s1 || (func_800F6438(i) && func_800F6774(i)))) {
                D_80128AF4 = i;
                return TRUE;
            }
        }
    }
    return FALSE;
}

s32 func_800C0BB4(void)
{
    return D_80128AF4;
}

// Probably a file split here based on bk decomp and bss (D_80128AF4)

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
