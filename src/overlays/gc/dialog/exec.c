#include "common.h"
#include "core1/1E2D890.h"
#include "core1/heap.h"
#include "core2/1E831D0.h"
#include "core2/1E99980.h"
#include "core2/1EC0300.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED68A0.h"
#include "gc/audiolist.h"
#include "gc/dialogcamera.h"
#include "gc/zoombox.h"
#include "gl/dbstring.h"
#include "gl/dialog.h"

#define DIALOG_UPDATE_CMD(i) (param_0->lines[param_0->selected] + i)

// A line of a dialog.
typedef struct {
    /* 0x0 */ s16 command;
    /* 0x2 */ s16 pad2;
    /* 0x4 */ u8 *text;
} DialogLine;

typedef struct {
    /* 0x0 */ u8 available : 2;
    /* 0x0 */ u8 busy : 2;
    /* 0x0 */ u8 unk0_0 : 4;
} DialogBoxFlags;

typedef s32 (*DialogCallback)(Unk80132ED0 *, s32, s32);

typedef struct {
    /* 0x00 */ s16 text_id;
    /* 0x02 */ u16 flags;
    /* 0x04 */ f32 position[3];
    /* 0x10 */ Unk80132ED0 *caller;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u8 pad16[2];
    /* 0x18 */ s32 caller_id;
    /* 0x1C */ DialogCallback end_callback;
    /* 0x20 */ DialogCallback event_callback;
    /* 0x24 */ DialogCallback value_callback;
    /* 0x28 */ s32 player;
} DialogQueueEntry;

// The dialog object: gc/dialogDll.h's DialogDll in full.
typedef struct {
    /* 0x000 */ u8 output[0x100];
    /* 0x100 */ u8 *asset;
    /* 0x104 */ DialogLine *lines[2];
    /* 0x10C */ u8 *text[2];
    /* 0x114 */ u8 count[2];
    /* 0x116 */ u8 index[2];
    /* 0x118 */ s16 command[2];
    /* 0x11C */ DialogBoxFlags box_flags[2];
    /* 0x11E */ u8 pad11E[2];
    /* 0x120 */ ZoomBox *box[2];
    /* 0x128 */ s16 unk128[2];
    /* 0x12C */ ZoomBox *unk12C;
    /* 0x130 */ u8 unk130[0x28];
    /* 0x158 */ s8 unk158;
    /* 0x159 */ u8 unk159;
    /* 0x15A */ u16 flags;
    /* 0x15C */ u32 state : 8;
    /* 0x15D */ u32 total : 8;
    /* 0x15E */ u16 selected : 1;
    /* 0x15E */ u16 opening : 1;
    /* 0x15E */ u16 unk15E_5 : 1;
    /* 0x15E */ u16 unk15E_4 : 1;
    /* 0x15E */ u16 unk15E_3 : 1;
    /* 0x15E */ u16 unk15E_2 : 1;
    /* 0x15E */ u16 value_count : 2;
    /* 0x15F */ u8 opened : 2;
    /* 0x15F */ u8 kept : 2;
    /* 0x15F */ u8 closed : 2;
    /* 0x15F */ u8 pending : 2;
    /* 0x160 */ s8 confirmed;
    /* 0x161 */ u8 queue_count : 4;
    /* 0x161 */ u8 queue_first : 4;
    /* 0x162 */ s16 text_id;
    /* 0x164 */ s16 last_text_id;
    /* 0x166 */ s8 unk166;
    /* 0x167 */ u8 unk167;
    /* 0x168 */ Unk80132ED0 *caller;
    /* 0x16C */ s32 caller_id;
    /* 0x170 */ DialogCallback end_callback;
    /* 0x174 */ DialogCallback event_callback;
    /* 0x178 */ DialogCallback value_callback;
    /* 0x17C */ s32 player;
    /* 0x180 */ u8 unk180;
    /* 0x181 */ u8 pad181[3];
    /* 0x184 */ DialogQueueEntry queue[4];
} DialogExec;

extern void _gldialog_entrypoint_5(s32);
extern u8 *_gldialog_entrypoint_4(s32);
extern void func_800C01D8(s32, s32);
extern void _subaddiedialog_entrypoint_12_raw(Unk80132ED0 *, s32, s32);
extern s32 _subaddiedialog_entrypoint_14(Unk80132ED0 *, s32, s32);
extern s32 _subaddiedialog_entrypoint_15(Unk80132ED0 *, s32, s32);
extern void _gczoombox_entrypoint_24(ZoomBox *, s32);
extern void _gczoombox_entrypoint_25(ZoomBox *, s32);
extern void _gczoombox_entrypoint_35(ZoomBox *, Unk80132ED0 *, s16, s32);
extern void func_800C0890(s32, s32);
extern void _gczoombox_entrypoint_26(ZoomBox *, s32, f32, f32, s32);
extern void _gczoombox_entrypoint_20(ZoomBox *, f32, s32, s32, f32, s32, s32);
extern s32 _gczoombox_entrypoint_39(ZoomBox *);
extern s32 _gczoombox_entrypoint_37(ZoomBox *, s16);

// TU-NOTE: this overlay's .data is defined here in C; the values are taken from the ROM.
f32 D_80802EA0_gcdialogexec[4] = {0.54f, 0.6f, 0.55f, 0.0f};

// Returns 1 if obj's id equals id; -1 never matches.
int func_80800000_gcdialogexec(Unk80132ED0 *obj, u32 id)
{
    s32 ret;
    if (id == -1) {
        ret = 0;
    } else {
        ret = (id == obj->unk12_1);
    }
    return ret;
}

void func_8080002C_gcdialogexec(DialogExec *dialog)
{
    ZoomBox *extra_box;
    s32 i;

    for (i = 0; i < 2; i++) {
        _gczoombox_entrypoint_0(dialog->box[i]);
        dialog->box[i] = NULL;
    }
    extra_box = dialog->unk12C;
    if (extra_box != NULL) {
        _gczoombox_entrypoint_0(extra_box);
        dialog->unk12C = NULL;
    }
}

// Frees the line tables and releases the dialog asset.
short func_808000A0_gcdialogexec(DialogExec *dialog)
{
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < dialog->count[i]; j++) {
            dialog->lines[i][j].text = NULL;
        }
        dialog->count[i] = 0;
        heap_free(dialog->lines[i]);
        dialog->lines[i] = NULL;
    }
    if (dialog->text_id != -1) {
        _gldialog_entrypoint_5(dialog->text_id);
    }
    dialog->asset = NULL;
}

// Matching: K&R-style definition, needed for the match.
// Resets the dialog state after freeing its lines.
void func_80800164_gcdialogexec(dialog) DialogExec *dialog;
{
    func_808000A0_gcdialogexec(dialog);
    if (!dialog->box_flags[0].available && !dialog->box_flags[1].available) {
        func_8080002C_gcdialogexec(dialog);
    }
    dialog->text_id = -1;
    dialog->flags = dialog->total = 0;
    dialog->caller = NULL;
    dialog->unk167 = 0;
    dialog->end_callback = NULL;
    dialog->event_callback = NULL;
    dialog->value_callback = NULL;
}

// Ends the dialog: notifies the callback and the player, then resets.
void func_808001DC_gcdialogexec(DialogExec *dialog)
{
    dialog->last_text_id = dialog->text_id;
    if (dialog->end_callback) {
        if (dialog->caller == NULL) {
            dialog->end_callback(dialog->caller, dialog->text_id, dialog->confirmed);
        } else if (func_80800000_gcdialogexec(dialog->caller, dialog->caller_id)) {
            dialog->end_callback(dialog->caller, dialog->text_id, dialog->confirmed);
        }
    }
    if (dialog->caller && func_80800000_gcdialogexec(dialog->caller, dialog->caller_id) &&
        dialog->caller->unk18_16) {
        _subaddiedialog_entrypoint_12_raw(dialog->caller, dialog->text_id, dialog->confirmed);
    }
    if (dialog->flags & 8) {
        if (!func_800A9C98() || !dialog->unk15E_3) {
            if (func_800F6438(dialog->player)) {
                func_800F82D4(dialog->player, 0);
            }
        }
    }
    func_800FECB8(0);
    func_80800164_gcdialogexec(dialog);
}

s32 func_808002E4_gcdialogexec(u8 *text)
{
    s32 use_alt;
    s32 count = 0;
    u8 *cursor;

    use_alt = _gldialog_entrypoint_1(text);
    for (cursor = text; *cursor != 0; cursor++) {
        if (*cursor == (use_alt ? 0xAE : 0x7E)) {
            count++;
            // Matching: empty block, needed for the match.
            if (text) {
            }
        }
    }
    return count;
}

// Copies src to out, replacing each marker character with the next string from replacements.
void func_80800350_gcdialogexec(u8 *out, u8 *src, u8 *replacements, s32 use_alt, s32 add_codes)
{
    s32 out_pos;
    s32 i;
    s32 repl_pos;

    repl_pos = 0;
    out_pos = 0;
    for (i = 0; src[i] != '\0'; i++) {
        if (src[i] == (use_alt ? 0xAE : '~')) {
            if (add_codes) {
                out[out_pos++] = 0xFD;
                out[out_pos++] = 0x68;
            }

            for (; replacements[repl_pos] != '\0'; repl_pos++) {
                out[out_pos++] = replacements[repl_pos];
                if (add_codes && !use_alt && replacements[repl_pos] == ' ') {
                    out[out_pos++] = 0xFD;
                    out[out_pos++] = 0x68;
                }
            }
            repl_pos++;

            if (add_codes) {
                out[out_pos++] = 0xFD;
                out[out_pos++] = 0x6C;
            }
        } else {
            out[out_pos++] = src[i];
        }
    }

    out[out_pos] = '\0';
}

void func_80800478_gcdialogexec(DialogExec *dialog, s32 value)
{
    DialogCallback callback;
    Unk80132ED0 *caller;
    Unk80132ED0 *caller_2;
    Unk80132ED0 *caller_3;

    callback = dialog->event_callback;
    if (callback != NULL) {
        caller = dialog->caller;
        if (caller == NULL) {
            callback(caller, dialog->text_id, value);
        } else if (func_80800000_gcdialogexec(caller, dialog->caller_id) != 0) {
            dialog->event_callback(
                dialog->caller, dialog->text_id, value);
        }
    }
    caller_2 = dialog->caller;
    if ((caller_2 != NULL) &&
        (func_80800000_gcdialogexec(caller_2, dialog->caller_id) != 0)) {
        caller_3 = dialog->caller;
        if (caller_3->unk18_16) {
            _subaddiedialog_entrypoint_13(caller_3, dialog->text_id, value);
        }
    }
}

void func_8080052C_gcdialogexec(DialogExec *dialog)
{
    f32 scale;
    if (dialog->unk158 >= 0) {
        string_copy(dialog->unk130, _gldbstring_entrypoint_1(_gldbstring_entrypoint_0(0, 0x1865),
                                                                dialog->unk158));
        _gldbstring_entrypoint_2(0x1865);
        dialog->unk12C = _gczoombox_entrypoint_5(0x72, 0x44, 2, 0, func_800C0890);
        scale = (D_80802EA0_gcdialogexec)[dialog->unk158];
        _gczoombox_entrypoint_26(dialog->unk12C,
                                 (s32) ((304.0f - scale * 216.0f) * 0.5f), 1.0f, scale, 0);
        _gczoombox_entrypoint_20(dialog->unk12C, 100.0f, 0, 2, 0.1f, 0, 0);
        _gczoombox_entrypoint_8(dialog->unk12C, dialog->unk130);
        _gczoombox_entrypoint_9(dialog->unk12C);
        _gczoombox_entrypoint_11(dialog->unk12C);
    }
}

// Runs one script command of the current box; returns 0 when this step is done.
s32 func_8080064C_gcdialogexec(DialogExec *dialog)
{
    s32 scan;

    dialog->command[dialog->selected] =
        ((DialogLine *) ((s32) dialog->lines[dialog->selected] +
                         dialog->index[dialog->selected] * 8))
            ->command;
    dialog->text[dialog->selected] =
        ((DialogLine *) ((s32) dialog->lines[dialog->selected] +
                         dialog->index[dialog->selected] * 8))
            ->text;
    switch (dialog->command[dialog->selected]) {
        case -8:
            func_80800478_gcdialogexec(dialog, *dialog->text[dialog->selected]);
            dialog->index[dialog->selected]++;
            return 1;
        case -9:
            dialog->index[dialog->selected]++;
            return *dialog->text[dialog->selected] + 1;
        case -2:
            dialog->unk158 = *dialog->text[dialog->selected];
            dialog->index[dialog->selected]++;
            return 1;
        case -1:
            return 1;
    }
    if (dialog->box[dialog->selected] == NULL ||
        _gczoombox_entrypoint_39(dialog->box[dialog->selected]) ||
        dialog->box_flags[dialog->selected].busy != 0) {
        dialog->selected ^= 1;
        return 0;
    }
    switch (dialog->command[dialog->selected]) {
        case -11:
        case -10:
            do {
                dialog->index[dialog->selected]++;
                dialog->command[dialog->selected] =
                    ((DialogLine *) ((s32) dialog->lines[dialog->selected] +
                                     dialog->index[dialog->selected] * 8))
                        ->command;
            } while (dialog->command[dialog->selected] == -10 || dialog->command[dialog->selected] == -11);
            return 1;
        case -4:
            dialog->box_flags[dialog->selected].available = 1;
            dialog->box_flags[dialog->selected].busy = 1;
            dialog->opening = 1;
            dialog->selected ^= 1;
            return 0;
        case -5:
            dialog->box_flags[dialog->selected].available = 0;
            dialog->box_flags[dialog->selected].busy = 1;
            dialog->opening = 1;
            dialog->selected ^= 1;
            return 0;
        case -7:
            for (scan = dialog->index[dialog->selected];
                 dialog->lines[dialog->selected][scan].command < -5; scan++) {
            }
            dialog->box_flags[dialog->selected].available = 0;
            dialog->index[dialog->selected]++;
            dialog->selected ^= 1;
            return 1;
        case -6:
            dialog->box_flags[dialog->selected].available = 0;
            dialog->index[dialog->selected]++;
            dialog->selected ^= 1;
            dialog->opening = 1;
            return 1;
        default:
            dialog->index[dialog->selected]++;
            return 1;
    }
}

// Matching: K&R-style definition, needed for the match.
void func_80800A50_gcdialogexec(dialog, new_state) DialogExec *dialog;
u32 new_state;
{
    s32 i;
    s32 camera_arg;
    s32 result;
    s32 result_2;

    if (dialog->state == 6) {
        if (new_state == 6) {
            return;
        }
    }
    switch (new_state) {
        case 1:
            for (i = 0; i < 2; i++) {
                if (dialog->box[i] != NULL) {
                    if (dialog->box_flags[i].available == 0) {
                        _gczoombox_entrypoint_9(dialog->box[i]);
                    }
                    dialog->box_flags[i].available = 0;
                }
            }
            dialog->unk158 = -1;
            break;
        case 5:
            for (i = 0; i < 2; i++) {
                if (dialog->box[i] != NULL && dialog->box_flags[i].available == 0) {
                    _gczoombox_entrypoint_12(dialog->box[i]);
                    _gczoombox_entrypoint_10(dialog->box[i]);
                }
            }
            if (dialog->unk12C != NULL) {
                _gczoombox_entrypoint_12(dialog->unk12C);
                _gczoombox_entrypoint_10(dialog->unk12C);
            }
            break;
        case 6:
            dialog->unk15E_2 = 1;
            camera_arg = -1;
            while ((result = func_8080064C_gcdialogexec(dialog)) != 0) {
                if (result >= 2) {
                    camera_arg = result - 1;
                }
            }
            while ((result_2 = func_8080064C_gcdialogexec(dialog)) != 0) {
                if (result_2 >= 2) {
                    camera_arg = result_2 - 1;
                }
            }
            if (camera_arg != -1 && !(dialog->flags & 0x200)) {
                _gcdialogcamera_entrypoint_10(dialog, camera_arg, 0);
            }
            dialog->pending = 0;
            for (i = 0; i < 2; i++) {
                dialog->box_flags[i].available = 0;
                if (dialog->box[i] != NULL) {
                    result = _gczoombox_entrypoint_33(dialog->box[i]);
                    dialog->pending = dialog->pending + result;
                }
            }
            dialog->unk15E_2 = 0;
            break;
        case 7:
            func_808001DC_gcdialogexec(dialog);
            new_state = 0;
            break;
        case 8:
            for (i = 0; i < 2; i++) {
                if (dialog->box_flags[i].available == 0) {
                    _gczoombox_entrypoint_0(dialog->box[i]);
                    dialog->box[i] = NULL;
                }
            }
            func_808001DC_gcdialogexec(dialog);
            break;
        case 10:
            if (dialog->unk12C != NULL) {
                _gczoombox_entrypoint_12(dialog->unk12C);
                _gczoombox_entrypoint_10(dialog->unk12C);
            }
            break;
        case 11:
            func_8080052C_gcdialogexec(dialog);
    }
    dialog->state = new_state;
}

// Matching: K&R-style definition, needed for the match.
void func_80800D30_gcdialogexec(dialog, arg1, msg) DialogExec *dialog;
{
    s32 avail_0;
    s32 avail_1;

    switch (msg) {
        case 1:
            dialog->opened++;
            break;
        case 3:
            func_80800A50_gcdialogexec(dialog, 2);
            break;
        case 4:
            if (dialog->state == 6) {
                dialog->pending--;
                if (dialog->pending == 0) {
                    avail_0 = dialog->box_flags[0].available ? 1 : 0;
                    avail_1 = dialog->box_flags[1].available ? 1 : 0;
                    func_80800A50_gcdialogexec(dialog, (avail_1 + avail_0) ? 8 : 5);
                }
            } else {
                if ((s32) dialog->kept <
                    (dialog->box_flags[0].available ? 1 : 0) + (dialog->box_flags[1].available ? 1 : 0)) {
                    dialog->kept++;
                    if (dialog->kept + dialog->closed == dialog->total) {
                        func_80800A50_gcdialogexec(dialog, 8);
                    }
                }
            }
            break;
        case 6:
            dialog->closed++;
            if (dialog->closed == dialog->total) {
                func_80800A50_gcdialogexec(dialog, 7);
            }
            if (dialog->kept + dialog->closed == dialog->total) {
                func_80800A50_gcdialogexec(dialog, 8);
            }
    }
}

// Matching: K&R-style definition, needed for the match.
void func_80800F60_gcdialogexec(dialog, param_1, msg) DialogExec *dialog;
{
    s32 next_state;
    switch (msg) {
        case 3:
            if (dialog->state == 11)
                func_80800A50_gcdialogexec(dialog, 4);
        case 1:
        case 4:
            break;
        case 6:
            if (dialog->state == 10) {
                next_state = dialog->box_flags[dialog->selected].available ? 8 : 2;
                func_80800A50_gcdialogexec(dialog, next_state);
            }
    }
}

s32 func_80801008_gcdialogexec(s32 box_index)
{
    return box_index ? 0x1C : 0xC8;
}

s32 func_80801020_gcdialogexec(s32 box_index)
{
    return box_index ? 1 : 0;
}

// Parses the dialog asset into per-box line tables.
void func_80801038_gcdialogexec(DialogExec *dialog, s32 text_id)
{
    s32 i;
    s32 j;
    u8 *data;
    s32 code;
    char raw;
    s32 len;

    data = dialog->asset = _gldialog_entrypoint_4(text_id);
    for (i = 0; i < 2; i++) {
        dialog->count[i] = *data++;
        dialog->lines[i] = heap_alloc(dialog->count[i] * sizeof(DialogLine));
        for (j = 0; j < dialog->count[i]; j++) {
            code = raw = *data++;
            if (raw > 0 && raw < 0x20) {
                code = -raw;
                if (raw == 3) {
                    code = *data++ + 0x75;
                }
            } else {
                code = (raw >= 0x80) ? raw - 0x80 : raw;
            }
            if (code == 0x51 || code == 0x79) {
                code = dialog->unk167 - 0xC;
            }
            dialog->lines[i][j].command = code;
            len = *data;
            data++;
            dialog->lines[i][j].text = data;
            data += len;
        }
    }
}

// Matching: K&R-style definition, needed for the match.
void func_808011A4_gcdialogexec(dialog, param_1, param_2, param_3, param_4,
                                param_5) DialogExec *dialog;
s32 param_1;
s32 param_2;
s32 param_3;
s32 param_4;
s32 param_5;
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (dialog->box[i]) {
            _gczoombox_entrypoint_20(dialog->box[i], (f32) param_3, param_1, param_2,
                                     0.4f, param_4, param_5);
        }
    }
}

// Starts a dialog: loads the lines, creates the zoom boxes, sets the initial state.
void func_80801268_gcdialogexec(DialogExec *dialog, s32 text_id, s32 flags,
                                Unk80132ED0 *caller, DialogCallback param_4, DialogCallback event_callback,
                                DialogCallback value_callback, s16 param_7)
{
    s32 i;
    s32 j;
    s32 first_code;

    dialog->unk167 = param_7;
    func_80801038_gcdialogexec(dialog, text_id);
    dialog->caller = caller;
    dialog->kept = 0;
    // Matching: chained assignment, needed for the match.
    dialog->total = dialog->closed = dialog->opened = dialog->pending = dialog->kept;
    dialog->end_callback = param_4;
    dialog->event_callback = event_callback;
    dialog->value_callback = value_callback;
    dialog->caller_id = (caller != NULL) ? (caller->unk12_1 ? caller->unk12_1 : -1) : -1;
    dialog->value_count = 0;
    for (i = 0; i < 2; i++) {
        j = 0;
        first_code = dialog->lines[i][0].command;
        while (dialog->lines[i][j].command < -5 && j < dialog->count[i]) {
            j++;
        }
        dialog->command[i] = first_code;
        dialog->text[i] = dialog->lines[i]->text;
        dialog->index[i] = 0;
        dialog->unk128[i] = func_80801008_gcdialogexec(i);
        dialog->box_flags[i].busy = 0;
        if (dialog->lines[i][j].command >= 0) {
            if (!dialog->box_flags[i].available) {
                if (dialog->lines[i][j].command + 0xC != 0x29 &&
                    dialog->lines[i][j].command + 0xC != 0x84) {
                    dialog->box[i] = _gczoombox_entrypoint_5(
                        dialog->unk128[i], dialog->lines[i][j].command + 0xC, 0,
                        func_80801020_gcdialogexec(i), func_800C01D8);
                } else {
                    dialog->box[i] = _gczoombox_entrypoint_5(
                        dialog->unk128[i], dialog->lines[i][j].command + 0xC, 0,
                        1 - func_80801020_gcdialogexec(i), func_800C01D8);
                }
                if (flags & 0x100) {
                    _gczoombox_entrypoint_24(dialog->box[i], 0);
                }
                if (flags & 0x400) {
                    _gczoombox_entrypoint_25(dialog->box[i], 1);
                }
            } else {
                if (func_80800000_gcdialogexec(dialog->caller, dialog->caller_id)) {
                    _gczoombox_entrypoint_35(dialog->box[i], dialog->caller, dialog->unk167,
                                             dialog->caller_id);
                }
                dialog->opened++;
            }
            dialog->total++;
        } else {
            if (dialog->lines[i][j].command < -4) {
                if (dialog->box_flags[i].available) {
                    _gczoombox_entrypoint_10(dialog->box[i]);
                    dialog->total++;
                } else {
                    dialog->box[i] = NULL;
                }
                dialog->box_flags[i].available = 0;
            } else {
                if (dialog->box_flags[i].available) {
                    dialog->total++;
                    dialog->opened++;
                }
            }
        }
    }
    dialog->text_id = text_id;
    dialog->flags = flags;
    if (dialog->command[0] < 0) {
        dialog->selected = 0;
    } else {
        dialog->selected = 1;
    }
    dialog->opening = 1;
    dialog->confirmed = (func_800A9C98() && dialog->unk15E_3) ? 1 : -1;
    func_80800A50_gcdialogexec(dialog, (func_800A9C98() && dialog->unk15E_3) ? 6 : 1);
    func_808011A4_gcdialogexec(dialog, 5, 2, 15, flags & 2, flags & 0x80);
}

// Starts the dialog, or queues it when one is already running.
s32 gcdialogexec_entrypoint_0(DialogExec *dialog, s32 text_id, s32 flags, f32 *pos,
                              Unk80132ED0 *caller, DialogCallback param_5, DialogCallback event_callback,
                              DialogCallback value_callback, s16 param_8)
{
    s32 slot;

    if (!func_800C0638()) {
        dialog->player = character_getActiveIndex();
        func_80801268_gcdialogexec(dialog, text_id, flags, caller, param_5, event_callback, value_callback,
                                   param_8);
        if (flags & 8) {
            if (!func_800A9C98() || !dialog->unk15E_3) {
                if (pos != NULL) {
                    func_800F8300(dialog->player, dialog->command[1] < 0 ? 1 : 3, pos);
                } else {
                    func_800F82D4(dialog->player, dialog->command[1] < 0 ? 1 : 3);
                }
            }
        }
        func_800FEC60(0);
        return 1;
    }
    if ((flags & 0x20)) {
        if (!(dialog->flags & 0x40)) {
            func_800C0658();
        } else {
            dialog->queue_count = 0;
            dialog->queue_first = 0;
        }
    }
    if ((flags & 4) || (flags & 0x20)) {
        slot = dialog->queue_first + dialog->queue_count;
        if (slot >= 4) {
            slot -= 4;
        }
        dialog->queue[slot].text_id = text_id;
        dialog->queue[slot].flags = flags;
        if (pos != NULL) {
            ml_vec3f_copy(dialog->queue[slot].position, pos);
        } else {
            ml_vec3f_clear(dialog->queue[slot].position);
        }
        dialog->queue[slot].caller = caller;
        dialog->queue[slot].unk14 = param_8;
        dialog->queue[slot].caller_id =
            (caller != NULL) ? (caller->unk12_1
                                     ? caller->unk12_1
                                     : -1)
                              : -1;
        dialog->queue[slot].end_callback = param_5;
        dialog->queue[slot].event_callback = event_callback;
        dialog->queue[slot].value_callback = value_callback;
        dialog->queue[slot].player = character_getActiveIndex();
        dialog->queue_count++;
        if (flags & 8) {
            if (!func_800A9C98() || !dialog->unk15E_3) {
                if (!func_800F5B0C(dialog->queue[slot].player)) {
                    if (pos != NULL) {
                        func_800F8300(dialog->queue[slot].player, 2, pos);
                    } else {
                        func_800F82D4(dialog->queue[slot].player, 2);
                    }
                } else {
                    func_800F82D4(dialog->queue[slot].player,
                                  func_800F5B0C(dialog->queue[slot].player));
                }
            }
        }
        return 1;
    }
    return 0;
}

// Starts the next queued dialog.
void gcdialogexec_entrypoint_1(DialogExec *dialog)
{
    DialogQueueEntry *entry;

    entry = &dialog->queue[dialog->queue_first];
    func_80801268_gcdialogexec(dialog, entry->text_id, entry->flags, entry->caller, entry->end_callback,
                               entry->event_callback, entry->value_callback, entry->unk14);
    dialog->caller_id = entry->caller_id;
    dialog->player = entry->player;
    func_800FEC60(0);
    if ((entry->flags & 8) && (!func_800A9C98() || !dialog->unk15E_3)) {
        if (func_800F6438(dialog->player)) {
            func_800F82D4(dialog->player, 0);
        }
        if (ml_vec3f_is_zero(entry->position)) {
            if (func_800F6438(dialog->player)) {
                func_800F82D4(dialog->player, (dialog->command[1] < 0) ? 1 : 3);
            }
        } else {
            if (func_800F6438(dialog->player)) {
                func_800F8300(dialog->player, (dialog->command[1] < 0) ? 1 : 3, entry->position);
            }
        }
    }
    dialog->queue_first++;
    if (dialog->queue_first >= 4) {
        dialog->queue_first -= 4;
    }
    dialog->queue_count--;
}

void gcdialogexec_entrypoint_2(DialogExec *dialog)
{
    s32 box;
    s32 i;

    dialog->box_flags[0].available = 0;
    dialog->box_flags[1].available = 0;
    if (func_800C0638()) {
        func_80800A50_gcdialogexec(dialog, 6);
    } else {
        if (dialog->state != 6) {
            dialog->pending = 0;
            for (i = 0; i < 2; i++) {
                dialog->box_flags[i].available = 0;
                if (dialog->box[i]) {
                    dialog->pending += _gczoombox_entrypoint_33(dialog->box[i]);
                }
            }
            if (dialog->pending) {
                dialog->state = 6;
            }
        }
    }
    dialog->queue_count = 0;
    dialog->queue_first = 0;
}

s32 gcdialogexec_entrypoint_3(DialogExec *dialog, s32 text_index, s32 param_2, s32 param_3, s32 param_4,
                              DialogCallback value_callback)
{
    gcdialogexec_entrypoint_0(dialog, text_index + 0xE06, 0x44, 0, 0, 0, 0, value_callback, 0);
    func_808011A4_gcdialogexec(dialog, param_3, param_4, param_2, 0, 0);
    return 1;
}

void gcdialogexec_entrypoint_4(DialogExec *dialog, s32 param_1, s32 param_2, s32 param_3, s32 param_4,
                               s32 param_5)
{
    func_808011A4_gcdialogexec(dialog, param_1, param_2, param_3, param_4, param_5);
}

void gcdialogexec_entrypoint_5(DialogExec *dialog, s32 param_1, s32 msg)
{
    func_80800D30_gcdialogexec(dialog, param_1, msg);
}

void gcdialogexec_entrypoint_6(DialogExec *dialog, s32 new_state)
{
    func_80800A50_gcdialogexec(dialog, new_state);
}

void gcdialogexec_entrypoint_7(DialogExec *dialog)
{
    func_80800164_gcdialogexec(dialog);
}

void gcdialogexec_entrypoint_8(DialogExec *arg0)
{
    func_80800A50_gcdialogexec(arg0,0x2);
}

void gcdialogexec_entrypoint_9(DialogExec *dialog, s32 param_1, s32 msg)
{
    func_80800F60_gcdialogexec(dialog, param_1, msg);
}

// Asks the callbacks for a choice and substitutes its text into the output buffer.
s32 func_80801DB4_gcdialogexec(DialogExec *dialog)
{
    s32 choice;
    s32 add_codes;
    s32 add_codes_2;
    s32 use_alt;
    s32 offset;

    choice = -1;
    if (dialog->value_callback) {
        add_codes = 1;
        if (dialog->caller == NULL) {
            choice = dialog->value_callback(dialog->caller, dialog->text_id,
                                            dialog->index[dialog->selected]);
        } else if (func_80800000_gcdialogexec(dialog->caller, dialog->caller_id)) {
            choice = dialog->value_callback(dialog->caller, dialog->text_id,
                                            dialog->index[dialog->selected]);
        }
        if (choice < 0) {
            choice = -1 - choice;
            add_codes = 0;
        }
        if (choice >= 0 &&
            (offset = choice * 8,
             ((DialogLine *) ((u8 *) (dialog->lines[dialog->selected] + dialog->index[dialog->selected]) +
                              offset))[1].command == -10)) {
            use_alt = _gldialog_entrypoint_1(
                (dialog->lines[dialog->selected] + dialog->index[dialog->selected])->text);
            func_80800350_gcdialogexec(
                dialog->output, (dialog->lines[dialog->selected] + dialog->index[dialog->selected])->text,
                ((DialogLine *) ((u8 *) (dialog->lines[dialog->selected] + dialog->index[dialog->selected]) +
                                 offset))[1].text,
                use_alt, add_codes);
        } else {
            choice = -1;
        }
    }
    if (dialog->caller && func_80800000_gcdialogexec(dialog->caller, dialog->caller_id) &&
        dialog->caller->unk18_16) {
        add_codes_2 = 1;
        choice = _subaddiedialog_entrypoint_14(dialog->caller, dialog->text_id,
                                                dialog->index[dialog->selected]);
        if (choice < 0) {
            choice = -1 - choice;
            add_codes_2 = 0;
        }
        if (choice >= 0 &&
            (offset = choice * 8,
             ((DialogLine *) ((u8 *) (dialog->lines[dialog->selected] + dialog->index[dialog->selected]) +
                              offset))[1].command == -10)) {
            use_alt = _gldialog_entrypoint_1(
                (dialog->lines[dialog->selected] + dialog->index[dialog->selected])->text);
            func_80800350_gcdialogexec(
                dialog->output, (dialog->lines[dialog->selected] + dialog->index[dialog->selected])->text,
                ((DialogLine *) ((u8 *) (dialog->lines[dialog->selected] + dialog->index[dialog->selected]) +
                                 offset))[1].text,
                use_alt, add_codes_2);
        } else {
            choice = -1;
        }
    }
    return choice;
}

// Collects replacement strings from the callbacks and substitutes them into the output buffer.
s32 func_80802020_gcdialogexec(DialogExec *dialog)
{
    s32 marker_count;
    s32 use_alt;
    s32 i;
    char buf[16];
    s32 value;
    s32 buf_pos;
    s32 j;

    value = -1;
    marker_count = func_808002E4_gcdialogexec(
        ((DialogLine *) ((s32) dialog->lines[dialog->selected] +
                         dialog->index[dialog->selected] * 8))
            ->text);
    use_alt = _gldialog_entrypoint_1(
        ((DialogLine *) ((s32) dialog->lines[dialog->selected] +
                         dialog->index[dialog->selected] * 8))
            ->text);
    buf[0] = 0;
    if (dialog->value_callback != NULL) {
        buf_pos = 0;
        for (i = 0; i < marker_count; i++) {
            if (dialog->caller == NULL) {
                value = dialog->value_callback(dialog->caller, dialog->text_id, dialog->value_count++);
            } else if (func_80800000_gcdialogexec(dialog->caller, dialog->caller_id)) {
                value = dialog->value_callback(dialog->caller, dialog->text_id, dialog->value_count++);
            }
            string_IToAPrefix(buf + buf_pos, value, 0, use_alt);
            while (buf[buf_pos] != 0) {
                buf_pos++;
            }
            buf_pos++;
            buf[buf_pos] = 0;
        }
    }
    if (dialog->caller != NULL && func_80800000_gcdialogexec(dialog->caller, dialog->caller_id)) {
        if (dialog->caller->unk18_16) {
            buf[0] = 0;
            buf_pos = 0;
            for (j = 0; j < marker_count; j++) {
                string_IToAPrefix(
                    buf + buf_pos,
                    _subaddiedialog_entrypoint_14(dialog->caller, dialog->text_id, dialog->value_count++),
                    0, use_alt);
                while (buf[buf_pos] != 0) {
                    buf_pos++;
                }
                buf_pos++;
                buf[buf_pos] = 0;
            }
        }
    }
    func_80800350_gcdialogexec(
        dialog->output,
        ((DialogLine *) ((s32) dialog->lines[dialog->selected] +
                         dialog->index[dialog->selected] * 8))
            ->text,
        buf,
        _gldialog_entrypoint_1(
            ((DialogLine *) ((s32) dialog->lines[dialog->selected] +
                             dialog->index[dialog->selected] * 8))
                ->text),
        0);
    return 0;
}

void gcdialogexec_entrypoint_10(DialogExec *param_0)
{
    s32 i;
    s32 j;
    s32 result;
    s32 buttons[6];
    s32 unk_0[3];
    s32 handled;
    u8 *answers[8];

    result = -1;
    if (param_0->flags & 0x80) {
        func_80015ECC(0, buttons);
        func_80015F5C(0, unk_0);
    } else {
        func_80015E80(0, buttons);
        func_80015F28(0, unk_0);
    }

    switch (param_0->state) {
        case 1:
            // Count empty boxes; both empty means the dialog is over.
            for (j = 0, i = 0; i < 2; i++) {
                if (param_0->box[i] == NULL) {
                    j++;
                }
            }
            if (j == 2) {
                func_80800A50_gcdialogexec(param_0, 7);
            } else if (param_0->opened == param_0->total) {
                param_0->opened = 0;
                func_80800A50_gcdialogexec(param_0, 2);
            }
            break;

        case 2:
            // Fetch the current line; negative codes are script commands.
            handled = 0;
            param_0->command[param_0->selected] =
                DIALOG_UPDATE_CMD(param_0->index[param_0->selected])->command;
            param_0->text[param_0->selected] =
                DIALOG_UPDATE_CMD(param_0->index[param_0->selected])->text;

            switch (param_0->command[param_0->selected]) {
                case -8:
                    func_80800478_gcdialogexec(param_0,
                                               *param_0->text[param_0->selected]);
                    param_0->index[param_0->selected]++;
                    handled = 1;
                    break;
                case -9:
                    if (!(param_0->flags & 0x200)) {
                        _gcdialogcamera_entrypoint_10(
                            param_0, *param_0->text[param_0->selected], 0);
                    }
                    param_0->index[param_0->selected]++;
                    handled = 1;
                    break;
                case -2:
                    param_0->unk158 = *param_0->text[param_0->selected];
                    param_0->index[param_0->selected]++;
                    func_80800A50_gcdialogexec(param_0, 11);
                    handled = 1;
                    break;
                case -1:
                    if (_subaddiedialog_entrypoint_15(
                            param_0->caller, param_0->text_id,
                            param_0->index[param_0->selected]) == 1U) {
                        func_80800A50_gcdialogexec(param_0, 9);
                    }
                    param_0->index[param_0->selected]++;
                    handled = 1;
            }
            if (handled) {
                break;
            }
            if (param_0->box[param_0->selected] == NULL ||
                _gczoombox_entrypoint_39(param_0->box[param_0->selected]) ||
                param_0->box_flags[param_0->selected].busy) {
                param_0->selected ^= 1;
            } else {
                switch (param_0->command[param_0->selected]) {
                    case -11:
                    case -10:
                        do {
                            param_0->index[param_0->selected]++;
                            param_0->command[param_0->selected] =
                                DIALOG_UPDATE_CMD(param_0->index[param_0->selected])
                                    ->command;
                        } while (param_0->command[param_0->selected] == -10 ||
                                 param_0->command[param_0->selected] == -11);
                        break;
                    case -4:
                        if (param_0->index[param_0->selected] == 0) {
                            param_0->kept++;
                        }
                        _gczoombox_entrypoint_12(param_0->box[param_0->selected]);
                        param_0->box_flags[param_0->selected].available = 1;
                        param_0->box_flags[param_0->selected].busy = 1;
                        param_0->selected ^= 1;
                        param_0->opening = 1;
                        break;
                    case -5:
                        _gczoombox_entrypoint_12(param_0->box[param_0->selected]);
                        _gczoombox_entrypoint_10(param_0->box[param_0->selected]);
                        param_0->box_flags[param_0->selected].available = 0;
                        param_0->box_flags[param_0->selected].busy = 1;
                        param_0->selected ^= 1;
                        param_0->opening = 1;
                        break;
                    case -7:
                        for (j = param_0->index[param_0->selected];
                             param_0->lines[param_0->selected][j].command < -5;
                             j++) {
                        }
                        if (param_0->lines[param_0->selected][j].command >=
                            0) {
                            _gczoombox_entrypoint_37(
                                param_0->box[param_0->selected],
                                param_0->lines[param_0->selected][j].command +
                                    12);
                        }
                        if (param_0->index[param_0->selected]) {
                            _gczoombox_entrypoint_12(param_0->box[param_0->selected]);
                        }
                        if (!param_0->index[param_0->selected] &&
                            param_0->box_flags[param_0->selected].available == 2) {
                            _gczoombox_entrypoint_12(param_0->box[param_0->selected]);
                        }
                        param_0->box_flags[param_0->selected].available = 0;
                        param_0->index[param_0->selected]++;
                        param_0->selected ^= 1;
                        param_0->opening = 1;
                        break;
                    case -6:
                        _gczoombox_entrypoint_12(param_0->box[param_0->selected]);
                        param_0->box_flags[param_0->selected].available = 0;
                        param_0->index[param_0->selected]++;
                        param_0->selected ^= 1;
                        param_0->opening = 1;
                        break;
                    default:
                        if (DIALOG_UPDATE_CMD(param_0->index[param_0->selected] + 1)
                                ->command == -10) {
                            result = func_80801DB4_gcdialogexec(param_0);
                        } else if (DIALOG_UPDATE_CMD(param_0->index[param_0->selected] +
                                                     1)
                                       ->command == -11) {
                            result = func_80802020_gcdialogexec(param_0);
                        }
                        if (!_gczoombox_entrypoint_1(
                                DIALOG_UPDATE_CMD(param_0->index[param_0->selected])
                                    ->text)) {
                            param_0->index[param_0->selected]++;
                        } else {
                            if (func_80800000_gcdialogexec(param_0->caller, param_0->caller_id)) {
                                _gczoombox_entrypoint_35(
                                    param_0->box[param_0->selected], param_0->caller,
                                    param_0->unk167, param_0->caller_id);
                            }
                            if (result == -1) {
                                if (_gczoombox_entrypoint_37(
                                        param_0->box[param_0->selected],
                                        param_0->command[param_0->selected] + 12)) {
                                    _gczoombox_entrypoint_12(
                                        param_0->box[param_0->selected]);
                                    param_0->opening = 1;
                                } else {
                                    _gczoombox_entrypoint_18(
                                        param_0->box[param_0->selected]);
                                }
                            }
                            if (param_0->opening) {
                                _gczoombox_entrypoint_11(
                                    param_0->box[param_0->selected]);
                                param_0->opening = 0;
                            }
                            if (result == -1) {
                                for (j = param_0->index[param_0->selected];
                                     DIALOG_UPDATE_CMD(j)->command ==
                                         param_0->command[param_0->selected] &&
                                     j - param_0->index[param_0->selected] < 8 &&
                                     DIALOG_UPDATE_CMD(j + 1)->command != -11 &&
                                     DIALOG_UPDATE_CMD(j + 1)->command != -10;
                                     j++) {
                                    answers[j -
                                            param_0->index[param_0->selected]] =
                                        DIALOG_UPDATE_CMD(j)->text;
                                }
                                _gczoombox_entrypoint_32(
                                    param_0->box[param_0->selected]);
                                _gczoombox_entrypoint_7(
                                    param_0->box[param_0->selected],
                                    j - param_0->index[param_0->selected],
                                    answers);
                                param_0->index[param_0->selected] = j;
                            } else {
                                _gczoombox_entrypoint_32(
                                    param_0->box[param_0->selected]);
                                _gczoombox_entrypoint_8(param_0->box[param_0->selected],
                                                        param_0->output);
                                param_0->index[param_0->selected]++;
                            }
                            func_80800A50_gcdialogexec(param_0, 3);
                        }
                }
            }
            break;
        case 3:
            // Wait for the player to advance the text.
            if ((param_0->flags & 1) && buttons[1] == 1U) {
                func_80800A50_gcdialogexec(param_0, 6);
                break;
            }
            if (param_0->flags & 0x40) {
                break;
            }
            if ((param_0->flags & 0x80) ? (func_80015F0C(0, 1) ^ 1) : (func_80015F0C(0, 0) ^ 1)) {
                break;
            }
            func_80800A50_gcdialogexec(param_0, 6);
            break;
        case 4:
            // Wait for the answer: first button confirms, second cancels.
            if (buttons[0] == 1) {
                param_0->confirmed = 1;
                _gcaudiolist_entrypoint_0(6);
            } else if (buttons[1] == 1) {
                param_0->confirmed = 0;
                _gcaudiolist_entrypoint_0(7);
            }
            if (param_0->confirmed != -1) {
                func_80800A50_gcdialogexec(param_0, 10);
            }
            break;
        case 7:
            func_80800A50_gcdialogexec(param_0, 0);
    }
}
