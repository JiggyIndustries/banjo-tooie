#include "ch/anemone.h"

#define ANEMONE_DATA(a) ((AnemoneData*)(a)->actorData)

void func_808003A8_chanemone(Actor* this);
void func_808005A0_chanemone(Actor* this, s32 arg1);

void func_8080000C_chanemone(Actor* this);
void func_80800260_chanemone(Actor* this);
s32 func_808002E8_chanemone(Actor* this, s32 msg, s32 arg2);
s32 func_80800648_chanemone(Unk80132ED0* marker, f32* position, f32 radius, f32* normal, s32 flags);

u32 D_808008B0_chanemone[10] = {0x0,       0x0,        0x3F4CCCCD, 0x14E0001,  0x3FC00000,
                                0x14F0002, 0x3FC00000, 0x14F0084,  0x40266666, 0x1500002};
ActorData D_808008D8_chanemone = {754, 863, 0x6D2, 1, D_808008B0_chanemone, func_8080000C_chanemone, func_80105834,
    func_80101870, 0x1194, 0, 0.0f, 0, 0, {{0, 40}}, NULL, func_80108ED0, 0, 0, func_80800260_chanemone,
    func_80107C2C, {{-32720, 25680}}, func_808002E8_chanemone, 0, 0};
s32 D_80800920_chanemone[5] = {0x130636, 0xA00E6, 0x10320, 0x7D00016, 0x46500000};
u32 D_80800934_chanemone[4] = {0x1305C0, 0xD0080, 0x990018, 0};
u32 D_80800944_chanemone[4] = {0x130637, 0xD0080, 0x990018, 0};
s32 D_80800954_chanemone[4] = {0x1304B7, 0xD00B3, 0xCC0016, 0x6D600000};
void* D_80800964_chanemone[7] = {NULL, NULL, NULL, func_80800648_chanemone, NULL, NULL, NULL};

ActorData* chanemone_entrypoint_0()
{
    return &D_808008D8_chanemone;
}

void func_8080000C_chanemone(Actor* this) {
    s32 flags;
    s32 upright;

    flags = 4;
    upright = this->unk70_10 != 3;
    func_808003A8_chanemone(this);
    if (func_8010D23C()) {
        if (this->unk70_10 != 1) {
            flags = 0x1E;
        }
        if (character_includedInTransformMask(character_getActiveIndex(), 0x400)) {
            flags |= 2;
        }
    }
    if (upright) {
        _sudeflect_entrypoint_1(this->position, this->scale * 850.0f, 0.0f, this->scale * 600.0f, flags);
        _sudeflect_entrypoint_0(this->position, this->scale * 800.0f, this->scale * 600.0f, flags);
    } else {
        _sudeflect_entrypoint_0(this->position, this->scale * 250.0f, this->scale * 700.0f, flags);
    }
    _subaddieaudioloop_entrypoint_5(this, this->position, this->unk70_10 == 1, 2000, D_80800920_chanemone);
    switch (this->unk70_10) {
        case 2:
            _subaddieaudioquick_entrypoint_3(this, this->position, D_80800934_chanemone, 0.2f);
            if (func_80101DDC(this)) {
                func_80102424(this, 3);
                this->unk58 = 6.0f;
            }
            break;
        case 3:
            if (timer_reachedZero(&this->unk58)) {
                func_80102424(this, 4);
            }
            break;
        case 4:
            _subaddieaudioquick_entrypoint_3(this, this->position, D_80800944_chanemone, 0.6f);
            if (func_80101DDC(this)) {
                func_80102424(this, 1);
                _subaddieDll_entrypoint_4(this, 0);
                actor_enableCollision(this);
            }
            break;
    }
}

void func_80800260_chanemone(Actor* this) {
    func_80102FDC(this, this->scale * 0.5f);
    this->unk54 = 0.0f;
    ANEMONE_DATA(this)->unk10 = 0.0f;
    this->unk50 = 0.0f;
    ANEMONE_DATA(this)->unk14 = 0.0f;
    ANEMONE_DATA(this)->unk1C = rand_fBounded(0.5f, 2.0f);
    ANEMONE_DATA(this)->unk18 = _subaddiesect_entrypoint_1(this);
    _subaddiesect_entrypoint_2(this, ANEMONE_DATA(this)->unk18, 0);
}

s32 func_808002E8_chanemone(Actor* this, s32 msg, s32 arg2) {
    s32 model;

    switch (msg) {
        case 0x3F:
            func_808005A0_chanemone(this, *(s32*)&arg2);
            return TRUE;

        case 0x95:
            _subaddiecustomhits_entrypoint_0(this, _chanemone_entrypoint_1);
            return TRUE;

        case 0x9C:
            model = func_8010262C(this->unk0, 1);
            if (model) {
                func_800E0AFC((void*)model, 100, 1.0f, ANEMONE_DATA(this)->unk14, ANEMONE_DATA(this)->unk10, 0.0f);
                return TRUE;
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808003A8_chanemone(Actor* this) {
    f32 dt;
    f32 player[3];
    f32 target[3];
    f32 angles[2];

    dt = time_getDelta();
    if (func_8010D23C()) {
        func_8010D254(player);
        ml_vec3f_copy(target, this->position);
        target[1] += this->scale + 200.0f;
        ml_translateAngleDist(target, this->rotation[1], this->scale * 300.0f);
        if (ml_vec3f_distance_sq(player, target) < 2250000.0f) {
            func_800F18FC(target, player, angles);
            this->unk54 = angles[1] - this->rotation[1];
            this->unk50 = -angles[0];
        } else if (timer_reachedZero(&ANEMONE_DATA(this)->unk1C)) {
            this->unk54 = rand_fBounded(-60.0f, 60.0f);
            this->unk50 = rand_fBounded(-50.0f, 50.0f);
            ANEMONE_DATA(this)->unk1C = rand_fBounded(0.5f, 2.0f);
        }
    } else {
        this->unk54 = 0.0f;
        this->unk50 = 0.0f;
    }
    this->unk54 = ml_clamp_f(ml_absNormalizeAngle_f(this->unk54), -60.0f, 60.0f);
    this->unk50 = ml_clamp_f(ml_absNormalizeAngle_f(this->unk50), -50.0f, 50.0f);
    ANEMONE_DATA(this)->unk10 = func_800F1FF0(ANEMONE_DATA(this)->unk10, this->unk54, 0.1f, 4.0f * dt, 60.0f * dt);
    ANEMONE_DATA(this)->unk14 = func_800F1FF0(ANEMONE_DATA(this)->unk14, this->unk50, 0.1f, 4.0f * dt, 60.0f * dt);
}

void func_808005A0_chanemone(Actor* this, s32 arg1) {
    s32 state;

    if (this->unk6C_0 == 1) {
        state = this->unk70_10;
        switch (state) {
            case 1:
            case 4:
                _subaddieaudioquick_entrypoint_2(this, this->position, D_80800954_chanemone);
                func_80102424(this, 2);
                _subaddieDll_entrypoint_4(this, 1);
                actor_disableCollision(this);
                break;

            case 3:
                this->unk58 = 6.0f;
                break;
        }
    }
}

s32 func_80800648_chanemone(Unk80132ED0* marker, f32* position, f32 radius, f32* normal, s32 flags) {
    Actor* actor;
    s32 result;
    s32 sp64;
    f32 center[3];
    void* asset;
    f32 angle;
    void* asset2;

    actor = func_80106790(marker);
    switch (func_800CB854(&sp64)) {
        case 2:
            ml_vec3s_to_vec3f(center, &marker->unk1E);
            ml_vec3f_add(center, actor->position);
            return position_isWithinRangeOf(center, actor->unk68_16 * 0.8f * actor->scale + radius, position);

        case 5:
            asset = func_80103D98(marker);
            if (asset == NULL) {
                return 0;
            }
            result = func_800B1F8C(asset, actor->position, actor->rotation, actor->scale, 0, func_801040A8(actor), position, radius, normal, 0x1E);
            break;

        default:
            asset2 = func_80103D98(marker);
            if (asset2 == NULL) {
                return 0;
            }
            angle = ml_normalizeAngle_f(func_800F1DCC(func_800F1DF4(actor->position, position), actor->rotation[1]));
            if (angle < 90.0f) {
                flags = 0xC;
            } else if (angle < 180.0f) {
                flags = 0x18;
            } else if (angle < 270.0f) {
                flags = 0x12;
            } else {
                flags = 6;
            }
            result = func_800B1F8C(asset2, actor->position, actor->rotation, actor->scale, 0, func_801040A8(actor), position, radius, normal, flags);
            break;
    }
    if (result) {
        actor->unk6C_0 = result;
    }
    return result;
}

void** chanemone_entrypoint_1(void) {
    return D_80800964_chanemone;
}
