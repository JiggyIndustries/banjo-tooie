#include "ba/interrupt.h"
#include "ba/babykaz.h"

extern void func_80094430(PlayerState *, f32);
extern void func_800A391C(PlayerState *, f32);
extern void _bashoes_entrypoint_12(PlayerState *, f32);
extern void _baduo_entrypoint_20(PlayerState *, f32 *, f32);
extern void _baduo_entrypoint_9(PlayerState *, f32);
extern void _bainvisible_entrypoint_5(PlayerState *, f32);

s32 func_80099840(PlayerState *self, s32 arg1);
s32 func_80099B54(PlayerState *self);

s32 func_800995B0(void) {
    return sizeof(BaUnknownC0);
}

void func_800995B8(PlayerState *self, s32 arg1) {
    f32 sp34[3];
    f32 sp28[3];

    func_800A34CC(self, 1);
    switch (arg1) {
        case 0:
            func_800EC398(self->unkC0->unk14, sp34);
            func_800A34AC(self, sp34);
            break;
        case 1:
            func_800A34AC(self, self->unkC0->unk8);
            break;
        case 2:
            activePlayer_getCoords(sp34);
            func_800EFCD8(sp28, activePlayer_getYaw(), 100.0f);
            sp28[1] = 0.0f;
            sp34[0] += sp28[0];
            sp34[1] += sp28[1];
            sp34[2] += sp28[2];
            func_800A34AC(self, sp34);
            func_800A34CC(self, self->unkC0->unk1C);
            break;
        case 3:
            func_800A34AC(self, self->unkC0->unk8);
            break;
    }
}

s32 func_800996E0(PlayerState *self) {
    s32 health = player_getCurrentHealth(self);

    if (health < 2) {
        player_affectCurrentHealth(self, -health);
        return FALSE;
    }
    player_affectCurrentHealth(self, 1 - health);
    return TRUE;
}

s32 func_80099730(PlayerState *self, s32 arg1) {
    func_8009AD20(self, 0xD);
    func_800995B8(self, 2);
    if (arg1) {
        func_800996E0(self);
    } else {
        player_affectCurrentHealth(self, -1);
    }
    if (player_getCurrentHealth(self)) {
        return _badata_entrypoint_26(self);
    } else {
        return _badata_entrypoint_20(self);
    }
}

void func_800997BC(PlayerState *self) {
    f32 sp2C[3];
    f32 sp20[3];

    player_getCoords(self, sp20);
    ml_vec3f_getVecFromYaw(sp2C, yaw_get(self), 100.0f);
    sp20[0] += sp2C[0];
    sp20[1] += sp2C[1];
    sp20[2] += sp2C[2];
    func_800A34AC(self, sp20);
    player_affectCurrentHealth(self, -1);
}

s32 func_80099840(PlayerState *self, s32 arg1) {
    s32 health = player_getCurrentHealth(self);
    s32 cond = !arg1 && health;

    if (cond) {
        return _badata_entrypoint_26(self);
    }
    return _badata_entrypoint_20(self);
}

void func_8009989C(PlayerState *self, s32 arg1) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (arg1 == self->unkC0->unk28[i].unk24) {
            return;
        }
    }
    for (i = 0; i < 5; i++) {
        if (self->unkC0->unk28[i].unk24 == 0) {
            self->unkC0->unk28[i].unk24 = arg1;
            self->unkC0->unk28[i].unk18 = self->unkC0->unk18;
            self->unkC0->unk28[i].unk0 = self->unkC0->unk0;
            self->unkC0->unk28[i].unk4 = self->unkC0->unk4;
            self->unkC0->unk28[i].unk14 = self->unkC0->unk14;
            ml_vec3f_copy(self->unkC0->unk28[i].unk8, self->unkC0->unk8);
            return;
        }
    }
}

void func_80099970(PlayerState *self) {
    s32 i;
    s32 state;

    for (i = 0; i < 5; i++) {
        if (self->unkC0->unk28[i].unk24 != 0) {
            func_8009ACF4(self, self->unkC0->unk28[i].unk0);
            func_8009AD04(self, self->unkC0->unk28[i].unk4);
            func_8009AD14(self, self->unkC0->unk28[i].unk14);
            func_8009AD20(self, self->unkC0->unk28[i].unk18);
            func_8009AD44(self, self->unkC0->unk28[i].unk8);
            state = self->unkC0->unk28[i].unk24;
            self->unkC0->unk28[i].unk24 = 0;
            bs_checkInterrupt(self, state);
            return;
        }
    }
}

f32 func_80099A34(PlayerState *self) {
    return self->unkC0->unk0;
}

f32 func_80099A40(PlayerState *self) {
    return self->unkC0->unk4;
}

Unk80132ED0* func_80099A4C(PlayerState *self) {
    return self->unkC0->unk14;
}

s32 func_80099A58(PlayerState *self) {
    return self->unkC0->unk18;
}

s32 func_80099A64(PlayerState *self) {
    return self->unkC0->unk1C;
}

s32 func_80099A70(PlayerState *self) {
    return self->unkC0->unk20;
}


void func_80099A7C(PlayerState *self, f32 arg1[3]) { ml_vec3f_copy(arg1, self->unkC0->unk8); }

// Queues some interrupts, forwards others to the default dispatcher, else resets to state 0.
void func_80099AA8(PlayerState *player)
{
    s32 code = bs_getInterruptType(player);

    switch (code) {
        case 0xF:
        case 0x13:
        case 0x26:
        case 0x2A:
        case 0x30:
            func_8009989C(player, code);
            break;

        case 0x27:
        case 0x31:
        case 0x32:
        case 0x33:
        case 0x4D:
        case 0x62:
        case 0x63:
        case 0x6B:
        case 0x6C:
        case 0x7C:
        case 0x7D:
        case 0x81:
        case 0x89:
        case 0x91:
        case 0x98:
        case 0x9A:
            func_80099B94(player);
            return;
    }

    bs_setInterruptResponse(player, 1);
    bs_setState(player, BS_STATE_0_INVALID);
}

s32 func_80099B54(PlayerState *self) {
    func_8009EAE8(actorList_getFromMarker(func_80099A4C(self))->unk6C_9);
    return _badata_entrypoint_33(self);
}

// Default interrupt dispatcher: maps the current interrupt code to a state change.
void func_80099B94(PlayerState *player)
{
    s32 state_tmp;
    s32 cur_state;
    struct ba_unknown_C0_s *payload_a;
    s32 result;
    s32 damage;
    s32 state;
    s32 unk_0;
    f32 unk_2[3];
    s32 unk_3;
    Unk80132ED0 *marker;
    s16 unk_4[2];
    s16 unk_5[2];
    struct ba_unknown_C0_s *payload_b;
    struct ba_unknown_C0_s *payload_c;
    s32 unk_6;
    result = 1;
    state = 0;
    cur_state = bs_getCurrentState(player);

    switch (bs_getInterruptType(player)) {
        case 57:
            baflag_set(player, 37);
            baflag_set(player, 46);
            baflag_set(player, 36);
            state = _badrone_entrypoint_24(player);
            result = 2;
            goto block_180;
        case 94:
            baflag_set(player, 37);
            baflag_set(player, 58);
            baflag_set(player, 36);
            _bafpctrl_entrypoint_11(player, 6, 1);
            state = _badrone_entrypoint_24(player);
            result = 2;
            goto block_180;
        case 105:
            baflag_set(player, 36);
            if (bs_matchesCurrentStateType(player, BS_STATETYPE_9_FLYING)) {
                baflag_set(player, BA_FLAG_2F);
                baflag_set(player, BA_FLAG_30);
                _bafpctrl_entrypoint_11(player, 14, 1);
            } else
                state = _badrone_entrypoint_24(player);
            result = 2;
            goto block_180;
        case 10:
            result = 2;
            state = _badrone_entrypoint_28(player);
            goto block_180;
        case 81:
            if (func_8008DD90(player) == 0) {
                func_8009AD20(player, 1);
                case 106:
                    damage = func_80099A58(player);
                    if (damage)
                        player_affectCurrentHealth(player, -damage);
                    if (player_getCurrentHealth(player) == 0) {
                        state = func_80099840(player, 1);
                    } else
                        state = _badrone_entrypoint_17(player);
                    result = 2;
            }
            goto block_180;
        case 82:
            damage = func_80099A58(player);
            if (damage)
                player_affectCurrentHealth(player, -damage);
            if (player_getCurrentHealth(player) == 0) {
                state = func_80099840(player, 1);
            } else
                state = _badrone_entrypoint_20(player, player->unkC0->unk8, 2);
            result = 2;
            goto block_180;
        case 111:
            state = _badrone_entrypoint_18(player, player->unkC0->unk14);
            result = 2;
            goto block_180;
        case 107:
            _bafpctrl_entrypoint_13(player, 0);
            if (func_800A3404(player))
                func_8009337C(player, 1);
            if (func_8008DAA8(player) && player_getTransformation(player) != TRANSFORM_11_CLOCKWORK && player_inFirstPState(player) == 0 &&
                func_800A9420(player->unk184) == 0) {
                unk_0 = _character_findCharOfTransform(TRANSFORM_11_CLOCKWORK);
                if (unk_0 != -1)
                    func_800F7B9C(unk_0, 148);
            }
            result = 2;
            goto block_180;
        case 108:
            _bafpctrl_entrypoint_13(player, 1);
            if (func_800A3404(player))
                func_8009337C(player, 0);
            if (bs_isUncontrolled(player) == 0 && bs_currentStateHasFlag(player, 16) == 0 &&
                bs_currentStateHasFlag(player, 8) == 0 && _bafpctrl_entrypoint_4(player) == 3)
                _bafpctrl_entrypoint_19(player);
            result = 2;
            goto block_180;
        case 93:
            if (player->unkC0->unk18) {
                baflag_set(player, 57);
            } else
                baflag_clear(player, 57);
            result = 2;
            goto block_180;
        case 47:
            state = _badrone_entrypoint_20(player, player->unkC0->unk8, 1);
            result = 2;
            goto block_180;
        case 146:
            player_affectCurrentHealth(player, -1);
            state = _badrone_entrypoint_20(player, player->unkC0->unk8, 1);
            result = 2;
            goto block_180;
        case 36:
            if (func_8008DD90(player) == 0) {
                func_800995B8(player, 0);
                state = _badata_entrypoint_27(player);
                result = 2;
            }
            goto block_180;
        case 35:
            if (func_8008DD90(player) == 0) {
                func_800995B8(player, 1);
                state = _badata_entrypoint_27(player);
                result = 2;
            }
            goto block_180;
        case 45:
        case 152:
            func_800995B8(player, 3);
            if (player_inWater(player) && bs_matchesCurrentStateType(player, BS_STATETYPE_B_SWIM)) {
                state = 162;
            } else
                state = _badata_entrypoint_27(player);
            result = 2;
            goto block_180;
        case 137:
            _babounce_entrypoint_7(player, player->unkC0->unk14);
            result = 2;
            goto block_180;
        case 104:
            func_800995B8(player, 3);
            state = _badrone_entrypoint_22(player, player->unkC0->unk8);
            result = 2;
            goto block_180;
        case 69:
            if (character_includedInTransformMask(player->unk184, 513)) {
                state = 288;
            } else
                state = func_80099840(player, 1);
            result = 2;
            goto block_180;
        case 87:
            _bacough_entrypoint_4(player, 1);
            result = 2;
            goto block_180;
        case 86:
            _bacough_entrypoint_4(player, 2);
            result = 2;
            goto block_180;
        case 68:
            state = 287;
            result = 2;
            goto block_180;
        case 19:
            player_affectCurrentHealth(player, -0x3E7);
        case 11:
            func_800997BC(player);
            state = func_80099840(player, 0);
            result = 2;
            goto block_180;
        case 38:
            player_affectCurrentHealth(player, -0x3E7);
            _basudie_entrypoint_1(player);
            _basudie_entrypoint_0(player);
            result = 2;
            goto block_180;
        case 25:
            state = func_8009F354(player);
            result = 2;
            goto block_180;
        case 17:
            state = 84;
            result = 2;
            goto block_180;
        case 77:
            _bababykaz_entrypoint_14(player);
            result = 2;
            goto block_180;
        case 124:
            state = _badrone_entrypoint_19(player);
            result = 2;
            goto block_180;
        case 76:
            _baduo_entrypoint_15(player, player->unkC0->unk8);
            result = 2;
            goto block_180;
        case 62:
            _baduo_entrypoint_17(player, player->unkC0->unk8);
            result = 2;
            goto block_180;
        case 60:
            _baduo_entrypoint_18(player, player->unkC0->unk8);
            result = 2;
            goto block_180;
        case 63:
            payload_a = player->unkC0;
            _baduo_entrypoint_20(player, payload_a->unk8, payload_a->unk0);
            result = 2;
            goto block_180;
        case 95:
            func_80094430(player, player->unkC0->unk0);
            result = 2;
            goto block_180;
        case 43:
            baflag_set(player, 56);
            _bashoes_entrypoint_12(player, player->unkC0->unk0);
            if (bs_stateHasFlag(player, cur_state, 64) == 0)
                state = func_8009F354(player);
            result = 2;
            goto block_180;
        case 41:
            baflag_set(player, 55);
            _bashoes_entrypoint_12(player, player->unkC0->unk0);
            if (bs_stateHasFlag(player, cur_state, 64) == 0)
                state = func_8009F354(player);
            result = 2;
            goto block_180;
        case 26:
            baflag_set(player, BA_FLAG_10_TOUCHING_TURBO_TRAINERS);
            _bashoes_entrypoint_12(player, player->unkC0->unk0);
            if (bs_stateHasFlag(player, cur_state, 64) == 0)
                state = func_8009F354(player);
            result = 2;
            goto block_180;
        case 27:
            baflag_set(player, BA_FLAG_E_TOUCHING_WADING_BOOTS);
            func_800A391C(player, player->unkC0->unk0);
            state = func_8009F354(player);
            result = 2;
            goto block_180;
        case 71:
            marker = func_80099A4C(player);
            _suegg_entrypoint_6(marker, unk_2, &unk_3);
            func_8009AD20(player, _gcegg_entrypoint_7(unk_3) + 2);
            if (func_8009BD44(player) != 3 && func_8008DD90(player) == 0) {
                func_800995B8(player, 0);
                if (event_sendToActorByMarker(marker, EVENT_1C_PLAYER_HURT, player->unk184) != 1)
                    player_affectCurrentHealth(player, -1);
                state = func_80099840(player, 0);
                result = 2;
            }
            goto block_180;
        case 31:
            if (func_8009BD44(player) != 3 && func_8008DD90(player) == 0 && func_8008E974(player)) {
                case 49:
                    func_800995B8(player, 2);
                    player_affectCurrentHealth(player, -1);
                    state = func_80099840(player, 0);
                    result = 2;
            }
            goto block_180;
        case 33:
            if (func_8009BD44(player) != 3 && func_8008DD90(player) == 0) {
                case 51:
                    func_800995B8(player, 0);
                    if (event_sendToActorByMarker(player->unkC0->unk14, EVENT_1C_PLAYER_HURT,
                                      player->unk184) != 1)
                        player_affectCurrentHealth(player, -1);
                    state = func_80099840(player, 0);
                    result = 2;
            }
            goto block_180;
        case 78:
            if (func_8009BD44(player) != 3) {
                func_800995B8(player, 1);
                player_affectCurrentHealth(player, -func_80099A58(player));
                if (player->deathmatch) {
                    if (player_getCurrentHealth(player) == 0)
                        event_sendToActorsOfType(PROP_2C4_FPS_GAME, EVENT_70_MULTIPLAYER_KILL,
                                                 player->unk184 * 16 | func_80099A70(player));
                    if (player_getTransformation(player) == TRANSFORM_6_BEE) {
                        state = _badata_entrypoint_26(player);
                    } else
                        state = func_80099840(player, 0);
                } else
                    state = func_80099840(player, 0);
                result = 2;
            }
            goto block_180;
        case 32:
            if (func_8009BD44(player) != 3) {
                func_800995B8(player, 1);
                player_affectCurrentHealth(player, -1);
                state = func_80099840(player, 0);
                result = 2;
            }
            goto block_180;
        case 46:
            func_800995B8(player, 3);
            player_affectCurrentHealth(player, -1);
            state = func_80099840(player, 0);
            result = 2;
            goto block_180;
        case 145:
            state = _badrone_entrypoint_21(player);
            result = 2;
            goto block_180;
        case 64:
            _baduo_entrypoint_11(player, 1);
            result = 2;
            goto block_180;
        case 132:
            if (func_800A3970(player, player->unkC0->unk18))
                result = 2;
            goto block_180;
        case 20:
            state = 5;
            result = 2;
            goto block_180;
        case 96:
            bs_setSplitStatus(1);
            _baduo_entrypoint_7(player, 1);
            func_800A0CF4(player, 1);
            player_setTransformation(player, TRANSFORM_1_BK);
            func_800A3904(player, 1);
            goto block_180;
        case 53:
            baflag_set(player, BA_FLAG_1A);
            state = func_8009F354(player);
            result = 2;
            goto block_180;
        case 4:
        case 5:
            _baduo_entrypoint_10(player, 0);
            _baduo_entrypoint_11(player, 0);
            result = 2;
            goto block_180;
        case 58:
            if (player_isSplitUp(player)) {
                _baduo_entrypoint_11(player, 1);
                result = 2;
            } else {
                _baduo_entrypoint_8(player, player->unkC0->unk8);
                _baduo_entrypoint_9(player, player->unkC0->unk0 + 180.0f);
                _baduo_entrypoint_10(player, 1);
                result = 2;
            }
            goto block_180;
        case 59:
            if (player_isSplitUp(player)) {
                _baduo_entrypoint_11(player, 1);
                _baduo_entrypoint_8(player, player->unkC0->unk8);
                result = 2;
            }
            goto block_180;
        case 65:
            _baduo_entrypoint_11(player, 0);
            result = 2;
            goto block_180;
        case 149:
            func_8009EC08(unk_4, unk_5);
            unk_4[1] = func_80099A58(player);
            unk_5[1] = func_80099A64(player);
            if (unk_4[0] != unk_4[1] || unk_5[0] != unk_5[1])
                func_8009EB24(unk_4[1], unk_5[1]);
            result = 2;
            goto block_180;
        case 150:
            func_8009EBD0();
            result = 2;
            goto block_180;
        case 151:
            func_800A05DC(player);
            result = 2;
            goto block_180;
        case 39:
            state = func_80099B54(player);
            result = 2;
            goto block_180;
        case 52:
            state = _badrone_entrypoint_26(player);
            result = 2;
            goto block_180;
        case 12:
            unk_0 = activePlayer_getTransformation();
            unk_6 = !(unk_0 == 1);
            if (unk_6)
                unk_6 = !(unk_0 == 10);
            if (bs_getControlState(player) == 0 && unk_6 == 0 && baflag_isTrue(player, BA_FLAG_F) == 0 &&
                player_isStable(player) == 0) {
                state = 79;
                result = 2;
            }
            goto block_180;
        case 61:
            _baduo_entrypoint_19(player);
            result = 2;
            goto block_180;
        case 30:
            if (func_8008D630(player)) {
                result = 2;
                state = _badata_entrypoint_29(player);
            }
            goto block_180;
        case 29:
            if (func_8008D630(player)) {
                result = 2;
                state = _badata_entrypoint_31(player);
            }
            goto block_180;
        case 28:
            if (func_8008D630(player)) {
                result = 2;
                state = _badata_entrypoint_32(player);
            }
            goto block_180;
        case 21:
            result = 2;
            if (bs_getStateType(player, cur_state) == BS_STATETYPE_9_FLYING)
                state = 36;
            else
                switch (func_800F40EC(player)) {
                    case 1:
                        state = 45;
                        break;
                    case 2:
                        state = 43;
                        break;
                    case 0:
                        if (player_isStable(player))
                            state_tmp = _badata_entrypoint_34(player);
                        else
                            state_tmp = _badata_entrypoint_24(player);
                        state = state_tmp;
                }
            baphysics_set_target_horizontal_velocity(player, 0);
            func_8009BA9C(player, 0);
            goto block_180;
        case 37:
            result = 2;
            state = _badata_entrypoint_32(player);
            goto block_180;
        case 147:
            _bafpctrl_entrypoint_19(player);
            result = 2;
            goto block_180;
        case 138:
            func_80094574(player, player->unkC0->unk18);
            result = 2;
            goto block_180;
        case 56:
            result = 2;
            state = 181;
            goto block_180;
        case 89:
            _basquash_entrypoint_3(player, 1);
            state = func_80099730(player, 0);
            goto block_180;
        case 90:
            _basquash_entrypoint_3(player, 1);
            state = func_80099730(player, 1);
            goto block_180;
        case 154:
            _basquash_entrypoint_3(player, 1);
            goto block_180;
        case 91:
            _basquash_entrypoint_3(player, 2);
            state = func_80099730(player, 0);
            goto block_180;
        case 92:
            _basquash_entrypoint_3(player, 2);
            state = func_80099730(player, 1);
            goto block_180;
        case 15:
            baflag_set(player, BA_FLAG_6);
            state = func_8009F354(player);
            result = 2;
            goto block_180;
        case 48:
            player_affectCurrentHealth(player, -0x3E7);
            baflag_set(player, BA_FLAG_6);
            state = func_8009F354(player);
            result = 2;
            goto block_180;
        case 55:
            state = _badrone_entrypoint_27(player);
            result = 2;
            goto block_180;
        case 42:
            result = 2;
            state = func_8009F354(player);
            baflag_set(player, BA_FLAG_14_LOSE_BOGGY_RACE);
            goto block_180;
        case 73:
            baflag_set(player, BA_FLAG_2_ON_SPRING_PAD);
            result = 2;
            goto block_180;
        case 74:
            baflag_set(player, BA_FLAG_1_ON_FLIGHT_PAD);
            result = 2;
            goto block_180;
        case 97:
            _bsfirstp_entrypoint_26(player);
            return;
        case 139:
            state = 66;
            result = 2;
            goto block_180;
        case 98:
            func_800A3544(player, 1);
            func_8009337C(player, 0);
            result = 2;
            goto block_180;
        case 99:
            func_800A3544(player, 0);
            func_8009337C(player, 1);
            result = 2;
            goto block_180;
        case 102:
            payload_b = player->unkC0;
            func_8008ED88(player, payload_b->unk8, payload_b->unk14);
            result = 2;
            goto block_180;
        case 103:
            _bainvisible_entrypoint_5(player, player->unkC0->unk0);
            result = 2;
            goto block_180;
        case 125:
            if (player->deathmatch) {
                _badeathmatch_entrypoint_5(
                    player,
                    _badeathmatch_entrypoint_4(player->unkC0->unk18),
                    player->unkC0->unk1C);
                result = 2;
            } else {
                payload_c = player->unkC0;
                inventory_addValue(payload_c->unk18, payload_c->unk1C);
                result = 2;
            }
            goto block_180;
        case 140:
            bafalldamage_start(player);
    }

block_180:
    bs_setInterruptResponse(player, result);
    bs_setState(player, state);
}

void func_8009AB78(PlayerState *self) {
    TransformationId transform;
    s32 sp28;
    BanjoStateId next;

    transform = player_getTransformation(self);
    sp28 = 1;
    next = BS_STATE_0_INVALID;
    switch (bs_getInterruptType(self)) {
        case 0x12:
            if (baflag_isFalse(self, BA_FLAG_F) && bastatetimer_isDone(self, BA_STATE_TIMER_ID_0_UNKNOWN)
                && (transform == TRANSFORM_1_BK || transform == TRANSFORM_A_BANJO)) {
                sp28 = 2;
                func_8008F6B8(self, func_8008E9AC(self));
            }
            break;
        case 8:
            next = 0x3C;
            sp28 = 2;
            break;
        default:
            _bahold_entrypoint_4(self);
            func_80099B94(self);
            return;
    }
    bs_setState(self, next);
    bs_setInterruptResponse(self, sp28);
}

void func_8009AC6C(PlayerState *self) {
    s32 i;

    self->unkC0->unk18 = 0;
    self->unkC0->unk14 = NULL;
    ml_vec3f_clear(self->unkC0->unk8);
    for (i = 0; i < 5; i++) {
        self->unkC0->unk28[i].unk24 = 0;
    }
}

void func_8009ACF4(PlayerState* arg0, f32 arg1) {
    arg0->unkC0->unk0 = arg1;
}
void func_8009AD04(PlayerState* arg0, f32 arg1) {
    arg0->unkC0->unk4 = arg1;
}

void func_8009AD14(PlayerState* arg0, Unk80132ED0* arg1) {
    arg0->unkC0->unk14 = arg1;
}

void func_8009AD20(PlayerState* arg0, s32 arg1) {
    arg0->unkC0->unk18 = arg1;
}

void func_8009AD2C(PlayerState* arg0, s32 arg1) {
    arg0->unkC0->unk1C = arg1;
}

void func_8009AD38(PlayerState* arg0, s32 arg1) {
    arg0->unkC0->unk20 = arg1;
}

void func_8009AD44(PlayerState *self, f32 arg1[3]) {
    ml_vec3f_copy(self->unkC0->unk8, arg1);
}
