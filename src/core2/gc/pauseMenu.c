#include "core2/gc/pauseMenu.h"
#include "gc/zoombox.h"

extern u8 D_8012762C;

PauseState *D_80128AF0;
s32 D_80128AF4;
u8 D_80128AF8[0x8];

// Set while not paused, so the first paused frame saves the frame.
// D_8011A7D0
s32 sPauseNeedsCapture = TRUE;
static u32 D_8011A7D0_rest[3] = {0, 0, 0};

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
            var_s1 = flag_getValue(FLAG2_6E3_TOWER_OF_TRAGEDY_QUIZ_LOCATION_VIEW_ACTIVE) == 0;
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
