#include "ch/beanstalkseed.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
} BeanstalkSeedData;

typedef struct {
    /* 0x00 */ f32 unk0[5];
} BeanstalkSeedF32x5;

typedef struct {
    /* 0x00 */ f32 unk0[3];
} BeanstalkSeedF32x3;

#define BEANSTALKSEED_DATA(a) ((BeanstalkSeedData*)(a)->actorData)

void func_80800804_chbeanstalkseed(Actor* arg0, s32 arg1);

#define AF(p, i) (*(f32 *) &(p)->actorData[i])
typedef struct {
    u8 pad_0[0x72];
    u16 st : 6;
    u16 rest : 10;
} SeedState;

void func_8080003C_chbeanstalkseed(Actor* arg0);
void func_80800000_chbeanstalkseed(Actor* arg0);
s32 func_8080026C_chbeanstalkseed(Actor* arg0, s32 msg, s32 arg2);
void func_808003D8_chbeanstalkseed(Actor *param_0);
void func_80800950_chbeanstalkseed(Actor* arg0, GraphicsBuffers* arg1);
s32 func_80800A0C_chbeanstalkseed(Actor* arg0, s32 msg, s32 arg2);

u32 D_80800BD0_chbeanstalkseed[4] = {0x0, 0x0, 0x407B851F, 0x1FC0001};
BeanstalkSeedF32x5 D_80800BE0_chbeanstalkseed = {{0.07f, 0.2f, 0.57f, 0.7f, -1.0f}};
BeanstalkSeedF32x3 D_80800BF4_chbeanstalkseed = {{0.37f, 0.87f, -1.0f}};
ActorData D_80800C00_chbeanstalkseed = {295, 1037, 0x8CF, 1, D_80800BD0_chbeanstalkseed, func_8080003C_chbeanstalkseed,
    func_80105834, func_80101870, 0x3E8, 0, 0.0f, 0, 0, {{128, 0}}, NULL, func_80108ED0,
    0, 0, func_80800000_chbeanstalkseed, func_80107C2C, {{-32768, 9216}}, func_8080026C_chbeanstalkseed,
    0, 0};
Vec3f D_80800C48_chbeanstalkseed = {{0.0f, 0.0f, 0.0f}};
ActorData D_80800C54_chbeanstalkseed = {344, 1152, 0x8DD, 1, NULL, func_808003D8_chbeanstalkseed, func_80105834, func_80800950_chbeanstalkseed,
    0x7D0, 0, 0.0f, 0, 0, {{2, 1057}}, NULL, func_80108ED0, 0, 0, NULL, func_80107C2C,
    {{-32736, 9218}}, func_80800A0C_chbeanstalkseed, 0, 0};

void func_80800000_chbeanstalkseed(Actor* arg0)
{
    if (flag_getValue(arg0->unk74_7 + 0x33D)) {
        func_800FFA88(arg0->unk0);
    }
}

void func_8080003C_chbeanstalkseed(Actor* arg0)
{
    BeanstalkSeedF32x5 frames1 = D_80800BE0_chbeanstalkseed;
    BeanstalkSeedF32x3 frames2 = D_80800BF4_chbeanstalkseed;

    if (func_80101E4C(arg0, frames1.unk0)) {
        func_800C4140(((u16)(rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) + 0xDABF0, arg0->position, 0x3E800FA);
    } else if (func_80101E4C(arg0, frames2.unk0)) {
        func_800C4140(((u16)(rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) + 0xDACD5, arg0->position, 0x3E800FA);
    }
}

s32 func_8080026C_chbeanstalkseed(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_3E_ACTOR_TOUCHED) {
        flag_setValueTrue(arg0->unk74_7 + 0x33D);
        func_800FC6B0(0);
        inventory_incrementValue(0x50);
        if (!flag_getValue(FLAG2_6BE_UNK) && character_getTransform(character_getActiveIndex()) == TRANSFORM_1_BK) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1430, 6, arg0->position, 0xC);
            flag_setValueTrue(FLAG2_6BE_UNK);
        }
        func_800FFA88(arg0->unk0);
        return TRUE;
    }
    return FALSE;
}

ActorData* chbeanstalkseed_entrypoint_0()
{
    return &D_80800C00_chbeanstalkseed;
}
s32 func_80800328_chbeanstalkseed(Actor* arg0)
{
    if (!func_8010C500(arg0)) {
        return FALSE;
    }
    if (!inventory_getValue(0x50)) {
        return FALSE;
    }
    if (!character_includedInTransformMask(character_getActiveIndex(), ALLOW_BANJO | ALLOW_BK)) {
        return FALSE;
    }
    if (func_800F6720(character_getActiveIndex())) {
        return FALSE;
    }
    if (func_800F66F0(character_getActiveIndex())) {
        return FALSE;
    }
    return TRUE;
}

// Kind 2 (planting spot) update, by state.
void func_808003D8_chbeanstalkseed(Actor *param_0)
{
    s32 unk_0;
    f32 growth;
    s32 i;
    s32 item;
    s32 found;
    f32 push;
    f32 hit_pos[3];

    switch (((SeedState *) param_0)->st) {
        case 1:
            if (func_80800328_chbeanstalkseed(param_0)) {
                item = func_801000D8(param_0, 1, 0x14);
                _subaddieitem_entrypoint_0(item, 0x481, 0x3E8, 0);
                _subaddieitem_entrypoint_2(item);
                func_80101FDC(param_0, 2);
            }
            break;
        case 2:
            found = actor_getAdditionalMem(param_0, 1);
            if (_subaddieitem_entrypoint_3(param_0, param_0->position, found)) {
                found = _subaddiefind_entrypoint_2(0x481, 0);
                if (found != 0) {
                    param_0->rotation[1] = *(f32 *) (found + 0x48);
                    func_800FFA88(*(s32 *) found);
                }
                func_80800804_chbeanstalkseed(param_0, 3);
                func_80100074(param_0, 1, 0);
            }
            break;
        case 3:
            func_8010C964(param_0);
            break;
        case 4:
            if (timer_reachedValueInc(&param_0->unk58, 6.0f)) {
                func_80800804_chbeanstalkseed(param_0, 5);
                break;
            }
            growth = 0.00001f;
            for (i = 0; i < 8; i++) {
                if (param_0->unk58 < 0.75f * i) {
                    continue;
                }
                if (0.75f * (i + 1) < param_0[0].unk58) {
                    growth += 0.125f;
                } else {
                    growth += func_80013970(ml_map_f(ml_remainder_f(param_0->unk58, 0.75f),
                                                           0.0f, 0.75f, 0.0f, 90.0f)) *
                               0.125f;
                }
            }
            AF(param_0, 3) = param_0->unk54;
            param_0->unk54 = growth;
            param_0->scale = ml_map_f(param_0->unk58, 0.0f, 6.0f, 0.0f, 1.0f) * growth;
            if (ml_remainder_f(AF(param_0, 3), 0.125f) > ml_remainder_f(param_0->unk54, 0.125f)) {
                if (param_0->unk58 < 5.8f) {
                    func_800C3F48(
                        ((u16) (u32) (ml_map_f(param_0->unk58, 0.0f, 6.0f, 0.5f, 1.0f) *
                                      1023.0f)
                         << 21) +
                        0x1B5C1D);
                }
            }
            break;
        case 5:
            func_8010D254(hit_pos);
            if (func_800F0064(hit_pos, param_0->scale * 150.0f, param_0->position)) {
                if (param_0->position[1] < hit_pos[1] && hit_pos[1] <= AF(param_0, 5)) {
                    _subaddieDll_entrypoint_4(param_0, 1);
                    push = ml_map_f(hit_pos[1], param_0->position[1], AF(param_0, 5),
                                            100.0f, 75.0f) *
                              param_0->scale;
                    i = character_getActiveIndex();
                    func_800F7F50(i, param_0->position, &param_0->actorData[4], push, 1,
                                  1);
                    break;
                }
            }
            _subaddieDll_entrypoint_4(param_0, 0);
    }
}

void func_80800804_chbeanstalkseed(Actor* arg0, s32 arg1)
{
    switch (arg1) {
        case 1:
            arg0->unk64_16 = FALSE;
            break;

        case 3:
            arg0->unk64_16 = TRUE;
            func_80103140(arg0, 0x8CF, arg0->unk0->unk16);
            flag_setValueTrue(arg0->unk74_7 + 0x323);
            break;

        case 4:
            _subaddieDll_entrypoint_4(arg0, 1);
            func_80103140(arg0, 0x8DD, arg0->unk0->unk16);
            arg0->unk58 = 0.0f;
            arg0->scale = 0.01f;
            _capod_entrypoint_13(arg0->unk0, NULL, arg0->unk74_7 * 2 - 0x58, 0x6810);
            arg0->unk54 = 1.0f;
            func_800C3F48(0x3FFB5C1D);
            break;

        case 5:
            flag_setValueTrue(arg0->unk74_7 + 0x325);
            _subaddieDll_entrypoint_4(arg0, 0);
            arg0->scale = 1.0f;
            func_8010A63C(arg0);
            break;
    }
    func_80102424(arg0, arg1);
}

void func_80800950_chbeanstalkseed(Actor* arg0, GraphicsBuffers* arg1)
{
    Vec3f rotation;

    switch (arg0->unk70_10) {
        case 1:
        case 2:
            break;

        case 4:
            func_80101870(arg0, arg1);
            if (arg0->unk7C_12) {
                rotation = D_80800C48_chbeanstalkseed;
                func_800DF830(1);
                func_800DE498(arg1, arg0->position, rotation.f, 1.0f, NULL, (s32)asset_load(0x8CF));
            }
            break;

        default:
            func_80101870(arg0, arg1);
            break;
    }
}

s32 func_80800A0C_chbeanstalkseed(Actor* arg0, s32 msg, s32 arg2)
{
    s32 id;

    switch (msg) {
        case 0xB:
            _capod_entrypoint_14();
            event_sendToActorsOfType(0x40E, 0x4C, 0);
            return 4;

        case 0x4B:
            if (arg0->unk70_10 == 3) {
                func_80800804_chbeanstalkseed(arg0, 4);
                return TRUE;
            }
            return FALSE;

        case EVENT_95_ACTOR_SPAWNED:
            ml_vec3f_copy(BEANSTALKSEED_DATA(arg0)->unk10, arg0->position);
            BEANSTALKSEED_DATA(arg0)->unk10[1] += 2412.0f * arg0->scale * 0.8f;
            id = arg0->unk74_7;
            if (id >= 0x33 || id < 0x35) {
                if (flag_getValue(id + 0x325)) {
                    func_80800804_chbeanstalkseed(arg0, 5);
                    return TRUE;
                }
                if (flag_getValue(arg0->unk74_7 + 0x323)) {
                    func_80800804_chbeanstalkseed(arg0, 3);
                    return TRUE;
                }
                func_80800804_chbeanstalkseed(arg0, 1);
            }
            return TRUE;
    }
    return FALSE;
}

ActorData* chbeanstalkseed_entrypoint_1()
{
    return &D_80800C54_chbeanstalkseed;
}
