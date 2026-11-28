#include "gs/attract.h"

extern GsAttractState gAttractState;
void __gsattract_startEntry(s32 entry_index);

void __gsattract_selectPlaylist(s32 mode);

// D_808003D0_gsattract
GsAttractShot sAttractPlaylist[16] = {
    {MAP_14F_IOH_WOODED_HOLLOW, 8, 1, TRANSFORM_1_BK, 0},
    {MAP_116_TDL_INSIDE_MOUNTAIN, 7, 0, TRANSFORM_1_BK, 0},
    {MAP_13A_CCL_CENTRAL_CAVERN, 8, 0, TRANSFORM_D_MUMBO, 0},
    {MAP_18B_CS_STARTUP_INTRO, -1, 0, 0, 0},
    {MAP_EB_WW_HAUNTED_CAVERN, 5, 1, TRANSFORM_1_BK, 0},
    {MAP_128_HFP_ICY_SIDE, 8, 0, TRANSFORM_1_BK, 0},
    {MAP_B9_MT_PRISON_COMPOUND, 7, 0, TRANSFORM_D_MUMBO, 0},
    {MAP_18B_CS_STARTUP_INTRO, -1, 0, 0, 0},
    {MAP_11A_TDL_STOMPING_PLAINS, 8, 1, TRANSFORM_1_BK, 0},
    {MAP_108_GI_FLOOR_3, 8, 0, TRANSFORM_7_WASHING_MACHINE, 0},
    {MAP_E6_WW_STAR_SPINNER, 8, 0, TRANSFORM_D_MUMBO, 0},
    {MAP_18B_CS_STARTUP_INTRO, -1, 0, 0, 0},
    {244, 7, 1, TRANSFORM_B_KAZOOIE, 0},
    {MAP_114_TDL_TRAIN_STATION, 6, 0, TRANSFORM_12_T_REX_SMALL, 0},
    {MAP_1A7_JRL_JOLLY_ROGERS_LAGOON, 8, 0, TRANSFORM_D_MUMBO, 0},
    {MAP_18B_CS_STARTUP_INTRO, -1, 0, 0, 0},
};
// sAttractPlaylist's demos from their widescreen recordings.
// D_80800430_gsattract
GsAttractShot sAttractPlaylistWide[16] = {
    {MAP_14F_IOH_WOODED_HOLLOW, 7, 1, TRANSFORM_1_BK, 0},
    {MAP_116_TDL_INSIDE_MOUNTAIN, 5, 0, TRANSFORM_1_BK, 0},
    {MAP_13A_CCL_CENTRAL_CAVERN, 7, 0, TRANSFORM_D_MUMBO, 0},
    {MAP_18B_CS_STARTUP_INTRO, -1, 0, 0, 0},
    {MAP_EB_WW_HAUNTED_CAVERN, 6, 1, TRANSFORM_1_BK, 0},
    {MAP_128_HFP_ICY_SIDE, 7, 0, TRANSFORM_1_BK, 0},
    {MAP_B9_MT_PRISON_COMPOUND, 6, 0, TRANSFORM_D_MUMBO, 0},
    {MAP_18B_CS_STARTUP_INTRO, -1, 0, 0, 0},
    {MAP_11A_TDL_STOMPING_PLAINS, 4, 1, TRANSFORM_1_BK, 0},
    {MAP_108_GI_FLOOR_3, 7, 0, TRANSFORM_7_WASHING_MACHINE, 0},
    {MAP_E6_WW_STAR_SPINNER, 7, 0, TRANSFORM_D_MUMBO, 0},
    {MAP_18B_CS_STARTUP_INTRO, -1, 0, 0, 0},
    {244, 5, 1, TRANSFORM_B_KAZOOIE, 0},
    {MAP_114_TDL_TRAIN_STATION, 3, 0, TRANSFORM_12_T_REX_SMALL, 0},
    {MAP_1A7_JRL_JOLLY_ROGERS_LAGOON, 6, 0, TRANSFORM_D_MUMBO, 0},
    {MAP_18B_CS_STARTUP_INTRO, -1, 0, 0, 0},
};
// D_80800490_gsattract
GsAttractMode sAttractModes[2] = {
    {MAP_158_GAME_SELECT, 1, 0x10, sAttractPlaylist, 1},
    {MAP_158_GAME_SELECT, 1, 0x10, sAttractPlaylistWide, 1},
};

// Restarts the demo timer.
void gsattract_entrypoint_0(void)
{
    gAttractState.timer = 0.0f;
}

// Advances the demo timer and spawns the attract sprites; Start on pad 0 ends the demos.
void gsattract_entrypoint_1(void)
{
    f32 prev;

    prev = gAttractState.timer;
    if (func_800C95D4()) {
        gAttractState.timer += func_800D9004();
    }
    if ((sAttractModes[gAttractState.mode].unk8 & 1) &&
        6.0f <= gAttractState.timer && prev < 6.0f) {
        _chattract_entrypoint_1(controller_getError() ? 3 : 1);
    }
    if ((sAttractModes[gAttractState.mode].unk8 & 2) &&
        0.5f <= gAttractState.timer && prev < 0.5f) {
        _chattract_entrypoint_1(2);
    }
    if ((sAttractModes[gAttractState.mode].shots[gAttractState.shot].unk3 & 1) &&
        1.0f <= gAttractState.timer && prev < 1.0f) {
        _chattract_entrypoint_1(0);
    }
    if (func_800C95D4() && func_80015FA0(0)) {
        demo_leave();
    }
}

void gsattract_entrypoint_2(Gfx ** arg0) 
{
}
// Starts the next demo of the playlist, wrapping around at the end.
void gsattract_entrypoint_3(void)
{
    s32 next_entry;

    if (game_isMapChangeRequested() == 0) {
        next_entry = gAttractState.shot + 1;
        if (next_entry >= sAttractModes[gAttractState.mode].shotCount) {
            next_entry = 0;
        }
        __gsattract_startEntry(next_entry);
    }
}

// Leaves no playlist selected, so the next start begins at the first demo.
void gsattract_entrypoint_4(void)
{
    gAttractState.mode = 2;
}

// Selects a playlist and restarts it at the first entry.
// func_80800274_gsattract
void __gsattract_selectPlaylist(s32 mode)
{
    gAttractState.mode = mode;
    gAttractState.shot = sAttractModes[(u8) mode].shotCount;
}

// Starts the demo entry of the current playlist.
// func_808002A4_gsattract
void __gsattract_startEntry(s32 entry_index)
{
    GsAttractShot *entry;
    GsAttractState *state;
    state = &gAttractState;
    state->shot = entry_index;
    entry = &sAttractModes[state->mode].shots[entry_index];
    // Negative type: plain warp instead of a demo.
    if (entry->exit < 0) {
        map_travelToTarget(entry->map, 1, 1);
    } else {
        gameState_setTransformation(entry->transformation);
        demo_playDemo(DEMO_2_ATTRACT, entry->map, entry->exit);
    }
}

// Starts the attract demos of playlist mode.
void gsattract_entrypoint_5(s32 mode)
{
    if (!game_isMapChangeRequested()) {
        if (widescreen_enabled) {
            mode = 1;
        }
        if (mode != gAttractState.mode) {
            __gsattract_selectPlaylist(mode);
        }
        func_800FE4E4();
        func_800A9B84();
        demo_setReturnMap(sAttractModes[gAttractState.mode].returnMap, sAttractModes[gAttractState.mode].returnExit);
        gsattract_entrypoint_3();
    }
}
