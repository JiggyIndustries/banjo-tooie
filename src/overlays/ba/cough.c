#include "common.h"

#include "ba/cough.h"

#include "ba/sfx.h"
#include "ba/stepfx.h"
#include "core2/rand.h"

s32 bacough_entrypoint_0(void) {
    return sizeof(BaCough);
}

s32 bacough_entrypoint_1(PlayerState *self) {
    return self->cough->unk0;
}

void bacough_entrypoint_2(PlayerState *self) {
    bacough_entrypoint_4(self, 0);
}

void bacough_entrypoint_3(PlayerState *self) {
    self->cough->unk0 = 0;
    bacough_entrypoint_4(self, 1);
}

void bacough_entrypoint_4(PlayerState *self, s32 arg1) {
    switch (arg1) {
        case 1:
            func_8009ADF0(self, 9, 0);
            break;

        case 2:
            self->cough->unk4 = 2.0f;
            func_8009ADF0(self, 9, 1);
            break;
    }
    self->cough->unk0 = arg1;
}

void bacough_entrypoint_5(PlayerState *self) {
    s32 sp24;
    f32 sp20;
    f32 sp1C;

    if ((self->cough->unk0 == 2)
        && func_800F424C(self)
        && timer_reachedZero(&self->cough->unk4)
    ){
        sp20 = rand_f();
        sp1C = rand_fBounded(0.97f, 1.03f);
        switch (player_getTransformation(self)) {
            case TRANSFORM_1_BK:
            case TRANSFORM_A_BANJO:
                if(sp20 < 0.3333f) {
                    sp24 = SFX_571_BANJO_COUGH_1;
                } else if (0.6666f < sp20) {
                    sp24 = SFX_572_BANJO_COUGH_2;
                } else {
                    sp24 = SFX_573_BANJO_COUGH_3;
                }
                break;

            case TRANSFORM_B_KAZOOIE:
                if (sp20 < 0.5f) {
                    sp24 = SFX_45B_COUGHING;
                } else {
                    sp24 = SFX_59F_KAZOOIE_ATTACK_1;
                }
                break;

            case TRANSFORM_D_MUMBO:
                if (sp20  < 0.5f) {
                    sp24 = SFX_50F_MUMBO_OW_1;
                } else {
                    sp24 = SFX_510_MUMBO_OW_2;
                }
                break;
            default:
                sp24 = 0;
                break;
        }

        if (sp24 != 0) {
            func_8009DB04(self, sp24, sp1C, 24000);
        }
        
        if (rand_percentChance(0.1f)) {
            self->cough->unk4 = rand_fBounded(0.3f, 0.8f);
        } else if (rand_percentChance(0.4f)) {
            self->cough->unk4 = rand_fBounded(1.5f, 2.5f);
        } else {
            self->cough->unk4 = rand_fBounded(3.5f, 4.5f);
        }
    }
}
