#include "ch/mumbo/pad.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
} MumboPadData;

#define MUMBOPAD_DATA(a) ((MumboPadData *) (a)->actorData)

typedef struct {
    u8 pad_0[0x2A];
    u8 pad_2A_6 : 2;
    u8 unk_2A_5 : 1;
    u8 pad_2A_0 : 5;
} MumboPadInfo;

void func_80800674_chmumbopad(Actor *actor, s32 player);
void func_808008CC_chmumbopad(Actor *actor, s32 player);
void func_80800014_chmumbopad(Actor *arg0, f32* arg1, PropId arg2);
s32 func_80800048_chmumbopad(Actor* arg0);
int func_80800098_chmumbopad(Actor* arg0);
void func_8080063C_chmumbopad(Actor* arg0, s32 arg1);
void func_80800140_chmumbopad(Actor *actor);
void func_8080044C_chmumbopad(Actor* arg0);
s32 func_80800514_chmumbopad(Actor* arg0, s32 arg1, s32 arg2);

s16 D_80801060_chmumbopad[18] ={0x2A5, 0x17E, 0x163, 0x154, 0x154, 0x154, 0x297, 0x292, 0x28E,
                                 0x28D, 0x3F5, 0x3EE, 0x40E, 0x346, 0x45A, 0x457, 0x4D8, 0x0};
s16 D_80801084_chmumbopad[17][2] = {0x7D8, 0x9D5, 0x7D8, 0x9D5, 0x7E0, 0x9DF, 0x7D9, 0x9E0, 0x7D9,
                                    0x9E0, 0x7D9, 0x9E0, 0x7DB, 0x9E2, 0x7DC, 0x9E5, 0x7DC, 0x9E5,
                                    0x7DC, 0x9E5, 0x7DE, 0x9E3, 0x7DE, 0x9E3, 0x7DD, 0x9E4, 0x7DA,
                                    0x9E9, 0x7DA, 0x9E9, 0x7DA, 0x9E9, 0x7DF, 0x9DE};
s16 D_808010C8_chmumbopad[18] = {-1, -1, 1404, -1, -1, -1, -1, -1, -1, 1405, 1406, 1407, 1408, -1, -1, -1, -1, 0};
s16 D_808010EC_chmumbopad[18] = {149, 1276, -1, 234, 236, 235, 233, 351, 352, -1, 440, 809, -1, -1, -1, 883, 350, 0};
ActorData D_80801110_chmumbopad = {528, 688, 0xFFFF, 1, NULL, func_8080044C_chmumbopad, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 6172}}, NULL, func_80108ED0, 0, 0, func_80800140_chmumbopad,
    func_80107C2C, {{-32768, 11266}}, func_80800514_chmumbopad, NULL};

s16 chmumbopad_entrypoint_0(s32 arg0)
{
    return D_80801084_chmumbopad[arg0][1];
}

void func_80800014_chmumbopad(Actor *arg0, f32* arg1, PropId arg2)
{
    _gspropctrl_entrypoint_11(_gccubesearch_entrypoint_1(arg2, arg1), arg1);
}

s32 func_80800048_chmumbopad(Actor* arg0)
{
    s16 temp_a1;

    temp_a1 = D_808010C8_chmumbopad[arg0->unk6C_0];
    if (temp_a1 != -1)
    {
        return flag_getValue((enum flag_e)temp_a1);
    }
    return 0;
}

int func_80800098_chmumbopad(Actor* arg0)
{
    s16 temp_a0;

    switch (arg0->unk6C_0)
    {
    case 12:
        return flag_getValue(FLAG_358_UNK) && flag_getValue(FLAG_359_UNK);
    case 13:
        return flag_getMultipleValue(FLAG_1CA_PROGRESS_SABREMAN_STATE_1, 2) != 0;
    default:
        temp_a0 = D_808010EC_chmumbopad[arg0->unk6C_0];
        if (temp_a0 != -1)
        {
            return flag_getValue(temp_a0);
        }
        break;
    }
    return 0;
}

// Spawn: derives the pad index from the map id (and marker variant) and sets up the pad.
void func_80800140_chmumbopad(Actor *actor)
{
    s32 map_id;

    map_id = map_getCurrent();
    switch (map_id) {
        case 0xD7:
            actor->unk6C_0 = 0;
            break;
        case 0xC7:
            actor->unk6C_0 = 1;
            break;
        case 0xB8:
            actor->unk6C_0 = 2;
            break;
        case 0xE6:
            actor->unk6C_0 = 3;
            break;
        case 0xD6:
            if (actor->unk6C_21 == 0xB4) {
                actor->unk6C_0 = 5;
            } else {
                actor->unk6C_0 = 4;
            }
            break;
        case 0x1A7:
            actor->unk6C_0 = 6;
            break;
        case 0x118:
            actor->unk6C_0 = 7;
            break;
        case 0x112:
            if (actor->unk6C_21 == 0x5D) {
                actor->unk6C_0 = 8;
            } else {
                actor->unk6C_0 = 9;
            }
            break;
        case 0x107:
            actor->unk6C_0 = 10;
            break;
        case 0x10B:
            actor->unk6C_0 = 11;
            break;
        case 0x136:
            actor->unk6C_0 = 12;
            break;
        case 0x128:
            if (actor->unk6C_21 == 0x144) {
                actor->unk6C_0 = 13;
            } else if (flag_getValue(FLAG_376_PROGRESS_MUMBO_MAGIC_LIFEFORCE_ALIEN_ALIVE)) {
                actor->unk6C_0 = 15;
            } else {
                actor->unk6C_0 = 14;
            }
            break;
        case 0x155:
            actor->unk6C_0 = 16;
            break;
    }
    func_80103140(actor, D_80801084_chmumbopad[actor->unk6C_0][0], actor->unk0->unk16);
    func_8010A654(actor, flag_getValue(FLAG2_64D_UNK));
    if (func_80800098_chmumbopad(actor)) {
        if (func_8010CB84(actor->position, (s32) func_80103EAC(actor))) {
            func_80101FDC(actor, 2);
        } else {
            actor_mark_delete(actor);
            return;
        }
    }
    func_80800014_chmumbopad(actor, MUMBOPAD_DATA(actor)->unk0, D_80801060_chmumbopad[actor->unk6C_0]);
    if (character_getTransform(character_getActiveIndex()) != TRANSFORM_D_MUMBO) {
        _subaddiefade_entrypoint_1(actor, 0x87);
    }
}

void func_8080044C_chmumbopad(Actor* arg0)
{

    switch (arg0->unk70_10)
    {
    case 1:
        if (!(arg0->unk74_29))
        {
            func_80103110(arg0, 0U);
            if (func_80800098_chmumbopad(arg0) != 0)
            {
                _subaddiefade_entrypoint_3(arg0);
                func_80101FDC(arg0, 3U);
            }
        }
        arg0->unk74_29 = 0;
        return;
    case 2:
        if (!(arg0->unk74_29))
        {
            _subaddiefade_entrypoint_3(arg0);
            func_80101FDC(arg0, 3U);
        }
        arg0->unk74_29 = 0;
        return;
    }
}

s32 func_80800514_chmumbopad(Actor* arg0, s32 arg1, s32 arg2)
{

    switch (arg1)
    {
    case EVENT_91_ACTOR_STOOD_ON:

        if (!(arg0->unk64_19) && !(arg0->unk74_29) && !(arg0->unk0->unk28_13))
        {
            func_808008CC_chmumbopad(arg0, arg2);
        }
        func_80103110(arg0, 1U);
        break;
    case 0x32:
        func_80800674_chmumbopad(arg0, arg2);
        break;
    case 0xBB:
        if (arg2 == (arg0->unk6C_0))
        {
            arg0->unk0->unk28_13 = 0;
        }
        break;
    case 0x2E:
        if (((s16*)&arg2)[0] == 0x11DE)
        {
            _chintrotext_entrypoint_1(0x18BD, arg0->unk6C_0, 0, 1);
            arg0->unk64_19 = 0;
        }
    default:
        return 0;
    }
    return 1;
}

void func_8080063C_chmumbopad(Actor* arg0, s32 arg1)
{
    func_800F7874(arg1, arg0->unk0, arg0->position);
    func_800F5FA8(arg1);
}

// Spell cast: sends the cast message to this pad's target actor.
void func_80800674_chmumbopad(Actor *actor, s32 player)
{
    func_800F7CF4(player, 0x43, MUMBOPAD_DATA(actor)->unk0);
    func_800C067C(0x11DD);
    if (!func_80800048_chmumbopad(actor)) {
        _subaddiedialog_entrypoint_11(actor->unk0, 0x11DE, 6, actor->position, 0);
        actor->unk64_19 = 1;
    }
    actor->unk64_20 = 1;
    actor->unk74_30 = 0;
    func_800C067C(0x11DD);
    switch (actor->unk6C_0) {
        case 0:
        case 1:
            break;
        case 2:
            actor->unk64_20 = 0;
            break;
        case 3:
            event_sendToActorsOfType(0x337, 10, 0);
            break;
        case 4:
            event_sendToActorsOfType(0x39D, 10, 0);
            break;
        case 5:
            event_sendToActorsOfType(0x39C, 10, 0);
            break;
        case 6:
            event_sendToActorsOfType(0x297, EVENT_4B_MUMBO_MAGIC, 0);
            break;
        case 7:
            event_sendToActorsOfType(0x292, EVENT_4B_MUMBO_MAGIC, 0);
            break;
        case 8:
            event_sendToActorsOfType(0x28E, EVENT_4B_MUMBO_MAGIC, 8);
            break;
        case 9:
            event_sendToActorsOfType(0x28D, EVENT_4B_MUMBO_MAGIC, 9);
            actor->unk64_20 = 0;
            break;
        case 11:
            event_sendToActorsOfType(0x3EE, EVENT_4B_MUMBO_MAGIC, 0);
            actor->unk64_20 = 0;
            break;
        case 10:
            event_sendToActorsOfType(0x3F5, EVENT_4B_MUMBO_MAGIC, 0);
            actor->unk64_20 = 0;
            break;
        case 12:
            event_sendToActorsOfType(0x40E, EVENT_4B_MUMBO_MAGIC, 12);
            actor->unk64_20 = 0;
            break;
        case 13:
            event_sendToActorsOfType(0x346, EVENT_4B_MUMBO_MAGIC, 0);
            break;
        case 14:
            event_sendToActorsOfType(0x45A, EVENT_4B_MUMBO_MAGIC, 0);
            break;
        case 15:
            event_sendToActorsOfType(0x457, EVENT_4B_MUMBO_MAGIC, 0);
            break;
        case 16:
            event_sendToActorsOfType(0x4D8, EVENT_4B_MUMBO_MAGIC, 0);
            break;
    }
    ((MumboPadInfo *) actor->unk0)->unk_2A_5 = !actor->unk64_20;
}

// Mumbo stands on the pad: shows the tutorial text and, on the cast button, checks the
// per-pad preconditions before casting.
void func_808008CC_chmumbopad(Actor *actor, s32 player)
{
    s32 input[6];

    if (character_getActiveIndex() == player) {
        if (character_getTransform(player) == TRANSFORM_D_MUMBO) {
            controller_copyFaceButtons(0, input);
            actor->unk74_29 = 1;
            if (!flag_getValue(FLAG_09B_FTT_MUMBO_PAD_INSTRUCTIONS)) {
                flag_setValueTrue(FLAG_09B_FTT_MUMBO_PAD_INSTRUCTIONS);
                _subaddiedialog_entrypoint_11(actor->unk0, 0x11DD, 6, actor->position, 0);
            }
            if (input[1] == 1 && !actor->unk64_20 && !flag_getValue(FLAG3_9DE_UNK)) {
                switch (actor->unk6C_0) {
                    case 0:
                        if (!flag_getValue(FLAG_095_PROGRESS_MUMBO_MAGIC_LEVITATE_CHUFFY_RAISED)) {
                            func_8080063C_chmumbopad(actor, player);
                        }
                        break;
                    case 1:
                        if (!flag_getMultipleValue(FLAG_4FC_UNK, 4)) {
                            func_8080063C_chmumbopad(actor, player);
                        }
                        break;
                    case 2:
                        func_8080063C_chmumbopad(actor, player);
                        return;
                    case 3:
                        func_8080063C_chmumbopad(actor, player);
                        return;
                    case 4:
                        func_8080063C_chmumbopad(actor, player);
                        return;
                    case 5:
                        func_8080063C_chmumbopad(actor, player);
                        return;
                    case 6:
                        if (!flag_getValue(FLAG_0E9_MAGIC_SUNLIGHT_OXYGENATED_WATER)) {
                            func_8080063C_chmumbopad(actor, player);
                        }
                        break;
                    case 7:
                        if (!flag_getValue(FLAG_15F_UNK)) {
                            func_8080063C_chmumbopad(actor, player);
                        }
                        break;
                    case 8:
                        if (!flag_getValue(FLAG_160_UNK)) {
                            func_8080063C_chmumbopad(actor, player);
                        }
                        break;
                    case 9:
                        func_8080063C_chmumbopad(actor, player);
                        return;
                    case 11:
                        if (!flag_getValue(FLAG3_A05_UNK) && !flag_getValue(FLAG_329_PHYSICAL_GI_WallCrusherTurnedOff)) {
                            if (!flag_getValue(FLAG3_A06_UNK)) {
                                func_8080063C_chmumbopad(actor, player);
                                return;
                            }
                            if (!actor->unk74_30) {
                                actor->unk74_30 = 1;
                                _subaddiedialog_entrypoint_11(actor->unk0, 0x11E9, 0xE,
                                                              actor->position, 0x10);
                            }
                        }
                        break;
                    case 10:
                        if (!flag_getValue(FLAG3_A06_UNK)) {
                            if (!flag_getValue(FLAG3_A05_UNK)) {
                                func_8080063C_chmumbopad(actor, player);
                                return;
                            }
                            if (!actor->unk74_30) {
                                actor->unk74_30 = 1;
                                _subaddiedialog_entrypoint_11(actor->unk0, 0x11E9, 0xE,
                                                              actor->position, 0x10);
                            }
                        }
                        break;
                    case 12:
                        if (!flag_getValue(FLAG_1E1_PHYSICAL_CCL_RainbowSpawned) || !flag_getValue(FLAG_358_UNK) ||
                            !flag_getValue(FLAG_359_UNK) || !flag_getValue(FLAG_35A_UNK)) {
                            func_8080063C_chmumbopad(actor, player);
                        }
                        break;
                    case 13:
                        if (!flag_getMultipleValue(FLAG_1CA_PROGRESS_SABREMAN_STATE_1, 2)) {
                            func_8080063C_chmumbopad(actor, player);
                        }
                        break;
                    case 14:
                        if (flag_getValue(FLAG_375_PROGRESS_HFP_UFO_LANDED) && !flag_getValue(FLAG_376_PROGRESS_MUMBO_MAGIC_LIFEFORCE_ALIEN_ALIVE)) {
                            func_8080063C_chmumbopad(actor, player);
                            return;
                        }
                        if (!actor->unk74_30) {
                            actor->unk74_30 = 1;
                            _subaddiedialog_entrypoint_11(actor->unk0, 0x11EC, 0xE,
                                                          actor->position, 0x10);
                        }
                        break;
                    case 15:
                        if (!flag_getValue(FLAG_373_PROGRESS_HFP_SAVED_KID_2) && flag_getValue(FLAG2_6B4_UNK)) {
                            func_8080063C_chmumbopad(actor, player);
                            return;
                        }
                        if (!actor->unk74_30) {
                            actor->unk74_30 = 1;
                            _subaddiedialog_entrypoint_11(actor->unk0, 0x11EC, 0xE,
                                                          actor->position, 0x10);
                        }
                        break;
                    case 16:
                        if (flag_getValue(FLAG_4F3_STATION_TRAIN_PARKED_IN_IoH) && !flag_getValue(FLAG_15E_UNK)) {
                            if (!func_800C0638()) {
                                if (flag_getValue(FLAG_189_UNK)) {
                                    func_8080063C_chmumbopad(actor, player);
                                    return;
                                }
                                if (flag_getValue(FLAG2_6DB_UNK)) {
                                    _subaddiedialog_entrypoint_11(actor->unk0, 0x150E, 0xE,
                                                                  actor->position, 0x10);
                                    return;
                                }
                                _subaddiedialog_entrypoint_11(actor->unk0, 0x150F, 0xE,
                                                              actor->position, 0x10);
                                flag_setValueTrue(FLAG2_6DB_UNK);
                            }
                        } else if (!func_800C0638()) {
                            if (flag_getValue(FLAG2_6DC_UNK)) {
                                _subaddiedialog_entrypoint_11(actor->unk0, 0x150D, 0xE,
                                                              actor->position, 0x10);
                                return;
                            }
                            _subaddiedialog_entrypoint_11(actor->unk0, 0x150C, 0xE,
                                                          actor->position, 0x10);
                            flag_setValueTrue(FLAG2_6DC_UNK);
                        }
                }
            }
        } else if (!flag_getValue(FLAG_09A_FTT_MUMBO_PAD)) {
            flag_setValueTrue(FLAG_09A_FTT_MUMBO_PAD);
            _subaddiedialog_entrypoint_11(actor->unk0, 0x11DC, 6, actor->position, 0);
        }
    }
}

ActorData* chmumbopad_entrypoint_1(void)
{
    return &D_80801110_chmumbopad;
}
