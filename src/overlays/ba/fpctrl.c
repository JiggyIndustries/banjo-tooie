#include "ba/fpctrl.h"

s16 D_808010A0_bafpctrl[8] = {19, SFX_487_CAMERA_ZOOM_CLOSEST, 10, 307, 22, 12000, 0, 0};
s16 D_808010B0_bafpctrl[8] = {19, SFX_488_CAMERA_ZOOM_MEDIUM, 10, 307, 22, 12000, 0, 0};
s16 D_808010C0_bafpctrl[8] = {19, SFX_46B_PAUSE_MENU_HOIP, 10, 358, 22, 10000, 0, 0};
s16 D_808010D0_bafpctrl[8] = {19, SFX_46C_PAUSE_MENU_SHWOOP, 10, 358, 22, 10000, 0, 0};

s32 bafpctrl_entrypoint_0(void) 
{
    return 0x1C;
}

s32 func_80800008_bafpctrl(PlayerState *self)
{
    if (bakey_pressed(self, BUTTON_C_UP) && bafpctrl_entrypoint_6(self) && !(self->fpctrl->unk0 & 2)) {
        return TRUE;
    }
    if (player_inWater(self)) {
        if (activePlayer_getTransformation() == TRANSFORM_1_BK && func_8008FF94() == 0) {
            return TRUE;
        }
    } else {
        if (func_8008DF8C(self, 0x19) == 0) {
            if (bafpctrl_entrypoint_4(self) != 1) {
                return FALSE;
            }
            return TRUE;
        }
    }
    return FALSE;
}

void func_808000DC_bafpctrl(PlayerState *self, f32 arg1, f32 arg2)
{
    self->fpctrl->unk18 = arg2;
    func_800C51A4(func_800A4C68(self), arg1);
}

void func_80800114_bafpctrl(PlayerState *self)
{
    f32 fov;

    if (!baflag_isTrue(self, 0x3A) && !baflag_isTrue(self, 0x2E) && ability_getValue(ABILITY_2B_AMAZE_O_GAZE_GLASSES)) {
        fov = self->fpctrl->unk18;
        fov = (bakey_held(self, BUTTON_C_LEFT) && fov < 40.0f) ? fov + 1.5f : fov;
        fov = (bakey_held(self, BUTTON_C_RIGHT) && fov > 5.21f) ? fov - 1.5f : fov;
        func_808000DC_bafpctrl(self, 0.36397022f / ml_tan_deg(fov * 0.5f), fov);
    }
}

void func_8080022C_bafpctrl(PlayerState *self)
{
    f32 rot[3];

    player_getRotation(self, rot);
    rot[0] = -bapitch_get(self);
    rot[1] = yaw_getIdeal(self) + 180.0f;
    rot[2] = -baroll_get(self);
    _ncba1p_entrypoint_7(func_800A4CA8(self), rot);
}

void func_808002A4_bafpctrl(PlayerState *self)
{
    f32 rot[3];
    f32 dt;
    f32 speed;

    if (_ncba1p_entrypoint_10(func_800A4CA8(self)) == 2) {
        _ncba1p_entrypoint_8(func_800A4CA8(self), rot);
        if (!baflag_isTrue(self, 0x25)) {
            dt = time_getDelta();
            speed = bafpctrl_entrypoint_3(self) * 90.0f;
            rot[0] -= bastick_getY(self) * speed * dt;
            rot[1] -= bastick_getX(self) * speed * dt;
            rot[2] = 0.0f;
            rot[0] = _bsdronelook_entrypoint_2(rot[0]);
        }
        _ncba1p_entrypoint_7(func_800A4CA8(self), rot);
        yaw_setIdeal(self, rot[1] + 180.0f);
    }
}

void func_808003BC_bafpctrl(PlayerState *self)
{
    f32 rot[3];

    if (_ncba1p_entrypoint_10(func_800A4CA8(self)) == 2) {
        _ncba1p_entrypoint_8(func_800A4CA8(self), rot);
        yaw_setIdeal(self, rot[1] + 180.0f);
    }
}

void func_80800424_bafpctrl(PlayerState *self, s32 arg1)
{
    s32 prev;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 airborneEggAim;
    s32 subAquaEggAim;
    s32 eggAim;
    s32 canAim;

    prev = self->fpctrl->unk14;
    switch (prev) {
        case 0:
            self->fpctrl->unk16 = 0;
            break;
        case 2:
            if (arg1 == 1) {
                func_8010D930(0xC, bs_currentStateHasFlag(self, 2), NULL, D_808010D0_bafpctrl);
            }
            _baeggaim_entrypoint_1(self);
            break;
    }
    self->fpctrl->unk14 = arg1;
    switch (arg1) {
        case 2:
            if (self->fpctrl->unk16 != 0) {
                func_8010D930(0xC, bs_currentStateHasFlag(self, 2), NULL, D_808010C0_bafpctrl);
            } else {
                self->fpctrl->unk16++;
            }
            _baeggaim_entrypoint_2(self);
            break;
        case 1:
            sp30 = bs_matchesCurrentStateType(self, BS_STATETYPE_9_FLYING);
            sp2C = bs_matchesCurrentStateType(self, BS_STATETYPE_B_SWIM);
            sp28 = !sp30 && !sp2C;
            airborneEggAim = ability_getValue(ABILITY_1B_AIRBORNE_EGG_AIM);
            subAquaEggAim = ability_getValue(ABILITY_1F_SUB_AQUA_EGG_AIM);
            eggAim = ability_getValue(ABILITY_16_EGG_AIM);
            canAim = (sp30 && airborneEggAim) || (sp2C && subAquaEggAim) || (sp28 && eggAim);
            if (prev == 0 && canAim && !(self->fpctrl->unk0 & 4)) {
                self->fpctrl->unk15 = 1;
            } else {
                self->fpctrl->unk15 = 0;
            }
            break;
    }
}

void func_808005FC_bafpctrl(PlayerState *self, f32 arg1[3])
{
    f32 offset[3];

    func_800F3BD0(self, 5, arg1);
    ml_vec3f_getVecFromYaw(offset, yaw_get(self), 5.0f);
    ml_vec3f_add(arg1, offset);
}

void func_8080064C_bafpctrl(PlayerState *self)
{
    if (!bs_getControlState(self)) {
        func_8010D930(0xC, bs_currentStateHasFlag(self, 2), NULL, D_808010B0_bafpctrl);
    }
    func_80110C2C(func_800A4CA8(self));
    baflag_clear(self, 0x24);
    baflag_clear(self, 0x25);
    baflag_clear(self, 0x2E);
    baflag_clear(self, BA_FLAG_17_FIRST_PERSON_VIEW);
    baflag_clear(self, 0x3A);
    func_80800424_bafpctrl(self, 0);
    func_808000DC_bafpctrl(self, 1.0f, 40.0f);
}

void func_80800704_bafpctrl(PlayerState *self)
{
    f32 pos[3];
    f32 rot[3];
    f32 sp24[3];

    if (!(self->fpctrl->unk0 & 8)) {
        func_8010D930(0xC, bs_currentStateHasFlag(self, 2), NULL, D_808010A0_bafpctrl);
    }
    func_80110BF0(func_800A4CA8(self));
    func_808005FC_bafpctrl(self, pos);
    _ncba1p_entrypoint_6(func_800A4CA8(self), pos);
    if (baflag_isTrue(self, 0x25)) {
        func_80099A7C(self, sp24);
        _badrone_entrypoint_33(self, sp24);
        func_800A516C(rot, sp24, pos);
    } else {
        player_getRotation(self, rot);
        rot[1] += 180.0f;
        rot[0] = 0.0f;
        rot[2] = 0.0f;
    }
    _ncba1p_entrypoint_7(func_800A4CA8(self), rot);
    yaw_setIdeal(self, rot[1] + 180.0f);
    if (self->fpctrl->unk0 & 8) {
        yaw_applyIdeal(self);
        _ncba1p_entrypoint_12(func_800A4CA8(self), 0.01f);
    }
    baflag_set(self, BA_FLAG_17_FIRST_PERSON_VIEW);
    self->fpctrl->unk14 = 0;
    func_80800424_bafpctrl(self, 1);
}

void func_80800880_bafpctrl(PlayerState *self)
{
    if (self->fpctrl->unk0 & 1) {
        _ncba1p_entrypoint_7(func_800A4CA8(self), self->fpctrl->unk4);
    }
}

void func_808008CC_bafpctrl(PlayerState *self)
{
    f32 pos[3];

    func_808005FC_bafpctrl(self, pos);
    _ncba1p_entrypoint_6(func_800A4CA8(self), pos);
}

int func_80800904_bafpctrl(PlayerState *self)
{
    return bakey_pressed(self, BUTTON_C_DOWN) && ability_getValue(ABILITY_16_EGG_AIM) && bafpctrl_entrypoint_6(self) && !(self->fpctrl->unk0 & 4);
}

s32 func_80800970_bafpctrl(PlayerState *self)
{
    s32 ret;

    ret = FALSE;
    switch (self->fpctrl->unk14) {
        case 1:
            if (func_80800904_bafpctrl(self) || baflag_isTrue(self, 0x24)) {
                self->fpctrl->unk15 = 1;
            }
            if (self->fpctrl->unk15 && _baeggcursor_entrypoint_2(self) == 1 && _ncba1p_entrypoint_11(func_800A4CA8(self)) < 0.25f) {
                func_80800424_bafpctrl(self, 2);
                break;
            }
            if (func_80800008_bafpctrl(self) && _ncba1p_entrypoint_10(func_800A4CA8(self)) == 2) {
                ret = TRUE;
                break;
            }
            if (bafpctrl_entrypoint_6(self)) {
                if (self->fpctrl->unk11) {
                    func_8080022C_bafpctrl(self);
                } else {
                    func_808002A4_bafpctrl(self);
                }
                func_80800880_bafpctrl(self);
                func_808008CC_bafpctrl(self);
            }
            break;
        case 2:
            func_80094AB4(self);
            if (func_80800904_bafpctrl(self) && _baeggcursor_entrypoint_2(self) == 2) {
                if (baflag_isTrue(self, 0x24)) {
                    ret = TRUE;
                } else {
                    func_80800424_bafpctrl(self, 1);
                }
                break;
            }
            if (func_80800008_bafpctrl(self)) {
                ret = TRUE;
                break;
            }
            if (bafpctrl_entrypoint_6(self)) {
                if (self->fpctrl->unk11) {
                    func_8080022C_bafpctrl(self);
                } else {
                    func_808003BC_bafpctrl(self);
                }
                func_808008CC_bafpctrl(self);
                func_80800880_bafpctrl(self);
                _baeggaim_entrypoint_3(self);
            }
            break;
    }
    func_80800114_bafpctrl(self);
    return ret;
}

s32 bafpctrl_entrypoint_1(PlayerState *self)
{
    return self->fpctrl->unk11;
}

s32 bafpctrl_entrypoint_2(PlayerState *self)
{
    return self->fpctrl->unk12;
}

f32 bafpctrl_entrypoint_3(PlayerState *self)
{
    return ml_map_f(self->fpctrl->unk18, 10.0f, 40.0f, 0.2f, 1.0f);
}

s32 bafpctrl_entrypoint_4(PlayerState *self)
{
    return self->fpctrl->unk10;
}

s32 bafpctrl_entrypoint_5(PlayerState *self)
{
    return self->fpctrl->unk14 == 2;
}

s32 bafpctrl_entrypoint_6(PlayerState *self)
{
    return self->fpctrl->unk13;
}

void bafpctrl_entrypoint_7(PlayerState *self) 
{
}

void bafpctrl_entrypoint_8(PlayerState *self)
{
    self->fpctrl->unk10 = 0;
    bafpctrl_entrypoint_14(self, 1);
    ml_vec3f_clear(self->fpctrl->unk4);
    self->fpctrl->unk0 = 0;
    bafpctrl_entrypoint_9(self, 0);
    bafpctrl_entrypoint_10(self, 0);
    bafpctrl_entrypoint_13(self, 1);
    self->fpctrl->unk18 = 40.0f;
}

void bafpctrl_entrypoint_9(PlayerState *self, s32 arg1)
{
    self->fpctrl->unk11 = arg1;
}

void bafpctrl_entrypoint_10(PlayerState *self, s32 arg1)
{
    self->fpctrl->unk12 = arg1;
}

void bafpctrl_entrypoint_11(PlayerState *self, s32 arg1, s32 arg2)
{
    if (arg2 != 0) {
        self->fpctrl->unk0 |= arg1;
        return;
    }
    self->fpctrl->unk0 &= ~arg1;
}

void bafpctrl_entrypoint_12(PlayerState *self, f32 arg1[3])
{
    ml_vec3f_copy(self->fpctrl->unk4, arg1);
}

void bafpctrl_entrypoint_13(PlayerState *self, s32 arg1)
{
    self->fpctrl->unk13 = arg1;
    _baeggcursor_entrypoint_6(self, arg1);
}

void bafpctrl_entrypoint_14(PlayerState *self, s32 arg1)
{
    switch (self->fpctrl->unk10) {
        case 1:
            if (arg1 == 1) {
                return;
            }
            break;
        case 3:
            func_8080064C_bafpctrl(self);
            break;
    }
    self->fpctrl->unk10 = arg1;
    switch (arg1) {
        case 1:
            bafpctrl_entrypoint_9(self, 0);
            bafpctrl_entrypoint_10(self, 0);
            self->fpctrl->unk0 = 0;
            func_8009ADF0(self, 7, 0);
            break;
        case 2:
            func_8009ADF0(self, 7, 1);
            break;
        case 3:
            func_8009ADF0(self, 7, 1);
            func_80800704_bafpctrl(self);
            break;
    }
}

int func_80800E30_bafpctrl(PlayerState *self)
{
    return bakey_pressed(self, BUTTON_C_UP) && bafpctrl_entrypoint_6(self) && func_800F6774(self->unk184) && _ncba1p_entrypoint_10(func_800A4CA8(self)) != 3;
}

void bafpctrl_entrypoint_15(PlayerState *self)
{
    switch (self->fpctrl->unk10) {
        case 1:
            break;
        case 2:
            if (func_80800E30_bafpctrl(self)) {
                bafpctrl_entrypoint_14(self, 3);
            }
            break;
        case 3:
            if (func_80800970_bafpctrl(self)) {
                bafpctrl_entrypoint_14(self, 2);
            }
            break;
    }
}

void bafpctrl_entrypoint_16(PlayerState *self, s32 arg1)
{
    if (self->fpctrl->unk13 && self->fpctrl->unk10 != 3) {
        bafpctrl_entrypoint_14(self, arg1);
    }
}

void bafpctrl_entrypoint_17(PlayerState *self)
{
    if (self->fpctrl->unk13) {
        bafpctrl_entrypoint_14(self, 1);
    }
}

void bafpctrl_entrypoint_18(PlayerState *self, s32 arg1)
{
    if (arg1) {
        bafpctrl_entrypoint_14(self, 2);
        bafpctrl_entrypoint_9(self, 1);
        bafpctrl_entrypoint_10(self, 1);
        func_800947EC(self, 1, 1);
        func_800947EC(self, 2, 1);
    } else {
        bafpctrl_entrypoint_14(self, 1);
        func_800947EC(self, 1, 0);
        func_800947EC(self, 2, 0);
    }
}

void bafpctrl_entrypoint_19(PlayerState *self)
{
    if (bafpctrl_entrypoint_4(self) == 3) {
        bafpctrl_entrypoint_14(self, 1);
        func_800A3544(self, 0);
        func_8009337C(self, 1);
        func_800A4EC8(self);
        _plcamera_entrypoint_0(self->unk184);
    }
}
