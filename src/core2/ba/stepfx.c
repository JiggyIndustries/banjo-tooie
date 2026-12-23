#include "ba/stepfx.h"

extern f32 _basnowball_entrypoint_5(PlayerState *);
extern void func_8009DC98(PlayerState *, s32, f32, f32);
extern void _fxstep_entrypoint_10(FxStep *, s32);
extern void _fxstep_entrypoint_13(FxStep *, s32);
extern void _bsvan_entrypoint_2(PlayerState *);
extern void _bswasher_entrypoint_0(PlayerState *);

s16 D_80119320[16] = {44, -350, 300, -350, 350, 500, 350, 2586, 0, 0, 0, 0, 0, 0, 0, 0};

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
                func_8009DB04(player, SFX_448_LOCKUP_CLOSING, 1.0f, 5000);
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
            func_8009DB04(player, SFX_56E_BIG_STEP, sfx_volume,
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
            func_8009DBF0(player, SFX_4C7_HEAVYDOOR_SLAM, 1.3f);
            _bashake_entrypoint_0(player, 1, 2);
            _bsvan_entrypoint_2(player);
            return;
        case 7:
            func_8009DC98(player, SFX_4C1_UNKNOWN, 0.9f, 0.92f);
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
    _fxstep_entrypoint_5(self->unk124->step, player_getFloorProperties(self), player_getWaterHeight(self));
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
