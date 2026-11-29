#include "core2/1E7BFA0.h"

extern f32 _basnowball_entrypoint_5(PlayerState *);
extern void func_8009DC98(PlayerState *, s32, f32, f32);
extern void _fxstep_entrypoint_10(FxStep *, s32);
extern void _fxstep_entrypoint_13(FxStep *, s32);
extern void _bsvan_entrypoint_2(PlayerState *);
extern void _bswasher_entrypoint_0(PlayerState *);

s16 D_80119320[16] = {44, -350, 300, -350, 350, 500, 350, 2586, 0, 0, 0, 0, 0, 0, 0, 0};
f32 D_80119340[20][3] = {{5e+01f, 5e+01f, 5e+01f}, {5e+01f, 65.0f, 1.2e+02f}, {5e+01f, 5e+01f, 1e+02f}, {5e+01f,
    5e+01f, 5e+01f}, {5e+01f, 5e+01f, 5e+01f}, {5e+01f, 5e+01f, 5e+01f}, {5e+01f,
    5e+01f, 1e+02f}, {9e+01f, 75.0f, 1.5e+02f}, {5e+01f, 45.0f, 7e+01f}, {5e+01f,
    5e+01f, 5e+01f}, {5e+01f, 65.0f, 1.2e+02f}, {4e+01f, 65.0f, 1e+02f}, {85.0f,
    65.0f, 1.3e+02f}, {5e+01f, 74.0f, 1.4e+02f}, {1.5e+02f, 3e+02f, 6e+02f}, {4e+01f,
    5e+01f, 1e+02f}, {1e+02f, 74.0f, 148.0f}, {25.0f, 3e+01f, 6e+01f}, {9e+01f, 75.0f,
    1.5e+02f}, {3e+02f, 3e+02f, 6e+02f}};
f32 D_80119430[20][2] = {{5e+01f, 5e+01f}, {65.0f, 65.0f}, {5e+01f, 5e+01f}, {5e+01f, 5e+01f}, {5e+01f, 5e+01f},
    {5e+01f, 5e+01f}, {5e+01f, 5e+01f}, {84.0f, 84.0f}, {5e+01f, 5e+01f}, {5e+01f,
    5e+01f}, {65.0f, 65.0f}, {65.0f, 65.0f}, {9e+01f, 9e+01f}, {7e+01f, 7e+01f},
    {3e+02f, 3e+02f}, {5e+01f, 5e+01f}, {1.2e+02f, 6e+01f}, {25.0f, 25.0f}, {84.0f,
    84.0f}, {3e+02f, 3e+02f}};
f32 D_801194D0[16] = {1.0f, 1.6f, 1.6f, 1.0f, 1.0f, 1.0f, 1.6f, 1.6f, 1.4f, 1.6f, 1.6f, 1.6f, 1.6f, 1.6f, 1.6f, 1.6f};

s32 func_800A26B0(void) 
{
    return sizeof(BaUnknown124);
}

void func_800A26B8(PlayerState* self)
{
    f32 position[3];
    f32 waterHeight;
    f32 sp2C;
    f32 sp28;

    player_getCoords(self, position);
    waterHeight = player_getWaterHeight(self);
    func_80095870(self, &sp2C, &sp28);
    if (!(sp2C + sp28 < waterHeight - position[1]))
    {
        position[1] = waterHeight;
        func_8009FC34(self, 1);
        func_800BABB8(_fxsplash_entrypoint_2(position, 25.0f), NULL, NULL, 1.0f, D_80119320);
    }
}

void func_800A275C(PlayerState* self, s32 arg1)
{
    f32 position[3];
    f32 speed;
    Emitter *handle;

    func_8009FC34(self, 2);
    speed = ml_map_f(baphysics_get_horizontal_velocity(self), 0.0f, 500.0f, 70.0f, 250.0f);
    func_8008FE94(self->unk124->unk4, position);
    if (arg1 == 0)
    {
        position[1] = player_getWaterHeight(self);
    }
    handle = _fxsplash_entrypoint_2(position, 8.0f);
    func_800BA930(handle, -speed, 300, -speed, speed, 350, speed);
    func_800BA22C(handle, 5);
}

// Footstep callback: per-terrain sfx, screen shake and splashes.
void func_800A2848(struct FxStep* step, s32 event, s32 player_index)
{
    s32 unk_1;
    s32 in_water;
    s32 is_splash_event;
    PlayerState *player;
    player = character_getPlayerState(player_index);
    is_splash_event = event == 4 || event == 11 || ((event == 21) != 0);
    in_water = player_inWater(player);
    if (is_splash_event)
        func_800A275C(player, event == 21);
    switch (activePlayer_getTransformation()) {
        case 15:
            if (is_splash_event || in_water)
                _fxstep_entrypoint_13((step), 14);
            else
                func_8009DB04(player, 0x448, 1.0f, 5000);
            break;
        case 14:
            _bashake_entrypoint_0(player, 0, 0);
            _fxstep_entrypoint_13((step), 19);
            if (event == 20)
                _fxstep_entrypoint_13((step), 20);
            break;
        case 19:
            _bashake_entrypoint_0(player, 0, 0);
            _fxstep_entrypoint_13((step), 22);
            break;
        case 1:
        case 11:
            if (bs_currentStateHasFlag(player, 0x80)) {
                switch (_bashoes_entrypoint_1(player)) {
                    case 4:
                        _fxstep_entrypoint_13((step), 23);
                        break;
                    case 5:
                        _fxstep_entrypoint_13((step), 26);
                        break;
                }
            }
    }
}

// Second footstep callback; same terrain handling with other step effects.
void func_800A2A00(struct FxStep* step, s32 event, s32 player_index)
{
    PlayerState *player;
    s32 terrain;
    f32 snow_amount;
    s32 shoe_type;
    s32 is_splash;
    f32 sfx_volume;

    player = character_getPlayerState(player_index);
    is_splash = event == 4;
    if (is_splash == 0) {
        is_splash = event == 0xB;
        if (is_splash == 0) {
            is_splash = player_inWater(player) != 0;
        }
    }
    if (is_splash != 0) {
        func_800A26B8(player);
    }
    terrain = activePlayer_getTransformation();
    switch (terrain) {
        case 2:
            snow_amount = _basnowball_entrypoint_5(player);
            _basnowball_entrypoint_10(player);
            sfx_volume = ml_map_f(snow_amount, 0.0f, 1.0f, 1.5f, 0.85f);
            func_8009DB04(player, 0x56E, sfx_volume,
                          (s32) ml_map_f(snow_amount, 0.0f, 1.0f, 8000.0f, 32767.0f));
            if (snow_amount == 1.0f) {
                _bashake_entrypoint_0(player, 1, 2);
            }
            return;
        case 14:
            _fxstep_entrypoint_10((step), 0x13);
            if (event == 0x14) {
                _fxstep_entrypoint_13((step), 0x14);
            }
            _bashake_entrypoint_0(player, 3, 3);
            return;
        case 19:
            _fxstep_entrypoint_10((step), 0x16);
            _bashake_entrypoint_0(player, 3, 3);
            return;
        case 18:
            _bashake_entrypoint_0(player, 1, 2);
            return;
        case 16:
            func_8009DBF0(player, 0x4C7, 1.3f);
            _bashake_entrypoint_0(player, 1, 2);
            _bsvan_entrypoint_2(player);
            return;
        case 7:
            func_8009DC98(player, 0x4C1, 0.9f, 0.92f);
            _bashake_entrypoint_0(player, 1, 2);
            _bswasher_entrypoint_0(player);
            return;
        // Matching: stray empty statement after the case label.
        case 1:;
        case 11:
            if (bs_currentStateHasFlag(player, 0x80) != 0) {
                shoe_type = _bashoes_entrypoint_1(player);
                switch (shoe_type) {
                    case 4:
                        _fxstep_entrypoint_10((step), 0x17);
                        return;
                    case 5:
                        _fxstep_entrypoint_10((step), 0x1A);
                }
            }
    }
}

void func_800A2C84(PlayerState* self)
{
    f32 position[3];

    player_getCoords(self, position);
    _fxstep_entrypoint_6(self->unk124->step, position);
    _fxstep_entrypoint_5(self->unk124->step, func_80096628(self), player_getWaterHeight(self));
}

void func_800A2CE8(PlayerState* self, f32 arg1, s32 arg2)
{
    if (anctrl_isAt(baanim_getAnimCtrlPtr(self), arg1))
    {
        func_800A2EEC(self, arg2);
    }
}

void func_800A2D2C(PlayerState* self, f32 arg1, s32 arg2)
{
    if (anctrl_isAt(baanim_getAnimCtrlPtr(self), arg1))
    {
        func_800A2FCC(self, arg2);
    }
}

void func_800A2D70(PlayerState* self)
{
    _fxstep_entrypoint_0(self->unk124->step);
}

void func_800A2D94(PlayerState* self)
{
    self->unk124->step = _fxstep_entrypoint_1();
    func_800A2EDC(self, 1.0f);
    _fxstep_entrypoint_3(self->unk124->step, !game_isMultiplayer());
    _fxstep_entrypoint_4(self->unk124->step, func_800A2A00, self->unk184);
    _fxstep_entrypoint_7(self->unk124->step, func_800A2848, self->unk184);
}

void func_800A2E18(PlayerState* self)
{
    BanjoStateId state;

    state = bs_getCurrentState(self);
    func_800A2C84(self);
    if ((bs_getStateType(self, state) == BS_STATETYPE_8_STILT) || bs_stateHasFlag(self, state, 0x40))
    {
        _fxstep_entrypoint_8(self->unk124->step, 0.2f, self->unk124->unk8);
    }
    else
    {
        _fxstep_entrypoint_8(self->unk124->step, 0.0f, self->unk124->unk8);
    }
}

void func_800A2EAC(PlayerState* self)
{
    func_800A2C84(self);
    _fxstep_entrypoint_9(self->unk124->step);
}

void func_800A2EDC(PlayerState* self, f32 arg1)
{
    self->unk124->unk8 = arg1;
}

void func_800A2EEC(PlayerState* self, s32 arg1)
{
    BanjoStateId state;

    state = bs_getCurrentState(self);
    func_800A2C84(self);
    self->unk124->unk4 = arg1;
    if ((bs_getStateType(self, state) == BS_STATETYPE_8_STILT) || bs_stateHasFlag(self, state, 0x40))
    {
        _fxstep_entrypoint_11(self->unk124->step, 0.2f, self->unk124->unk8);
    }
    else
    {
        _fxstep_entrypoint_11(self->unk124->step, 0.0f, self->unk124->unk8);
    }
}

void func_800A2F90(PlayerState* self, s32 arg1)
{
    _fxstep_entrypoint_2(self->unk124->step, 0);
    func_800A2EEC(self, arg1);
}

void func_800A2FCC(PlayerState* self, s32 arg1)
{
    func_800A2C84(self);
    self->unk124->unk4 = arg1;
    _fxstep_entrypoint_12(self->unk124->step);
}

void func_800A300C(PlayerState* self)
{
    self->unk124->step = func_800BC3F0(self->unk124->step);
}

s32 func_800A3040(void) 
{
    return sizeof(ba_unkA0_s);
}

f32 player_getSpeedModifier(PlayerState* self)
{
    if (!cheat_isActive(CHEAT_7_SUPERBANJO))
    {
        return 1.0f;
    }
    if (player_wearingClawClambers(self) != 0)
    {
        return 1.2f;
    }
    return D_801194D0[self->unkA0->transformation];
}

void func_800A30B4(PlayerState* self, f32* arg1, f32* arg2)
{
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 temp_f0;

    func_800A3148(self, &sp24, &sp20, &sp1C);
    temp_f0 = sp1C * 0.5f;
    ml_vec3f_assign_value(arg1, -sp24, sp20 - temp_f0, -sp24);
    ml_vec3f_assign_value(arg2, sp24, sp20 + temp_f0, sp24);
}

void func_800A3148(PlayerState* self, f32* arg1, f32* arg2, f32* arg3)
{
    f32 temp_f0;
    u8 temp_v1;

    temp_v1 = self->unkA0->transformation;
    *arg1 = D_80119340[temp_v1][0];
    *arg2 = D_80119340[temp_v1][1];
    *arg3 = D_80119340[temp_v1][2];
    switch (temp_v1)
    {
    case 2:
        temp_f0 = _basnowball_entrypoint_4(self);
        *arg1 *= temp_f0;
        *arg2 *= temp_f0;
        *arg3 *= temp_f0;
        return;
    case 9:
        _bsfirstp_entrypoint_6(self, arg1, arg2, arg3);
        return;
    }
}

void func_800A3200(PlayerState* self, f32* arg1, f32* arg2)
{
    f32 temp_f0;
    u8 temp_v0;

    temp_v0 = self->unkA0->transformation;
    *arg1 = D_80119430[temp_v0][0];
    *arg2 = D_80119430[temp_v0][1];
    if (temp_v0 == 2)
    {
        temp_f0 = _basnowball_entrypoint_4(self);
        *arg1 *= temp_f0;
        *arg2 *= temp_f0;
    }
}

TransformationId player_getTransformation(PlayerState* self)
{
    return (TransformationId)self->unkA0->transformation;
}

s32 func_800A3280(PlayerState* self)
{
    return (s32)self->unkA0->unk2A;
}

f32 func_800A328C(PlayerState* self)
{
    return self->unkA0->unk48;
}

f32 func_800A3298(PlayerState* self)
{
    return self->unkA0->unk48 - player_getWaterHeight(self);
}

void func_800A32C4(PlayerState* self, f32* arg1) { ml_vec3f_copy(arg1, self->unkA0->unk0); }

u8 func_800A32EC(PlayerState* self)
{
    return self->unkA0->unk2B;
}

Unk80132ED0* func_800A32F8(PlayerState* self)
{
    return self->unkA0->unk44;
}

s32 bs_isBKTogether(PlayerState* self)
{
    return bs_getSplitStatus() == SPLIT_STATE_NOTSPLIT;
}

void func_800A3328(PlayerState* self, f32* arg1)
{
    ml_vec3f_copy(arg1, self->unkA0->unk2C);
}

u8 func_800A3354(PlayerState* self)
{
    return self->unkA0->unk54;
}

u8 func_800A3360(PlayerState* self)
{
    return self->unkA0->unk55;
}

u8 func_800A336C(PlayerState* self)
{
    return self->unkA0->unk3C;
}

f32 func_800A3378(PlayerState* self)
{
    return self->unkA0->unk38 * 1;
}

f32 func_800A3394(PlayerState* self)
{
    return self->unkA0->unk24;
}

void func_800A33A0(PlayerState* self, f32* arg1) { ml_vec3f_copy(arg1, self->unkA0->unkC); }

void func_800A33CC(PlayerState* self, f32* arg1) { ml_vec3f_copy(arg1, self->unkA0->unk18); }

u8 func_800A33F8(PlayerState* self)
{
    return self->unkA0->unk28;
}

u8 func_800A3404(PlayerState* self)
{
    return self->unkA0->unk3F;
}

void player_setTransformation(PlayerState* self, TransformationId nextTransform)
{
    ba_unkA0_s* var_v0;

    var_v0 = self->unkA0;
    if (var_v0->transformation == TRANSFORM_A_BANJO)
    {
        func_800947EC(self, 1, 0);
        func_800A0D68(self, 0);
        var_v0 = self->unkA0;
    }
    var_v0->transformation = nextTransform;
    if (self->unkA0->transformation == TRANSFORM_A_BANJO)
    {
        func_800947EC(self, 1, 1);
        func_800A0D68(self, 1);
    }
}

void func_800A34A0(PlayerState* self, s32 arg1)
{
    self->unkA0->unk2A = arg1;
}

void func_800A34AC(PlayerState* self, f32* arg1)
{
    ml_vec3f_copy(self->unkA0->unk0, arg1);
}

void func_800A34CC(PlayerState* self, s32 arg1)
{
    self->unkA0->unk2B = arg1;
}

void func_800A34D8(PlayerState* self, Unk80132ED0 *arg1)
{
    self->unkA0->unk44 = arg1;
}

void func_800A34E4(PlayerState* self, s32 arg1)
{
    self->unkA0->unk3C = arg1;
}

void func_800A34F0(PlayerState* self, f32* arg1)
{
    ml_vec3f_copy(self->unkA0->unkC, arg1);
}

void func_800A3514(PlayerState* self, f32* arg1)
{
    ml_vec3f_copy(self->unkA0->unk18, arg1);
}

void func_800A3538(PlayerState* self, s32 arg1)
{
    self->unkA0->unk28 = arg1;
}

void func_800A3544(PlayerState* self, s32 arg1)
{
    self->unkA0->unk3F = arg1;
}

void func_800A3550(PlayerState* self, s32 arg1)
{
    self->unkA0->unk50 = arg1;
}

void func_800A355C(PlayerState* self)
{
    f32 sp24;
    s32 sp20;
    ba_unkA0_s* temp_v0;

    sp24 = player_getCoordVertical(self);
    sp20 = player_movementGroup(self);
    if ((player_isStable(self) != 0) || (player_inWater(self) != 0) || ((sp20 == 0xA) && (func_8008EF3C(self, NULL) != 3)) || (sp20 == 5))
    {
        func_800A3550(self, 1);
    }
    else
    {
        func_800A3550(self, 2);
    }
    temp_v0 = self->unkA0;
    if ((temp_v0->unk50 != 2) || !(sp24 <= temp_v0->unk4C))
    {
        temp_v0->unk48 = temp_v0->unk4C;
        self->unkA0->unk4C = sp24;
    }
}

void func_800A3644(PlayerState* self)
{
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    s32 sp30;
    s32 sp2C;

    sp34 = time_getDelta();
    sp38 = func_800963E4(self);
    sp30 = func_80096628(self);
    if (self->unkA0->unk3D != 0)
    {
        self->unkA0->unk38 = sp38 > 35.0f ? 1.0f : 0.0f;
    }
    else
    {
        sp3C = ml_map_f(sp38, 20.0f, 60.0f, 0.6f, 1.3f);
        if ((func_80096518(self) == 0) && !(sp30 & 0x50))
        {
            sp2C = func_80096434(self);
            if ((player_touchingWall(self) != 0) && (sp2C & 0x50))
            {
                sp30 = sp2C;
            }
        }
        if ((sp30 & 0x50) && (player_inWater(self) == 0))
        {
            self->unkA0->unk38 = ml_min_f(self->unkA0->unk38 + (sp34 * sp3C), 1.0f);
        }
        else
        {
            self->unkA0->unk38 = 0.0f;
        }
        if (self->unkA0->unk38 == 1.0f)
        {
            if (sp30 & 0x10)
            {
                bastatetimer_set(self, BA_STATE_TIMER_ID_5_UNKNOWN, 0.18f);
            }
            else if (sp30 & 0x40)
            {
                bastatetimer_set(self, BA_STATE_TIMER_ID_6_UNKNOWN, 0.18f);
            }
        }
    }
    self->unkA0->unk3D = 0;
}

void func_800A380C(PlayerState* self)
{
    self->unkA0->unk38 = 0.98f;
}

void func_800A3820(PlayerState* self)
{
    f32 temp_f0;

    ml_vec3f_clear(self->unkA0->unk0);
    ml_vec3f_clear(self->unkA0->unkC);
    player_getCoords(self, self->unkA0->unk2C);
    self->unkA0->unk3D = 0;
    self->unkA0->unk38 = 0.0f;
    func_800A380C(self);
    self->unkA0->unk3C = 1;
    self->unkA0->unk40 = 0.0f;
    self->unkA0->unk50 = 0;
    temp_f0 = player_getCoordVertical(self);
    self->unkA0->unk48 = temp_f0;
    self->unkA0->unk4C = temp_f0;
    self->unkA0->transformation = 0;
    player_setTransformation(self, func_8009E958());
    self->unkA0->unk54 = 1;
    self->unkA0->unk55 = 1;
    self->unkA0->unk3E = 1;
}

void func_800A38F0(PlayerState* self, s32 arg1, s32 arg2)
{
    self->unkA0->unk54 = (u8)arg1;
    self->unkA0->unk55 = (u8)arg2;
}

void func_800A3904(PlayerState* self, s32 arg1)
{
    self->unkA0->unk3E = (u8)arg1;
}

void func_800A3910(PlayerState* self, s32 arg1)
{
    self->unkA0->unk3D = arg1;
}

void func_800A391C(PlayerState *self, f32 arg1)
{
    self->unkA0->unk24 = arg1;
}

s32 func_800A392C(PlayerState* self, s32 arg1)
{
    f32 sp2C[3];

    player_getCoords(self, sp2C);
    return gcdialog_showDialog(arg1, 2, sp2C, NULL, 0, 0, 0);
}

s32 func_800A3970(PlayerState* self, s32 arg1)
{
    if (self->unkA0->unk40 != 0.0f)
    {
        return 0;
    }
    self->unkA0->unk40 = 10.0f;
    if (player_getTransformation(self) == TRANSFORM_11_CLOCKWORK)
    {
        bs_checkInterrupt(self, 0x1F);
    }
    if (arg1 != 0)
    {
        return func_800A392C(self, arg1);
    }
    switch (player_getTransformation(self))
    {
    case TRANSFORM_A_BANJO:
        return func_800A392C(self, ASSET_1212_DIALOG_KAZOOIE_WORLD_EXIT_AS_BANJO);
    case TRANSFORM_B_KAZOOIE:
        return func_800A392C(self, ASSET_1213_DIALOG_BANJO_WORLD_EXIT_AS_KAZOOIE);
    case TRANSFORM_D_MUMBO:
        return func_800A392C(self, ASSET_1214_DIALOG_MUMBO_WORLD_EXIT);
    case TRANSFORM_11_CLOCKWORK:
        return func_800A392C(self, ASSET_1216_DIALOG_JAMJARS_WORLD_EXIT_AS_CLOCKWORK_KAZOOIE);
    default:
        return func_800A392C(self, ASSET_1217_DIALOG_WUMBA_WORLD_EXIT_AS_TRANSFORMATION);
    }
}

void func_800A3A80(PlayerState* self)
{
    ba_unkA0_s* temp_v0;

    temp_v0 = self->unkA0;
    if (temp_v0->unk40 != 0.0f)
    {
        timer_reachedZero(&temp_v0->unk40);
    }
    if (player_isStable(self) != 0)
    {
        player_getCoords(self, self->unkA0->unk2C);
    }
    if ((player_isStable(self) != 0) || (bs_matchesCurrentStateType(self, BS_STATETYPE_A_CLIMB) != 0))
    {
        baflag_clear(self, BA_FLAG_5_HAS_PECKED);
        baflag_clear(self, BA_FLAG_12_HAS_FLAPPED);
    }
    if (player_inWater(self) != 0)
    {
        baflag_clear(self, BA_FLAG_5_HAS_PECKED);
        baflag_clear(self, BA_FLAG_12_HAS_FLAPPED);
    }
    func_800A3644(self);
    func_800A355C(self);
    if (func_80096568(self, 0x600) != 0)
    {
        func_8009BD18(self, 0.75f);
    }
}
