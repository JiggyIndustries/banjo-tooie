#include "ch/onearmbandit.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 spin;
} OneArmBanditData;

#define ONEARMBANDIT_DATA(a) ((OneArmBanditData*)(a)->actorData)

void func_80800040_chonearmbandit(Actor* arg0);
void func_80800680_chonearmbandit(Actor* arg0, s32 state);
void func_808006F8_chonearmbandit(Actor* arg0, s32 arg1);
void func_80800740_chonearmbandit(Actor* arg0, f32 arg1);
s32 func_808008E0_chonearmbandit(Actor* arg0, f32 arg1);
void func_80800A14_chonearmbandit(Actor* arg0, f32 arg1);
void func_80800AB8_chonearmbandit(Actor* arg0);
void func_80800D00_chonearmbandit(Actor* arg0);
s32 func_80800E78_chonearmbandit(Actor* arg0);
void func_808010AC_chonearmbandit(Actor* arg0, s32 arg1);
void func_80801114_chonearmbandit(Actor* arg0);
s32 func_80801154_chonearmbandit(Actor* arg0);

void func_8080007C_chonearmbandit(Actor* arg0);
void func_8080063C_chonearmbandit(Actor* arg0, GraphicsBuffers* arg1);
void func_80800018_chonearmbandit(Actor* arg0);
s32 func_80800520_chonearmbandit(Actor* arg0, s32 msg, s32 arg2);
void func_80800EBC_chonearmbandit(Actor* arg0);
void func_80801040_chonearmbandit(Actor* arg0, GraphicsBuffers* arg1);
void func_80800F80_chonearmbandit(Actor* arg0);
s32 func_80801008_chonearmbandit(Actor* arg0, s32 msg, s32 arg2);

u32 D_808011F0_chonearmbandit[3] = {0x130417, 0x163A98, 0};
s32 D_808011FC_chonearmbandit[6] = {0, 0, 0x3F000000, 0x3F800000, 0x3F800000, 0};
u32 D_80801214_chonearmbandit[5] = {0x10000, 0x80000, 0x80000, 0x90000, 0xA0000};
u32 D_80801228_chonearmbandit[22] = {
    0x0,        0x0,       0x3F4CCCCD, 0x1800044, 0x3F4CCCCD, 0x1800001, 0x3F19999A, 0x1820001,
    0x3F4CCCCD, 0x1800001, 0x3F666666, 0x1810002, 0x3F4CCCCD, 0x1800001, 0x3FA00000, 0x17F0002,
    0x3F4CCCCD, 0x1800044, 0x3FA00000, 0x2,       0x3F4CCCCD, 0x1800044};
s32 D_80801280_chonearmbandit[15] = {3, 0x40800000, 0xFD0000, 42, 0x40400000, 0xFD0000, 18, 0x40000000, 0xFF0000, 67,
    0x3FC00000, 0x2420000, 66, 0x3FE00000, 0x2430000};
int D_808012BC_chonearmbandit[18] = {0x1960144,
                                     0x6C90001,
                                     (u32) &D_80801228_chonearmbandit,
                                     (u32) func_8080007C_chonearmbandit,
                                     (u32) func_80105834,
                                     (u32) func_8080063C_chonearmbandit,
                                     0x9C40000,
                                     0x40000000,
                                     0x0,
                                     0x43050261,
                                     0x0,
                                     (u32) func_80108ED0,
                                     0xC,
                                     (u32) func_80800018_chonearmbandit,
                                     (u32) func_80107C2C,
                                     -0x7FCDAFE3,
                                     (u32) func_80800520_chonearmbandit,
                                     (u32) &D_80801214_chonearmbandit};
ActorData D_80801304_chonearmbandit = {750, 859, 0x6CA, 1, NULL, func_80800EBC_chonearmbandit, func_80105834, func_80801040_chonearmbandit,
    0, 0, 1.0f, 0, 0, {{0, 0}}, NULL, func_80108ED0, 0, 0, func_80800F80_chonearmbandit,
    func_80107C2C, {{-32768, 1040}}, func_80801008_chonearmbandit, 0, 0};
u32 D_8080134C_chonearmbandit[2] = {0x13052D, 0x180000};
s32 D_80801354_chonearmbandit[4] = {0x13052F, 0xD010C, 0x1260018, 0};
s32 D_80801364_chonearmbandit[14] = {0x1D09DD, 0x20C0C0, 0xC0800016, 0x80022, 0x9900CC, 0x1000133, 0x150033, 0x99002B,
    0xB300E6, 0xB000A, 0x140005, 0x2002D, 0x12C0190, 0};
s32 D_8080139C_chonearmbandit[2] = {0x130413, 0};
s32 D_808013A4_chonearmbandit[1] = {0x1D075C};
static u32 D_808013A4_chonearmbandit_rest[13] = {
    0x150033,   0x990027, 0x6400C8,  0x6400C8, 0x2B00CC, 0x1000016, 0x1400001B,
    0xFE70FED4, 0x2D012C, 0x190001E, 0x50005,  0xD000A,  0x0};
s32 D_808013DC_chonearmbandit[1] = {0x13052C};
static u32 D_808013DC_chonearmbandit_rest[2] = {0xD00F3, 0x10C0000};
s32 D_808013E8_chonearmbandit[14] = {0x1D09E6, 0x150033, 0x990027, 0x6400C8, 0x6400C8, 0x2B004C, 0x660016, 0x10000024,
    0x4C0066, 0xC000A, 0, 0, 0, 0};

ActorData* chonearmbandit_entrypoint_0()
{
    return &D_808012BC_chonearmbandit;
}
ActorData* chonearmbandit_entrypoint_1()
{
    return &D_80801304_chonearmbandit;
}
void func_80800018_chonearmbandit(Actor* arg0)
{
    ONEARMBANDIT_DATA(arg0)->speed = 400.0f;
    func_80800040_chonearmbandit(arg0);
}

void func_80800040_chonearmbandit(Actor* arg0)
{
    _subaddierouteDll_entrypoint_3(arg0, actor_getAdditionalMem(arg0, 1), arg0->position);
    _subaddierouteDll_entrypoint_1(arg0);
}

void func_8080007C_chonearmbandit(Actor* arg0)
{
    s32 pad;

    if (arg0->unk78_2) {
        return;
    }
    switch (arg0->unk70_10) {
        case 1:
            if (arg0->unk64_29) {
                func_80800680_chonearmbandit(arg0, 2);
            } else if (func_8010C9B0(arg0->position, 1500)) {
                func_80800680_chonearmbandit(arg0, 4);
            }
            break;

        case 2:
            if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808011F0_chonearmbandit, 0.75f)) {
                _subaddiejoy_entrypoint_10(arg0, 0.8f, 0.2f);
            }
            func_808008E0_chonearmbandit(arg0, 0.0f);
            if (_subaddiejoy_entrypoint_6(arg0, 1)) {
                func_80800680_chonearmbandit(arg0, 3);
            } else if (_subaddiejoy_entrypoint_6(arg0, 0)) {
                func_80800680_chonearmbandit(arg0, 5);
            }
            if (!arg0->unk64_29) {
                func_80800680_chonearmbandit(arg0, 3);
            }
            break;

        case 3:
            if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808011F0_chonearmbandit, 0.75f)) {
                _subaddiejoy_entrypoint_10(arg0, 0.8f, 0.2f);
            }
            func_80800A14_chonearmbandit(arg0, 0.7f);
            func_808008E0_chonearmbandit(arg0, 0.0f);
            if (func_80101E14(arg0, 0.999f)) {
                if (arg0->unk64_29) {
                    if (!_subaddiejoy_entrypoint_6(arg0, 1)) {
                        func_80800680_chonearmbandit(arg0, 2);
                    }
                } else if (!func_8010C9B0(arg0->position, 800)) {
                    func_80800680_chonearmbandit(arg0, 4);
                }
            }
            break;

        case 4:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808011F0_chonearmbandit, 0.75f);
            if (func_80101E14(arg0, 0.999f)) {
                if (arg0->unk64_29) {
                    func_80800680_chonearmbandit(arg0, 2);
                } else if (!func_8010C9B0(arg0->position, 1500)) {
                    func_80800680_chonearmbandit(arg0, 1);
                } else if (func_8010C9B0(arg0->position, 800)) {
                    func_80800680_chonearmbandit(arg0, (func_8010D278() == 0x10) ? 6 : 2);
                }
            } else {
                func_80800740_chonearmbandit(arg0, 0.0f);
                if (func_8010C9B0(arg0->position, 1500)) {
                    if (func_80102CF4(arg0, 8.0f)) {
                        func_80800680_chonearmbandit(arg0, 5);
                    }
                } else {
                    func_80800680_chonearmbandit(arg0, 1);
                }
            }
            break;

        case 5:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_8080134C_chonearmbandit, 0.1f);
            if (func_80101E14(arg0, 0.25f)) {
                func_80108B04(arg0, 0);
            }
            if (func_80101DDC(arg0)) {
                arg0->unk58 -= time_getDelta();
                if (arg0->unk58 < 0.0f) {
                    if (arg0->unk64_29) {
                        func_80800680_chonearmbandit(arg0, 2);
                    } else {
                        func_80800680_chonearmbandit(arg0, func_8010C9B0(arg0->position, 800) ? ((func_8010D278() == 0x10) ? 6 : 2) : 4);
                    }
                }
            }
            break;

        case 7:
            if (func_80101DDC(arg0)) {
                func_80800680_chonearmbandit(arg0, 1);
            }
            break;

        case 6:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808011F0_chonearmbandit, 0.75f);
            if (func_80101E14(arg0, 0.999f)) {
                if (arg0->unk64_29) {
                    func_80800680_chonearmbandit(arg0, 2);
                } else if (!func_8010C9B0(arg0->position, 800)) {
                    func_80800680_chonearmbandit(arg0, 4);
                }
            }
            func_808008E0_chonearmbandit(arg0, 180.0f);
            break;
    }
}

s32 func_80800520_chonearmbandit(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x3F:
            func_808006F8_chonearmbandit(arg0, arg2);
            break;

        case 0x40:
            _chexploder_entrypoint_4(arg0, &(*(Unk80132ED0**)&arg2)->unk0->unk4, 4);
            break;

        case 0x3D:
            if (!func_801072A8(arg0)) {
                func_80800AB8_chonearmbandit(arg0);
            }
            break;

        case 0x90:
            func_80800D00_chonearmbandit(arg0);
            break;

        case 2:
            if ((s32)arg0->unk70_10 > 0 && !_subaddieDll_entrypoint_3(arg0)) {
                func_80107070(arg0, 1);
            }
            break;

        case EVENT_95_ACTOR_SPAWNED:
            _subaddierouteDll_entrypoint_1(arg0);
            break;

        case 0x38:
            func_80101074(D_80801280_chonearmbandit);
            return 5;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080063C_chonearmbandit(Actor* arg0, GraphicsBuffers* arg1)
{
    func_800DF744(3, 1);
    func_800DF744(4, 0);
    func_80101870(arg0, arg1);
}

void func_80800680_chonearmbandit(Actor* arg0, s32 state)
{
    func_80102424(arg0, state);
    if (state == 5) {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801354_chonearmbandit);
        if (arg0->unk64_29) {
            arg0->unk58 = 0.36f;
        } else {
            arg0->unk58 = 1.2f;
        }
    }
}

void func_808006F8_chonearmbandit(Actor* arg0, s32 arg1)
{
    if (!arg0->unk78_2 && arg0->unk70_10 != 7) {
        func_80800680_chonearmbandit(arg0, 7);
    }
}

void func_80800740_chonearmbandit(Actor* arg0, f32 arg1)
{
    f32 target[3];
    s32 state;
    f32 turn;
    f32 dt;

    if (arg0->unk64_29) {
        _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
        func_80102BF8(arg0, 0.2f, 6.0f, 220.0f);
        return;
    }
    dt = time_getDelta();
    func_8010D09C(character_getActiveIndex(), target, 0.8f);
    state = arg0->unk70_10;
    if (state == 2 || state == 3 || state == 6) {
        if (_subaddierouteDll_entrypoint_4(arg0)) {
            arg0->unk54 = ml_normalizeAngle_f(func_80102D78(arg0, target) + arg1);
            _subaddierouteDll_entrypoint_7(arg0, actor_getAdditionalMem(arg0, 1), arg0->rotation[1], arg0->unk54, 200.0f, 0x4000);
        }
    } else {
        arg0->unk54 = ml_normalizeAngle_f(func_80102D78(arg0, target) + arg1);
    }
    turn = func_800F1DCC(func_800F1FF0(arg0->rotation[1], arg0->unk54, 0.15f, dt * 4.0f, dt * 120.0f), arg0->rotation[1]);
    turn *= func_800F3780(func_80101F24(arg0), D_808011FC_chonearmbandit, 3);
    arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1] + turn);
}

s32 func_808008E0_chonearmbandit(Actor* arg0, f32 arg1)
{
    f32 speed;
    s32 pad;
    f32 factor;
    s32 moved;

    speed = ONEARMBANDIT_DATA(arg0)->speed;
    if (arg0->unk64_29) {
        factor = _subaddiejoy_entrypoint_9(arg0, NULL, 0);
        ONEARMBANDIT_DATA(arg0)->speed = func_800F3780(func_80101F24(arg0), D_808011FC_chonearmbandit, 3) * (arg0->scale * (factor * 400.0f));
    } else {
        ONEARMBANDIT_DATA(arg0)->speed = func_800F3780(func_80101F24(arg0), D_808011FC_chonearmbandit, 3) * (arg0->scale * 400.0f);
    }
    func_80800740_chonearmbandit(arg0, arg1);
    if (arg0->unk64_29) {
        func_8010B990(arg0, 0x205025);
    } else {
        func_8010B990(arg0, 0x5425);
    }
    moved = FALSE;
    if (ONEARMBANDIT_DATA(arg0)->speed > 0.0f) {
        moved = TRUE;
    }
    ONEARMBANDIT_DATA(arg0)->speed = speed;
    return moved;
}

void func_80800A14_chonearmbandit(Actor* arg0, f32 arg1)
{
    f32 pos[3];

    if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808011F0_chonearmbandit, arg1)) {
        if (_subaddieskeleton_entrypoint_2(arg0->unk0, 5, pos)) {
            if (arg0->position[1] < pos[1]) {
                pos[1] = arg0->position[1];
            }
            func_800BBCB8(pos, pos, 0.7f, 6, D_80801364_chonearmbandit);
        }
        _subaddiejoy_entrypoint_10(arg0, 1.4f, 0.3f);
    }
}

void func_80800AB8_chonearmbandit(Actor* arg0)
{
    f32 target[3];
    f32 pos[3];
    f32 diff;
    f32 angle;
    Actor* child;

    if (!_subaddieskeleton_entrypoint_2(arg0->unk0, 4, pos)) {
        ml_vec3f_copy(pos, arg0->position);
        pos[1] += arg0->scale * 60.0f;
    }
    child = func_80108528(0x35B, pos, (s32)arg0->rotation[1], &arg0);
    func_80102FDC(child, arg0->scale);
    func_8010D09C(character_getActiveIndex(), target, 0.8f);
    target[1] += 60.0f;
    if (arg0->unk64_29) {
        angle = ml_normalizeAngle_f(func_800F1DF4(child->position, target));
        if (func_800F20BC(angle, arg0->rotation[1], 8.0f)) {
            child->rotation[1] = angle;
        } else {
            child->rotation[1] = arg0->rotation[1];
        }
    } else {
        child->rotation[1] = ml_normalizeAngle_f(func_800F1DF4(child->position, target));
        diff = func_800F1DCC(child->rotation[1], arg0->rotation[1]);
        if (diff < -60.0f) {
            child->rotation[1] = arg0->rotation[1] - 60.0f;
        } else if (diff > 60.0f) {
            child->rotation[1] = arg0->rotation[1] + 60.0f;
        }
    }
    child->rotation[0] = ml_normalizeAngle_f(func_800F1828(child->position, target));
    if (child->rotation[0] > 180.0f) {
        if (child->rotation[0] < 350.0f) {
            child->rotation[0] = 350.0f;
        }
    } else if (child->rotation[0] > 10.0f) {
        child->rotation[0] = 10.0f;
    }
    func_80108944(child, arg0);
}

void func_80800D00_chonearmbandit(Actor* arg0)
{
    s32 color[3];
    Actor* other;
    s32 id;
    s32 pos[3];
    f32 rot;
    s32 type;

    other = func_80106790(func_80101080());
    _chexploder_entrypoint_9(other, 3, 0);
    _chexploder_entrypoint_9(other, 4, 1);
    _chexploder_entrypoint_6(other, 1000.0f, 1200.0f);
    _subaddiefade_entrypoint_9(arg0, color);
    _subaddiefade_entrypoint_11(other, color);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_8080139C_chonearmbandit);
    _subaddiejoy_entrypoint_10(arg0, 1.4f, 0.3f);
    arg0->unk64_24 = FALSE;
    id = func_80800E78_chonearmbandit(arg0);
    if (id) {
        collectable_spawnItem(id, TYPE_8_TICKET, arg0->position, 1, NULL);
    } else if (func_8010A430(arg0)) {
        rot = rand_fBounded(0.0f, 359.0f);
        if (rand_percentChance(0.5f)) {
            type = 0x18;
        } else {
            type = 0x19;
        }
        func_80103DFC(arg0, (f32*)pos);
        _chbaddiesetup_entrypoint_5((s32)_chbaddiesetup_entrypoint_10, type, pos[0], pos[1], pos[2], *(s32*)&rot);
    }
    if (!func_80107070(arg0, 3)) {
        actor_mark_delete(arg0);
    }
}

s32 func_80800E78_chonearmbandit(Actor* arg0)
{
    s32 id;

    id = arg0->unk74_7 - 0x31;
    if (collectable_isSpawned(id, TYPE_8_TICKET)) {
        return 0;
    }
    return id;
}

void func_80800EBC_chonearmbandit(Actor* arg0)
{
    f32 dt;

    dt = time_getDelta();
    if (timer_reachedZero_dupe(&arg0->unk58) && !arg0->unk7C_12 && !arg0->unk64_20) {
        actor_disableCollision(arg0);
        _subaddiefade_entrypoint_3(arg0);
        arg0->unk64_20 = TRUE;
    }
    arg0->unk54 += dt * ONEARMBANDIT_DATA(arg0)->spin;
    if (func_8001210C(1)) {
        func_80801114_chonearmbandit(arg0);
    }
    if (arg0->unk70_10 == 1) {
        func_80801154_chonearmbandit(arg0);
    }
}

void func_80800F80_chonearmbandit(Actor* arg0)
{
    f32 sign;

    if (rand_percentChance(0.5f)) {
        sign = -1.0f;
    } else {
        sign = 1.0f;
    }
    ONEARMBANDIT_DATA(arg0)->spin = rand_fBounded(600.0f, 800.0f) * sign;
    arg0->unk58 = 4.0f;
    ONEARMBANDIT_DATA(arg0)->speed = 1000.0f;
}

s32 func_80801008_chonearmbandit(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == 0x40) {
        func_808010AC_chonearmbandit(arg0, *(s32*)&arg2);
        return TRUE;
    }
    return FALSE;
}

void func_80801040_chonearmbandit(Actor* arg0, GraphicsBuffers* arg1)
{
    f32 rot[3];

    ml_vec3f_assign_value(rot, arg0->unk50, arg0->unk54, 0.0f);
    func_800DF47C(func_801015D0, arg0);
    func_800DE448(arg0->position, rot, arg0->scale, NULL, func_8010347C(arg0->unk0));
}

void func_808010AC_chonearmbandit(Actor* arg0, s32 arg1)
{
    func_800BBCB8(arg0->position, arg0->position, arg0->scale, 6, D_808013A4_chonearmbandit);
    func_800C4AF0(arg0->position, D_808013DC_chonearmbandit);
    actor_disableCollision(arg0);
    actor_mark_delete(arg0);
}

void func_80801114_chonearmbandit(Actor* arg0)
{
    func_800BBCB8(arg0->position, NULL, arg0->scale, 1, D_808013E8_chonearmbandit);
}

s32 func_80801154_chonearmbandit(Actor* arg0)
{
    s32 flags;

    flags = 6;
    if (!arg0->unk64_20) {
        flags = 0x100006;
    }
    if (func_8010B990(arg0, flags) & 0x30) {
        func_801096C8(arg0, NULL);
        func_808010AC_chonearmbandit(arg0, 0);
        return TRUE;
    }
    return FALSE;
}
