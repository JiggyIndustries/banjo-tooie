#include "ba/setup.h"

extern u8 D_8012762C;

s32 basetup_entrypoint_0(void) 
{
    return 0x4;
}

void func_80800008_basetup(PlayerState *self)
{
    MapId map;
    s32 sp18;

    map = map_getCurrent();
    sp18 = map_getCurrentExit();
    if (!func_800DB9B0()) {
        if (((map == MAP_13A_CCL_CENTRAL_CAVERN) && (sp18 == 0xE)) || ((map == MAP_136_CCL_CLOUD_CUCKOOLAND) && (sp18 == 0x1B))) {
            if (flag_getValue(FLAG_327_TDL_DIPPYS_POOL_FULL)) {
                func_800A0FF0(self);
            }
        }
    }
}

void func_80800080_basetup(PlayerState *self)
{
    ShoeType shoes;

    shoes = _bashoes_entrypoint_1(self);
    if (func_800F40EC(self)) {
        switch (player_getTransformation(self)) {
            case TRANSFORM_1_BK:
                if (shoes == SHOETYPE_NO_SHOES || shoes == SHOETYPE_TURBO_TRAINER || shoes == SHOETYPE_CLAW_CLAMBER || shoes == SHOETYPE_SPRINGY_STEP) {
                    _bashoes_entrypoint_6(self, 1);
                }
                break;
            case TRANSFORM_B_KAZOOIE:
                if (shoes == SHOETYPE_TURBO_TRAINER || shoes == SHOETYPE_CLAW_CLAMBER || shoes == SHOETYPE_SPRINGY_STEP) {
                    _bashoes_entrypoint_6(self, 2);
                }
                break;
        }
    }
}

void func_80800140_basetup(f32 arg0[3])
{
    f32 sp24[3];
    f32 sp18[3];

    ml_vec3f_copy(sp18, arg0);
    arg0[1] -= 1000.0f;
    func_800C6A7C(sp18, arg0, sp24, 0x420025);
}

void func_80800194_basetup(PlayerState *self, f32 arg1[3], f32 arg2[3])
{
    TransformationId transformation;
    MapId map;
    s32 sp1C;

    transformation = player_getTransformation(self);
    map = map_getCurrent();
    sp1C = map_getCurrentExit();
    if (!func_800DB9B0()) {
        if (((map == MAP_112_TDL_TERRYDACTYLAND) && (sp1C == 0xF)) || ((map == MAP_116_TDL_INSIDE_MOUNTAIN) && (sp1C == 2))) {
            if (transformation == TRANSFORM_12_T_REX_SMALL) {
                func_80800140_basetup(arg1);
                func_80800140_basetup(arg2);
            }
        }
    }
}

void basetup_entrypoint_1(s32 arg0, s32 arg1)
{
    PlayerState *self;
    BanjoStateId state;
    s32 sp24;

    self = character_getPlayerState(arg1);
    state = _badata_entrypoint_35(self);
    sp24 = func_800EA068(8);
    switch (func_8009E958()) {
        case TRANSFORM_1_BK:
            if (sp24 && ability_getValue(ABILITY_15_BREEGULL_BLASTER)) {
                state = BS_STATE_C8_FP_ENTER_SLOW;
            }
            break;
        case TRANSFORM_9_FIRST_PERSON:
            if (sp24) {
                state = BS_STATE_CB_FP_ENTER_FAST;
            } else {
                state = BS_STATE_C9_PUTTING_AWAY_FP_KAZOOIE;
            }
            break;
    }
    func_800A3544(self, 0);
    bs_setState(self, state);
}

void func_808002D4_basetup(PlayerState *self)
{
    bastatetimer_set(self, BA_STATE_TIMER_ID_2_LONGLEG, func_8009E97C());
    bastatetimer_set(self, BA_STATE_TIMER_ID_3_TURBO_TALON, func_8009E988());
    if (func_8009EA64()) {
        bs_setState(self, _badata_entrypoint_33(self));
    } else if (func_8009EA20()) {
        bs_setState(self, BS_STATE_11E);
    } else {
        func_80800008_basetup(self);
        bs_setState(self, _badata_entrypoint_35(self));
    }
    func_80800080_basetup(self);
}

void func_80800394_basetup(PlayerState *self)
{
    s32 isTorpedo;
    s32 sp30;
    TransformationId transformation;
    s32 noState;
    TransformationId sp24;
    s32 found;

    isTorpedo = bs_getSplitStatus() == SPLIT_STATE_TALON_TORPEDO;
    sp30 = func_8008DAA8(self);
    transformation = player_getTransformation(self);
    noState = bs_getCurrentState(self) == BS_STATE_0_INVALID;
    if (sp30) {
        if (noState) {
            func_808002D4_basetup(self);
        }
    } else {
        if (noState) {
            func_808002D4_basetup(self);
        }
    }
    if (!sp30) {
        sp24 = player_getTransformation(self);
        if (character_includedInTransformMask(character_getActiveIndex(), ALLOW_CLOCKWORK)) {
            if (player_isSplitUp(self) && sp24 == TRANSFORM_A_BANJO) {
                func_800F457C(self, 2);
            } else {
                bs_setState(self, _badrone_entrypoint_29(self));
            }
        } else if (isTorpedo) {
            bs_setState(self, 0xED);
        } else {
            func_800F457C(self, 2);
        }
        if (func_800F8DA8(sp24)) {
            func_800F8D50(self->unk184, sp24);
        }
    } else {
        found = FALSE;
        switch (transformation) {
            case TRANSFORM_B_KAZOOIE:
                if (isTorpedo) {
                    found = TRUE;
                }
                break;
            case TRANSFORM_E_GOLDEN_GOLIATH:
            case TRANSFORM_11_CLOCKWORK:
                found = TRUE;
                break;
        }
        if (found) {
            func_800F8128(self->unk184);
        }
    }
}

s32 func_80800534_basetup(PlayerState *self)
{
    f32 sp2C[3];

    if (func_800DB9B0() || _glcutDll_entrypoint_1()) {
        func_80800394_basetup(self);
        return TRUE;
    }
    if (!func_8008DAA8(self)) {
        func_80800394_basetup(self);
        if (!func_800F99FC() && !func_800F99E8() && func_800F8B7C() && player_isSplitUp(self)) {
            _plcamera_entrypoint_13(self->unk184, func_800F8A50());
        }
        return TRUE;
    }
    if (func_800F99FC()) {
        if (player_getTransformation(self) == TRANSFORM_A_BANJO) {
            func_808002D4_basetup(self);
        }
        return TRUE;
    }
    if (func_800F99E8()) {
        func_80800394_basetup(self);
        return TRUE;
    }
    if (func_800F8B7C() && player_isSplitUp(self)) {
        bs_getSoloSpawnPos(player_getTransformation(self), sp2C);
        func_800F452C(self, sp2C);
        yaw_setIdeal(self, func_800F8A50());
        yaw_applyIdeal(self);
        _plcamera_entrypoint_13(self->unk184, func_800F8A50());
        func_80800394_basetup(self);
        return TRUE;
    }
    if (func_8009EA64()) {
        func_80800394_basetup(self);
        return TRUE;
    }
    return FALSE;
}

Prop *func_808006F0_basetup(s32 arg0)
{
    return _gccubesearch_entrypoint_14(_gemarkersDll_entrypoint_1(arg0), NULL);
}

Prop *func_8080071C_basetup(s32 arg0)
{
    s32 id = PROP_052_EXIT_SETUP_UNKNOWN;

    if (demo_isActive()) {
        return NULL;
    }
    if (arg0 > 0 && arg0 < 0x29) {
        id = arg0 + 0x52;
    }
    return _gccubesearch_entrypoint_14(id, NULL);
}

TransformationId func_80800778_basetup(PlayerState *self)
{
    TransformationId transformation = func_8009E958();

    switch (transformation) {
        case TRANSFORM_9_FIRST_PERSON:
            if (map_getCurrent() == MAP_116_TDL_INSIDE_MOUNTAIN) {
                transformation = TRANSFORM_1_BK;
                func_8009EB18(0);
            }
            break;
        case TRANSFORM_1_BK:
            if (func_800EA068(8)) {
                if (ability_getValue(ABILITY_15_BREEGULL_BLASTER)) {
                    transformation = TRANSFORM_9_FIRST_PERSON;
                }
            }
            break;
    }
    if (func_800EA068(0x40)) {
        switch (map_getCurrent()) {
            case MAP_182_MP_SUBMARINE:
                transformation = TRANSFORM_C_SUB;
                break;
            case MAP_188_MP_ZUBBAS_NEST:
                transformation = TRANSFORM_6_BEE;
                break;
            default:
                transformation = TRANSFORM_9_FIRST_PERSON;
                break;
        }
        func_8009E9D8(transformation);
    }
    return transformation;
}

void basetup_entrypoint_2(PlayerState *self)
{
    Prop *sp64;
    Prop *sp60;
    s32 sp5C;
    f32 sp50[3];
    f32 yaw;
    f32 sp40[3];
    TransformationId transformation;
    s32 pad;
    f32 sp2C[3];
    f32 sp28;

    if (player_getTransformation(self) == 4 || _gclevel_entrypoint_4(1)) {
        func_800F44DC(self, 0);
        return;
    }
    if (func_80800534_basetup(self)) {
        return;
    }
    sp5C = map_getCurrentExit();
    sp64 = func_808006F0_basetup(sp5C);
    if (sp64 != NULL) {
        sp60 = func_8080071C_basetup(sp5C);
    } else {
        if (_sudeathmatch_entrypoint_0(self->unk184, sp50, sp40)) {
            yaw = sp40[1];
        } else if (sp64 == NULL) {
            func_800F44DC(self, 0);
            return;
        }
        sp60 = NULL;
    }
    transformation = func_80800778_basetup(self);
    if (transformation == TRANSFORM_9_FIRST_PERSON) {
        _bashoes_entrypoint_6(self, 1);
        func_8009EB0C(0.0f);
        if (sp60 != NULL && !func_8009E994()) {
            transformation = func_8009E958();
        } else {
            func_800A3544(self, (D_8012762C == LEVEL_1B_MULTIPLAYER) ? TRUE : FALSE);
        }
    }
    player_setTransformation(self, transformation);
    func_80092778(self);
    func_800F44DC(self, 0);
    if (sp64 != NULL) {
        _gspropctrl_entrypoint_11(sp64, sp50);
        yaw = _gspropctrl_entrypoint_12(sp64);
    }
    func_800F44DC(self, 1);
    self->setup->unk0 = -1;
    if (func_8009EA4C() == 2) {
        if (func_800EA068(8) && ability_getValue(ABILITY_15_BREEGULL_BLASTER)) {
            func_8009EAD0(1);
        } else {
            yaw += 180.0f;
        }
    }
    yaw_setIdeal(self, yaw);
    yaw_applyIdeal(self);
    if (sp60 != NULL) {
        sp28 = 1.0f;
        if (func_800EA068(4)) {
            sp28 = _gspropctrl_entrypoint_13(sp60) * 0.1f;
        }
        _gspropctrl_entrypoint_11(sp60, sp2C);
        func_80800194_basetup(self, sp2C, sp50);
        func_800F452C(self, sp2C);
        func_808002D4_basetup(self);
        func_800F497C(self->unk184);
        func_800F49D4(self->unk184, (s32 (*)()) _basetup_entrypoint_1, (Unk80132ED0 *) self->unk184);
        func_800F4A8C(self->unk184, sp50, sp28);
    } else {
        func_800F452C(self, sp50);
        func_808002D4_basetup(self);
    }
}

void basetup_entrypoint_3(PlayerState *arg0) {}

void basetup_entrypoint_4(PlayerState *arg0) {}
