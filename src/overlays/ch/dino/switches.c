#include "ch/dino/switches.h"

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
} DinoSwitchesConfig;

extern ActorAnimation D_8011A248[];
extern ActorAnimation D_8011A270[];

s32 func_80800108_chdinoswitches(Actor *actor);
extern void _bsbtrot_entrypoint_8(PlayerState *);

void func_80800270_chdinoswitches(Actor *actor);
void func_80800A48_chdinoswitches(Actor *actor);
void func_80800030_chdinoswitches(Actor *actor);
void func_80800714_chdinoswitches(Actor *actor);
void func_808008F0_chdinoswitches(Actor *actor);
void func_808007A0_chdinoswitches(Actor *actor);
s32 func_808002B0_chdinoswitches(Actor *actor, s32 msg, s32 arg);
s32 func_808003E8_chdinoswitches(Actor *actor, s32 msg, s32 arg);
s32 func_80800848_chdinoswitches(Actor* arg0, s32 msg, s32 arg2);
s32 func_80800A88_chdinoswitches(Actor* arg0, s32 msg, s32 arg2);

DinoSwitchesConfig D_80800B20_chdinoswitches[12] = {
    {50, FLAG_0C6_TDL_STOMPING_PLAINS_KAZOOIE_SWITCH_DOOR_OPEN, 1024, ASSET_7B9_MODEL_KAZOOIE_SWITCH, 5, ASSET_7C4_MODEL_GRILL_1, 0x821, 0x11A, FLAG_0C6_TDL_STOMPING_PLAINS_KAZOOIE_SWITCH_DOOR_OPEN},
    {51, FLAG_0C7_TDL_STOMPING_PLAINS_BANJO_SWITCH_DOOR_OPEN, 512, ASSET_7B8_MODEL_BANJO_SWITCH, 7, ASSET_7C4_MODEL_GRILL_1, 0x821, 0x11A, FLAG_0C7_TDL_STOMPING_PLAINS_BANJO_SWITCH_DOOR_OPEN},
    {52, FLAG_0C8_TDL_STOMPING_PLAINS_BANJO_KAZOOIE_SWITCH_DOOR_OPEN, 1, ASSET_942_MODEL_BANJO_KAZOOIE_SWITCH, 9, ASSET_7C4_MODEL_GRILL_1, 0x821, 0x11A, FLAG_0C8_TDL_STOMPING_PLAINS_BANJO_KAZOOIE_SWITCH_DOOR_OPEN},
    {52, FLAG_180_TDL_TALON_TORPEDO_SWITCH_JINJO_GATE_OPEN, 0, ASSET_948_MODEL_TALON_TORPEDO_SWITCH, 4, ASSET_7C4_MODEL_GRILL_1, 0x821, 0x112, FLAG_180_TDL_TALON_TORPEDO_SWITCH_JINJO_GATE_OPEN},
    {53, FLAG3_A10_TDL_BIG_T_REX_SWITCH_PRESSED, 262144, ASSET_784_MODEL_BIG_T_REX_SWITCH, 32, ASSET_7C4_MODEL_GRILL_1, 0x1882, 0x112, FLAG2_676_TDL_BIG_T_REX_SWITCH_GATE_OPEN},
    {55, FLAG_32A_TDL_GRENADE_SWITCH_JINJO_GATE_OPEN, 0, ASSET_7CE_MODEL_GRENADE_SWITCH, 63, ASSET_7C4_MODEL_GRILL_1, 0x821, 0x112, FLAG_32A_TDL_GRENADE_SWITCH_JINJO_GATE_OPEN},
    {50, FLAG_16A_TDL_OOGLE_BOOGLE_CAVE_SWITCH_PRESSED, -1, ASSET_7CD_MODEL_SWITCH_UNKNOWN, -1, ASSET_7C4_MODEL_GRILL_1, 0x821, 0x115, FLAG_16A_TDL_OOGLE_BOOGLE_CAVE_SWITCH_PRESSED},
    {50, FLAG_184_TDL_UNGA_BUNGAS_CAVE_SWITCH_1_PRESSED, -1, ASSET_7CD_MODEL_SWITCH_UNKNOWN, -1, ASSET_7C4_MODEL_GRILL_1, 0x821, 0x119, FLAG_184_TDL_UNGA_BUNGAS_CAVE_SWITCH_1_PRESSED},
    {51, FLAG_185_TDL_UNGA_BUNGAS_CAVE_SWITCH_2_PRESSED, -1, ASSET_7CD_MODEL_SWITCH_UNKNOWN, -1, ASSET_7C4_MODEL_GRILL_1, 0x821, 0x119, FLAG_185_TDL_UNGA_BUNGAS_CAVE_SWITCH_2_PRESSED},
    {50, FLAG_183_TDL_INSIDE_MOUNTAIN_SWITCH_PRESSED, -1, ASSET_7CD_MODEL_SWITCH_UNKNOWN, 23, ASSET_7C4_MODEL_GRILL_1, 0x821, 0x116, FLAG_183_TDL_INSIDE_MOUNTAIN_SWITCH_PRESSED},
    {50, FLAG_182_MT_MAYAN_KICKBALL_STADIUM_SWITCH_PRESSED, -1, ASSET_7CD_MODEL_SWITCH_UNKNOWN, -1, ASSET_7C4_MODEL_GRILL_1, 0x821, 0xBB, FLAG_182_MT_MAYAN_KICKBALL_STADIUM_SWITCH_PRESSED},
    {50, FLAG_0E3_MT_TREASURE_CHAMBER_SWITCH_DOOR_OPEN, -1, ASSET_7CD_MODEL_SWITCH_UNKNOWN, 8, ASSET_7C4_MODEL_GRILL_1, 0x821, 0xC5, FLAG_0E3_MT_TREASURE_CHAMBER_SWITCH_DOOR_OPEN},
};
ActorAnimation D_80800C10_chdinoswitches[4] = {{0.0f, 0, 0}, {0.0f, 0, 0}, {1.25f, ASSET_8E_ANIM_SWITCH_PRESS, 2}, {1.25f, ASSET_8E_ANIM_SWITCH_PRESS, 4}};
ActorData D_80800C30_chdinoswitches = {MARKER_343_SWITCH, PROP_130_TDL_SWITCH, 0xFFFF, 1, NULL, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, NULL, 0, 0, func_80800030_chdinoswitches,
    actor_new, {{-32756, 11282}}, func_808002B0_chdinoswitches, NULL};
ActorData D_80800C78_chdinoswitches = {MARKER_343_SWITCH, PROP_433_BIG_T_REX_SWITCH, ASSET_784_MODEL_BIG_T_REX_SWITCH, 1, NULL, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, NULL, 0, 0, func_80800030_chdinoswitches,
    actor_new, {{-32756, 11282}}, func_808003E8_chdinoswitches, NULL};
ActorData D_80800CC0_chdinoswitches = {
    MARKER_09C_TDL_HIT_SWITCH, PROP_434_TDL_HIT_SWITCH, ASSET_749_MODEL_SWITCH_UNKNOWN, 1, D_80800C10_chdinoswitches, func_808007A0_chdinoswitches, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, func_80108ED0, 0, 0,
    func_80800714_chdinoswitches, actor_new, {{-32760, 11264}}, func_80800848_chdinoswitches,
    NULL
};
ActorData D_80800D08_chdinoswitches = {MARKER_0AC_DOOR, PROP_364_TDL_SWITCH_GRILL, ASSET_7C4_MODEL_GRILL_1, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{16386, 2048}}, NULL, NULL, 0, 0, func_808008F0_chdinoswitches,
    actor_new, {{-32760, 11282}}, func_80800A88_chdinoswitches, NULL};

ActorData* chdinoswitches_entrypoint_0(void)
{
    return &D_80800C30_chdinoswitches;
}
ActorData* chdinoswitches_entrypoint_1(void)
{
    return &D_80800C78_chdinoswitches;
}
ActorData* chdinoswitches_entrypoint_2(void)
{
    return &D_80800CC0_chdinoswitches;
}
ActorData* chdinoswitches_entrypoint_3(void)
{
    return &D_80800D08_chdinoswitches;
}
void func_80800030_chdinoswitches(Actor *actor)
{
    s32 row;

    row = func_80800108_chdinoswitches(actor);
    actor->actorData[0] = row;
    if ((row == 4) && ((flag_getValue(FLAG2_676_TDL_BIG_T_REX_SWITCH_GATE_OPEN) != 0) || (collectable_isCollected(JINJO_18_TDL_DADDY_T_REX_SWITCH_GATE, TYPE_0_JINJO) != 0))) {
        flag_setValueTrue(FLAG3_A10_TDL_BIG_T_REX_SWITCH_PRESSED);
    }
    _chswitch_entrypoint_7(actor, D_80800B20_chdinoswitches[row].unk2);
    _chswitch_entrypoint_8(actor, D_80800B20_chdinoswitches[row].unk4);
    if (actor->actorData[0] == 4) {
        if (flag_getValue(D_80800B20_chdinoswitches[row].unk2) != 0) {
            func_80103110(actor, 0);
        }
    } else {
        _chswitch_entrypoint_9(actor);
    }
}

s32 func_80800108_chdinoswitches(Actor *actor)
{
    s32 map_id;
    s32 i;

    map_id = map_getCurrent();
    for (i = 1; i < 12; i++) {
        if (map_id == D_80800B20_chdinoswitches[i].unk10 && actor->unk74_7 == D_80800B20_chdinoswitches[i].unk0) {
            return i;
        }
    }
    return 0;
}

void func_80800270_chdinoswitches(Actor *actor)
{
    s32 row;

    row = actor->actorData[0];
    func_801032B0(actor, D_80800B20_chdinoswitches[row].unk8, actor->unk0->unk16);
}

s32 func_808002B0_chdinoswitches(Actor *actor, s32 msg, s32 arg)
{
    s32 pad[2];
    Unk80132ED0 *linked;
    s32 row;

    switch (msg) {
        case EVENT_07_ACTIVATE:
            linked = actor->unk3C;
            if (linked)
                event_sendToActorByMarker(linked, msg, 0);
            break;
        case EVENT_95_ACTOR_SPAWNED:
            _subaddiefind_entrypoint_10(actor, PROP_364_TDL_SWITCH_GRILL, actor->unk74_7);
            func_80800270_chdinoswitches(actor);
            return _chswitch_entrypoint_10(actor, msg, arg);
        case EVENT_99_GET_ANIMATIONS:
            if (actor->unk74_21)
                row = actor->actorData[0];
            else
                row = func_80800108_chdinoswitches(actor);
            switch (D_80800B20_chdinoswitches[row].unk8) {
                case ASSET_7B8_MODEL_BANJO_SWITCH:
                case ASSET_7B9_MODEL_KAZOOIE_SWITCH:
                case ASSET_942_MODEL_BANJO_KAZOOIE_SWITCH:
                    event_setPointer(D_8011A270);
                    return 1;
                default:
                    event_setPointer(D_8011A248);
                    return 1;
            }
        default:
            return _chswitch_entrypoint_10(actor, msg, arg);
    }
    return 1;
}

s32 func_808003E8_chdinoswitches(Actor *actor, s32 msg, s32 arg)
{
    s32 unk_0;
    s32 unk_1;

    switch (msg) {
        case EVENT_07_ACTIVATE:
            if (!collectable_isCollected(JINJO_18_TDL_DADDY_T_REX_SWITCH_GATE, TYPE_0_JINJO)) {
                func_80103110(actor, 0);
                event_sendToActorByMarker(actor->unk3C, EVENT_07_ACTIVATE, 0);
                func_800CE8D8(0, 35.0f, 0x23);
                func_800CE88C(0, 1);
                func_800CE928(0, _chdinoswitches_entrypoint_4, NULL);
            }
            break;
        case EVENT_91_ACTOR_STOOD_ON:
            if (character_includedInTransformMask(arg, 0x40000) && func_800CEAA8(0) &&
                func_800CE95C(0) == _chdinoswitches_entrypoint_4) {
                func_800CE8D8(0, 35.0f, 0x23);
                func_800CE928(0, _chdinoswitches_entrypoint_4, NULL);
            }
            return _chswitch_entrypoint_10(actor, msg, arg);
        case EVENT_08_DEACTIVATE:
            func_80103110(actor, 1);
            break;
        case EVENT_99_GET_ANIMATIONS:
            event_setPointer(D_8011A248);
            break;
        case EVENT_B7_JIGGY_OR_JINJO_COLLECTED:
            if (!(arg & 0xFFFF)) {
                if (((arg >> 16) & 0xFFFF) == 0x18) {
                    if (func_800CEAA8(0) && func_800CE95C(0) == _chdinoswitches_entrypoint_4) {
                        func_800CE928(0, NULL, NULL);
                        func_800CE88C(0, 0);
                    }
                    if (actor->unk3C)
                        event_sendToActorByMarker(actor->unk3C, EVENT_07_ACTIVATE, 0);
                }
            }
            break;
        case EVENT_95_ACTOR_SPAWNED:
            _subaddiefind_entrypoint_10(actor, PROP_364_TDL_SWITCH_GRILL, actor->unk74_7);
            _chswitch_entrypoint_10(actor, msg, arg);
            if (flag_getValue(D_80800B20_chdinoswitches[actor->actorData[0]].unk2))
                func_80103110(actor, 0);
            break;
        default:
            return _chswitch_entrypoint_10(actor, msg, arg);
    }
    return 1;
}

void chdinoswitches_entrypoint_4(s32 arg0, Unk80132ED0 *arg1)
{
    Actor* door;
    Actor* button;

    if (map_getCurrent() == MAP_112_TDL_TERRYDACTYLAND) {
        door = _subaddiefind_entrypoint_11(PROP_364_TDL_SWITCH_GRILL, 0x35);
        button = _subaddiefind_entrypoint_11(PROP_433_BIG_T_REX_SWITCH, 0x35);
        event_sendToActorsOfType(PROP_433_BIG_T_REX_SWITCH, EVENT_08_DEACTIVATE, 0);
        event_sendToActor(door, EVENT_08_DEACTIVATE, 0);
        func_80103110(button, 1);
    } else if (!flag_getValue(FLAG3_A3A_TDL_BIG_T_REX_SWITCH_GATE_CLOSES_CUTSCENE)) {
        _glcutDll_entrypoint_6(MAP_112_TDL_TERRYDACTYLAND, 0x37);
    } else {
        flag_setValueFalse(FLAG3_A10_TDL_BIG_T_REX_SWITCH_PRESSED);
        flag_setValueFalse(FLAG2_676_TDL_BIG_T_REX_SWITCH_GATE_OPEN);
    }
}

void func_80800714_chdinoswitches(Actor *actor)
{
    actor->actorData[0] = func_80800108_chdinoswitches(actor);
    if (flag_getValue(D_80800B20_chdinoswitches[actor->actorData[0]].unk2)) {
        func_80102424(actor, 3);
        func_80101EE4(actor, 0.3f);
        actor_disableCollision(actor);
    }
    if (actor->actorData[0] == 3) {
        func_80109EEC(actor, 0x44);
    }
}

void func_808007A0_chdinoswitches(Actor *actor)
{
    if (actor->unk70_10 == 2 && func_80101E14(actor, 0.3f)) {
        flag_setValueTrue(D_80800B20_chdinoswitches[actor->actorData[0]].unk2);
        func_80102424(actor, 3);
        func_80101EE4(actor, 0.3f);
        func_80103110(actor, 0);
        if (actor->unk3C != NULL)
            event_sendToActorByMarker(actor->unk3C, EVENT_07_ACTIVATE, 0);
    }
}

s32 func_80800848_chdinoswitches(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            _gcaudiolist_entrypoint_0(0);
            func_80102424(arg0, 2);
            actor_disableCollision(arg0);
            func_80103110(arg0, 1);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            _subaddiefind_entrypoint_10(arg0, PROP_364_TDL_SWITCH_GRILL, arg0->unk74_7);
            func_80800270_chdinoswitches(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808008F0_chdinoswitches(Actor *actor)
{
    DinoSwitchesConfig *entry;
    s32 row = func_80800108_chdinoswitches(actor);
    s32 unk_0;

    actor->actorData[0] = row;
    entry = &D_80800B20_chdinoswitches[row];
    if (row == 4 && collectable_isCollected(JINJO_18_TDL_DADDY_T_REX_SWITCH_GATE, TYPE_0_JINJO))
        flag_setValueTrue(entry->unk12);
    if (_chdoormake_entrypoint_3(actor, 0.0f, 90.0f, actor->scale * 350.0f,
                                 entry->unkE, entry->unk12)) {
        _chdoormake_entrypoint_5(actor, 2.75f);
        _chdoormake_entrypoint_8(actor, 14);
        unk_0 = entry->unkA;
        if (unk_0 != -1)
            _chdoormake_entrypoint_9(actor, 0, unk_0, 0x10);
    }
    switch (actor->actorData[0]) {
        case 3:
            func_8010A800(actor, 0);
            break;
        case 4:
            _chdoormake_entrypoint_9(actor, 1, 0x23, 0x810);
            _chdoormake_entrypoint_12(actor, 1, 0x37);
            _chdoormake_entrypoint_10(actor, 1, 0xA3A);
            _chdoormake_entrypoint_10(actor, 0, 0xA23);
    }
}

void func_80800A48_chdinoswitches(Actor *actor)
{
    s32 row;

    row = actor->actorData[0];
    func_80103140(actor, D_80800B20_chdinoswitches[row].unkC, actor->unk0->unk16);
}

s32 func_80800A88_chdinoswitches(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg0->actorData[0] == 4 && arg2 == 0x23 && _glcutDll_entrypoint_19(0x37)) {
                _glcutDll_entrypoint_17();
            }
            return 3;

        case EVENT_95_ACTOR_SPAWNED:
            func_80800A48_chdinoswitches(arg0);
            break;
    }
    return _chdoor_eventHandler(arg0, msg, arg2);
}
