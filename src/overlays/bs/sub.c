#include "bs/sub.h"

void func_80800C60_bssub(PlayerState*);

void func_80800C1C_bssub(PlayerState* self);
void func_80800E34_bssub(PlayerState* self);
void func_80800E98_bssub(PlayerState* self);
void func_80800EE0_bssub(PlayerState* self);
void func_80800F70_bssub(PlayerState* self);
void func_80800F98_bssub(PlayerState* self);
void func_80800FC0_bssub(PlayerState* self);
void func_80801004_bssub(PlayerState* self);
void func_80801130_bssub(PlayerState* self);
void func_80801188_bssub(PlayerState* self);
void func_80800064_bssub(PlayerState* self);
void func_8080121C_bssub(PlayerState* self);
void func_80801244_bssub(PlayerState* self);
void func_80801284_bssub(PlayerState* self);
void func_808012F0_bssub(PlayerState* self);
void func_80801318_bssub(PlayerState* self);
void func_80801358_bssub(PlayerState* self);
void func_808013C4_bssub(PlayerState* self);
void func_808013EC_bssub(PlayerState* self);
void func_80801428_bssub(PlayerState* self);
void func_80801490_bssub(PlayerState* self);
void func_808014B8_bssub(PlayerState* self);
void func_80801518_bssub(PlayerState* self);
void func_80801578_bssub(PlayerState* self);
void func_808015A0_bssub(PlayerState* self);
void func_80801618_bssub(PlayerState* self);

s16 D_808016E0_bssub[38] = {29, ASSET_9DC_SPRITE_SMOKE_2, 10, 0, 0, 0, 0, 0, 0, 44, -80, 50, -80, 80, 50, 80, 21, 20,
    102, 32, -3856, -4016, 34, 51, 102, 204, 307, 22, 4096, 24, 0, 6, 0, 0, 43, 153, 179, 0};
s16 D_8080172C_bssub[14] = {22, 2, 21, 0, 179, 30, 30, 30, 4, 153, 7, 5, 0, 0};
s16 D_80801748_bssub[22] = {38, 150, 150, 0, 250, 250, 0, 46, -88, 0, 150, 88, 359, 250, 27, -200,
    -100, 43, 691, 691, 0, 0};
s16 D_80801774_bssub[22] = {38, 400, 200, 0, 900, 500, 0, 46, -92, 0, 600, -40, 359, 800, 27, -1500,
    -1400, 43, 614, 614, 0, 0};
s16 D_808017A0_bssub[22] = {29, ASSET_9D6_SPRITE_EXPLOSION, 21, 0, 76, 22, 4096, 30, 30, 30, 25, 0, 0, 34, 256, 256, 1024,
    1024, 43, 128, 128, 0};
s16 D_808017CC_bssub[58] = {12, 35, 43, 512, 640, 45, 20, 40, 34, 20, 30, 35, 48, 1050, 12, 45, 43,
    384, 512, 45, 50, 70, 34, 33, 38, 46, 58, 1562, 12, 55, 43, 256, 384, 45, 70, 80, 34, 40, 53,
    64, 76, 1818, 12, 60, 45, 80, 90, 43, 128, 256, 34, 61, 64, 74, 89, 2074, 0, 0};
BsSubParticle D_80801840_bssub[10] = {{1, ASSET_711_MODEL_TRANSFORMATION_SUBMARINE_PART_1}, {1, ASSET_712_MODEL_TRANSFORMATION_SUBMARINE_PART_2}, {1, ASSET_713_MODEL_TRANSFORMATION_SUBMARINE_PART_3}, {3, ASSET_714_MODEL_TRANSFORMATION_SUBMARINE_PART_4}, {4, ASSET_715_MODEL_TRANSFORMATION_SUBMARINE_PART_5}, {2, ASSET_716_MODEL_TRANSFORMATION_SUBMARINE_PART_6}, {1, ASSET_717_MODEL_TRANSFORMATION_SUBMARINE_PART_7}, {1,
    ASSET_718_MODEL_TRANSFORMATION_SUBMARINE_PART_8}, {1, ASSET_719_MODEL_TRANSFORMATION_SUBMARINE_PART_9}, {1, ASSET_963_MODEL_TRANSFORMATION_DEATH_PIECE}};
BsScript D_80801890_bssub[4] = {
    func_80800C1C_bssub,
    func_80800E34_bssub,
    func_80800E98_bssub,
    func_80800EE0_bssub
};
BsScript D_808018A0_bssub[4] = {
    func_80800F70_bssub,
    func_80800F98_bssub,
    func_80800FC0_bssub,
    _bsdrone_entrypoint_3
};
BsScript D_808018B0_bssub[4] = {
    func_80801004_bssub,
    func_80801130_bssub,
    func_80801188_bssub,
    func_80800064_bssub
};
BsScript D_808018C0_bssub[4] = {
    func_8080121C_bssub,
    func_80801244_bssub,
    func_80801284_bssub,
    func_80800064_bssub
};
BsScript D_808018D0_bssub[4] = {
    func_808012F0_bssub,
    func_80801318_bssub,
    func_80801358_bssub,
    func_80800064_bssub
};
BsScript D_808018E0_bssub[4] = {
    func_808013C4_bssub,
    func_808013EC_bssub,
    func_80801428_bssub,
    func_80800064_bssub
};
BsScript D_808018F0_bssub[4] = {
    func_80801490_bssub,
    func_808014B8_bssub,
    func_80801518_bssub,
    func_80800064_bssub
};
BsScript D_80801900_bssub[4] = {
    func_80801578_bssub,
    func_808015A0_bssub,
    func_80801618_bssub,
    func_80800064_bssub
};

void func_80800000_bssub(PlayerState* self) {
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, 0xF);
}

f32 func_80800030_bssub(f32 self, f32 arg1) {
    return arg1 * 300.0f;
}

f32 func_80800048_bssub(f32 self, f32 arg1) {
    return -arg1 * 428.57144f;
}

void func_80800064_bssub(PlayerState* self) {

    switch (bs_getInterruptType(self))
    {


    case 0x85:
        _basub_entrypoint_15(self, func_80099A58(self));
        break;

    case 0x2D:
        func_800995B8(self, 3);
        bs_setInterruptResponse(self, 2);
        bs_setState(self, 0x46);
        break;
    default:
        func_80099B94(self);
        break;
    }
}

void func_808000F0_bssub(PlayerState* self) {
    f32 var_f22;
    f32 sp48;
    f32 temp_f0;
    f32 temp_f20;

    temp_f20 = ml_map_f(baphysics_get_velocity(self), 0.0f, 225.0f, 0.0f, 1.0f);
    if (player_inWater(self) != 0)
    {
        var_f22 = ml_mapNormal_f(temp_f20, 50.0f, 150.0f);
        sp48 = ml_mapNormal_f(temp_f20, 0.5f, 2.0f);
        baroll_setAngularVelocity(self, ml_mapNormal_f(temp_f20, 40.0f, 150.0f), ml_mapNormal_f(temp_f20, 0.6f, 3.0f));
        yaw_setVelocityBounded(self, 250.0f, 20.0f);
    }
    else
    {
        var_f22 = 250.0f;
        sp48 = 2.8f;
        baroll_setAngularVelocity(self, 250, 2.8f);
        yaw_setVelocityBounded(self, 300.0f, 3.0f);
    }
    temp_f0 = _bafpctrl_entrypoint_3(self);
    var_f22 *= ml_map_f(temp_f0, 0.1f, 1.0f, SQ(temp_f0), 1.0f);
    bapitch_setAngularVelocity(self, var_f22, sp48);
}

void func_80800254_bssub(PlayerState* self) {
    f32 step;
    f32 angle;
    f32 maxSpeed;
    f32 scale;
    f32 delta;
    s32 inWater;
    f32 position[3];
    Emitter *particle;

    maxSpeed = player_getSpeedModifier(self) * 90.0f;
    delta = time_getDelta();
    inWater = player_inWater(self);
    if (inWater) {
        baphysics_set_gravity(self, 0.0f);
        baphysics_set_terminal_velocity(self, -4000.0f);
        _bamovethrust_entrypoint_4(self, 0.9f);
        _bamovethrust_entrypoint_3(self, self->unk16C);
    } else {
        baphysics_set_gravity(self, -1800.0f);
        baphysics_set_terminal_velocity(self, -4000.0f);
        _bamovethrust_entrypoint_4(self, 0.95f);
        _bamovethrust_entrypoint_3(self, self->unk16C * 0.25f);
    }
    if (bakey_held(self, BUTTON_A) || _basub_entrypoint_2(self) != 0.0f) {
        step = func_80800030_bssub(self->unk16C, delta);
    } else {
        step = func_80800048_bssub(self->unk16C, delta);
    }
    if (_basub_entrypoint_2(self) != 0.0f) {
        self->unk16C = ml_clamp_f(self->unk16C + step, 0, _basub_entrypoint_2(self));
    } else {
        self->unk16C = ml_clamp_f(self->unk16C + step, 0, maxSpeed);
    }
    _basub_entrypoint_13(self, ml_map_f(self->unk16C, 0.0f, maxSpeed, 200.0f, 1350.0f));
    scale = ml_map_f(self->unk16C, 0.0f, maxSpeed, 0.8f, 1.1f);
    angle = mlAbsF(mlDiffDegF(yaw_getIdeal(self), yaw_get(self)));
    scale += ml_map_f(angle / delta, 0.0f, 128.0f, 0.0f, -0.12f);
    if (!inWater) {
        scale += 0.7f;
    }
    _basub_entrypoint_11(self, scale);
    angle = bapitch_getIdeal(self);
    if (angle > 180.0f) {
        angle -= 360.0f;
    }
    _basub_entrypoint_12(self, ml_mapAbsRange_f(angle, 0.0f, 85.0f, 0.0f, 60.0f));
    if (inWater) {
        if (_basub_entrypoint_2(self) != 0.0f) {
            func_800914FC(self, 60.0f, 1);
        } else {
            func_800914FC(self, ml_map_f(self->unk16C, 0.0f, maxSpeed, rand_fBounded(1.0f, 3.0f), 40.0f), 0);
        }
    } else if (self->unk16C > 0.0f && player_isStable(self)) {
        player_getCoords(self, position);
        particle = func_800B5BE4(8);
        func_800BABB8(particle, position, NULL, 1.0f, D_808016E0_bssub);
        func_800BA77C(particle, 0, 0, rand_fBounded(0.0f, 359.0f));
        func_800BA22C(particle, 1);
    }
    func_808000F0_bssub(self);
}

void func_80800634_bssub(PlayerState* self) {
    f32 sp3C;
    s32 pad[2];
    f32 sp30;
    f32 sp2C;
    f32 temp_f0;
    f32 var_f2;

    sp2C = bastick_getX(self);
    sp30 = time_getDelta();
    temp_f0 = ml_map_f(baphysics_get_velocity(self), 0.0f, 225.0f, 11.25f, 45.0f);
    baroll_setIdeal(self, ml_map_f(sp2C, -1.0f, 1.0f, -temp_f0, temp_f0));
    if (player_inWater(self) != 0)
    {
        var_f2 = ml_map_f(baphysics_get_velocity(self), 0.0f, 225.0f, 42.666668f, 128.0f);
    }
    else
    {
        var_f2 = 300.0f;
    }
    sp3C = ml_map_f(sp2C, -1.0f, 1.0f, var_f2, -var_f2) * sp30;
    sp3C *= _bafpctrl_entrypoint_3(self);
    yaw_setIdeal(self, yaw_getIdeal(self) + sp3C);
}

void func_80800768_bssub(PlayerState* self) {
    s32 pad;

    f32 sp28;
    f32 sp24;
    f32 temp_f0;
    if (player_inWater(self) != 0) {
        sp28 = 275.0f;
        sp24 = 85.0f;
    }
    else {
        sp28 = 325.0f;
        sp24 = 30.0f;
    }
    temp_f0 = bastick_getY(self);
    if (temp_f0 < 0.0f) {
        bapitch_setIdeal(self, ml_map_f(temp_f0, -1.0f, 0.0f, sp28, 360.0f));
        return;
    }
    bapitch_setIdeal(self, ml_map_f(temp_f0, 0.0f, 1.0f, 0.0f, sp24));
}

void func_80800834_bssub(PlayerState* self) {
    if (bakey_pressed(self, BUTTON_L) != 0) {
        _basub_entrypoint_1(self);
    }
    if (bakey_pressed(self, BUTTON_Z) != 0) {
        _basub_entrypoint_8(self, baphysics_get_velocity(self));
    }
    if (bakey_pressed(self, BUTTON_B) != 0) {
        if (func_800EA068(0x40) != 0) {
            _basub_entrypoint_3(self, 160, 1.0f);
            return;
        }
        _basub_entrypoint_5(self);
    }
}

void func_808008D8_bssub(PlayerState* self) {
    if (bs_matchesNextStateType(self, BS_STATETYPE_F_SUB) == 0) {
        func_800947EC(self, 1, 0);
        func_800961AC(self, 1);
        baphysics_reset_terminal_and_grav(self);
        bapitch_setIdeal(self, 0.0f);
        baroll_setIdeal(self, 0.0f);
        bapitch_resetAngularVelocity(self);
        baroll_resetAngularVelocity(self);
        bastick_resetZones(self);
        func_80095A40(self);
        func_80095964(self, 0);
        func_80093360(self, 0.0f);
        _basub_entrypoint_9(self);
        func_800910BC(self, 1);
        _bafpctrl_entrypoint_18(self, 0);
        func_8009E474(self);
        func_80092864(self, 1.0f);
    }
}

void func_808009B0_bssub(PlayerState* self)
{
    if (bs_matchesPreviousStateType(self, BS_STATETYPE_F_SUB) == 0)
    {
        _basub_entrypoint_10(self);
        self->unk16C = 0.0f;
        self->unk170 = 0.0f;
        baphysics_set_gravity(self, 0);
        baphysics_set_terminal_velocity(self, -399.99f);
        func_800961AC(self, 9);
        func_80095964(self, 1);
        func_8009BC5C(self, 2.0f);
        bastick_setZoneMax(self, 0, 0.12f);
        bastick_setZoneMax(self, 1, 1.0f);
        func_800959C8(self, 90.0f, 70.0f);
        func_8009E4AC(self);
        func_8009E55C(self, 0, 70.0f);
        func_8009E55C(self, 1, 0.0f);
        func_8009E55C(self, 2, 0.0f);
        func_80093360(self, 55.0f);
        func_800910BC(self, 4);
        func_808000F0_bssub(self);
        _bafpctrl_entrypoint_18(self, 1);
        func_800947EC(self, 1, 1);
        func_80092864(self, 2.0f);
    }
}

void func_80800AEC_bssub(PlayerState* self)
{
    _basub_entrypoint_14(self);
}

void func_80800B0C_bssub(PlayerState* self)
{
    _baspin_entrypoint_1(self);
}

void func_80800B2C_bssub(PlayerState* self)
{
    baanim_playForDuration_loopSmooth(self, ASSET_12E_ANIM_BSSUB_IDLE, 6.0f);
    func_80800000_bssub(self);
    _bamovethrust_entrypoint_3(self, 0.0f);
    _bamovethrust_entrypoint_4(self, 0.9f);
    _basub_entrypoint_11(self, 0.6f);
    _basub_entrypoint_13(self, 1.0f);
    _baspin_entrypoint_2(self, ASSET_130_ANIM_BSSUB_OW, 1.8f, 3, 1);
    _batimer_set(self, 9, 1.8f);
    func_800FC660(0x19);
}

void func_80800BD8_bssub(PlayerState* self) {
    _baspin_entrypoint_3(self);
    if (_batimer_decrement(self, 9) != 0) {
        event_sendToActorsOfType(PROP_2C4_FPS_GAME, EVENT_71_MULTIPLAYER_RESPAWN, self->unk184);
    }
}

void func_80800C1C_bssub(PlayerState* self) {
    if (self->unk15C.word != 0) {
        func_80800B0C_bssub(self);
    }
    else {
        _basudie_entrypoint_8(self);
    }
    func_808008D8_bssub(self);
}

void func_80800C60_bssub(PlayerState* self) {
    Emitter *particles[10];
    f32 position[3];
    s32 i;

    func_8009DB04(self, SFX_413_EXPLOSION_1, 1, 0x7FFF);
    func_8009D9D4(self);
    player_getCoords(self, position);
    func_800BBCB8(position, NULL, 1.0f, 1, D_808017A0_bssub);
    for (i = 0; i < 10; i++) {
        particles[i] = func_800B53A4(D_80801840_bssub[i].count);
        func_800BA670(particles[i], D_80801840_bssub[i].sprite);
        particles[i] = func_800BABB8(particles[i], position, position, 1.0f, D_8080172C_bssub);
    }
    if (player_inWater(self)) {
        func_800BABB8(_fxairbub_entrypoint_1(position, 100.0f, player_getWaterHeight(self), 1.0f), position, position, 1.0f, D_808017CC_bssub);
        for (i = 0; i < 10; i++) {
            particles[i] = func_800BABB8(particles[i], position, position, 1.0f, D_80801748_bssub);
        }
    } else {
        for (i = 0; i < 10; i++) {
            particles[i] = func_800BABB8(particles[i], position, position, 1.0f, D_80801774_bssub);
        }
    }
    for (i = 0; i < 10; i++) {
        func_800BA22C(particles[i], D_80801840_bssub[i].count);
    }
}

void func_80800E34_bssub(PlayerState* self)
{
    func_808009B0_bssub(self);
    self->unk15C.word = func_800EA068(0x40);
    if (self->unk15C.word != 0)
    {
        func_80800B2C_bssub(self);
        return;
    }
    _bafpctrl_entrypoint_19(self);
    _basudie_entrypoint_9(self, 30.0f);
    func_80800C60_bssub(self);
}

void func_80800E98_bssub(PlayerState* self)
{
    func_80800AEC_bssub(self);
    if (self->unk15C.word != 0)
    {
        func_80800BD8_bssub(self);
        return;
    }
    _basudie_entrypoint_10(self);
}

void func_80800EE0_bssub(PlayerState* self)
{
    if (bs_getInterruptType(self) == 0x83)
    {
        func_8009BDAC(self, func_80099A34(self));
        func_80093370(self, 1);
        bs_setState(self, 0x131);
        bs_setInterruptResponse(self, 2);
        return;
    }
    _basudie_entrypoint_11(self);
}

BsScript bssub_entrypoint_0(s32 arg0) {
    return D_80801890_bssub[arg0];
}

void func_80800F70_bssub(PlayerState* self)
{
    _bsdrone_entrypoint_2(self);
    func_808008D8_bssub(self);
}

void func_80800F98_bssub(PlayerState* self)
{
    func_808009B0_bssub(self);
    _bsdrone_entrypoint_0(self);
}

void func_80800FC0_bssub(PlayerState* self)
{
    func_80800AEC_bssub(self);
    func_80800254_bssub(self);
    _bsdrone_entrypoint_1(self);
}

BsScript bssub_entrypoint_1(s32 arg0) {
    return D_808018A0_bssub[arg0];
}

void func_80801004_bssub(PlayerState* self)
{
    func_80090A2C(self);
    func_808008D8_bssub(self);
}

void func_8080102C_bssub(PlayerState* self) {
    AnimCtrl* sp2C;
    AssetId sp28;

    sp2C = baanim_getAnimCtrlPtr(self);
    sp28 = anctrl_getIndex(sp2C);
    func_8008CA4C(self, BAANIM_UPDATE_2_SCALE_HORZ);
    if (baphysics_get_velocity(self) < 300.0f)
    {
        if (sp28 != ASSET_12E_ANIM_BSSUB_IDLE)
        {
            baanim_playForDuration_loopSmooth(self, ASSET_12E_ANIM_BSSUB_IDLE, 6.0f);
            func_8008B1C8(sp2C, 0.4f);
        }
        func_8008C9F0(self, 0.0f, 900.0f, 6.0f, 6.0f);
        return;
    }
    if (sp28 != ASSET_12F_ANIM_BSSUB_MOVE)
    {
        baanim_playForDuration_loopSmooth(self, ASSET_12F_ANIM_BSSUB_MOVE, 0.45f);
        func_8008B1C8(sp2C, 0.4f);
    }
    func_8008C9F0(self, 0.0f, 900.0f, 1.5f, 0.45f);
}

void func_80801130_bssub(PlayerState* self)
{
    func_808009B0_bssub(self);
    func_8080102C_bssub(self);
    baanim_setDurationRange(self, 0.3f, 10.0f);
    func_8008CA30(self, 1.0f);
    func_800909CC(self);
}

void func_80801188_bssub(PlayerState* self)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    func_80800AEC_bssub(self);
    func_8080102C_bssub(self);
    func_80800634_bssub(self);
    func_80800768_bssub(self);
    func_80800254_bssub(self);
    func_80800834_bssub(self);
    if (self->unk16C == 0.0f) {
        nextState = 0x131;
    }
    bs_setState(self, nextState);
}

BsScript bssub_entrypoint_2(s32 arg0) {
    return D_808018B0_bssub[arg0];
}

void func_8080121C_bssub(PlayerState* self)
{
    _baspin_entrypoint_1(self);
    func_808008D8_bssub(self);
}

void func_80801244_bssub(PlayerState* self) {
    func_808009B0_bssub(self);
    _baspin_entrypoint_2(self, ASSET_130_ANIM_BSSUB_OW, 1.8f, 3, 1);
}

void func_80801284_bssub(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    func_80800AEC_bssub(self);
    func_800914FC(self, 40.0f, 0);
    if (_baspin_entrypoint_3(self) == 2) {
        nextState = 0x131;
    }
    bs_setState(self, nextState);
}

BsScript bssub_entrypoint_3(s32 arg0) {
    return D_808018C0_bssub[arg0];
}

void func_808012F0_bssub(PlayerState* self)
{
    _baspin_entrypoint_1(self);
    func_808008D8_bssub(self);
}

void func_80801318_bssub(PlayerState* self) {
    func_808009B0_bssub(self);
    _baspin_entrypoint_2(self, ASSET_130_ANIM_BSSUB_OW, 1.8f, 3, 1);
}

void func_80801358_bssub(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    func_80800AEC_bssub(self);
    func_800914FC(self, 40.0f, 0);
    if (_baspin_entrypoint_3(self) == 2) {
        nextState = 0x131;
    }
    bs_setState(self, nextState);
}

BsScript bssub_entrypoint_4(s32 arg0) {
    return D_808018D0_bssub[arg0];
}

void func_808013C4_bssub(PlayerState* self)
{
    _babounce_entrypoint_3(self);
    func_808008D8_bssub(self);
}

void func_808013EC_bssub(PlayerState* self) {
    func_808009B0_bssub(self);
    _babounce_entrypoint_4(self, 2);
    _babounce_entrypoint_5(self, ASSET_12E_ANIM_BSSUB_IDLE, 6.0f);
}

void func_80801428_bssub(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    func_80800AEC_bssub(self);
    func_800914FC(self, 40.0f, 0);
    if (_babounce_entrypoint_9(self) != 0) {
        nextState = 0x131;
    }
    bs_setState(self, nextState);
}

BsScript bssub_entrypoint_5(s32 arg0) {
    return D_808018E0_bssub[arg0];
}

void func_80801490_bssub(PlayerState* self)
{
    _bsrest_entrypoint_14(self);
    func_808008D8_bssub(self);
}
void func_808014B8_bssub(PlayerState* self) {
    func_808009B0_bssub(self);
    bapitch_setIdeal(self, 0.0f);
    _bsrest_entrypoint_16(self);
    func_8009B94C(self, NULL);
    func_8009BA9C(self, NULL);
    self->unk16C = 0.0f;
}

void func_80801518_bssub(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    func_80800AEC_bssub(self);
    if (_bsrest_entrypoint_20(self) != 0) {
        nextState = _badata_entrypoint_34(self);
    }
    bs_setState(self, nextState);
}

BsScript bssub_entrypoint_6(s32 arg0) {
    return D_808018F0_bssub[arg0];
}

void func_80801578_bssub(PlayerState* self)
{
    func_80090A2C(self);
    func_808008D8_bssub(self);
}

void func_808015A0_bssub(PlayerState* self) {
    AnimCtrl* sp24;

    sp24 = baanim_getAnimCtrlPtr(self);
    func_808009B0_bssub(self);
    if (anctrl_getIndex(sp24) == ASSET_12E_ANIM_BSSUB_IDLE) {
        anctrl_setDuration(sp24, 6.0f);
    }
    else {
        baanim_playForDuration_loopSmooth(self, ASSET_12E_ANIM_BSSUB_IDLE, 6.0f);
    }
    func_800909CC(self);
    func_80800000_bssub(self);
}

void func_80801618_bssub(PlayerState* self) {
    BanjoStateId sp24;

    sp24 = BS_STATE_0_INVALID;
    func_80800AEC_bssub(self);
    func_80800634_bssub(self);
    func_80800768_bssub(self);
    func_80800254_bssub(self);
    func_80800834_bssub(self);
    if (self->unk16C != 0.0f) {
        sp24 = 0x12C;
    }
    bs_setState(self, sp24);
}

BsScript bssub_entrypoint_7(s32 arg0) {
    return D_80801900_bssub[arg0];
}
