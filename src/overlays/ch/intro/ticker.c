#include "ch/intro/ticker.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
} IntroTickerData;

#define INTROTICKER_DATA(a) ((IntroTickerData *) (a)->actorData)

typedef struct {
    /* 0x00 */ s16 map;
    /* 0x02 */ s16 prevTrack; // faded out when it is playing, or -1
    /* 0x04 */ s16 track; // started, or -1
    /* 0x06 */ s16 pad6;
} IntroTickerMusic;

typedef struct {
    /* 0x00 */ s16 map;
    /* 0x02 */ s16 next;
} IntroTickerLink;

void chIntroTicker_update(Actor* arg0);
void func_808003BC_chintroticker(Actor *arg0);
void chIntroTicker_init(Actor* arg0);

// D_80800830_chintroticker
IntroTickerMusic sIntroTickerMusic[15] = {
    {MAP_18E_MEANWHILE, -1, 135, 0},
    {MAP_18C_BOB_EXPLANATION, 135, 136, 0},
    {MAP_18F_BOB_FIRING_AT_JV, 136, 137, 0},
    {MAP_190_JINGALING_TEMPLE_DRAIN, 137, 138, 0},
    {MAP_17E_CS_ZOMBIE_JINGALING, 138, 139, 0},
    {MAP_18D_ENERGY_GAINED_BOB, 139, 140, 0},
    {MAP_194_CS_ABOUT_TO_BOB, -1, 142, 0},
    {MAP_197_CS_JINGALING_REVIVE, 142, 143, 0},
    {MAP_198_CS_JINGALING_TEMPLE_FIX, 143, 144, 0},
    {MAP_199_CS_JINGALING_CELEBRATE, 144, 145, 0},
    {MAP_195_CS_LETS_FIX_BOTTLES, 145, 147, 0},
    {MAP_193_CS_BOTTLES_REVIVED, 147, 148, 0},
    {MAP_192_CS_BOTTLES_GETS_HOME, 148, 149, 0},
    {MAP_191_CS_PARTY_ENDED, -1, 152, 0},
    {MAP_196_CS_GRUNTY_HEAD_PLAYING, 152, 153, 0},
};
// The front-end entry each ticker state marks seen (gcfrontend_entrypoint_9), unlocking its replay?
// D_808008A8_chintroticker
s32 sIntroTickerFrontendEntries[6] = {0, 0, 128, 129, 130, 131};
// D_808008C0_chintroticker
s32 sIntroTickerClockResetMaps[1] = {MAP_A1_CS_INTRO};
// The cutscene chains: each map and the one after it; a negative next ends the chain.
// D_808008C4_chintroticker
IntroTickerLink sIntroTickerLinks[28] = {
    {MAP_A1_CS_INTRO, MAP_A8_CS_POKER},
    {MAP_A8_CS_POKER, MAP_A2_CS_DRILL_START},
    {MAP_A2_CS_DRILL_START, MAP_A9_CS_EARTHQUAKE},
    {MAP_A9_CS_EARTHQUAKE, MAP_A3_CS_DRILL_BOULDER},
    {MAP_A3_CS_DRILL_BOULDER, MAP_AA_CS_IT_STOPPED},
    {MAP_AA_CS_IT_STOPPED, MAP_A4_CS_MAGIC_LIFT_BOULDER},
    {MAP_A4_CS_MAGIC_LIFT_BOULDER, MAP_AB_CS_EVACUATE_HOUSE},
    {MAP_AB_CS_EVACUATE_HOUSE, MAP_A5_CS_REVENGE},
    {MAP_A5_CS_REVENGE, MAP_AC_CS_COME_ON},
    {MAP_AC_CS_COME_ON, MAP_A6_CS_WITCHES_LEAVE},
    {MAP_A6_CS_WITCHES_LEAVE, MAP_A7_CS_HOUSE_DESTROYED},
    {MAP_A7_CS_HOUSE_DESTROYED, -2},
    {MAP_18E_MEANWHILE, MAP_18C_BOB_EXPLANATION},
    {MAP_18C_BOB_EXPLANATION, MAP_18F_BOB_FIRING_AT_JV},
    {MAP_18F_BOB_FIRING_AT_JV, MAP_190_JINGALING_TEMPLE_DRAIN},
    {MAP_190_JINGALING_TEMPLE_DRAIN, MAP_17E_CS_ZOMBIE_JINGALING},
    {MAP_17E_CS_ZOMBIE_JINGALING, MAP_18D_ENERGY_GAINED_BOB},
    {MAP_18D_ENERGY_GAINED_BOB, -3},
    {MAP_194_CS_ABOUT_TO_BOB, MAP_197_CS_JINGALING_REVIVE},
    {MAP_197_CS_JINGALING_REVIVE, MAP_198_CS_JINGALING_TEMPLE_FIX},
    {MAP_198_CS_JINGALING_TEMPLE_FIX, MAP_199_CS_JINGALING_CELEBRATE},
    {MAP_199_CS_JINGALING_CELEBRATE, MAP_195_CS_LETS_FIX_BOTTLES},
    {MAP_195_CS_LETS_FIX_BOTTLES, MAP_193_CS_BOTTLES_REVIVED},
    {MAP_193_CS_BOTTLES_REVIVED, MAP_192_CS_BOTTLES_GETS_HOME},
    {MAP_192_CS_BOTTLES_GETS_HOME, -4},
    {MAP_191_CS_PARTY_ENDED, MAP_196_CS_GRUNTY_HEAD_PLAYING},
    {MAP_196_CS_GRUNTY_HEAD_PLAYING, -5},
    {MAP_18B_CS_STARTUP_INTRO, -1},
};
ActorData D_80800934_chintroticker = {709, 884, 0, 1, NULL, chIntroTicker_update, func_80105834, func_8010A730,
    0, 0, 0.0f, 0, 0, {{8, 4}}, func_808003BC_chintroticker, NULL, 0, 0, chIntroTicker_init,
    actor_new, {{-32768, 514}}, NULL, NULL};

// func_80800000_chintroticker
void __chIntroTicker_startMusic(Actor* arg0)
{
    s32 map;
    s32 i;

    map = map_getCurrent();
    for (i = 0; i < 15; i++)
    {
        if (map == sIntroTickerMusic[i].map)
        {
            if ((sIntroTickerMusic[i].prevTrack != -1) && comusic_isTrackQueued(sIntroTickerMusic[i].prevTrack))
            {
                func_800FCAE0(sIntroTickerMusic[i].prevTrack, 0, 0x2EE0);
                func_800FCA90(sIntroTickerMusic[i].prevTrack);
            }
            if (sIntroTickerMusic[i].track != -1)
            {
                comusic_playTrack(sIntroTickerMusic[i].track);
            }
        }
    }
}

// State 1 is the startup intro, 2 the opening story, 3 to 5 later story scenes.
// func_808000B0_chintroticker
s32 __chIntroTicker_setStateForMap(Actor* arg0, s32 map)
{
    s32 state;

    state = 0;
    switch (map)
    {
    case MAP_A1_CS_INTRO:
    case MAP_A2_CS_DRILL_START:
    case MAP_A3_CS_DRILL_BOULDER:
    case MAP_A4_CS_MAGIC_LIFT_BOULDER:
    case MAP_A5_CS_REVENGE:
    case MAP_A6_CS_WITCHES_LEAVE:
    case MAP_A7_CS_HOUSE_DESTROYED:
    case MAP_A8_CS_POKER:
    case MAP_A9_CS_EARTHQUAKE:
    case MAP_AA_CS_IT_STOPPED:
    case MAP_AB_CS_EVACUATE_HOUSE:
    case MAP_AC_CS_COME_ON:
        state = 2;
        break;
    case MAP_17E_CS_ZOMBIE_JINGALING:
    case MAP_18C_BOB_EXPLANATION:
    case MAP_18D_ENERGY_GAINED_BOB:
    case MAP_18E_MEANWHILE:
    case MAP_18F_BOB_FIRING_AT_JV:
    case MAP_190_JINGALING_TEMPLE_DRAIN:
        state = 3;
        break;
    case MAP_192_CS_BOTTLES_GETS_HOME:
    case MAP_193_CS_BOTTLES_REVIVED:
    case MAP_194_CS_ABOUT_TO_BOB:
    case MAP_195_CS_LETS_FIX_BOTTLES:
    case MAP_197_CS_JINGALING_REVIVE:
    case MAP_198_CS_JINGALING_TEMPLE_FIX:
    case MAP_199_CS_JINGALING_CELEBRATE:
        state = 4;
        break;
    case MAP_191_CS_PARTY_ENDED:
    case MAP_196_CS_GRUNTY_HEAD_PLAYING:
        state = 5;
        break;
    case MAP_167_MT_STILL:
        break;
    case MAP_18B_CS_STARTUP_INTRO:
        state = 1;
        break;
    }
    if (sIntroTickerFrontendEntries[state] != 0)
    {
        _gcfrontend_entrypoint_9(sIntroTickerFrontendEntries[state]);
    }
    arg0->unk79_4 = state;
    return TRUE;
}

// On the first map of a chain, sets the progress flags its cutscenes are staged with; the startup intro shows the
// missing-controller message instead.
void func_80800188_chintroticker(Actor* actor, s32 arg1)
{
    if ((arg1 == MAP_A1_CS_INTRO) || (arg1 == MAP_18B_CS_STARTUP_INTRO) || (arg1 == MAP_18E_MEANWHILE) || (arg1 == MAP_194_CS_ABOUT_TO_BOB) || (arg1 == MAP_196_CS_GRUNTY_HEAD_PLAYING))
    {
        switch (actor->unk79_4)
        {

        case 1:
            if (controller_getError())
            {
                _chattract_entrypoint_1(3);
                return;
            }
            break;
        case 2:
            flag_setValueTrue(FLAG_578_PROGRESS_BOTTLES_ENERGY_RESTORED);
            return;
        case 3:
            flag_setValueFalse(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED);
            flag_setValueFalse(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY);
            return;
        case 4:
            flag_setValueTrue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED);
            flag_setValueFalse(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY);
            flag_setValueFalse(FLAG_578_PROGRESS_BOTTLES_ENERGY_RESTORED);
            break;
        case 0:
        case 5:
        default:
            return;
        }
    }
}

// Sets the progress flags a chain leaves behind when it ends.
void func_80800254_chintroticker(Actor* arg0)
{
    switch (arg0->unk79_4)
    {
    case 2:
        flag_setValueFalse(FLAG_578_PROGRESS_BOTTLES_ENERGY_RESTORED);
        break;
    case 3:
        flag_setValueTrue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED);
        flag_setValueFalse(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY);
        break;
    case 4:
        flag_setValueFalse(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED);
        flag_setValueTrue(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY);
        flag_setValueFalse(FLAG_1A5_UNK);
        flag_setValueTrue(FLAG_578_PROGRESS_BOTTLES_ENERGY_RESTORED);
        break;
    case 0:
    case 1:
    case 5:
        break;
    }
}

// func_808002DC_chintroticker
void chIntroTicker_init(Actor* arg0)
{
    s32 map;
    s32 i;

    map = map_getCurrent();
    for (i = 0; i < 1; i++)
    {
        if (map == sIntroTickerClockResetMaps[i])
        {
            _glintrosyncDll_entrypoint_2(0);
        }
    }
    if (!__chIntroTicker_setStateForMap(arg0, map))
    {
        actor_mark_delete(arg0);
        return;
    }
    func_80800188_chintroticker(arg0, map);
    if (_glcutDll_entrypoint_18() == 0x68)
    {
        arg0->unk64_20 = TRUE;
    }
    __chIntroTicker_startMusic(arg0);
    INTROTICKER_DATA(arg0)->unk10 = 0.0f;
    INTROTICKER_DATA(arg0)->unk14 = 0.0f;
}

void func_808003BC_chintroticker(Actor *arg0)
{
}
// The startup intro goes on to the attract demos, the opening story to Spiral Mountain.
// func_808003C4_chintroticker
void __chIntroTicker_finish(Actor* arg0)
{
    func_80800254_chintroticker(arg0);
    if (game_isReplayMinigame())
    {
        _gcfrontend_entrypoint_10();
        func_800EA334(1);
        return;
    }
    if (func_800DB9B0())
    {
        _glcutDll_entrypoint_12(1);
        _glcutDll_entrypoint_17();
        return;
    }
    switch (arg0->unk79_4)
    {
    case 2:
        transitionToMap(MAP_AF_SM_SPIRAL_MOUNTAIN, 4, 1);
        break;
    case 1:
        _gsattract_entrypoint_5(0);
        break;
    case 4:
        transitionToMap(MAP_160_CK_GUN_CHAMBER, 4, 1);
        break;
    case 5:
        _gcfrontend_entrypoint_13();
        break;
    case 3:
        break;
    }
}

// A negative arg1 ends the chain.
// func_808004A8_chintroticker
void __chIntroTicker_goTo(Actor* arg0, s32 arg1)
{
    if (!game_isMapChangeRequested())
    {
        if (arg1 >= 0)
        {
            if (arg0->unk64_20)
            {
                _glcutDll_entrypoint_14(1);
                _glcutDll_entrypoint_24(arg1, -1, -1);
                return;
            }
            transitionToMap(arg1, 0, 1);
            return;
        }
        __chIntroTicker_finish(arg0);
    }
}

// Skips to the end of the chain map arg1 is in.
// func_80800530_chintroticker
void __chIntroTicker_skipToEnd(Actor* arg0, s32 arg1)
{
    u32 i;
    IntroTickerLink* link;

    link = sIntroTickerLinks;
    for (i = 0; i < 28; i++, link++)
    {
        if (arg1 == link->map)
        {
            break;
        }
    }
    for (; i < 28; i++, link++)
    {
        if (link->next < 0)
        {
            __chIntroTicker_goTo(arg0, link->next);
            return;
        }
    }
}

// Start skips the startup intro to the game select once it is skippable; B skips the rest of a story chain.
// func_808005AC_chintroticker
void chIntroTicker_update(Actor* arg0)
{
    s32 map;
    s32 i;

    map = map_getCurrent();
    if (flag_getAndSetValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG, 0))
    {
        for (i = 0; i < 28; i++)
        {
            if (map == sIntroTickerLinks[i].map)
            {
                __chIntroTicker_goTo(arg0, sIntroTickerLinks[i].next);
            }
        }
    }
    switch (arg0->unk79_4)
    {
    case 1:
        if (flag_getValue(FLAG5_D56_LOGO_SCREEN_SKIPPABLE) && !game_isMapChangeRequested() && (func_80015FA0(0) == 1))
        {
            _gcfrontend_entrypoint_10();
        }
        break;
    case 2:
    default:
        if (controller_getHeldFrames(0, 1) == 1)
        {
            __chIntroTicker_skipToEnd(arg0, map);
        }
        break;
    }
    _glintrosyncDll_entrypoint_4(func_800D9004());
    INTROTICKER_DATA(arg0)->unk10 += func_800D9004();
    INTROTICKER_DATA(arg0)->unk14 += time_getDelta();
}

ActorData* chintroticker_entrypoint_0(void)
{
    return &D_80800934_chintroticker;
}
