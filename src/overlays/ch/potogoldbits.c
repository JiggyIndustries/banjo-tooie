#include "ch/potogoldbits.h"
#include "ch/switch.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} PotOGoldBitsData;

#define POT_DATA(a) ((PotOGoldBitsData*)(a)->actorData)

extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);

void func_80800000_chpotogoldbits(Actor* arg0);
s32 func_80800030_chpotogoldbits(Actor* arg0, s32 msg, s32 arg2);
void func_80800188_chpotogoldbits(Actor* arg0);
void func_8080007C_chpotogoldbits(Actor* arg0);
s32 func_80800618_chpotogoldbits(Actor* arg0, s32 msg, s32 arg2);
void func_80800810_chpotogoldbits(Actor* arg0);

ActorData D_80800920_chpotogoldbits = {MARKER_343_SWITCH, PROP_407_CCL_POT_O_GOLD_SWITCH, ASSET_82D_MODEL_CCL_POT_O_GOLD_SWITCH, 1, D_8011A220, _chswitch_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, func_80108ED0, 0, 0, func_80800000_chpotogoldbits,
    actor_new, {{-32768, 11266}}, func_80800030_chpotogoldbits, NULL};
s16 D_80800968_chpotogoldbits[8] = {19, SFX_5B9_MACHINE_MOVE_LOOP, 22, 25000, 10, 256, 2, 0};
s16 D_80800978_chpotogoldbits[8] = {19, SFX_5E7_UNKNOWN, 22, 32767, 10, 256, 2, 0};
ActorData D_80800988_chpotogoldbits = {MARKER_0AC_DOOR, PROP_408_CCL_POT_O_GOLD_PLATFORM, ASSET_82F_MODEL_CCL_POT_O_GOLD_PLATFORM, 1, NULL, func_80800188_chpotogoldbits, func_80105834, actor_draw,
    0, 0, 1.0f, 0, 0, {{2, 18432}}, NULL, NULL, 0, 0, func_8080007C_chpotogoldbits,
    actor_new, {{-32768, 1026}}, func_80800618_chpotogoldbits, NULL};
ActorData D_808009D0_chpotogoldbits = {MARKER_0AC_DOOR, PROP_409_CCL_POT_O_GOLD_DOOR, ASSET_82E_MODEL_CCL_POT_O_GOLD_DOOR, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0x7D0,
    0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_80800810_chpotogoldbits, actor_new,
    {{-32768, 9218}}, _chdoor_eventHandler, NULL};

void func_80800000_chpotogoldbits(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0, FLAG3_A2D_CCL_POT_O_GOLD_SWITCH_PRESSED);
    _chswitch_entrypoint_8(arg0, 0x601);
}

s32 func_80800030_chpotogoldbits(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_07_ACTIVATE) {
        event_sendToActorsOfType(PROP_408_CCL_POT_O_GOLD_PLATFORM, EVENT_07_ACTIVATE, 0);
        return TRUE;
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

ActorData* chpotogoldbits_entrypoint_0(void)
{
    return &D_80800920_chpotogoldbits;
}
void func_8080007C_chpotogoldbits(Actor* arg0)
{
    f32 pos[3];

    ml_vec3f_copy(POT_DATA(arg0)->unk10, arg0->position);
    ml_vec3f_copy(POT_DATA(arg0)->unk0, arg0->position);
    if (map_getCurrent() == MAP_136_CCL_CLOUD_CUCKOOLAND) {
        POT_DATA(arg0)->unk0[1] -= 500.0f;
        POT_DATA(arg0)->unkC = 0.0f;
        arg0->unk54 = 3.0f;
        return;
    }
    character_getCoords(character_getActiveIndex(), pos);
    if (map_getCurrentExit() == 1 && arg0->position[1] <= pos[1]) {
        POT_DATA(arg0)->unk0[1] -= 2000.0f;
        POT_DATA(arg0)->unkC = 0.0f;
        arg0->unk54 = 3.0f;
        func_80101FDC(arg0, 9);
        func_800CE88C(0, 0);
        return;
    }
    actorMarker_mark_delete(arg0->unk0);
}

void func_80800188_chpotogoldbits(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 1:
            func_80103110(arg0, 0);
            break;

        case 2:
            if (!arg0->unk74_30) {
                arg0->unk74_30 = TRUE;
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800978_chpotogoldbits);
            }
            if (timer_reachedZero_dupe(&POT_DATA(arg0)->unk1C)) {
                func_80101FDC(arg0, 3);
            }
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800968_chpotogoldbits);
            break;

        case 3:
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800968_chpotogoldbits);
            if (timer_reachedValueInc(&POT_DATA(arg0)->unkC, arg0->unk54)) {
                _subaddieaudioloop_entrypoint_2(arg0);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800978_chpotogoldbits);
                func_80101FDC(arg0, 4);
            }
            break;

        case 4:
            func_80103110(arg0, 0);
            break;

        case 5:
            if (!arg0->unk74_30) {
                arg0->unk74_30 = TRUE;
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800978_chpotogoldbits);
            }
            if (timer_reachedZero_dupe(&POT_DATA(arg0)->unk1C)) {
                func_80101FDC(arg0, 6);
            }
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800968_chpotogoldbits);
            break;

        case 6:
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800968_chpotogoldbits);
            if (timer_reachedZero_dupe(&POT_DATA(arg0)->unkC)) {
                _subaddieaudioloop_entrypoint_2(arg0);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800978_chpotogoldbits);
                func_80101FDC(arg0, 1);
            }
            break;

        case 8:
            if (!arg0->unk74_30) {
                arg0->unk74_30 = TRUE;
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800978_chpotogoldbits);
            }
            if (timer_reachedZero_dupe(&POT_DATA(arg0)->unk1C)) {
                func_80101FDC(arg0, 9);
            }
            break;

        case 9:
            if (timer_reachedValueInc(&POT_DATA(arg0)->unkC, arg0->unk54)) {
                _subaddieaudioloop_entrypoint_2(arg0);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800978_chpotogoldbits);
                arg0->unk74_30 = FALSE;
                func_80101FDC(arg0, 10);
            }
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800968_chpotogoldbits);
            break;

        case 10:
            if (!arg0->unk74_30) {
                arg0->unk74_30 = TRUE;
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800978_chpotogoldbits);
            }
            if (timer_reachedZero_dupe(&POT_DATA(arg0)->unk1C)) {
                arg0->unk50 = 0.5f;
                func_80101FDC(arg0, 11);
            }
            break;

        case 11:
            if (timer_reachedZero_dupe(&arg0->unk50)) {
                actorMarker_mark_delete(arg0->unk0);
            }
            arg0->alpha = ml_map_f(arg0->unk50, 0.5f, 0.0f, 255.0f, 0.0f);
            break;
    }
    arg0->unk58 = func_800F12D4(POT_DATA(arg0)->unkC, 0.0f, arg0->unk54, 0.0f, 1.0f);
    ml_vec3f_interpolate(arg0->position, POT_DATA(arg0)->unk10, POT_DATA(arg0)->unk0, arg0->unk58);
    if (POT_DATA(arg0)->unk1C != 0) {
        arg0->position[1] += ml_sin_deg(ml_map_f(POT_DATA(arg0)->unk1C, 0.3f, 0.0f, 0.0f, 1.0f) * 180.0f) * 20.0f;
    }
}

s32 func_80800618_chpotogoldbits(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_07_ACTIVATE:
            if (arg0->unk70_10 != 4) {
                arg0->unk74_30 = FALSE;
                _capod_entrypoint_13(arg0->unk0, NULL, 3, 0x810);
                func_80103110(arg0, 1);
                POT_DATA(arg0)->unk1C = 0.3f;
                func_80101FDC(arg0, 2);
            }
            return TRUE;

        case EVENT_08_DEACTIVATE:
            if (arg0->unk70_10 == 4) {
                arg0->unk74_30 = FALSE;
                _capod_entrypoint_13(arg0->unk0, NULL, 5, 0x810);
                func_80103110(arg0, 1);
                POT_DATA(arg0)->unk1C = 0.3f;
                func_80101FDC(arg0, 5);
            }
            return TRUE;

        case EVENT_91_ACTOR_STOOD_ON:
            if ((s32)arg0->unk70_10 == 7) {
                func_80103110(arg0, 1);
                arg0->unk74_30 = FALSE;
                POT_DATA(arg0)->unk1C = 0.3f;
                func_80101FDC(arg0, 8);
            }
            return TRUE;

        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg2 == 3) {
                func_800CE8D8(0, arg0->unk74_7, arg0->unk74_7);
                func_800CE928(0, _chpotogoldbits_entrypoint_1, NULL);
                func_800CE88C(0, 1);
            }
            return 3;
    }
    return FALSE;
}

void chpotogoldbits_entrypoint_1(s32 arg0, Unk80132ED0 *arg1)
{
    event_sendToActorsOfType(PROP_408_CCL_POT_O_GOLD_PLATFORM, EVENT_08_DEACTIVATE, 0);
}

ActorData* chpotogoldbits_entrypoint_2(void)
{
    return &D_80800988_chpotogoldbits;
}
void func_80800810_chpotogoldbits(Actor* arg0)
{
    if (map_getCurrentExit() == 0xD) {
        func_80101FDC(arg0, 4);
    }
    _chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, arg0->scale * 212.0f, 2, -1);
    _chdoormake_entrypoint_5(arg0, 1.0f);
    _chdoormake_entrypoint_7(arg0, 0.5f);
    _chdoormake_entrypoint_8(arg0, 2);
    if (arg0->unk70_10 == 4) {
        event_sendToActor(arg0, EVENT_08_DEACTIVATE, 0);
    }
}

ActorData* chpotogoldbits_entrypoint_3(void)
{
    return &D_808009D0_chpotogoldbits;
}
