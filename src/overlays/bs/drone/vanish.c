#include "bs/drone/vanish.h"

s16 D_80800560_bsdronevanish[6] = {27, 700, 1200, 282, 0, 0};
s16 D_8080056C_bsdronevanish[6] = {27, -700, -1200, 282, 0, 0};
s16 D_80800578_bsdronevanish[2] = {41, 21};
static u32 D_80800578_bsdronevanish_rest[9] = {0x4C00CC, 0xAFFD3, 0xFFD3,   0x2D0000, 0x2D0022,
                                               0x260038, 0x7000C, 0x2B008C, 0x8C0000};

void func_80800000_bsdronevanish(PlayerState* self, s32 state) {
    switch (state) {
    case 1:
        _batimer_set(self, 0, 0.3f);
        break;
    case 2:
        func_800FC618(0x1C, -1);
        func_800FCA90(0x1C);
        _batimer_set(self, 0, 0.4f);
        break;
    case 3:
        func_80093370(self, 0);
        func_800FCAE0(0x1C, 0, 2000);
        _batimer_set(self, 0, 2.0f);
        break;
    }
    self->dronevanish->state = state;
}

void func_808000CC_bsdronevanish(PlayerState* self) {
    f32 position[3];

    player_getCoords_Dupe(self, position);
    func_800BABB8(self->dronevanish->unk4, position, NULL, 1.0f, D_80800560_bsdronevanish);
    func_800BABB8(self->dronevanish->unk0, position, NULL, 1.0f, D_80800560_bsdronevanish);
    position[1] += 130.0f;
    func_800BABB8(self->dronevanish->unk4, position, NULL, 1.0f, D_8080056C_bsdronevanish);
    func_800BABB8(self->dronevanish->unk0, position, NULL, 1.0f, D_8080056C_bsdronevanish);
}

void func_8080019C_bsdronevanish(s32 arg0, AssetId arg1) {
    func_800BABB8(arg0, NULL, NULL, 1.0f, D_80800578_bsdronevanish);
    func_800BA3FC(arg0, arg1);
}

void func_808001E4_bsdronevanish(PlayerState* self) {
    func_800B5450(self->dronevanish->unk4);
    func_800B5450(self->dronevanish->unk0);
}

void func_8080021C_bsdronevanish(PlayerState* self) {
    self->dronevanish->unk10 = 0.0f;
    self->dronevanish->unk8 = 0.0f;
    self->dronevanish->unkC = 1.0f;
    self->dronevanish->unk0 = func_800B53A4(0x3C);
    func_8080019C_bsdronevanish(self->dronevanish->unk0, 0x9E5);
    self->dronevanish->unk4 = func_800B53A4(0x3C);
    func_8080019C_bsdronevanish(self->dronevanish->unk4, 0x9E2);
}

void func_808002A4_bsdronevanish(PlayerState* self) {
    self->dronevanish->unk10 -= time_getDelta();
    while (self->dronevanish->unk10 < 0.0f) {
        func_808000CC_bsdronevanish(self);
        self->dronevanish->unk8 += 0.02f * self->dronevanish->unkC;
        self->dronevanish->unk10 += 0.02f;
    }
}

void bsdronevanish_entrypoint_0(PlayerState* self) {
    f32 duration;
    AssetId anim;

    _bastatemem_entrypoint_0(self, sizeof(BsDroneVanish));
    _badata_entrypoint_3(self, &anim, &duration);
    baanim_playForDuration_loopSmooth(self, anim, duration);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_7_FREEZE);
    func_800961AC(self, 6);
    func_8080021C_bsdronevanish(self);
    self->dronevanish->state = 0;
    func_80800000_bsdronevanish(self, 1);
}

void bsdronevanish_entrypoint_1(PlayerState* self) {
    BanjoStateId next = 0;
    s32 done;

    switch (self->dronevanish->state) {
    case 1:
        func_808002A4_bsdronevanish(self);
        if (_batimer_decrement(self, 0)) {
            func_80800000_bsdronevanish(self, 2);
        }
        break;
    case 2:
        func_808002A4_bsdronevanish(self);
        done = _batimer_decrement(self, 0);
        func_80092EBC(self, ml_map_f(_batimer_get(self, 0), 0.0f, 0.4f, 0.0f, 255.0f));
        if (done) {
            func_80800000_bsdronevanish(self, 3);
        }
        break;
    case 3:
        if (_batimer_decrement(self, 0)) {
            next = _badata_entrypoint_34(self);
        }
        break;
    }
    bs_setState(self, next);
}

void bsdronevanish_entrypoint_2(PlayerState* self) {
    func_808001E4_bsdronevanish(self);
    func_800961AC(self, 1);
    func_80092778(self);
    _bastatemem_entrypoint_1(self);
}
