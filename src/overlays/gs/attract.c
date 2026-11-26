#include "gs/attract.h"

extern GsAttractState D_80135470;
void func_808002A4_gsattract(s32 entry_index);

void func_80800274_gsattract(s32 mode);

GsAttractShot D_808003D0_gsattract[16] = {
    {335, 8, 1, 1, 0},
    {278, 7, 0, 1, 0},
    {314, 8, 0, 13, 0},
    {395, -1, 0, 0, 0},
    {235, 5, 1, 1, 0},
    {296, 8, 0, 1, 0},
    {185, 7, 0, 13, 0},
    {395, -1, 0, 0, 0},
    {282, 8, 1, 1, 0},
    {264, 8, 0, 7, 0},
    {230, 8, 0, 13, 0},
    {395, -1, 0, 0, 0},
    {244, 7, 1, 11, 0},
    {276, 6, 0, 18, 0},
    {423, 8, 0, 13, 0},
    {395, -1, 0, 0, 0},
};
// sAttractPlaylist's demos from their widescreen recordings.
GsAttractShot D_80800430_gsattract[16] = {
    {335, 7, 1, 1, 0},
    {278, 5, 0, 1, 0},
    {314, 7, 0, 13, 0},
    {395, -1, 0, 0, 0},
    {235, 6, 1, 1, 0},
    {296, 7, 0, 1, 0},
    {185, 6, 0, 13, 0},
    {395, -1, 0, 0, 0},
    {282, 4, 1, 1, 0},
    {264, 7, 0, 7, 0},
    {230, 7, 0, 13, 0},
    {395, -1, 0, 0, 0},
    {244, 5, 1, 11, 0},
    {276, 3, 0, 18, 0},
    {423, 6, 0, 13, 0},
    {395, -1, 0, 0, 0},
};
GsAttractMode D_80800490_gsattract[2] = {{344, 1, 0x10, D_808003D0_gsattract, 1}, {344, 1, 0x10, D_80800430_gsattract, 1}};

void gsattract_entrypoint_0(void)
{
    D_80135470.timer = 0.0f;
}

// Advances the demo timer and spawns the attract sprites; Start on pad 0 ends the demos.
void gsattract_entrypoint_1(void)
{
    f32 prev;

    prev = D_80135470.timer;
    if (func_800C95D4()) {
        D_80135470.timer += func_800D9004();
    }
    if ((D_80800490_gsattract[D_80135470.mode].unk8 & 1) &&
        6.0f <= D_80135470.timer && prev < 6.0f) {
        _chattract_entrypoint_1(controller_getError() ? 3 : 1);
    }
    if ((D_80800490_gsattract[D_80135470.mode].unk8 & 2) &&
        0.5f <= D_80135470.timer && prev < 0.5f) {
        _chattract_entrypoint_1(2);
    }
    if ((D_80800490_gsattract[D_80135470.mode].shots[D_80135470.shot].unk3 & 1) &&
        1.0f <= D_80135470.timer && prev < 1.0f) {
        _chattract_entrypoint_1(0);
    }
    if (func_800C95D4() && func_80015FA0(0)) {
        func_800A9C50();
    }
}

void gsattract_entrypoint_2(Gfx ** arg0) 
{
}
// Starts the next demo of the playlist, wrapping around at the end.
void gsattract_entrypoint_3(void)
{
    s32 next_entry;

    if (func_800A8264() == 0) {
        next_entry = D_80135470.shot + 1;
        if (next_entry >= D_80800490_gsattract[D_80135470.mode].shotCount) {
            next_entry = 0;
        }
        func_808002A4_gsattract(next_entry);
    }
}

// Leaves no playlist selected, so the next start begins at the first demo.
void gsattract_entrypoint_4(void)
{
    D_80135470.mode = 2;
}

// Selects a playlist and restarts it at the first entry.
void func_80800274_gsattract(s32 mode)
{
    D_80135470.mode = mode;
    D_80135470.shot = D_80800490_gsattract[(u8) mode].shotCount;
}

// Starts the demo entry of the current playlist.
void func_808002A4_gsattract(s32 entry_index)
{
    GsAttractShot *entry;
    GsAttractState *state;
    state = &D_80135470;
    state->shot = entry_index;
    entry = &D_80800490_gsattract[state->mode].shots[entry_index];
    // Negative type: plain warp instead of a demo.
    if (entry->unk2 < 0) {
        game_transitionToMapResettingLevel(entry->unk0, 1, 1);
    } else {
        func_800D3A14(entry->unk4);
        demo_playDemo(DEMO_2_ATTRACT, entry->unk0, entry->unk2);
    }
}

// Starts the attract demos of playlist mode.
void gsattract_entrypoint_5(s32 mode)
{
    if (!func_800A8264()) {
        if (widescreen_enabled) {
            mode = 1;
        }
        if (mode != D_80135470.mode) {
            func_80800274_gsattract(mode);
        }
        func_800FE4E4();
        func_800A9B84();
        func_800A9B8C(D_80800490_gsattract[D_80135470.mode].unk0, D_80800490_gsattract[D_80135470.mode].unk2);
        gsattract_entrypoint_3();
    }
}
