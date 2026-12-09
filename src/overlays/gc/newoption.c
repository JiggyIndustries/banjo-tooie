#include "gc/newoption.h"
#include "gc/zoombox.h"
#include "gc/zoomboxdata.h"

extern s16 _gczoombox_entrypoint_29(ZoomBox *);
extern void _gczoombox_entrypoint_28(ZoomBox *, s16);
extern u16 _gczoomboxdata_entrypoint_5(s32);
extern void _gczoombox_entrypoint_41(ZoomBox *, f32);
extern void _gczoombox_entrypoint_42(ZoomBox *, f32);
extern void _gczoombox_entrypoint_20(ZoomBox *, f32, s32, s32, f32, s32, s32);
extern void _gczoombox_entrypoint_26(ZoomBox *, int, f32, f32, s32);
extern void _gczoombox_entrypoint_36(ZoomBox *, s16);
extern s32 _gczoombox_entrypoint_37(ZoomBox *, s16);
void gcnewoption_entrypoint_5(NewOptionMenu *menu, void (*callback)(Unk80132ED0 *, NewOptionMenu *, s32, s32),
                              void (*callback2)(Unk80132ED0 *, NewOptionMenu *, s32, s32), s32 strings_id,
                              Unk80132ED0 *marker);
void func_8080103C_gcnewoption(NewOptionMenu *menu);
void func_808027DC_gcnewoption(NewOptionMenu *menu, s32 index);
void func_80800D28_gcnewoption(NewOptionMenu *menu);
void func_80801B5C_gcnewoption(NewOptionMenu *menu);
s32 func_808020C4_gcnewoption(NewOptionMenu *menu);
s32 func_808022E0_gcnewoption(NewOptionMenu *menu);
s32 func_8080241C_gcnewoption(NewOptionMenu *menu);
s32 func_80802674_gcnewoption(NewOptionMenu *menu);
s32 func_80801114_gcnewoption(NewOptionMenu *param_0);
int func_80801190_gcnewoption(NewOptionMenu *param_0);
void gcnewoption_entrypoint_31(NewOptionMenu *menu, s32 item, s16 portrait);
void func_808019D0_gcnewoption(NewOptionMenu *param_0);
s32 func_80801E68_gcnewoption(NewOptionMenu *param_0);
int func_80802534_gcnewoption(NewOptionMenu *param_0);
void func_80802998_gcnewoption(NewOptionMenu *param_0);
void func_80802A9C_gcnewoption(NewOptionMenu *param_0);

s32 func_80800070_gcnewoption(NewOptionMenu* arg0, s32 arg1);
void func_80802B24_gcnewoption(NewOptionMenu* arg0, s32 arg1);
void gcnewoption_entrypoint_40(NewOptionMenu* arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5);
void gcnewoption_entrypoint_42(NewOptionMenu* arg0, f32 arg1);
s32 func_80800000_gcnewoption(NewOptionMenu *menu, s32 delta);
s32 func_80800038_gcnewoption(NewOptionMenu *menu, s32 item);
void gcnewoption_entrypoint_0(NewOptionMenu *menu);
void gcnewoption_entrypoint_1(NewOptionMenu *menu, GraphicsBuffers *gfx);
int gcnewoption_entrypoint_3(NewOptionMenu *menu);
void gcnewoption_entrypoint_4(Actor *owner, s16 storage_slot,
                              void (*callback)(Unk80132ED0 *, NewOptionMenu *, s32, s32),
                              void (*callback2)(Unk80132ED0 *, NewOptionMenu *, s32, s32), s32 strings_id);
void gcnewoption_entrypoint_6(Actor *owner, s16 storage_slot);
void func_808010E0_gcnewoption(NewOptionMenu *menu, s32 item);
void gcnewoption_entrypoint_13(NewOptionMenu *menu, s32 item, s16 *color);
void func_808012C8_gcnewoption(s32 value);
void gcnewoption_entrypoint_15(Unk80132ED0 *marker, NewOptionMenu *menu, s32 item, s32 event);
void gcnewoption_entrypoint_16(Unk80132ED0 *marker, NewOptionMenu *menu, s32 item, s32 event);
s32 gcnewoption_entrypoint_17(NewOptionMenu *menu, unsigned int item);
int gcnewoption_entrypoint_18(NewOptionMenu *menu, int item);
int gcnewoption_entrypoint_19(NewOptionMenu *menu, int item);
int gcnewoption_entrypoint_20(NewOptionMenu *menu, int item);
void gcnewoption_entrypoint_21(NewOptionMenu *menu, int item);
void gcnewoption_entrypoint_22(NewOptionMenu *menu, int item);
void gcnewoption_entrypoint_23(NewOptionMenu *menu, int item);
void gcnewoption_entrypoint_24(NewOptionMenu *menu, s32 item, s32 value);
void gcnewoption_entrypoint_25(NewOptionMenu *menu, s32 flag);
void gcnewoption_entrypoint_26(NewOptionMenu *menu, s32 flag);
void gcnewoption_entrypoint_27(NewOptionMenu *menu, s32 item, s32 value);
void gcnewoption_entrypoint_28(NewOptionMenu *menu);
void gcnewoption_entrypoint_30(NewOptionMenu *menu, s16 *exclude);
void gcnewoption_entrypoint_32(NewOptionMenu *menu, s16 title_portrait);
void gcnewoption_entrypoint_33(NewOptionMenu *menu);
void gcnewoption_entrypoint_34(NewOptionMenu *menu, u32 text_id);
void gcnewoption_entrypoint_35(Unk80132ED0 *param_0, NewOptionMenu *param_1, s32 param_2, s32 param_3);
s32 gcnewoption_entrypoint_38(NewOptionMenu *menu, s32 param_1);
s32 gcnewoption_entrypoint_39(NewOptionMenu *menu);
s32 gcnewoption_entrypoint_43(NewOptionMenu *menu, s32 param_1, s32 param_2);
void gcnewoption_entrypoint_44(NewOptionMenu *menu, s32 param_1);

// Returns the box index `delta` entries after the first box, wrapped around the item count.
s32 func_80800000_gcnewoption(NewOptionMenu *menu, s32 delta)
{
    s16 count;
    s32 index;
    count = menu->count;
    index = menu->first_box + delta;
    if (index >= count) {
        index = index - count;
    } else if (index < 0) {
        // Matching: the mask is needed for the match.
        index = (index & 0xFFFFFFFF) + count;
    }
    return index;
}

// Returns the visible slot of an item, or -1 when it is not visible.
s32 func_80800038_gcnewoption(NewOptionMenu *menu, s32 item)
{
    s32 slot;
    slot = item - menu->first;
    if (slot >= menu->count) {
        return -1;
    }
    if (slot < 0) {
        return -1;
    }
    return slot;
}

s32 func_80800070_gcnewoption(NewOptionMenu* arg0, s32 arg1) {
	return arg0->first + arg1;
}

// Per-frame update; steps the menu state machine.
void gcnewoption_entrypoint_0(NewOptionMenu *menu)
{
    u8 prev_title_state;
    s32 i;
    s32 box;
    s32 buttons[6]; // controller_copyFaceButtons fills 6 words
    f32 stick[2];
    s32 pad_c[2]; // frame padding (unused locals)

    menu->unk1C_31 = 0;
    if (menu->title != NULL) {
        prev_title_state = menu->title_state;
    }
    switch (menu->state) {
        case 0:
            break;
        case 1:
            func_80800D28_gcnewoption(menu);
            menu->callback(menu->marker, menu, menu->selected, 0);
            menu->state = 2;
            break;
        case 2:
            menu->state = 3;
            break;
        case 3:
            if (func_80801E68_gcnewoption(menu)) {
                if ((s32) menu->unk1C_24 == 3) {
                    menu->state = 4;
                } else {
                    menu->state = 5;
                    menu->callback(menu->marker, menu, menu->selected, 8);
                    menu->callback(menu->marker, menu, menu->selected, 10);
                }
            }
            func_808019D0_gcnewoption(menu);
            break;
        case 4:
            for (i = 0; i < menu->count; i++) {
                box = func_80800000_gcnewoption(menu, i);
                func_808027DC_gcnewoption(menu, i);
                _gczoombox_entrypoint_4(menu->boxes[box]);
            }
            func_80801B5C_gcnewoption(menu);
            if (menu->title != NULL) {
                _gczoombox_entrypoint_4(menu->title);
            }
            func_80802998_gcnewoption(menu);
            break;
        case 5:
            func_808019D0_gcnewoption(menu);
            func_80802998_gcnewoption(menu);
            if (menu->unk10 <= 0.0f && menu->controller >= 0) {
                // Matching: `^ 0` on the controller index is needed for the match.
                controller_copyFaceButtons(menu->controller ^ 0, buttons);
                if (buttons[1] == 1) {
                    if (menu->unk1C_24 == 2) {
                        if (menu->callback != NULL) {
                            menu->callback(menu->marker, menu, menu->selected, 5);
                        }
                    } else {
                        menu->unk1C_29 = 1;
                        func_80802A9C_gcnewoption(menu);
                        menu->state = 6;
                    }
                } else if (buttons[0] == 1) {
                    switch ((s32) menu->unk1C_24) {
                        case 0:
                            if (menu->values[menu->selected] == -1) {
                                if (menu->callback != NULL) {
                                    menu->callback(menu->marker, menu, menu->selected, 3);
                                    return;
                                }
                            } else {
                                func_80802A9C_gcnewoption(menu);
                                menu->state = 6;
                            }
                            break;
                        case 1:
                            if (menu->callback != NULL) {
                                menu->callback(menu->marker, menu, menu->selected, 1);
                            }
                            break;
                        case 2:
                            if (menu->callback != NULL) {
                                menu->callback(menu->marker, menu, menu->selected, 4);
                            }
                    }
                    menu->unk10 = 0.6f;
                }
                if (menu->state != 5) {
                    break;
                }
                // Matching: same `^ 0` trick as above.
                if (!menu->unk1C_31 && !menu->unk1C_27 && (menu->controller ^ 0) >= 0) {
                    controller_copyJoystick(menu->controller ^ 0, stick);
                    if (0.8f < stick[1]) {
                        if (func_80801114_gcnewoption(menu)) {
                            menu->unk10 = 0.2f;
                        }
                    } else if (stick[1] < -0.8f) {
                        if (func_80801190_gcnewoption(menu)) {
                            menu->unk10 = 0.2f;
                        }
                    }
                }
                if (menu->unk1C_24 == 2 && menu->unk1C_27) {
                    controller_copyJoystick(menu->controller, stick);
                    if (menu->unk1C_30) {
                        if (mlAbsF(stick[0]) < 0.8f) {
                            menu->unk1C_30 = 0;
                        }
                    } else if (0.8f < stick[0]) {
                        if (menu->callback != NULL) {
                            menu->callback(menu->marker, menu, menu->selected, 7);
                        }
                        menu->unk1C_30 = 1;
                    } else if (stick[0] < -0.8f) {
                        if (menu->callback != NULL) {
                            menu->callback(menu->marker, menu, menu->selected, 6);
                        }
                        menu->unk1C_30 = 1;
                    }
                }
            } else if (0.0f < menu->unk10) {
                menu->unk10 -= time_getDelta();
            }
            break;
        case 6:
            func_808019D0_gcnewoption(menu);
            if (func_808020C4_gcnewoption(menu)) {
                menu->state = 11;
            }
            break;
        case 7:
            func_808019D0_gcnewoption(menu);
            if (func_808022E0_gcnewoption(menu)) {
                func_80802A9C_gcnewoption(menu);
                menu->state = 8;
            }
            break;
        case 8:
            func_808019D0_gcnewoption(menu);
            if (func_80802674_gcnewoption(menu)) {
                menu->state = 11;
            }
            break;
        case 11:
            func_8080103C_gcnewoption(menu);
            menu->state = 12;
            break;
        case 12:
            menu->state = 13;
            if (menu->callback != NULL) {
                if (menu->unk1C_29) {
                    menu->callback(menu->marker, menu, menu->selected, 2);
                    return;
                }
                menu->callback(menu->marker, menu, menu->selected, 3);
                return;
            }
            break;
        case 13:
            break;
        case 9:
            func_808019D0_gcnewoption(menu);
            if (func_8080241C_gcnewoption(menu)) {
                menu->state = 5;
                if (menu->callback != NULL) {
                    menu->callback(menu->marker, menu, menu->selected, 10);
                }
            }
            break;
        case 10:
            func_808019D0_gcnewoption(menu);
            if (func_80802534_gcnewoption(menu)) {
                menu->state = 5;
                func_80802B24_gcnewoption(menu, 0);
                if (menu->callback != NULL) {
                    menu->callback(menu->marker, menu, menu->selected, 10);
                }
            }
            break;
        default:
            break;
    }
    if (menu->title != NULL &&
        (menu->state == 3 || menu->state == 5 || menu->state == 10)) {
        if (prev_title_state != 3 && menu->title_state == 3) {
            menu->callback(menu->marker, menu, menu->selected, 9);
        }
    }
}

// Draws the menu; items scrolling past an end are drawn again on the other side.
void gcnewoption_entrypoint_1(NewOptionMenu *menu, GraphicsBuffers *gfx)
{
    f32 item_y;
    s32 saved_alpha;
    s32 saved_alpha2;
    s16 state;
    ZoomBox *title;
    s32 box;
    s32 slot;

    state = menu->state;
    if (state >= 2 && state < 0xC) {
        for (slot = 0; slot < menu->count; slot++) {
            box = func_80800000_gcnewoption(menu, slot);
            _gczoombox_entrypoint_2(menu->boxes[slot], gfx);
            if (menu->box_y[box] < menu->spacing) {
                item_y = menu->box_y[box];
                saved_alpha = _gczoombox_entrypoint_29(menu->boxes[box]);
                _gczoombox_entrypoint_28(menu->boxes[box], menu->unk34);
                _gczoombox_entrypoint_38(menu->boxes[box],
                                         (s32) (menu->box_y[box] +
                                                menu->spacing * menu->count +
                                                menu->y));
                _gczoombox_entrypoint_2(menu->boxes[box], gfx);
                _gczoombox_entrypoint_38(menu->boxes[box],
                                         (s32) (menu->y + item_y));
                _gczoombox_entrypoint_28(menu->boxes[box], (s16) saved_alpha);
            }
            if (menu->spacing * menu->count < menu->box_y[box]) {
                item_y = menu->box_y[box];
                saved_alpha2 = _gczoombox_entrypoint_29(menu->boxes[box]);
                _gczoombox_entrypoint_28(menu->boxes[box], menu->unk34);
                _gczoombox_entrypoint_38(menu->boxes[box],
                                         (s32) (menu->box_y[box] -
                                                menu->spacing * menu->count +
                                                menu->y));
                _gczoombox_entrypoint_2(menu->boxes[box], gfx);
                _gczoombox_entrypoint_38(menu->boxes[box],
                                         (s32) (menu->y + item_y));
                _gczoombox_entrypoint_28(menu->boxes[box], (s16) saved_alpha2);
            }
        }
        title = menu->title;
        if (title != 0) {
            _gczoombox_entrypoint_2(title, gfx);
        }
    }
}

int gcnewoption_entrypoint_2(void)
{
	return sizeof(NewOptionMenu);
}

int gcnewoption_entrypoint_3(NewOptionMenu *menu)
{
    s32 offset = 3;
    u8 *ptr = menu->strings + 3;
    while (menu->strings[offset] != 0x8D) {
        offset += ptr[1] + 2;
        ptr = menu->strings + offset;
    }
    return menu->strings[offset + 2] - 0x31;
}

// Allocates the state in actor local storage and initialises it.
void gcnewoption_entrypoint_4(Actor *owner, s16 storage_slot,
                              void (*callback)(Unk80132ED0 *, NewOptionMenu *, s32, s32),
                              void (*callback2)(Unk80132ED0 *, NewOptionMenu *, s32, s32), s32 strings_id)
{
    actor_reallocAdditionalMem(owner, storage_slot, sizeof(NewOptionMenu));
    gcnewoption_entrypoint_5(actor_getAdditionalMem(owner, storage_slot), callback, callback2, strings_id,
                             owner->unk0);
}

// Sets the state to its defaults: 30 empty entries (white, font 0xC) and the title string.
void gcnewoption_entrypoint_5(NewOptionMenu *menu, void (*callback)(Unk80132ED0 *, NewOptionMenu *, s32, s32),
                              void (*callback2)(Unk80132ED0 *, NewOptionMenu *, s32, s32), s32 strings_id,
                              Unk80132ED0 *marker)
{
    s32 i;

    menu->state = 0;
    menu->strings = _gldbstring_entrypoint_0(menu->strings, strings_id);
    menu->strings_id = strings_id;
    menu->callback = callback;
    menu->callback2 = callback2;
    menu->marker = marker;
    menu->unk1C_28 = 0;
    menu->unk1C_27 = 0;
    menu->unk1C_20 = 0;
    menu->unk1C_22 = 0;
    menu->unk1C_23 = 0;
    menu->unk1C_21 = 0;
    menu->unk1C_19 = 0;
    menu->silent = 0;
    menu->unk1C_18 = 0;
    menu->title_portrait = ZOOMBOX_SPRITE_0D_KAZOOIE;
    menu->language = _gldialog_entrypoint_0();
    menu->unk1C_17 = 0;
    gcnewoption_entrypoint_40(menu, 0x2C, 0x1C, 0x32, 1.0f, 1.0f);
    menu->controller = 0;
    menu->unk18 = 0.0f;
    for (i = 0; i < 30; i++) {
        menu->values[i] = 0;
        menu->texts[i] = -1;
        menu->colors[i][0] = 0xFF;
        menu->colors[i][1] = 0xFF;
        menu->colors[i][2] = 0xFF;
        menu->portraits[i] = ZOOMBOX_SPRITE_0C_BANJO;
        menu->unk218[i] = 0;
    }
}

// Destroys the menu and frees its local storage.
void gcnewoption_entrypoint_6(Actor *owner, s16 storage_slot)
{
    gcnewoption_entrypoint_7(actor_getAdditionalMem(owner, storage_slot));
    actor_reallocAdditionalMem(owner, storage_slot, 0);

}

// Destroys the boxes and releases the string table.
void gcnewoption_entrypoint_7(NewOptionMenu *menu)
{
    if (menu->state != 0xD || menu->title != NULL) {
        func_8080103C_gcnewoption(menu);
    }

    _gldbstring_free(menu->strings_id);
}

void gcnewoption_entrypoint_8(NewOptionMenu* arg0, s32 arg1) {
	arg0->count = arg1;
}

void gcnewoption_entrypoint_9(NewOptionMenu* arg0, s32 arg1) {
	arg0->item_count = arg1;
}

void gcnewoption_entrypoint_10(NewOptionMenu* arg0, s32 arg1) {
	arg0->unk1C_24 = arg1;
}

void gcnewoption_entrypoint_11(NewOptionMenu* arg0) {
	arg0->state = 1;
}

// Creates the item zoomboxes and the title zoombox.
void func_80800D28_gcnewoption(NewOptionMenu *menu)
{
    s32 i;

    for (i = 0; i < menu->count; i++) {
        menu->boxes[i] = _gczoombox_entrypoint_5(
            (i + 1) * menu->spacing + menu->y, menu->portraits[i], 2,
            menu->unk1C_17, 0);
        _gczoombox_entrypoint_41(menu->boxes[i], 45.0f);
        _gczoombox_entrypoint_42(menu->boxes[i], 0.3f);
        _gczoombox_entrypoint_26(menu->boxes[i], menu->x, menu->scale,
                                 menu->width, 0);
        _gczoombox_entrypoint_44(menu->boxes[i], menu->unk1C_23);
        _gczoombox_entrypoint_23(menu->boxes[i], menu->silent == 0);

        if (menu->unk1C_21) {
            _gczoombox_entrypoint_20(menu->boxes[i], 100.0f, 0, 2, 0.1f, 0, 0);
        }

        if (menu->unk1C_24 == 3) {
            _gczoombox_entrypoint_41(menu->boxes[i], 1000.0f);
            _gczoombox_entrypoint_21(menu->boxes[i], 0);
        }

        menu->box_y[i] = (i + 1) * menu->spacing;
        menu->box_color[i][0] = menu->box_color[i][1] = menu->box_color[i][2] = 255;
        menu->box_text[i] = -1;
        menu->box_portraits[i] = menu->portraits[i];
    }
    if (menu->unk1C_24 == 3) {
        menu->selected = -1;
    } else {
        menu->selected = 0;
    }
    menu->first = 0;
    menu->unk1C_29 = 0;
    if (menu->unk1C_28) {
        menu->title = NULL;
    } else {
        menu->title = _gczoombox_entrypoint_5(0x1C, menu->title_portrait, 0, 0, 0);

        if (!menu->unk1C_20) {
            menu->unk1C_18 = 1;
            _gczoombox_entrypoint_8(menu->title,
                                    _gldbstring_entrypoint_1(menu->strings, menu->title_text));
        }

        _gczoombox_entrypoint_23(menu->title, menu->silent == 0);

        if (menu->unk1C_21) {
            _gczoombox_entrypoint_20(menu->title, 30.0f, 0, 2, 0.1f, 0, 0);
        }
    }
    func_80802A9C_gcnewoption(menu);
}

// Destroys the item and title zoomboxes.
void func_8080103C_gcnewoption(NewOptionMenu *menu)
{
    s32 i;
    for (i = 0; i < menu->count; i++) {
        if (menu->boxes[i]) {
            _gczoombox_entrypoint_0(menu->boxes[i]);
            menu->boxes[i] = NULL;
            menu->box_state[i] = -1;
        }
    }
    if (menu->title) {
        _gczoombox_entrypoint_0(menu->title);
        menu->title = NULL;
        menu->title_state = 0xFF;
    }
}

// Plays the portrait voice of an item.
void func_808010E0_gcnewoption(NewOptionMenu *menu, s32 item)
{
    if (menu->silent == 0) {
        _gczoomboxdata_entrypoint_0(menu->portraits[item]);
    }
}

// Moves the selection up with wrap-around; returns 1 if it moved.
s32 func_80801114_gcnewoption(NewOptionMenu *menu)
{
    if (menu->selected <= 0) {
        return 0;
    }
    menu->selected--;
    if (func_80800038_gcnewoption(menu, menu->selected) == -1) {
        menu->first--;
        menu->first_box--;

        if (menu->first_box < 0) {
            menu->first_box = menu->count - 1;
        }
    }
    return 1;
}

// Moves the selection down with wrap-around; returns 1 if it moved.
int func_80801190_gcnewoption(NewOptionMenu *menu)
{
    if (menu->selected >= menu->item_count - 1)
        return 0;
    menu->selected++;
    if (func_80800038_gcnewoption(menu, menu->selected) == -1) {
        menu->first++;
        menu->first_box++;
        if (menu->first_box >= menu->count)
            menu->first_box = 0;
    }
    return 1;
}

void gcnewoption_entrypoint_12(NewOptionMenu *menu, u32 item, s16 value)
{
    if (menu->texts[item] != value) {
        menu->texts[item] = value;
    }
}

void gcnewoption_entrypoint_13(NewOptionMenu *menu, s32 item, s16 *color)
{
    if (((color[0] != menu->colors[item][0]) ||
         (color[1] != menu->colors[item][1])) ||
        (color[2] != menu->colors[item][2])) {
        menu->colors[item][0] = color[0];
        menu->colors[item][1] = color[1];
        menu->colors[item][2] = color[2];
    }
}

void gcnewoption_entrypoint_14(NewOptionMenu* arg0, s16 arg1, s16 arg2, s16 arg3, f32 arg4) {
	arg0->title_text = arg1;
	arg0->unk28 = arg2;
	arg0->unk2A = arg3;
	arg0->unk2C = arg4;
	arg0->unk30 = arg4;
}

// Plays the sound for a toggle value (0, 1 or -1).
void func_808012C8_gcnewoption(s32 value)
{
    s32 sfx_id;
    sfx_id = 0;
    switch (value) {
        case 0:
            sfx_id = 0x96;
            break;

        case 1:
            sfx_id = 0x97;
            break;

        case -1:
            sfx_id = 0xf;
    }

    if (sfx_id != 0) {
        comusic_playTrack(sfx_id);
    }
}

// Default menu callback: event 1 toggles the item's value.
void gcnewoption_entrypoint_15(Unk80132ED0 *marker, NewOptionMenu *menu, s32 item, s32 event)
{
    if (event == 1) {
        switch (menu->values[item]) {
            case 0:
                menu->values[item] = 1;
                menu->callback2(menu->marker, menu, item, event);
                break;

            case 1:
                menu->values[item] = 0;
                menu->callback2(menu->marker, menu, item, event);
                break;

            case -1:
                menu->callback2(menu->marker, menu, item, event);
        }

        func_808012C8_gcnewoption(menu->values[item]);
        return;
    }
    menu->callback2(menu->marker, menu, item, event);
}

void gcnewoption_entrypoint_16(Unk80132ED0 *marker, NewOptionMenu *menu, s32 item, s32 event)
{
    if (event != 1) {
        menu->callback2(menu->marker, menu, item, event);
    }
}

s32 gcnewoption_entrypoint_17(NewOptionMenu *menu, unsigned int item)
{
    return menu->values[item] == 0;
}

int gcnewoption_entrypoint_18(NewOptionMenu *menu, int item)
{
    return menu->values[item] == 1;
}

int gcnewoption_entrypoint_19(NewOptionMenu *menu, int item)
{
    return !(menu->values[item] + 1);
}

int gcnewoption_entrypoint_20(NewOptionMenu *menu, int item)
{
    return menu->values[item];
}

void gcnewoption_entrypoint_21(NewOptionMenu *menu, int item)
{
    menu->values[item] = 0;
}

void gcnewoption_entrypoint_22(NewOptionMenu *menu, int item)
{
    menu->values[item] = 1;
}

void gcnewoption_entrypoint_23(NewOptionMenu *menu, int item)
{
    menu->values[item] = -1;
}

void gcnewoption_entrypoint_24(NewOptionMenu *menu, s32 item, s32 value)
{
    menu->values[item] = value;
}

void gcnewoption_entrypoint_25(NewOptionMenu *menu, s32 flag)
{
    if (!(flag == 0)) {
        menu->unk1C_22 = 0;
    } else {
        menu->unk1C_22 = 1;
    }
}

void gcnewoption_entrypoint_26(NewOptionMenu *menu, s32 flag)
{
    s32 i;
    s32 box;

    if (flag) {
        menu->unk1C_23 = 0;
    } else {
        menu->unk1C_23 = 1;
    }
    for (i = 0; i < menu->count; i++) {
        box = func_80800000_gcnewoption(menu, i);

        if (menu->boxes[box]) {
            _gczoombox_entrypoint_44(menu->boxes[box], flag ? 0 : 1);
        }
    }
}

void gcnewoption_entrypoint_27(NewOptionMenu *menu, s32 item, s32 value)
{
    s32 box;
    s32 slot;

    menu->unk218[item] = value;
    slot = func_80800038_gcnewoption(menu, item);
    func_80800000_gcnewoption(menu, slot);
    if (slot != -1) {
        box = func_80800000_gcnewoption(menu, slot);

        if (menu->boxes[box] != 0) {
            _gczoombox_entrypoint_40(menu->boxes[box], value);
        }
    }
}

// Starts the closing animation of the title and all item boxes.
void gcnewoption_entrypoint_28(NewOptionMenu *menu)
{
    s32 i;
    gcnewoption_entrypoint_42(menu, 0.1f);
    menu->unk1C_21 = 1;
    if (menu->title)
        _gczoombox_entrypoint_20(menu->title, 30.0f, 0, 2, 0.1f, 0, 0);
    for (i = 0; i < menu->count; i++) {
        if (menu->boxes[i])
            _gczoombox_entrypoint_20(menu->boxes[i], 100.0f, 0, 2,
                                     0.1f, 0, 0);
    }
}

void gcnewoption_entrypoint_29(NewOptionMenu* arg0, s32 arg1) {
	arg0->unk1C_19 = arg1;
}

void gcnewoption_entrypoint_30(NewOptionMenu *menu, s16 *exclude)
{
    s16 chosen[30];
    s32 i;
    s32 candidate;
    u16 key;
    s32 unique;
    s32 j;

    for (i = 0; i < menu->item_count; i++) {
        unique = 0;
        do {
            candidate = rand_iBounded(12, 210);
            if (_gczoomboxdata_entrypoint_6(candidate)) {
                key = _gczoomboxdata_entrypoint_5(candidate);
                if (_gczoomboxdata_entrypoint_5(menu->title_portrait) != key) {
                    unique = 1;
                    if (exclude) {
                        for (j = 0; exclude[j] != -1; j++) {
                            if (_gczoomboxdata_entrypoint_5(exclude[j]) == key) {
                                unique = 0;
                                break;
                            }
                        }
                    }
                    if (unique) {
                        for (j = i - 1; j >= 0; j--) {
                            if (_gczoomboxdata_entrypoint_5(chosen[j]) == key) {
                                unique = 0;
                                break;
                            }
                        }
                    }
                }
            }
        } while (!unique);
        gcnewoption_entrypoint_31(menu, i, (s16) candidate);
        chosen[i] = candidate;
    }
}

void gcnewoption_entrypoint_31(NewOptionMenu *menu, s32 item, s16 portrait)
{
    menu->portraits[item] = portrait;
}

void gcnewoption_entrypoint_32(NewOptionMenu *menu, s16 title_portrait)
{
    menu->title_portrait = title_portrait;
    _gczoombox_entrypoint_37(menu->title, title_portrait);
}

void gcnewoption_entrypoint_33(NewOptionMenu *menu)
{
    s32 i;
    struct ZoomBox *box;
    menu->silent = 1;
    if (menu->title != NULL) {
        _gczoombox_entrypoint_23(menu->title, 0);
    }
    for (i = 0; i < menu->count; i++) {
        box = menu->boxes[i];
        _gczoombox_entrypoint_23(box, 0);
    }
}

// Replaces the title text.
void gcnewoption_entrypoint_34(NewOptionMenu *menu, u32 text_id)
{
    if (menu->title != NULL) {
        _gczoombox_entrypoint_32(menu->title);
        _gczoombox_entrypoint_8(
            menu->title,
            _gldbstring_entrypoint_1(menu->strings, (s16) text_id));
        menu->unk1C_18 = 1;
        menu->unk30 = menu->unk2C;
    }
}

// Updates and draws the item boxes and the title box.
void func_808019D0_gcnewoption(NewOptionMenu *menu)
{
    s32 selected_slot;
    s32 slot;
    s32 box;
    s32 item;
    ZoomBox *title;
    s32 title_state;
    if (!menu->unk1C_22) {
        selected_slot = func_80800038_gcnewoption(menu, menu->selected);
        for (slot = 0; slot < menu->count; slot++) {
            box = func_80800000_gcnewoption(menu, slot);
            item = func_80800070_gcnewoption(menu, slot);
            func_808027DC_gcnewoption(menu, slot);

            if (menu->unk1C_19) {
                _gczoombox_entrypoint_40(menu->boxes[box], selected_slot == slot ? 1 : 0);
            } else {
                _gczoombox_entrypoint_40(menu->boxes[box], menu->unk218[item]);
            }
            if (selected_slot == slot && !_gczoombox_entrypoint_22(menu->boxes[box])) {
                func_808010E0_gcnewoption(menu, item);
            }
            _gczoombox_entrypoint_21(menu->boxes[box], selected_slot == slot);
            _gczoombox_entrypoint_4(menu->boxes[box]);
        }
        func_80801B5C_gcnewoption(menu);
    }
    if (menu->title != 0) {
        title = menu->title;
        title_state = _gczoombox_entrypoint_3(menu->title);
        _gczoombox_entrypoint_4(title);
        if (menu->state == 3 || menu->state == 4 || menu->state == 5) {
            menu->title_state = title_state;
        }
    }
    menu->language = _gldialog_entrypoint_0();
}

// Slides each item box toward its slot position and fades boxes that wrap around.
void func_80801B5C_gcnewoption(NewOptionMenu *menu)
{
    s32 i;
    s32 box;
    f32 target_y;
    f32 diff;
    f32 limit;
    s16 alpha_in;
    s16 alpha_out;

    for (i = 0; i < menu->count; i++) {
        box = func_80800000_gcnewoption(menu, i);
        target_y = i + 1;
        target_y *= menu->spacing;
        limit = menu->spacing * 1.9f;
        diff = target_y - menu->box_y[box];
        if (limit < diff) {
            menu->box_y[box] =
                (menu->count + 1) * menu->spacing;
            _gczoombox_entrypoint_28(menu->boxes[box], 0);
            menu->unk34 = 255;
        } else if (diff < -limit) {
            menu->box_y[box] = 0.0f;
            _gczoombox_entrypoint_28(menu->boxes[box], 0);
            menu->unk34 = 255;
        }
        if (menu->unk34 >= 20.0f) {
            menu->unk34 -= 20.0f;
        }
        if (menu->spacing * 0.66f < menu->box_y[box] &&
            menu->box_y[box] <
                menu->spacing * ((f32) menu->count + 0.66f)) {
            alpha_in = _gczoombox_entrypoint_29(menu->boxes[box]);
            if (alpha_in < 236) {
                _gczoombox_entrypoint_28(menu->boxes[box], (s16) (alpha_in + 20));
            }
        } else {
            alpha_out = _gczoombox_entrypoint_29(menu->boxes[box]);
            if (alpha_out >= 20) {
                _gczoombox_entrypoint_28(menu->boxes[box], (s16) (alpha_out - 20));
            }
        }
        if (target_y != menu->box_y[box]) {
            if (target_y < menu->box_y[box]) {
                menu->box_y[box] -= 4.0f;

                if (menu->box_y[box] <= target_y) {
                    menu->box_y[box] = target_y;
                } else {
                    menu->unk1C_31 = 1;
                }
            } else if (menu->box_y[box] < target_y) {
                menu->box_y[box] += 4.0f;
                if (target_y <= menu->box_y[box]) {
                    menu->box_y[box] = target_y;
                } else {
                    menu->unk1C_31 = 1;
                }
            }
            _gczoombox_entrypoint_38(menu->boxes[box],
                                     (s32) (menu->y + menu->box_y[box]));
        }
    }
}

// Runs the open animation of the boxes; returns 1 once all of them are open.
s32 func_80801E68_gcnewoption(NewOptionMenu *menu)
{
    s32 i;
    s32 all_ready;
    s32 box_state;
    s32 title_state;

    all_ready = 1;
    for (i = 0; i < menu->count; i++) {
        box_state = _gczoombox_entrypoint_3(menu->boxes[i]);
        switch (box_state) {
            case 0:
                if (i == 0) {
                    if ((menu->title == 0) ||
                        (_gczoombox_entrypoint_3(menu->title) == 1) ||
                        (_gczoombox_entrypoint_3(menu->title) == 2) ||
                        (_gczoombox_entrypoint_3(menu->title) == 3) ||
                        (timer_reachedZero(&menu->title_timer) != 0)) {
                        _gczoombox_entrypoint_9(menu->boxes[i]);
                        if (menu->box_timer[i] == 0.0f) {
                            menu->box_timer[i] =
                                menu->unk18;
                        }
                    }
                } else if ((_gczoombox_entrypoint_3(menu->boxes[i - 1]) == 1) ||
                           (_gczoombox_entrypoint_3(menu->boxes[i - 1]) == 2) ||
                           (_gczoombox_entrypoint_3(menu->boxes[i - 1]) == 3) ||
                           (timer_reachedZero(&menu->box_timer[i - 1]) != 0)) {
                    _gczoombox_entrypoint_9(menu->boxes[i]);

                    if (menu->box_timer[i] == 0.0f) {
                        menu->box_timer[i] = menu->unk18;
                    }
                }
                break;
            case 1:
                _gczoombox_entrypoint_11(menu->boxes[i]);
                menu->box_state[i] = box_state;
                break;
            case 2:;
            case 3:
                menu->box_state[i] = box_state;
        }
        if (menu->box_state[i] <= 0) {
            all_ready = 0;
        }
    }
    if (menu->title != 0) {
        title_state = _gczoombox_entrypoint_3(menu->title);
        switch (title_state) {
            case 2:;
            case 3:
                break;
            case 0:
                all_ready = 0;
                if (title_state != menu->title_state) {
                    _gczoombox_entrypoint_9(menu->title);
                    _gczoombox_entrypoint_11(menu->title);
                    if (menu->title_timer == 0.0f) {
                        menu->title_timer =
                            menu->unk18;
                    }
                }
        }
        menu->title_state = (u8) title_state;
    }
    return all_ready;
}

s32 func_808020C4_gcnewoption(NewOptionMenu *menu)
{
        s32 i;
        s32 box_state;
        s32 all_settled = 1;
        s32 any_active = 0;
        s32 title_probe;
        s32 state;
        s32 title_state;

        for (i = 0; i < menu->count; i++) {
            box_state = _gczoombox_entrypoint_3(menu->boxes[i]);
            if (box_state == 0 || box_state == 2 || box_state == 3) {
                any_active = 1;
            }
        }
        if (menu->title) {
            title_probe = _gczoombox_entrypoint_3(menu->title);
            switch (title_probe) {
                case 0:
                case 2:
                case 3:
                    any_active = 1;
            }
        }
        for (i = 0; i < menu->count; i++) {
            state = _gczoombox_entrypoint_3(menu->boxes[i]);
            switch (state) {
                case 0:
                case 2:
                case 3:
                    all_settled = 0;
                    if (state != menu->box_state[i]) {
                        _gczoombox_entrypoint_33(menu->boxes[i]);
                    }
                    menu->box_state[i] = state;
                    break;
                case 4:
                    all_settled = 0;
                    if (!any_active) {
                        if (state != menu->box_state[i]) {
                            _gczoombox_entrypoint_10(menu->boxes[i]);
                        }
                        menu->box_state[i] = state;
                    }
                    break;
                case 5:
                    menu->box_state[i] = state;
                    break;
                default:
                    menu->box_state[i] = state;
            }
        }
        if (menu->title) {
            title_state = _gczoombox_entrypoint_3(menu->title);
            switch (title_state) {
                case 6:
                    break;
                case 0:
                case 2:
                case 3:
                    all_settled = 0;
                    if (title_state != menu->title_state) {
                        _gczoombox_entrypoint_33(menu->title);
                    }
                    break;
                case 4:
                    all_settled = 0;
                    if (title_state != menu->title_state) {
                        _gczoombox_entrypoint_10(menu->title);
                    }
            }
            menu->title_state = title_state;
        }
        return all_settled;
    }

s32 func_808022E0_gcnewoption(NewOptionMenu *menu)
{
        s32 i;
        s32 slot;
        s32 state;
        s32 settled = 1;

        for (i = 0; i < menu->count; i++) {
            if (func_80800070_gcnewoption(menu, i) != menu->selected) {
                slot = func_80800000_gcnewoption(menu, i);
                state = _gczoombox_entrypoint_3(menu->boxes[slot]);
                switch (state) {
                    case 0:
                    case 2:
                    case 3:
                        settled = 0;
                        if (state != menu->box_state[slot]) {
                            _gczoombox_entrypoint_12(menu->boxes[slot]);
                            _gczoombox_entrypoint_10(menu->boxes[slot]);
                        }
                        break;
                    case 4:
                        if (state != menu->box_state[slot]) {
                            _gczoombox_entrypoint_10(menu->boxes[slot]);
                        }
                        break;
                    case 5:
                        break;
                    default:
                        break;
                }
                menu->box_state[slot] = state;
            }
        }
        return settled;
    }

s32 func_8080241C_gcnewoption(NewOptionMenu *menu)
{
        s32 i;
        s32 slot;
        s32 state;
        s32 settled = 1;
        for (i = 0; i < menu->count; i++) {
            if (func_80800070_gcnewoption(menu, i) != menu->selected) {
                slot = func_80800000_gcnewoption(menu, i);
                state = _gczoombox_entrypoint_3(menu->boxes[slot]);
                switch (state) {
                    case 0:
                    case 2:
                    case 3:
                        settled = 0;
                        if (state != menu->box_state[slot]) {
                            _gczoombox_entrypoint_33(menu->boxes[slot]);
                            menu->box_text[slot] = -1;
                        }
                        break;
                    case 4:
                    case 5:
                        break;
                    default:
                        break;
                }
                menu->box_state[slot] = state;
            }
        }
        return settled;
    }

int func_80802534_gcnewoption(NewOptionMenu *menu)
    {
        s32 i;
        s32 slot;
        s32 state;
        s32 settled = 1;
        for (i = 0; i < menu->count; i++) {
            if (func_80800070_gcnewoption(menu, i) != menu->selected) {
                slot = func_80800000_gcnewoption(menu, i);
                state = _gczoombox_entrypoint_3(menu->boxes[slot]);
                switch (state) {
                    case 0:
                        settled = 0;
                        if (state != menu->box_state[slot]) {
                            _gczoombox_entrypoint_9(menu->boxes[slot]);
                            _gczoombox_entrypoint_11(menu->boxes[slot]);
                        }
                        break;
                    case 4:
                        settled = 0;
                        if (state != menu->box_state[slot])
                            _gczoombox_entrypoint_11(menu->boxes[slot]);
                        break;
                    case 2:
                        break;
                }
                menu->box_state[slot] = state;
            }
        }
        return settled;
    }

s32 func_80802674_gcnewoption(NewOptionMenu *menu)
{
        s32 settled;
        s32 slot;
        s32 state;

        settled = 1;
        slot = func_80800000_gcnewoption(
            menu, func_80800038_gcnewoption(menu, menu->selected));
        state = _gczoombox_entrypoint_3(menu->boxes[slot]);
        switch (state) {
            case 0:
            case 3:
                if (state != menu->box_state[slot]) {
                    _gczoombox_entrypoint_34(menu->boxes[slot]);
                }
                settled = 0;
                break;
            case 4:
                if (state != menu->box_state[slot]) {
                    _gczoombox_entrypoint_10(menu->boxes[slot]);
                }
                settled = 0;
                break;
            case 5:
            case 6:
                break;
            default:
                break;
        }
        menu->box_state[slot] = state;
        if (menu->title) {
            state = _gczoombox_entrypoint_3(menu->title);
            switch (state) {
                case 0:
                case 2:
                case 3:
                case 6:
                    settled = 0;
                    if (state != menu->title_state) {
                        _gczoombox_entrypoint_34(menu->title);
                    }
                    break;
                case 4:
                    settled = 0;
                    if (state != menu->title_state) {
                        _gczoombox_entrypoint_10(menu->title);
                    }
            }
            menu->title_state = state;
        }
        return settled;
    }

// Refreshes a visible item box when its entry's text, colour or font changed.
void func_808027DC_gcnewoption(NewOptionMenu *menu, s32 index)
{
    s32 entry;
    s32 slot;
    s32 text_id;
    s32 unk_0;
    entry = func_80800070_gcnewoption(menu, index);
    slot = func_80800000_gcnewoption(menu, index);
    text_id = menu->texts[entry];
    unk_0 = _gldialog_entrypoint_0();
    if (text_id != menu->box_text[func_80800000_gcnewoption(menu, index)] ||
        menu->box_color[slot][0] != menu->colors[entry][0] ||
        menu->box_color[slot][1] != menu->colors[entry][1] ||
        menu->box_color[slot][2] != menu->colors[entry][2] ||
        menu->box_portraits[slot] != menu->portraits[entry] || unk_0 != menu->language) {
        _gczoombox_entrypoint_32(menu->boxes[slot]);
        _gczoombox_entrypoint_27(menu->boxes[slot], menu->colors[entry]);
        _gczoombox_entrypoint_8(menu->boxes[slot],
                                _gldbstring_entrypoint_1(menu->strings, (s16) text_id));
        _gczoombox_entrypoint_40(menu->boxes[slot], menu->unk218[entry]);
        _gczoombox_entrypoint_36(menu->boxes[slot], menu->portraits[entry]);
        menu->box_text[slot] = text_id;
        menu->box_color[slot][0] = menu->colors[entry][0];
        menu->box_color[slot][1] = menu->colors[entry][1];
        menu->box_color[slot][2] = menu->colors[entry][2];
        menu->box_portraits[slot] = menu->portraits[entry];
    }
}

void func_80802998_gcnewoption(NewOptionMenu *menu)
    {
        s16 next_index;

        if (menu->title && (menu->unk28 || menu->unk2A)) {
            if (menu->unk30 <= 0.0f) {
                next_index = menu->title_text + 1;
                if (menu->unk2A < next_index) {
                    next_index = menu->unk28 - 1;
                }
                _gczoombox_entrypoint_32(menu->title);
                _gczoombox_entrypoint_8(menu->title,
                                        _gldbstring_entrypoint_1(menu->strings, next_index));
                menu->unk1C_18 = 1;
                menu->title_text = next_index;
                menu->unk30 = menu->unk2C;
            } else if (_gczoombox_entrypoint_3(menu->title) == 3) {
                menu->unk30 -= time_getDelta();
            }
        }
    }

// Resets the cached box states.
void func_80802A9C_gcnewoption(NewOptionMenu *menu)
{
    s32 i;
    for (i = 0; i < menu->count; i++) {
        menu->box_state[i] = -1;
    }
    menu->title_state = 0xFF;
}

void gcnewoption_entrypoint_35(Unk80132ED0 *param_0, NewOptionMenu *param_1, s32 param_2, s32 param_3)
    {
        union {
            struct {
                s16 local_0;
                s16 local_1;
            } local_0;
            s32 local_1;
        } packed;

        packed.local_0.local_0 = param_2;
        packed.local_0.local_1 = param_3;
        event_setPointer(param_1);
        event_sendToActorByMarker(param_0, EVENT_20_OPTION_MENU_CALLBACK, packed.local_1);
    }

void gcnewoption_entrypoint_36(NewOptionMenu* arg0) {
	arg0->unk1C_28 = 1;
}

void func_80802B24_gcnewoption(NewOptionMenu* arg0, s32 arg1)
{
	if (arg1 != 0)
	{
		arg0->unk1C_27 = 1;
		return;
	}
	arg0->unk1C_27 = 0;
}

u32 gcnewoption_entrypoint_37(NewOptionMenu *menu, u32 on)
    {
        s16 *state_ptr;
        if ((menu->state == 5) ||
            (menu->state == 4)) {
            state_ptr = &menu->state;
            if (on != 0) {
                menu->unk1C_29 = 1;
            } else {
                menu->unk1C_29 = 0;
            }
            func_80802A9C_gcnewoption(menu);
            *state_ptr = 6;
            return 1;
        }
        return 0;
    }

s32 gcnewoption_entrypoint_38(NewOptionMenu *menu, s32 param_1)
    {
        s32 slot;
        s16 state;
        state = menu->state;
        if ((state == 5) || (state == 0xA)) {
            slot = func_80800000_gcnewoption(
                menu, func_80800038_gcnewoption(menu, menu->selected));
            func_80802A9C_gcnewoption(menu);
            menu->state = 9;
            func_80802B24_gcnewoption(menu, 1);
            if (param_1 != 0) {
                _gczoombox_entrypoint_41(menu->boxes[slot], 1000.0f);
            }
            return 1;
        }
        return 0;
    }

s32 gcnewoption_entrypoint_39(NewOptionMenu *menu)
    {
        s32 slot;
        if (menu->state == 5 || menu->state == 9) {
            slot = func_80800000_gcnewoption(
                menu, func_80800038_gcnewoption(menu, menu->selected));
            func_80802A9C_gcnewoption(menu);
            menu->state = 10;
            _gczoombox_entrypoint_41(menu->boxes[slot], 45.0f);
            return 1;
        }
        return 0;
    }

void gcnewoption_entrypoint_40(NewOptionMenu* arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5) {
	arg0->x = arg1;
	arg0->y = arg2;
	arg0->spacing = arg3;
	arg0->scale = arg4;
	arg0->width = arg5;
}

// HEADER-CHANGE: include/gc/newoption.h declares gcnewoption_entrypoint_41 (and _gcnewoption_entrypoint_41)
// with an s32 second parameter (was u8); the target does not mask it on entry.
// Selects entry `index` and centres it in the visible window.
void gcnewoption_entrypoint_41(NewOptionMenu *menu, s32 index)
{
    menu->selected = index;
    menu->first_box = 0;
    menu->first = index - (menu->count - 1) / 2;
    if (menu->first < 0)
        menu->first = 0;
    if (menu->first > menu->item_count - menu->count) {
        menu->first = menu->item_count - menu->count;
    }
    func_808010E0_gcnewoption(menu, index);
}

void gcnewoption_entrypoint_42(NewOptionMenu* arg0, f32 arg1) {
	arg0->unk18 = arg1;
}

s32 gcnewoption_entrypoint_43(NewOptionMenu *menu, s32 param_1, s32 param_2)
    {
        s32 slot;

        slot = func_80800038_gcnewoption(menu, param_1);
        if (slot != -1) {
            slot = func_80800000_gcnewoption(menu, slot);
            _gczoombox_entrypoint_21(menu->boxes[slot], param_2);
            return 1;
        }
        return 0;
    }

void gcnewoption_entrypoint_44(NewOptionMenu *menu, s32 param_1)
    {
        menu->unk1C_20 = param_1;
        if (param_1) {
            _gczoombox_entrypoint_20(menu->title, 0.0f, 0, 2, 0.1f, 0, 0);
        } else {
            if (!menu->unk1C_18) {
                _gczoombox_entrypoint_32(menu->title);
                _gczoombox_entrypoint_8(menu->title, _gldbstring_entrypoint_1(
                                                            menu->strings, menu->title_text));
                menu->unk1C_18 = 1;
            }
            if (menu->unk1C_21) {
                _gczoombox_entrypoint_20(menu->title, 30.0f, 0, 2, 0.1f, 0, 0);
            } else {
                _gczoombox_entrypoint_20(menu->title, 15.0f, 0, 2, 0.1f, 0, 0);
            }
        }
    }

s32 gcnewoption_entrypoint_45(NewOptionMenu* arg0) {
	return arg0->selected;
}

void gcnewoption_entrypoint_46(NewOptionMenu* arg0, s32 arg1) {
	arg0->controller = arg1;
}

s32 gcnewoption_entrypoint_47(NewOptionMenu* arg0) {
	return arg0->title_state == 3;
}

int gcnewoption_entrypoint_48(NewOptionMenu* arg0) {
	return arg0->state >= 3 && arg0->state < 0xB;
}

void gcnewoption_entrypoint_49(NewOptionMenu* arg0, s32 arg1) {
	arg0->unk1C_17 = arg1;
}