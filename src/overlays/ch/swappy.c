#include "ch/swappy.h"

void func_808000B0_chswappy(Actor* this, s32 state);

void func_80800108_chswappy(Actor* this);
void func_808003DC_chswappy(Actor* this, GraphicsBuffers *arg1);
void func_80800000_chswappy(Actor* this);
s32 func_80800300_chswappy(Actor* this, s32 msg, s32 arg2);

s16 D_80800690_chswappy[30] = {
    43, 102, 128, 44, 0, 50, 0, 0, 100, 0, 39, -200, -200, 200, 200, 34, 76, 102, 38, 51, 21, 51,
    179, 22, 4, 51, 2, 282, 0, 0
};
u16 D_808006CC_chswappy[4] = {ASSET_9E4_SPRITE_RED_SPARKLE, ASSET_9E0_SPRITE_BLUE_SPARKLE, ASSET_9E2_SPRITE_GOLD_SPARKLE, 0};
ActorData D_808006D4_chswappy = {MARKER_26A_SWAP_CLOUD, PROP_158_SWAP_CLOUD, ASSET_6FB_MODEL_UNKNOWN, 1, NULL, func_80800108_chswappy, func_80105834, func_808003DC_chswappy,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, func_80800000_chswappy,
    actor_new, {{-32768, 17408}}, func_80800300_chswappy, NULL};

void func_80800000_chswappy(Actor* this)
{
    func_80102FDC(this, this->scale * 0.6f);
    if (bs_getSplitStatus() == SPLIT_STATE_SPLIT) {
        _subaddiefade_entrypoint_1(this, 0xFF);
        func_80103110(this, 1);
        actor_enableCollision(this);
        func_808000B0_chswappy(this, 1);
    } else {
        _subaddiefade_entrypoint_1(this, 0);
        func_80103110(this, 0);
        actor_disableCollision(this);
        func_808000B0_chswappy(this, 1);
    }
}

void func_808000B0_chswappy(Actor* this, s32 state)
{
    func_80101FDC(this, state);
    switch (state) {
        case 1:
            _subaddieDll_entrypoint_4(this, 0);
            break;

        case 2:
            break;

        case 3:
            break;
    }
}

void func_80800108_chswappy(Actor* this)
{
    s32 swapped;
    f32 coords[3];
    s32 chr;

    swapped = (s32)this->unk70_10 == 2;
    switch (this->unk70_10) {
        case 1:
            chr = _character_findCharOfTransform(TRANSFORM_A_BANJO);
            if (chr != -1) {
                character_getCoords(chr, coords);
                if (position_isWithinRangeOf(this->position, 100.0f, coords)) {
                    _sudeflect_entrypoint_1(coords, 125.0f, 0.0f, 40.0f, 0x1C);
                }
            }
            break;

        case 2:
            func_808000B0_chswappy(this, 3);
            break;

        case 3:
            if (!character_existsAtIndex(this->unk79_4) || func_800F7B9C(this->unk79_4, 0x41) == 2) {
                func_808000B0_chswappy(this, 1);
            }
            break;
    }
    if (bs_getSplitStatus() == SPLIT_STATE_SPLIT) {
        chswappy_entrypoint_0(this, swapped);
    }
    this->unk7C_14 = FALSE;
}

void func_80800234_chswappy(Actor* this, Unk80132ED0* other)
{
    s32 chr;

    if (other->unk24_22 == 0) {
        chr = other->unk18_5;
        if (character_includedInTransformMask(chr, ALLOW_BANJO | ALLOW_KAZOOIE)) {
            if (this->unk74_7 != 0x32 || character_getFloorMarker(chr)) {
                if (this->unk70_10 == 3 || func_800F7CF4(chr, 0x40, this->position) == 2) {
                    this->unk79_4 = chr;
                    func_808000B0_chswappy(this, 2);
                }
            }
        }
    }
}

s32 func_80800300_chswappy(Actor* this, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            func_808000B0_chswappy(this, 1);
            break;

        case EVENT_16_DUO_SPLIT:
            func_808000B0_chswappy(this, 1);
            func_80103110(this, 1);
            actor_enableCollision(this);
            _subaddiefade_entrypoint_2(this);
            break;

        case EVENT_17_DUO_JOINED:
            func_808000B0_chswappy(this, 1);
            func_80103110(this, 0);
            actor_disableCollision(this);
            _subaddiefade_entrypoint_5(this);
            break;

        case EVENT_3E_ACTOR_TOUCHED:
            func_80800234_chswappy(this, *(Unk80132ED0**)&arg2);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808003DC_chswappy(Actor* this, GraphicsBuffers *arg1)
{
    s32 visible;
    f32 target[3];

    visible = func_800E3E8C(this->position, 300.0f);
    func_8010A73C(this, arg1);
    if (visible && bs_getSplitStatus() == SPLIT_STATE_SPLIT) {
        viewport_getPosition_vec3f(target);
        if (ml_vec3f_distance_sq(this->position, target) < 6250000.0f) {
            this->unk7C_12 = TRUE;
        }
        this->unk7C_14 = TRUE;
    }
}

void chswappy_entrypoint_0(Actor* this, s32 arg1)
{
    f32 target[3];
    f32 end[3];
    f32 start[3];
    s32 i;
    f32 rotation[3];
    Emitter *handle;

    if (this->unk7C_12) {
        if (arg1) {
            handle = func_800B5BE4(0x1D);
            func_800BA3FC(handle, ASSET_9DE_SPRITE_WHITE_SPARKLE);
        } else {
            i = rand_iBounded(0, 3);
            handle = func_800B5BE4(i + 0x1E);
            func_800BA3FC(handle, D_808006CC_chswappy[i]);
        }
        viewport_getPosition_vec3f(target);
        func_800F18FC(this->position, target, rotation);
        ml_vec3f_copy(end, this->position);
        end[1] -= 200.0f;
        for (i = 0; i < 2; i++) {
            ml_vec3f_getVecFromYaw(start, rotation[1] + rand_fBounded(-90.0f, 90.0f), 50.0f);
            ml_vec3f_add(start, this->position);
            start[1] += -30.0f + rand_fBounded(0.0f, 100.0f);
            func_800BABB8(handle, start, end, 1.0f, D_80800690_chswappy);
        }
    }
}

ActorData* chswappy_entrypoint_1(void)
{
    return &D_808006D4_chswappy;
}
