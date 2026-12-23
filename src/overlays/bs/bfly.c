#include "bs/bfly.h"
#include "nc/ba/dive.h"

s16 D_80801D20_bsbfly[20] = {
    29, ASSET_9E4_SPRITE_RED_SPARKLE, 21, 25, 153, 34, 102, 89, 25, 25, 39, 400, 400, 800, 800, 43, 128, 128, 0, 0
};
BsScript D_80801D48_bsbfly[4] = {
    func_808003E0_bsbfly,
    func_80800248_bsbfly,
    func_80800320_bsbfly,
    func_80801BB4_bsbfly
};
BsScript D_80801D58_bsbfly[4] = {
    func_80800454_bsbfly,
    func_8080050C_bsbfly,
    func_80800624_bsbfly,
    func_8080042C_bsbfly
};
BsScript D_80801D68_bsbfly[4] = {
    func_80801138_bsbfly,
    func_80800D50_bsbfly,
    func_80800F10_bsbfly,
    func_80801BB4_bsbfly
};
BsScript D_80801D78_bsbfly[4] = {
    func_80801178_bsbfly,
    func_80801208_bsbfly,
    func_80801334_bsbfly,
    func_80801BB4_bsbfly
};
BsScript D_80801D88_bsbfly[4] = {
    func_8080183C_bsbfly,
    func_808014E8_bsbfly,
    func_808016B4_bsbfly,
    func_80099AA8
};
BsScript D_80801D98_bsbfly[4] = {
    func_808018F4_bsbfly,
    func_8080188C_bsbfly,
    func_808018D0_bsbfly,
    func_80801BB4_bsbfly
};
BsScript D_80801DA8_bsbfly[4] = {
    func_808019A4_bsbfly,
    func_8080193C_bsbfly,
    func_80801980_bsbfly,
    func_80801BB4_bsbfly
};
BsScript D_80801DB8_bsbfly[4] = {
    func_80801A44_bsbfly,
    func_808019EC_bsbfly,
    func_80801A1C_bsbfly,
    func_80099B94
};
BsScript D_80801DC8_bsbfly[4] = {
    func_80801B80_bsbfly,
    func_80801A80_bsbfly,
    func_80801AEC_bsbfly,
    func_80099B94
};
BsScript D_80801DD8_bsbfly[6] = {
    func_80801CBC_bsbfly,
    func_80801C58_bsbfly,
    func_80801C9C_bsbfly,
    _bsdrone_entrypoint_3,
    NULL,
    NULL
};

/* .code */
void func_80800000_bsbfly(PlayerState* self)
{
    f32 sp24[3];

    player_getCoords(self, sp24);
    sp24[0] += rand_fBounded(-30.0f, 30.0f);
    sp24[1] += 50.0f + rand_fBounded(0, 30.0f);
    sp24[2] += rand_fBounded(-30.0f, 30.0f);
    func_800BBCB8(sp24, 0, 1.0f, 1, D_80801D20_bsbfly);
}

void func_808000AC_bsbfly(PlayerState* self)
{
    func_80093360(self, 60.0f); // baModel_setYDisplacement
    yaw_setUpdateType(self, YAW_TYPE_3_BOUNDED);
    yaw_setVelocityBounded(self, 500.0f, 2.0f);
    baroll_setAngularVelocity(self, 500.0f, 2.0f);
    _bafly_entrypoint_20(self);
    func_800959C8(self, 65.0f, 50.0f);
    func_800961AC(self, 4);
}

void func_80800128_bsbfly(PlayerState* self)
{
    if (!bs_matchesPreviousStateType(self, BS_STATETYPE_9_FLYING))
    {
        _bastatemem_entrypoint_0(self, 0x20);
        _bafly_entrypoint_5(self);
        func_808000AC_bsbfly(self);
        _baboost_entrypoint_3(self);
        _baboost_entrypoint_4(self, 1);
    }
}

void func_80800188_bsbfly(PlayerState* self)
{
    if (!bs_matchesNextStateType(self, BS_STATETYPE_9_FLYING))
    {
        _bafly_entrypoint_4(self);
        _bastatemem_entrypoint_1(self);
        baphysics_reset_gravity(self);
        baphysics_reset_terminal_velocity(self);
        func_800A0CF4(self, 0);
        func_80093360(self, 0.0f);
        func_800A042C(self);
        yaw_setUpdateType(self, YAW_TYPE_1_DEFAULT);
        func_800A4E30(self);
        func_80095A40(self);
        func_800961AC(self, 1);
        _baboost_entrypoint_4(self, 0);
        baflag_clear(self, BA_FLAG_2F);
        baflag_clear(self, BA_FLAG_30);
    }
}

void func_80800248_bsbfly(PlayerState* self)
{
    baanim_playForDuration_once(self, ASSET_45_ANIM_BSBFLY_ENTER, 1.4f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    if (bastick_distance(self) != 0.0f)
    {
        yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
    }
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    func_8009BA9C(self, NULL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    baphysics_set_gravity(self, -1200.0f);
    func_800A0CF4(self, 1);
    func_8009D874(self);
    self->unk160.word = 0;
    self->unk15C.word = 0;
}

void func_80800320_bsbfly(PlayerState* self) 
{
    BanjoStateId next_state;
    AnimCtrl* anim_ctrl;

    next_state = 0;
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    if (self->unk160.word == 0) 
    {
        if (anctrl_isAt(anim_ctrl, 0.2416f) != 0) 
        {
            anctrl_setDuration(anim_ctrl, 2.4f);
            baphysics_set_vertical_velocity(self, 1600.0f);
            func_8009DE38(self, SFX_406_TAKING_FLIGHT_LIFTOFF, 0.7f); // sfx
            self->unk160.word = 1;
        }
    } 
    else 
    {
        func_80800000_bsbfly(self);
        if (baphysics_get_vertical_velocity(self) < 0.0f) 
        {
            next_state = BS_STATE_24_FLYING;
        }
    }
    bs_setState(self, next_state);
}

void func_808003E0_bsbfly(PlayerState* self)
{
    ability_setUsedWithJingle(ABILITY_USED_44_FLY);
    func_800A0CF4(self, 0);
    func_800A4E30(self);
}

BsScript bsbfly_entrypoint_0(s32 arg0)
{
    return D_80801D48_bsbfly[arg0];
}

void func_8080042C_bsbfly(PlayerState* self)
{
    bs_getInterruptType(self);
    func_80801BB4_bsbfly(self);
}

void func_80800454_bsbfly(PlayerState* self)
{
    BanjoStateId next_state;

    baflag_clear(self, BA_FLAG_2F);
    baflag_clear(self, BA_FLAG_30);
    next_state = bs_getNextState(self);
    if (((next_state == 0x18) || (next_state == 0x2A) || (next_state == 0x91))
        && (_bafpctrl_entrypoint_4(self) == 3))
    {
        baflag_set(self, BA_FLAG_2F);
        if (_bafpctrl_entrypoint_5(self) != 0) {
            baflag_set(self, BA_FLAG_30);
        }
    }
    _bafpctrl_entrypoint_17(self);
    _bafly_entrypoint_6(self, 0.0f);
    _bafly_entrypoint_7(self, 0);
    func_80800188_bsbfly(self);
}

void func_8080050C_bsbfly(PlayerState* self)
{

    baanim_playForDuration_loopSmooth(self, ASSET_38_ANIM_BSBFLY, 0.62f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_3_LOCKED_ROTATION);
    if (baflag_isTrue(self, BA_FLAG_9)) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
    } else {
        baphysics_set_target_horizontal_velocity(self, 600.0f);
    }
    baphysics_set_horizontal_velocity(self, yaw_getIdeal(self), baphysics_get_target_horizontal_velocity(self));
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    func_800A0CF4(self, 1);
    baphysics_set_gravity(self, -300.0f);
    baphysics_set_terminal_velocity(self, -99.9f);
    func_800A4DA4(self, 3);
    func_80800128_bsbfly(self);
    self->kazfly->unk0 = 1.0f;
    self->unk160.word = 0;
    self->kazfly->unk1C = 0;
    _bafly_entrypoint_19(self);
}

void func_80800624_bsbfly(PlayerState* self)
{
	BanjoStateId next_state;
    AnimCtrl *anim_ctrl;
    f32 temp_f0;
    s32 sp38;
    s32 var_v1;

    next_state = BS_STATE_0_INVALID;
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    _bafly_entrypoint_20(self);
    _bafly_entrypoint_9(self);
    _bafly_entrypoint_10(self, 300.0f, 80.0f);
    _bafly_entrypoint_11(self);
    var_v1 = 0;
    if (bakey_pressed(self, BUTTON_A) != 0) 
    {
        self->kazfly->unk1C = 1;
    }
    if ((self->kazfly->unk1C != 0) && ((globalTimer_getTime() % 3) == 0)) 
    {
        self->kazfly->unk1C = 0;
        var_v1 = _bafly_entrypoint_12(self);
    }
    if ((var_v1 != 0) || (self->unk15C.word != 0)) 
    {
        if (var_v1 != 0) 
        {
            anctrl_setDuration(anim_ctrl, 0.3f);
            _chusefeather_entrypoint_1(self->unk184, 0);
        }
        if (self->unk15C.word != 0) 
        {
            self->unk15C.word = 0;
            _baboost_entrypoint_2(self, 0.35f);
        } 
        else 
        {
            _baboost_entrypoint_2(self, 1.0f);
        }
    }
    sp38 = _baboost_entrypoint_1(self);
    _bafly_entrypoint_7(self, 0);
    switch (self->unk160.word)
    {
        case 0:
            if (sp38 != 0) 
            {
                self->unk160.word = 1;
            }
            break;
        case 1:
            _bafly_entrypoint_7(self, 1);
            temp_f0 = ml_normalizeAngle_f(bapitch_getIdeal(self) - 30.0f);
            if ((temp_f0 > 80.0f) && (temp_f0 < 300.0f)) 
            {
                temp_f0 = 300.0f;
            }
            bapitch_setIdeal(self, temp_f0);
            _bafly_entrypoint_21(self);
            if (sp38 != 0)
            {
                baphysics_set_vertical_velocity(self, sp38 * 400.0f);
            }
            if (sp38 == 0) 
            {
                anctrl_setDuration(anim_ctrl, 0.62f);
                _bafly_entrypoint_20(self);
                self->unk160.word = 0;
            }
            break;
    }
    if (anctrl_isAt(anim_ctrl, 0.1358f) != 0)
    {
        func_8009DFD4(self, SFX_3FF_CLAW_SWIPE, 0.6f, 0.7f, 0x2710, 0x2EE0);
    }
    _bafly_entrypoint_8(self, 300.0f, 80.0f, 600.0f, -300.0f, -99.9f, -700.0f, -1000.0f);
    if ((_bafpctrl_entrypoint_4(self) != 3)
        && (bainput_should_beak_bust(self) != 0))
    {
        next_state = BS_STATE_F_BBUSTER;
    }
    self->kazfly->unk0 = ml_max_f(self->kazfly->unk0 - time_getDelta(), 0);
    if ((self->kazfly->unk0 == 0.0f)
        && bakey_pressed(self, BUTTON_B)
        && player_canBeakBomb(self)
        && _bafly_entrypoint_12(self))
    {
        next_state = 0x2A;
    }
    if (player_inWater(self) != 0)
    {
        next_state = BS_STATE_2D_SWIM_IDLE;
    }
    if (_bafly_entrypoint_2(self) != 0) 
    {
        next_state = BS_STATE_1_IDLE;
    }
    _baboost_entrypoint_5(self);
    bs_setState(self, next_state);
}

BsScript bsbfly_entrypoint_1(s32 arg0)
{
    return D_80801D58_bsbfly[arg0];
}

void func_808009D0_bsbfly(PlayerState* self)
{
    f32 sp1C[3];

    player_getCoords(self, sp1C);
    ml_vec3f_add(sp1C, self->kazfly->unk10);
    func_800A34AC(self, sp1C);
    func_8009DF58(self, SFX_40D_BEAK_BUSTER_GROUND, 1.0f);
}

void func_80800A24_bsbfly(PlayerState* self, s32 arg1) 
{
    f32 rotation[3];
    AnimCtrl *animCtrl;

    animCtrl = baanim_getAnimCtrlPtr(self);
    switch (arg1) 
    {
        case 3:
            break;
        case 0:
            func_8009E0DC(self);
            baflag_clear(self, BA_FLAG_1C);
            break;
        case 1:
            baanim_playForDuration_onceSmooth(self, ASSET_43_ANIM_BSBFLY_BEAK_BOMB_START, 1);
            func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_7_FREEZE);
            _bafly_entrypoint_1(self, self->kazfly->unk10, rotation, 4200);
            yaw_setIdeal(self, rotation[1] + 180.0f);
            bapitch_setIdeal(self, rotation[0]);
            baroll_setIdeal(self, 0);
            func_8009BA9C(self, self->kazfly->unk10);
            func_800A0CF4(self, 1);
            func_800A4DA4(self, 4);
            _ncbadive_entrypoint_4(func_800A4CA8(self), self->kazfly->unk10);
            _ncbafly_entrypoint_5(func_800A4CA8(self), 1);
            func_8009DF94(self, SFX_439_BANJO_YAH_OH, 1, 28000);
            baflag_clear(self, BA_FLAG_1C);
            player_getCoords(self, self->kazfly->unk4);
            _chusefeather_entrypoint_1(self->unk184, 0);
            break;
        case 2:
            baphysics_set_type(self, BA_PHYSICS_8_CONSTANT_VELOCITY);
            func_800A4DA4(self, 4);
            _ncbadive_entrypoint_4(func_800A4CA8(self), self->kazfly->unk10);
            anctrl_setDuration(animCtrl, 0.05);
            func_8009DF94(self, 0x4000 + SFX_437_KAZOOIE_RRRUH, 1.3, 0x7FFF);
            baflag_set(self, BA_FLAG_1C);
            _batimer_set(self, 1, 0.0001);
            break;
    }
    self->unk160.word = arg1;
}

void func_80800C38_bsbfly(PlayerState* self)
{
    f32 unk0[3];
    f32 unk1[3];
    f32 unk2[3];

    ml_vec3f_copy(unk1, self->kazfly->unk10);
    view_getRotation_vec3f(func_800A4C48(self), unk2);
    ml_vec3f_assign_value(unk0, bastick_getX(self) * 1000.0f, 0.0f, 0.0f);
    ml_vec3f_pitch_rotate_copy(unk0, unk0, unk2[0]);
    ml_vec3f_yaw_rotate_copy(unk0, unk0, unk2[1]);
    ml_vec3f_add(unk1, unk0);
    ml_vec3f_assign_value(unk0, 0.0f, -bastick_getY(self) * 1000.0f, 0.0f);
    ml_vec3f_pitch_rotate_copy(unk0, unk0, unk2[0]);
    ml_vec3f_yaw_rotate_copy(unk0, unk0, unk2[1]);
    ml_vec3f_add(unk1, unk0);
    func_8009BA9C(self, unk1);
}

void func_80800D50_bsbfly(PlayerState* self)
{
    func_80800128_bsbfly(self);
    self->unk160.word = 0;
    func_80800A24_bsbfly(self, 1);
}

s32 func_80800D80_bsbfly(PlayerState* self, s32 arg1)
{
    f32 sp44;
    f32 sp38[3];
    f32 sp2C[3];
    s32 var_v0;
    int isStable;

    if (player_inWater(self) != 0) 
    {
        arg1 = 0x4C;
    }
    isStable = player_isStable(self);
    if((player_touchingWall(self) == 0) && (isStable == 0)) 
    {
        return arg1;
    }
    else
    {
        switch (isStable) 
        {
            default:
                player_getFloorNormal(self, sp38);
                var_v0 = player_getFloorProperties(self);
                break;
            case 0:
                player_getWallTouchNormal(self, sp38);
                var_v0 = func_80096434(self);
                break;
        } 
        ml_vec3f_copy(sp2C, self->kazfly->unk10);
        ml_vec3f_normalizeMagnitude(sp2C);
        sp44 = mlAbsF(ml_vec3f_dot_product(sp38, sp2C));
        if ((baflag_isTrue(self, BA_FLAG_8) != 0) || (var_v0 & 0x80)) 
        {
            func_808009D0_bsbfly(self);
            arg1 = 0x18;
        } 
        else if (sp44 > 0.4f) 
        {
            if (sp38[1] < 0.65f) 
            {
                func_808009D0_bsbfly(self);
                player_affectCurrentHealth(self, -1);
                if (player_getCurrentHealth(self) != 0)
                {
                    arg1 = 0x59;
                } 
                else 
                {
                    arg1 = 0x41;
                }
            } 
            else 
            {
                arg1 = 0x58;
            }
        } 
        else if (isStable != 0) 
        {
            arg1 = 0x58;
        }
    }
    return arg1;
}

void func_80800F10_bsbfly(PlayerState* self)
{
    BanjoStateId next_state;
    AnimCtrl *animCtrl;
    f32 unk0[3];
    s32 pad0;

    next_state = BS_STATE_0_INVALID;
    animCtrl = baanim_getAnimCtrlPtr(self);
    _bafly_entrypoint_11(self);
    func_8009DDDC(self);
    switch (self->unk160.word) {                              
        case 1:
            if (anctrl_isAt(animCtrl, 0.6905) != 0) {
                func_80800A24_bsbfly(self, 2);
            }
            break;
        case 2:
            func_80800C38_bsbfly(self);
            if (anctrl_isStopped(animCtrl) != 0) {
                anctrl_setIndex(animCtrl, ASSET_47_ANIM_BSBFLY_BEAK_BOMB);
                anctrl_setDuration(animCtrl, 0.3);
                anctrl_setPlaybackType(animCtrl, 2);
                anctrl_start(animCtrl);
            }
            player_getCoords(self, unk0);
            ml_vec3f_subtract(unk0, self->kazfly->unk4);
            _bafly_entrypoint_6(self, ml_map_f(ml_vec3f_magnitude_sq(unk0), 0, 16000000, 0.2, 0.7f));
            if (ml_vec3f_magnitude_sq(unk0) > 1.6e7f) {
                if (bakey_held(self, BUTTON_B) != 0) {
                    func_80800A24_bsbfly(self, 3);
                } else {
                    next_state = 0x57;
                }
            }
            func_80800000_bsbfly(self);
            next_state = func_80800D80_bsbfly(self, next_state);
            break;
        case 3:
            func_80800C38_bsbfly(self);
            if (bakey_released(self, BUTTON_B) != 0) {
                next_state = 0x57;
            } else if (_batimer_decrement(self, 1) != 0) {
                if (_bafly_entrypoint_12(self) != 0) {
                    _chusefeather_entrypoint_1(self->unk184, 0);
                    _batimer_set(self, 1, 1);
                } else {
                    next_state = 0x57;
                }
            }
            func_80800000_bsbfly(self);
            next_state = func_80800D80_bsbfly(self, next_state);
    }

    bs_setState(self, next_state);
}

void func_80801138_bsbfly(PlayerState* self)
{
    func_80800A24_bsbfly(self, 0);
    func_80800188_bsbfly(self);
}

BsScript bsbfly_entrypoint_2(s32 arg0)
{
    return D_80801D68_bsbfly[arg0];
}

void func_80801178_bsbfly(PlayerState* self)
{
    s32 temp_v0;

    func_8009E0DC(self);
    func_8009E100(self);
    if (bs_matchesNextStateType(self, BS_STATETYPE_9_FLYING) != 0) {
        func_808000AC_bsbfly(self);
    }
    temp_v0 = bs_getNextState(self);
    if ((temp_v0 == 0x20) || (temp_v0 == 0x24) || (temp_v0 == BS_STATE_2D_SWIM_IDLE)) {
        func_8009DBF0(self, SFX_3EA_BANJO_GUH_HUH, 1.0f);
    }
    func_80800188_bsbfly(self);
    func_800A0CF4(self, 0);
}

void func_80801208_bsbfly(PlayerState* self)
{
    AnimCtrl* anim_ctrl;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    anctrl_reset(anim_ctrl);
    func_8008B1C8(anim_ctrl, 0.3f);
    anctrl_setIndex(anim_ctrl, ASSET_CC_ANIM_BSFLY_BEAK_BOMB_END);
    anctrl_setDuration(anim_ctrl, 0.38f);
    anctrl_setPlaybackType(anim_ctrl, 2);
    anctrl_start(anim_ctrl);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_3_LOCKED_ROTATION);
    func_800A0CF4(self, 1);
    func_80800128_bsbfly(self);
    func_80095A40(self);
    func_800961AC(self, 1);
    baroll_setIdeal(self, 0.0f);
    bapitch_setIdeal(self, 0.0f);
    baphysics_reset_gravity(self);
    baphysics_reset_terminal_velocity(self);
    func_80093360(self, 0.0f);
    func_8009DF94(self, SFX_420_BANJO_OHHWAAOOO, 1.0f, 0x7FFF);
    func_8009DB04(self, SFX_444_CARTOONY_FALL, 1.0f, 0x7FFF);
    self->kazfly->unk0 = 0.35f;
    self->unk160.word = 0;
}

void func_80801334_bsbfly(PlayerState* self)
{
    BanjoStateId sp34;
    f32 sp28[3];

    sp34 = BS_STATE_0_INVALID;
    baphysics_get_velocity_vec3f(self, sp28);
    switch (self->unk160.word) {
        case 1:
            break;
        case 0:
            if (func_8008DF8C(self, 0x5A) != 0) {
                baanim_playForDuration_onceSmoothStartingAt(self, ASSET_8_ANIM_BSJUMP, 2.0f, 0.6667f);
                self->unk160.word = 1;
            }
            break;
    }
    self->kazfly->unk0 -= time_getDelta();
    if (self->kazfly->unk0 < 0.0f) {
        self->unk15C.word = 1;
        sp34 = BS_STATE_24_FLYING;
    }
    if (bainput_should_beak_bust(self) != 0) {
        sp34 = BS_STATE_F_BBUSTER;
    }
    if (player_isStable(self) != 0) {
        func_8009FE58(self);
        sp34 = BS_STATE_20_LANDING;
    }
    if (player_inWater(self) != 0) {
        sp34 = BS_STATE_2D_SWIM_IDLE;
    }
    bs_setState(self, sp34);
}

BsScript bsbfly_entrypoint_3(s32 arg0)
{
    return D_80801D78_bsbfly[arg0];
}

void func_8080145C_bsbfly(PlayerState* self)
{
    f32 var_f20;

    for(var_f20 = 0.0f; var_f20 < 360.0f; var_f20 += 45.0f)
    {
        _badust_entrypoint_5(self, var_f20, 230.0f);
    }
}

void func_808014E8_bsbfly(PlayerState* self)
{
    baanim_playForDuration_onceSmooth(self, ASSET_3E_ANIM_BSBFLY_BEAK_BOMB_CRASH, 1.4f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_3_LOCKED_ROTATION);
    func_800A0CF4(self, 1);
    func_8009DF18(self, SFX_417_HITTING_AN_ENEMY_3, 0.8f, 0x7FFF);
    func_8009D820(self, 1.8f);
    _bamotor_entrypoint_1(self, 1.0f, 0.5f, 0.5f);
    player_affectCurrentHealth(self, -1);
    if (player_getCurrentHealth(self) == 0) {
        _basudie_entrypoint_1(self);
    }
    func_8080145C_bsbfly(self);
    func_8008E944(self);
    self->unk160.word = 0;
}

void func_808015C4_bsbfly(PlayerState* self)
{
    AnimCtrl* anim_ctrl;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    if (anctrl_isAt(anim_ctrl, 0.3659f) != 0) {
        func_8009DF18(self, SFX_417_HITTING_AN_ENEMY_3, 1.0f, 0x36B0);
        func_8009DF18(self, 0x4000 + SFX_454_KAZOOIE_RAWW, 1.0f, 0x6D60);
    }
    if (anctrl_isAt(anim_ctrl, 0.6862f) != 0) {
        func_8009DF18(self, SFX_417_HITTING_AN_ENEMY_3, 0.8f, 0x4650);
        func_8009DF18(self, SFX_427_BANJO_AYE_1, 1.0f, 0x55F0);
    }
    if (anctrl_isAt(anim_ctrl, 0.92f) != 0) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
    }
    if (anctrl_getAnimTimer(anim_ctrl) < 0.8f) {
        _badust_entrypoint_9(self);
    }
}

void func_808016B4_bsbfly(PlayerState* self)
{
    BanjoStateId next_state;
    AnimCtrl* anim_ctrl;

    next_state = BS_STATE_0_INVALID;
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    func_8009D3A8(self, 0);
    switch (self->unk160.word) {
        case 0:
            func_808015C4_bsbfly(self);
            if (anctrl_isAt(anim_ctrl, 0.2f) != 0) {
                if (func_800F8B64() != 0) {
                    func_800A0180(self);
                    func_800A4DFC(self, 0xA);
                    _ncbadie_entrypoint_3(func_800A4CA8(self), 30.0f);
                    _basudie_entrypoint_1(self);
                    _batimer_set(self, 0, 3.2f);
                    self->unk160.word = 2;
                }
            } else if (anctrl_isAt(anim_ctrl, 0.92f) != 0) {
                baanim_playForDuration_onceSmooth(self, ASSET_D2_ANIM_BSSPLAT, 2.25f);
                self->unk160.word = 1;
            }
            break;
        case 1:
            if (anctrl_isAt(anim_ctrl, 0.63f) != 0) {
                next_state = BS_STATE_20_LANDING;
            }
            if (anctrl_isStopped(anim_ctrl) != 0) {
                next_state = BS_STATE_1_IDLE;
            }
            if (func_8008DD04(self) != 0) {
                next_state = BS_STATE_2F_FALL;
            }
            break;
        case 2:
            func_808015C4_bsbfly(self);
            if (_batimer_decrement(self, 0) != 0) {
                _basudie_entrypoint_0(self);
            }
            break;
    }
    bs_setState(self, next_state);
}

void func_8080183C_bsbfly(PlayerState* self)
{
    func_800A4E30(self);
    func_800A042C(self);
    func_800A0CF4(self, 0);
    func_8008E95C(self);
}

BsScript bsbfly_entrypoint_4(s32 arg0)
{
    return D_80801D88_bsbfly[arg0];
}

void func_8080188C_bsbfly(PlayerState* self)
{
    func_80800128_bsbfly(self);
    _bafly_entrypoint_13(self, 0, ASSET_D3_ANIM_BSBFLY_BEAK_BOMB_REBOUND, 1.2f);
    func_800A0CF4(self, 1);
}

void func_808018D0_bsbfly(PlayerState* self)
{
    _bafly_entrypoint_14(self, BS_STATE_24_FLYING, BS_STATE_2_SLOW_WALK);
}

void func_808018F4_bsbfly(PlayerState* self)
{
    func_800A0CF4(self, 0);
    _bafly_entrypoint_15(self);
    func_80800188_bsbfly(self);
}

BsScript bsbfly_entrypoint_5(s32 arg0)
{
    return D_80801D98_bsbfly[arg0];
}

void func_8080193C_bsbfly(PlayerState* self)
{
    func_80800128_bsbfly(self);
    _bafly_entrypoint_13(self, 1, ASSET_D3_ANIM_BSBFLY_BEAK_BOMB_REBOUND, 1.2f);
    func_800A0CF4(self, 1);
}

void func_80801980_bsbfly(PlayerState* self)
{
    _bafly_entrypoint_14(self, BS_STATE_24_FLYING, BS_STATE_2_SLOW_WALK);
}

void func_808019A4_bsbfly(PlayerState* self)
{
    func_800A0CF4(self, 0);
    _bafly_entrypoint_15(self);
    func_80800188_bsbfly(self);
}

BsScript bsbfly_entrypoint_6(s32 arg0)
{
    return D_80801DA8_bsbfly[arg0];
}

void func_808019EC_bsbfly(PlayerState* self)
{
    func_80800128_bsbfly(self);
    _bafly_entrypoint_16(self, ASSET_10D_ANIM_BSBFLY_KNOCKBACK, 1.0f);
}

void func_80801A1C_bsbfly(PlayerState* self)
{
    _bafly_entrypoint_17(self, BS_STATE_24_FLYING, BS_STATE_20_LANDING, &self->unk15C.word);
}

void func_80801A44_bsbfly(PlayerState* self)
{
    _bafly_entrypoint_18(self);
    func_80800188_bsbfly(self);
}

BsScript bsbfly_entrypoint_7(s32 arg0)
{
    return D_80801DB8_bsbfly[arg0];
}

void func_80801A80_bsbfly(PlayerState* self)
{
    func_80800128_bsbfly(self);
    baanim_playForDuration_loopSmooth(self, ASSET_38_ANIM_BSBFLY, 0.62f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_7_FREEZE);
    func_800A0CF4(self, 1);
    func_800A0024(self);
}

void func_80801AEC_bsbfly(PlayerState* self)
{
    BanjoStateId sp2C;

    sp2C = BS_STATE_0_INVALID;
    if (anctrl_isAt(baanim_getAnimCtrlPtr(self), 0.1358f) != 0) {
        func_8009DEC0(self, SFX_3FF_CLAW_SWIPE, 0.6f, 0.7f, 0x2710, 0x2EE0);
    }
    if (bs_getControlState(self) == 0) {
        sp2C = BS_STATE_24_FLYING;
    }
    func_800A0024(self);
    bs_setState(self, sp2C);
}

void func_80801B80_bsbfly(PlayerState* self)
{
    func_80800188_bsbfly(self);
}

BsScript bsbfly_entrypoint_8(s32 arg0)
{
    return D_80801DC8_bsbfly[arg0];
}

void func_80801BB4_bsbfly(PlayerState* self)
{

    switch (bs_getInterruptType(self)) {
        case 9:
            bs_setInterruptResponse(self, 2);
            baflag_set(self, BA_FLAG_7_TOUCHING_JIGGY);
            func_800A046C(self);
            return;
        case 24:
            if (bs_getCurrentState(self) == BS_STATE_24_FLYING) {
                _baboost_entrypoint_2(self, 6.0f);
                bs_setInterruptResponse(self, 2);
                return;
            }
            return;
        default:
            func_80099B94(self);
            break;
    }
}

void func_80801C58_bsbfly(PlayerState* self)
{
    func_80800128_bsbfly(self);
    _bsdrone_entrypoint_0(self);
    if (_badrone_entrypoint_3(self) == 0xE) {
        baphysics_set_type(self, BA_PHYSICS_7_FREEZE);
    }
}

void func_80801C9C_bsbfly(PlayerState* self)
{
    _bsdrone_entrypoint_1(self);
}

void func_80801CBC_bsbfly(PlayerState* self)
{
    _bsdrone_entrypoint_2(self);
    func_80800188_bsbfly(self);
}

BsScript bsbfly_entrypoint_9(s32 arg0)
{
    return D_80801DD8_bsbfly[arg0];
}
