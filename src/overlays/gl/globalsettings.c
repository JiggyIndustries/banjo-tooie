#include "gl/globalsettings.h"

s16 D_80800560_glglobalsettings[4][2] = {{1, 4}, {2, 4}, {3, 4}, {4, 4}};

void glglobalsettings_entrypoint_0(void)
{
    glglobalsettings_entrypoint_4(FALSE);
    glglobalsettings_entrypoint_6(0, 0);
    glglobalsettings_entrypoint_8(1);
}

void func_80800034_glglobalsettings(void)
{
    s32 x;
    s32 y;

    glglobalsettings_entrypoint_4(settings_isWideScreenEnabled());
    glglobalsettings_entrypoint_8(glglobalsettings_entrypoint_7());
    glglobalsettings_entrypoint_5(&x, &y);
    glglobalsettings_entrypoint_6(x, y);
}

u8* func_80800084_glglobalsettings(void)
{
    return heap_alloc(0x80);
}

s32 func_808000A4_glglobalsettings(s32 slot, u8* buffer)
{
    s32 tries;
    s32 ret;

    tries = 3;
    do {
        ret = _glgamestore_entrypoint_1(slot, buffer);
    } while (ret != 0 && --tries != 0);
    if (ret != 0) {
        _glglobaldata_entrypoint_4(buffer);
    }
    return ret;
}

void func_80800114_glglobalsettings(s32 slot)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (i != slot) {
            _glgamestore_entrypoint_5(i);
        }
    }
}

s32 func_80800168_glglobalsettings(u8** buffer)
{
    u8* tmp;
    u8* swap;
    s32 found;
    s32 count;
    s32 i;

    tmp = func_80800084_glglobalsettings();
    found = -1;
    for (i = 0, count = 0; i < 2; i++) {
        if (func_808000A4_glglobalsettings(i, tmp) == 0) {
            count++;
            found = i;
            swap = tmp;
            tmp = *buffer;
            *buffer = swap;
        }
    }
    if (count >= 2) {
        func_80800114_glglobalsettings(found);
    }
    heap_free(tmp);
    return found;
}

void glglobalsettings_entrypoint_1(void)
{
    s32 slot;
    u8* buffer;

    buffer = func_80800084_glglobalsettings();
    slot = func_80800168_glglobalsettings(&buffer);
    if (slot == -1) {
        glglobalsettings_entrypoint_0();
    } else {
        _glglobaldata_entrypoint_2(buffer);
        func_80800034_glglobalsettings();
    }
    heap_free(buffer);
}

s32 func_80800278_glglobalsettings(s32 slot, u8* buffer)
{
    u8* tmp;
    s32 ret;
    s32 tries;

    tries = 3;
    tmp = func_80800084_glglobalsettings();
    do {
        ret = _glgamestore_entrypoint_3(slot, buffer);
        if (ret == 0) {
            func_808000A4_glglobalsettings(slot, tmp);
        }
    } while (ret != 0 && --tries != 0);
    heap_free(tmp);
    return ret;
}

// Saves the global settings if they changed, to the slot the last save didn't use.
s32 glglobalsettings_entrypoint_2(void)
{
    s32 ret;
    s32 found;
    s32 i;
    u8* buffer;

    if (!flag_getValue(FLAG5_D54_IF_GLOBALFLAGS_CHANGED)) {
        return 0;
    }
    buffer = func_80800084_glglobalsettings();
    found = func_80800168_glglobalsettings(&buffer);
    _glglobaldata_entrypoint_3(buffer);
    for (i = 0; i < 2; i++) {
        if (i != found) {
            break;
        }
    }
    ret = func_80800278_glglobalsettings(i, buffer);
    if (ret == 0) {
        func_80800114_glglobalsettings(i);
        flag_setValueFalse(FLAG5_D54_IF_GLOBALFLAGS_CHANGED);
    }
    heap_free(buffer);
    return ret;
}

// glglobalsettings_entrypoint_3
s32 settings_isWideScreenEnabled(void)
{
    return flag_getValue(GFLAG_BB9_WIDESCREEN_ENABLED);
}

// Turns widescreen on or off and records it in the global settings.
void glglobalsettings_entrypoint_4(s32 enabled)
{
    set_widescreen(enabled);
    flag_setValue(GFLAG_BB9_WIDESCREEN_ENABLED, enabled ? TRUE : FALSE);
}

void glglobalsettings_entrypoint_5(s32* x, s32* y)
{
    *x = flag_getMultipleValue(GFLAG_BBA_SCREEN_ALIGN_X_1, 6) - 32;
    *y = flag_getMultipleValue(GFLAG_BC0_SCREEN_ALIGN_Y_1, 6) - 40;
}

void glglobalsettings_entrypoint_6(s32 x, s32 y)
{
    viMgr_setScreenOffset(x, y);
    x += 32;
    y += 40;
    if (x > 63) {
        x = 63;
    }
    if (y > 63) {
        y = 63;
    }
    flag_setMultipleValue(GFLAG_BBA_SCREEN_ALIGN_X_1, x, 6);
    flag_setMultipleValue(GFLAG_BC0_SCREEN_ALIGN_Y_1, y, 6);
}

// The speaker mode.
s32 glglobalsettings_entrypoint_7(void)
{
    return flag_getMultipleValue(GFLAG_BC6_SPEAKER_MODE_1, 2);
}

// Sets the speaker mode and the effects buses that go with it, and records it.
void glglobalsettings_entrypoint_8(s32 mode)
{
    audioManager_setSpeakerMode(D_80800560_glglobalsettings[mode][0]);
    audioManager_setFxBusMode(0, D_80800560_glglobalsettings[mode][1]);
    audioManager_setFxBusMode(1, D_80800560_glglobalsettings[mode][1]);
    flag_setMultipleValue(GFLAG_BC6_SPEAKER_MODE_1, mode, 2);
}
