#include "bs/drone/suckunder.h"

void func_80800000_bsdronesuckunder(PlayerState* self) {
    f32 velocity[3];

    ml_vec3f_assign_value(velocity, 0.0f, -333.3333f, 0.0f);
    func_8009BA9C(self, velocity);
}

void bsdronesuckunder_entrypoint_0(PlayerState* self)
{
    func_800961A0(self,0);
}

void bsdronesuckunder_entrypoint_1(PlayerState* self) {
    f32 duration;
    enum asset_e anim;

    _badata_entrypoint_4(self, &anim, &duration);
    baanim_playForDuration_loopSmooth(self, anim, duration);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_8_CONSTANT_VELOCITY);
    _batimer_set(self, 0xA, 0.3f);
    func_800961A0(self, 1);
    func_80800000_bsdronesuckunder(self);
}

void bsdronesuckunder_entrypoint_2(PlayerState* self) {
    switch (bs_getInterruptType(self)) {
    case 0x26:
    case 0x51:
    case 0x52:
    case 0x6A:
        func_80099B94(self);
        break;
    default:
        func_80099AA8(self);
        break;
    }
}

void bsdronesuckunder_entrypoint_3(PlayerState* self) {
    _batimer_decrement(self, 0xA);
    if (_batimer_get(self, 0xA) != 0.0f) {
        func_80800000_bsdronesuckunder(self);
    } else {
        func_8009BA9C(self, NULL);
    }
}
