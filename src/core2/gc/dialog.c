#include "core2/gc/dialog.h"
#include "gc/zoombox.h"

// D_801288B0
DialogExec g_Dialog;
u8 D_80128AE4[0x4];
u8 D_80128AE8[0x8];

// D_8011A7C0
s8 Y_POSITION_MODIFIERS[16] = {1, 30, 20, 15, 11, 8, 6, 4, 3, 2, -1, -1, 0, 0, 0, 0};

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
