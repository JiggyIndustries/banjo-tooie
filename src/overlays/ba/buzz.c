#include "common.h"

#include "ba/buzz.h"

#include "core2/sfx/source.h"
#include "core2/time.h"
#include "core2/mlscalar.h"

s32 babuzz_entrypoint_0(void) {
    return sizeof(BaBuzz);
}

f32 func_80800008_babuzz(f32 arg0) {
    f32 tmp_f2 = ml_quotient_fractional_f(arg0, 0.7f);
    tmp_f2 *= 2.0f;

    if (1.0f <= tmp_f2) {
        tmp_f2 = 2.0f - tmp_f2;
    }

    tmp_f2 -= 0.5f;
    tmp_f2 *= 0.04f;
    return tmp_f2;
}

f32 func_80800074_babuzz(f32 value, f32 target, f32 rate) {
    f32 dt;

    dt = time_getDelta();
    if (value < target) {
        value += dt * rate;
        if (target < value) {
            value = target;
        }
    } else {
        value -= dt * rate;
        if (value < target) {
            value = target;
        }

    }
    return value;
}


void babuzz_entrypoint_1(PlayerState *self) {
    sfxsource_freeSfxsourceByIndex(self->buzz->unk0);
    self->buzz->unk0 = 0;
}

void babuzz_entrypoint_2(PlayerState *self) {
    self->buzz->unk0 = sfxsource_createSfxsourceAndReturnIndex();
    self->buzz->unk4 = self->buzz->unkC = 1.0f;
    self->buzz->unk8 = self->buzz->unk10 = 8000;
    sfxsource_setSfxId(self->buzz->unk0, SFX_49B_HONEYCOMB_TALKING);
    sfxSource_setunk43_7ByIndex(self->buzz->unk0, 2);
    sfxsource_setPitch(self->buzz->unk0, self->buzz->unk4);
    sfxsource_setVolume(self->buzz->unk0, self->buzz->unk8);
    self->buzz->unk14 = 0;
}

void babuzz_entrypoint_3(PlayerState *self) {
    self->buzz->unk14 += time_getDelta();
    self->buzz->unk4 = func_80800074_babuzz(self->buzz->unk4, self->buzz->unkC, 0.3f);
    self->buzz->unk8 = (s32)func_80800074_babuzz((f32)self->buzz->unk8, (f32)self->buzz->unk10, 100.0f);
    sfxsource_setPitch(self->buzz->unk0, self->buzz->unk4 + func_80800008_babuzz(self->buzz->unk14));
    sfxsource_setVolume(self->buzz->unk0, self->buzz->unk8);
    func_800C3BDC(self->buzz->unk0);
}

void babuzz_entrypoint_4(PlayerState *self, f32 arg1) {
    self->buzz->unkC = arg1;
}

void babuzz_entrypoint_5(PlayerState *self, s32 arg1) {
    self->buzz->unk10 = arg1;
}
