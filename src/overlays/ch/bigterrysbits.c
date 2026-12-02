#include "ch/bigterrysbits.h"

void func_8080022C_chbigterrysbits(Actor* arg0);

extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);

void func_80800024_chbigterrysbits(Actor* arg0);
void func_80800160_chbigterrysbits(Actor* arg0);
void func_80800130_chbigterrysbits(Actor* arg0);
s32 func_808001A8_chbigterrysbits(Actor* arg0, s32 msg, s32 arg2);
void func_8080029C_chbigterrysbits(Actor* arg0);

ActorData D_80800380_chbigterrysbits = {MARKER_0AC_DOOR, PROP_461_TDL_TERRYS_NEST_ENTRANCE_GRILL, ASSET_7C4_MODEL_GRILL_1, 4, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0x752F, 0.0f, 0, 0, {{0, 1024}}, NULL, NULL, 0, 0, func_80800024_chbigterrysbits,
    actor_new, {{-32768, 11266}}, _chdoor_eventHandler, NULL};
ActorData D_808003C8_chbigterrysbits = {MARKER_2FF_TDL_TERRYS_NEST_CRACKED_STONE, PROP_365_TDL_TERRYS_NEST_CRACKED_STONE, ASSET_753_MODEL_TDL_TERRYS_NEST_CRACKED_STONE, 1, NULL, func_80800160_chbigterrysbits, func_80105834, actor_draw,
    0, 0x752F, 0.0f, FLAG_173_TDL_TERRYS_NEST_CRACKED_STONE_BROKEN, 0, {{0, 3072}}, NULL, func_80108ED0, 0, 0, func_80800130_chbigterrysbits,
    actor_new, {{-32768, 11264}}, func_808001A8_chbigterrysbits, NULL};
ActorData D_80800410_chbigterrysbits = {MARKER_0AC_DOOR, PROP_469_TDL_TERRYS_NEST_FLOOR_GRILL, ASSET_7C4_MODEL_GRILL_1, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0x752F, 0.0f, 0, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_8080029C_chbigterrysbits,
    actor_new, {{-32768, 11266}}, _chdoor_eventHandler, NULL};
s16 D_80800458_chbigterrysbits[12] = {19, SFX_4F4_SMASH, 10, 204, 22, 28000, 1, 1250, 8000, 0, 0, 0};

ActorData* chbigterrysbits_entrypoint_0(void)
{
    return &D_80800380_chbigterrysbits;
}
ActorData* chbigterrysbits_entrypoint_1(void)
{
    return &D_808003C8_chbigterrysbits;
}
ActorData* chbigterrysbits_entrypoint_2(void)
{
    return &D_80800410_chbigterrysbits;
}

void func_80800024_chbigterrysbits(Actor* arg0)
{
    s32 sp2C;
    s32 retry;

    sp2C = game_isReplayMinigame();
    retry = flag_getValue(FLAG_172_HAS_ENTERED_TERRY_FIGHT);
    if (character_includedInTransformMask(character_getActiveIndex(), ALLOW_MUMBO) || _glcutDll_entrypoint_20()) {
        func_80101FDC(arg0, 1);
    }
    arg0->rotation[0] = -50.0f;
    func_8010A800(arg0, 0);
    if (_chdoormake_entrypoint_3(arg0, 0.0f, arg0->rotation[0] + 90.0f, -400.0f, 0x802, -1)) {
        _chdoormake_entrypoint_5(arg0, 3.0f);
        _chdoormake_entrypoint_6(arg0, 0.8f);
        _chdoormake_entrypoint_8(arg0, 0xE);
    }
    if (!_glcutDll_entrypoint_20() && sp2C && !retry) {
        event_sendToActor(arg0, EVENT_08_DEACTIVATE, 0);
    }
}

void func_80800130_chbigterrysbits(Actor* arg0)
{
    if (_glcutDll_entrypoint_20()) {
        actor_mark_delete(arg0);
    }
}

void func_80800160_chbigterrysbits(Actor* arg0)
{
    if (arg0->unk70_10 == 2 && _subaddieDll_entrypoint_6(arg0, 0xB)) {
        func_8080022C_chbigterrysbits(arg0);
    }
}

s32 func_808001A8_chbigterrysbits(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_3F_ACTOR_HIT:
            if (_subaddieDll_entrypoint_5(arg0, *(Unk80132ED0 **)&arg2)) {
                func_80103110(arg0, 1);
                func_80101FDC(arg0, 2);
                return TRUE;
            }
            break;

        case EVENT_40_ACTOR_KILLED:
            func_8080022C_chbigterrysbits(arg0);
            return TRUE;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080022C_chbigterrysbits(Actor* arg0)
{
    f32 pos[3];

    ml_vec3f_copy(pos, arg0->position);
    pos[1] -= 80.0f;
    _chexploder_entrypoint_3(arg0, pos, 0xC);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800458_chbigterrysbits);
    flag_setValueTrue(FLAG_173_TDL_TERRYS_NEST_CRACKED_STONE_BROKEN);
}

void func_8080029C_chbigterrysbits(Actor* arg0)
{
    s32 defeated;
    s32 sp28;

    defeated = flag_getValue(FLAG_0E5_TDL_TERRY_DEFEATED);
    sp28 = game_isReplayMinigame();
    if (_glcutDll_entrypoint_20()) {
        actor_mark_delete(arg0);
        return;
    }
    if (defeated && !sp28) {
        func_80101FDC(arg0, 4);
    }
    arg0->rotation[0] = -90.0f;
    func_8010A800(arg0, 0);
    if (_chdoormake_entrypoint_3(arg0, arg0->rotation[1], arg0->rotation[0] + 90.0f, -400.0f, 3, -1)) {
        _chdoormake_entrypoint_5(arg0, 3.0f);
        _chdoormake_entrypoint_6(arg0, 0.8f);
    }
}
