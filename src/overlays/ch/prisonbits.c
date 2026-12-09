#include "ch/prisonbits.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} PrisonBitsData;

typedef struct {
    /* 0x00 */ u8 code[6];
    /* 0x06 */ u8 index;
} PrisonBitsSwitchMem;

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ SubGame game;
} PrisonBitsMem;

typedef struct {
    /* 0x00 */ u8 code[3][5];
} PrisonBitsCodes;

#define PRISONBITS_DATA(a) ((PrisonBitsData*)(a)->actorData)

void func_80800344_chprisonbits(Actor* arg0);
s32 func_80800BB4_chprisonbits(Actor* arg0);
void func_80800C18_chprisonbits(Actor* arg0);
s32 func_80800C84_chprisonbits(Actor* arg0);
void func_80800CC4_chprisonbits(Actor* arg0, s32 text, s32 arg2);
void func_80800DAC_chprisonbits(Actor* arg0);
int func_80800DFC_chprisonbits(Actor* arg0);

extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);
extern ActorAnimation D_8011A270[];

void func_80800224_chprisonbits(Actor* arg0);
void func_808000C0_chprisonbits(Actor* arg0);
s32 func_808002A0_chprisonbits(Actor* arg0, s32 msg, s32 arg2);
void func_808001E0_chprisonbits(Actor* arg0);
void func_80800200_chprisonbits(Actor* arg0);
void func_80800518_chprisonbits(Actor *actor);
void func_8080090C_chprisonbits(Actor* arg0);
void func_80800970_chprisonbits(Actor* arg0);
void func_8080044C_chprisonbits(Actor* arg0);
s32 func_808009C4_chprisonbits(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_80800F20_chprisonbits[11] = {
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {0.4f, ASSET_1DA_ANIM_DILBERTA_WALK, 1},
    {5.2f, ASSET_1D9_ANIM_DILBERTA_IDLE, 1},
    {2.1f, ASSET_1DB_ANIM_DILBERTA_UNKNOWN, 1},
    {0.3f, ASSET_1DA_ANIM_DILBERTA_WALK, 1},
    {5.2f, ASSET_1D9_ANIM_DILBERTA_IDLE, 1},
    {0.3f, ASSET_1DA_ANIM_DILBERTA_WALK, 1},
    {0.3f, ASSET_1DA_ANIM_DILBERTA_WALK, 1},
    {5.2f, ASSET_1D9_ANIM_DILBERTA_IDLE, 1},
    {5.2f, ASSET_1D9_ANIM_DILBERTA_IDLE, 1},
};
ActorData D_80800F78_chprisonbits = {MARKER_00E_MT_PRISON_COMPOUND_CELL_DOOR, PROP_11E_MT_PRISON_COMPOUND_CELL_DOOR, ASSET_647_MODEL_MT_PRISON_COMPOUND_CELL_DOOR, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_80800224_chprisonbits, actor_new,
    {{-32768, 11266}}, _chdoor_eventHandler, NULL};
ActorData D_80800FC0_chprisonbits = {MARKER_00F_MT_STAR_SWITCH, PROP_11F_MT_STAR_SWITCH, ASSET_644_MODEL_MT_STAR_SWITCH, 1, D_8011A270, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 7, func_808000C0_chprisonbits,
    actor_new, {{-32768, 11266}}, func_808002A0_chprisonbits, NULL};
ActorData D_80801008_chprisonbits = {MARKER_013_MT_MOON_SWITCH, PROP_120_MT_MOON_SWITCH, ASSET_645_MODEL_MT_MOON_SWITCH, 1, D_8011A270, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_808001E0_chprisonbits,
    actor_new, {{-32768, 11266}}, func_808002A0_chprisonbits, NULL};
ActorData D_80801050_chprisonbits = {MARKER_015_MT_SUN_SWITCH, PROP_121_MT_SUN_SWITCH, ASSET_646_MODEL_MT_SUN_SWITCH, 1, D_8011A270, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_80800200_chprisonbits,
    actor_new, {{-32768, 11266}}, func_808002A0_chprisonbits, NULL};
f32 D_80801098_chprisonbits[4] = {8e+01f, 8e+01f, 8e+01f, 1e+01f};
ActorData D_808010A8_chprisonbits = {MARKER_036_MT_DILBERTA, PROP_117_MT_DILBERTA, ASSET_66D_MODEL_DILBERTA, 3, D_80800F20_chprisonbits, func_80800518_chprisonbits, func_8080090C_chprisonbits,
    actor_draw, 0x9C4, 0, 1.0f, 0, 0, {{0, 289}}, func_80800970_chprisonbits,
    NULL, 0x34, 0, func_8080044C_chprisonbits, actor_new, {{-32768, 17538}},
    func_808009C4_chprisonbits, NULL};

ActorData* chprisonbits_entrypoint_0(void)
{
    return &D_80800F78_chprisonbits;
}
ActorData* chprisonbits_entrypoint_1(void)
{
    return &D_80800FC0_chprisonbits;
}
ActorData* chprisonbits_entrypoint_2(void)
{
    return &D_80801008_chprisonbits;
}
ActorData* chprisonbits_entrypoint_3(void)
{
    return &D_80801050_chprisonbits;
}
ActorData* chprisonbits_entrypoint_4(void)
{
    return &D_808010A8_chprisonbits;
}
void func_8080003C_chprisonbits(Actor* arg0, enum flag_e flag)
{
    _chswitch_entrypoint_7(arg0, flag);
}

void func_8080005C_chprisonbits(Actor* arg0, enum flag_e flag, s32 offset)
{
    Actor* center;

    center = _subaddiefind_entrypoint_2(PROP_120_MT_MOON_SWITCH, NULL);
    arg0->position[0] = center->position[0] + offset;
    arg0->position[2] = center->position[2];
    func_8080003C_chprisonbits(arg0, flag);
}

void func_808000C0_chprisonbits(Actor* arg0)
{
    PrisonBitsCodes codes = {{{3, 2, 1, 2, 3}, {1, 3, 1, 2, 2}, {2, 1, 3, 1, 1}}};
    PrisonBitsSwitchMem* mem;
    s32 i;
    s32 j;

    mem = actor_getAdditionalMem(arg0, 1);
    mem->index = 0;
    mem->code[0] = 0;
    if (!flag_getMultipleValue(FLAG_32B_MT_PRISON_CODE, 2)) {
        flag_setMultipleValue(FLAG_32B_MT_PRISON_CODE, rand_iBounded(0, 3) + 1, 2);
    }
    i = flag_getMultipleValue(FLAG_32B_MT_PRISON_CODE, 2) - 1;
    for (j = 0; j < 5; j++) {
        mem->code[j] = codes.code[i][j];
    }
    mem->code[5] = 0;
    func_8080005C_chprisonbits(arg0, MT_PRISON_COMPOUND_SPECIFIC_FLAG_0_STAR_SWITCH_PRESSED, -175);
    arg0->unk64_19 = flag_getValue(FLAG_0D5_MT_PRISON_COMPOUND_CELL_DOOR_OPEN);
}

subaddiedialog_UnkStruct0 D_80801100_chprisonbits = {FLAG_05B_DIALOG_MT_DILBERTA, 350, ASSET_F16_DIALOG_DILBERTA_MT_FIRST_MEET, ASSET_F17_DIALOG_DILBERTA_MT_REMINDER, 641, ASSET_1208_DIALOG_NPC_REFUSE_ONLY_BANJO, 0, ZOOMBOX_SPRITE_32_DILBERTA, 0, 12, 0, 0, 6};
s16 D_8080111C_chprisonbits[8] = {19, SFX_402_BANJO_LANDING_02, 22, 14000, 10, 281, 0, 0};
s16 D_8080112C_chprisonbits[6] = {19, SFX_44C_WALKING_NOISE_3, 22, 15000, 0, 0};
s16 D_80801138_chprisonbits[6] = {19, SFX_43A_BANJO_HUIII, 13, 460, 509, 0};
f32 D_80801144_chprisonbits[3] = {0.27f, 0.5f, -1.0f};

void func_808001E0_chprisonbits(Actor* arg0)
{
    func_8080003C_chprisonbits(arg0, MT_PRISON_COMPOUND_SPECIFIC_FLAG_1_MOON_SWITCH_PRESSED);
}

void func_80800200_chprisonbits(Actor* arg0)
{
    func_8080005C_chprisonbits(arg0, MT_PRISON_COMPOUND_SPECIFIC_FLAG_2_SUN_SWITCH_PRESSED, 175);
}

void func_80800224_chprisonbits(Actor* arg0)
{
    if (_chdoormake_entrypoint_0(arg0, 90.0f, 0x60, FLAG_0D5_MT_PRISON_COMPOUND_CELL_DOOR_OPEN)) {
        _chdoormake_entrypoint_8(arg0, 5);
        _chdoormake_entrypoint_5(arg0, 3.0f);
        _chdoormake_entrypoint_9(arg0, 0, 0, 0x10);
    }
}

s32 func_80800280_chprisonbits(enum flag_e flag)
{
    return flag_getValue(flag);
}

s32 func_808002A0_chprisonbits(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_07_ACTIVATE:
            event_sendToActorsOfType(PROP_11F_MT_STAR_SWITCH, EVENT_0A_TRIGGER, 0);
            break;

        case EVENT_0A_TRIGGER:
            func_80800344_chprisonbits(arg0);
            break;

        case EVENT_91_ACTOR_STOOD_ON:
            if (flag_getValue(FLAG_0D5_MT_PRISON_COMPOUND_CELL_DOOR_OPEN)) {
                return FALSE;
            }
        default:
            return _chswitch_entrypoint_10(arg0, msg, arg2);
    }
    return TRUE;
}

void func_80800344_chprisonbits(Actor* arg0)
{
    PrisonBitsSwitchMem* mem;
    s32 hit;

    mem = actor_getAdditionalMem(arg0, 1);
    if (mem->code[mem->index] == 0) {
        return;
    }
    hit = func_80800280_chprisonbits(mem->code[mem->index] - 1 + MT_PRISON_COMPOUND_SPECIFIC_FLAG_0_STAR_SWITCH_PRESSED);
    if (!hit) {
        hit = func_80800280_chprisonbits(mem->code[0] - 1 + MT_PRISON_COMPOUND_SPECIFIC_FLAG_0_STAR_SWITCH_PRESSED);
        if (hit) {
            mem->index = 0;
        }
    }
    if (hit) {
        if (flag_getValue(FLAG_0D5_MT_PRISON_COMPOUND_CELL_DOOR_OPEN)) {
            mem->index = 0;
            return;
        }
        if (mem->code[++mem->index] == 0) {
            flag_setValueTrue(FLAG_0D5_MT_PRISON_COMPOUND_CELL_DOOR_OPEN);
            event_sendToActorsOfType(PROP_11E_MT_PRISON_COMPOUND_CELL_DOOR, EVENT_07_ACTIVATE, 0);
        }
    } else if (func_80800280_chprisonbits(MT_PRISON_COMPOUND_SPECIFIC_FLAG_0_STAR_SWITCH_PRESSED)
               || func_80800280_chprisonbits(MT_PRISON_COMPOUND_SPECIFIC_FLAG_1_MOON_SWITCH_PRESSED)
               || func_80800280_chprisonbits(MT_PRISON_COMPOUND_SPECIFIC_FLAG_2_SUN_SWITCH_PRESSED)) {
        mem->index = 0;
    }
}

void func_8080044C_chprisonbits(Actor* arg0)
{
    PrisonBitsMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _susubgame_entrypoint_0(arg0, &mem->game, 1);
    _susubgame_entrypoint_12(&mem->game, D_80801098_chprisonbits);
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 0xA);
        return;
    }
    if (flag_getValue(FLAG_05C_GGM_DILBERTA_ARRIVED) && map_getCurrent() == MAP_B9_MT_PRISON_COMPOUND) {
        actor_mark_delete(arg0);
        return;
    }
    func_80800DAC_chprisonbits(arg0);
    _gspropctrl_entrypoint_11(_gccubesearch_entrypoint_0(PROP_127_MT_HOME_POINT, arg0), mem->unk10);
}

// Dilberta's main behaviour.
void func_80800518_chprisonbits(Actor *actor)
{
    PrisonBitsMem *state;
    f32 *home;
    f32 target[3];

    state = actor_getAdditionalMem(actor, 0);
    func_8010C820(actor, 0x28, 0x1E);
    if (actor_getAdditionalMem(actor, 1) != 0) {
        _suexpression_entrypoint_10(actor_getAdditionalMem(actor, 1), actor->unk0, 0);
    }
    switch (actor->unk70_10) {
        case 3:
            if (func_80800BB4_chprisonbits(actor) == 0 &&
                func_80800C84_chprisonbits(actor) == 0) {
                func_80102128(actor, 0x1F, 0x11,
                              func_80800DFC_chprisonbits(actor) != 0 ? 1.0f : 0.4f, 2);
            }
            break;
        case 2:
            if (func_80800DFC_chprisonbits(actor) != 0) {
                PRISONBITS_DATA(actor)->unkC = 450.0f;
                func_8010CE70(actor, (s32) (time_getDelta() * 350.0f), -1);
                func_8010B990(actor, 0x300105);
                func_80800BB4_chprisonbits(actor);
                break;
            }
            if (func_80800BB4_chprisonbits(actor) == 0 &&
                func_80800C84_chprisonbits(actor) == 0) {
                func_80102128(actor, 0x1F, 7, 0.3f, 3);
            }
            if ((func_8010BF4C(actor, state->unk0, 420.0f, (s32) (time_getDelta() * 350.0f), 0x300105) &
                 0x24) &&
                func_80102CF4(actor, 20.0f) != 0) {
                func_80800DAC_chprisonbits(actor);
            }
            if (ml_vec3f_within_horizontal_distance(actor->position, 100.0f, state->unk0) != 0) {
                func_80800DAC_chprisonbits(actor);
            }
            break;
        case 5:
            func_80800C84_chprisonbits(actor);
            func_8010CE70(actor, 5, 6);
            break;
        case 6:
            func_8010CE70(actor, 6, -1);
            break;
        case 7:
            PRISONBITS_DATA(actor)->unkC = 350.0f;
            func_80102844(actor, time_getDelta() * 350.0f, -1, home = state->unk10);
            func_8010B990(actor, 5);
            if (ml_vec3f_within_horizontal_distance(home, 120.0f, actor->position) != 0) {
                _capod_entrypoint_22();
                func_800F7F98(character_getActiveIndex(), 0);
                _susubgame_entrypoint_5(actor, &state->game, 3, 1, 0x2000);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_F18_DIALOG_DILBERTA_MT_BOULDER_BROKEN, 0xE, actor->position, ZOOMBOX_SPRITE_32_DILBERTA);
                func_80102424(actor, 4);
            }
            break;
        case 4:
            func_80800C18_chprisonbits(actor);
            func_8010CE70(actor, 9, -1);
        case 10:
            break;
        case 8:
            home = state->unk10;
            func_80102844(actor, 8.0f, -1, home);
            if (func_80102CF4(actor, 60.0f) != 0) {
                target[0] = state->unk10[0];
                target[1] = actor->position[1];
                target[2] = state->unk10[2];
                PRISONBITS_DATA(actor)->unkC = 300.0f;
                func_8010BF4C(actor, home, 300.0f, 6, 0x1005);
                if (ml_vec3f_within_horizontal_distance(actor->position, 100.0f, target) != 0) {
                    func_801058C4(actor, _glsplinefind_entrypoint_1(PROP_127_MT_HOME_POINT),
                                  PRISONBITS_DATA(actor)->unkC, 1);
                }
            }
    }
}

void func_8080090C_chprisonbits(Actor* arg0)
{
    PrisonBitsMem* mem;

    func_80105834(arg0);
    if (func_80105A5C(arg0)) {
        mem = actor_getAdditionalMem(arg0, 0);
        flag_setValueTrue(FLAG_05C_GGM_DILBERTA_ARRIVED);
        _susubgame_entrypoint_4(arg0, &mem->game);
        actor_mark_delete(arg0);
    }
}

void func_80800970_chprisonbits(Actor* arg0)
{
    PrisonBitsMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_8(arg0, 1);
    }
    _susubgame_entrypoint_4(arg0, &mem->game);
}

s32 func_808009C4_chprisonbits(Actor* arg0, s32 msg, s32 arg2)
{
    PrisonBitsMem* mem;
    s32 pad;
    f32 pos[3];

    mem = actor_getAdditionalMem(arg0, 0);
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800CC4_chprisonbits(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case EVENT_49_MAP_LOADED:
            if (arg2 == 0xC) {
                _susubgame_entrypoint_6(arg0, &((PrisonBitsMem*)actor_getAdditionalMem(arg0, 0))->game, 0x11, 0x2820, NULL);
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_F42_DIALOG_DILBERTA_MT_CUTSCENE, 0x44, arg0->position, ZOOMBOX_SPRITE_32_DILBERTA);
                func_80102424(arg0, 9);
                break;
            }
            return FALSE;

        case EVENT_29_MODEL_LOADED:
            _suexpression_entrypoint_7(arg0, 1, 0x32);
            _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 45.0f, 15.0f);
            _suexpression_entrypoint_14(actor_getAdditionalMem(arg0, 1), 1.0f, 1.0f);
            break;

        case EVENT_2A_MODEL_UNLOADED:
            _suexpression_entrypoint_8(arg0, 1);
            break;

        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return _susubgame_entrypoint_3(arg0, &mem->game, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 0x10);

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            ml_vec3f_assign_value(pos, 0.0f, func_8010CD28(arg0), 0.0f);
            _gcdialogcamera_entrypoint_3(D_80801098_chprisonbits, arg0->scale);
            _gcdialogcamera_entrypoint_5(pos);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

s32 func_80800BB4_chprisonbits(Actor* arg0)
{
    s32 text;

    text = _subaddiedialog_entrypoint_7(arg0, arg0->position, &D_80801100_chprisonbits);
    if (text != 0 && text != 0x1208) {
        _susubgame_entrypoint_5(arg0, &((PrisonBitsMem*)actor_getAdditionalMem(arg0, 0))->game, 4, 0, 0);
    }
    return text;
}

void func_80800C18_chprisonbits(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_8080111C_chprisonbits, D_80801144_chprisonbits);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_8080112C_chprisonbits, 0.75f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801138_chprisonbits, 0.6f);
}

s32 func_80800C84_chprisonbits(Actor* arg0)
{
    if (flag_getValue(FLAG_514_MT_DILBERTA_BILL_DRILL_BOULDER_BROKEN)) {
        func_80102424(arg0, 7);
        return TRUE;
    }
    return FALSE;
}

void func_80800CC4_chprisonbits(Actor* arg0, s32 text, s32 arg2)
{
    PrisonBitsMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (text) {
        case ASSET_F18_DIALOG_DILBERTA_MT_BOULDER_BROKEN:
            func_80102424(arg0, 8);
            _susubgame_entrypoint_6(arg0, &mem->game, 0xE, 0x2030, NULL);
            break;

        case ASSET_F42_DIALOG_DILBERTA_MT_CUTSCENE:
            _susubgame_entrypoint_4(arg0, &mem->game);
            _glcutDll_entrypoint_17();
            break;

        case ASSET_F4F_DIALOG_DILBERTA_MT_CALL_FOR_HELP:
            _susubgame_entrypoint_4(arg0, &mem->game);
            func_80102424(arg0, 3);
            break;

        default:
            _susubgame_entrypoint_4(arg0, &mem->game);
            func_80102424(arg0, 3);
            break;
    }
}

void func_80800DAC_chprisonbits(Actor* arg0)
{
    PrisonBitsMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_800CD08C(arg0->unk70_25 - 1, mem->unk0);
    mem->unk0[1] = arg0->position[1];
}

int func_80800DFC_chprisonbits(Actor* arg0)
{
    return !flag_getValue(FLAG_05B_DIALOG_MT_DILBERTA) && func_80090128() != 0 && func_8010C500(arg0) != 0;
}

void chprisonbits_entrypoint_5(Prop *arg0, Unk80132ED0 *arg1)
{
    Actor* actor;

    actor = _subaddiefind_entrypoint_2(PROP_117_MT_DILBERTA, NULL);
    if (actor != NULL && !flag_getValue(FLAG2_6A4_DIALOG_MT_DILBERTA_CALL_FOR_HELP)) {
        _susubgame_entrypoint_6(actor, &((PrisonBitsMem*)actor_getAdditionalMem(actor, 0))->game, 2, 0x430, NULL);
        _subaddiedialog_entrypoint_11(actor->unk0, ASSET_F4F_DIALOG_DILBERTA_MT_CALL_FOR_HELP, 0x44, actor->position, ZOOMBOX_SPRITE_32_DILBERTA);
        func_80102424(actor, 9);
        flag_setValueTrue(FLAG2_6A4_DIALOG_MT_DILBERTA_CALL_FOR_HELP);
    }
}
