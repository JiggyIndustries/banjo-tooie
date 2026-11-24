#include "ch/cactusofstrength.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
} CactusOfStrengthData;

#define CACTUS_DATA(a) ((CactusOfStrengthData*)(a)->actorData)

void func_80800110_chcactusofstrength(Actor* arg0, s32 arg1);
void func_808004F8_chcactusofstrength(Actor* arg0, s32 arg1);
void func_808006BC_chcactusofstrength(Actor* arg0);
void func_80800718_chcactusofstrength(Actor* arg0);
void func_80800780_chcactusofstrength(Actor* arg0);
void func_80800824_chcactusofstrength(Actor* arg0, f32 arg1);
void func_8080094C_chcactusofstrength(Actor* arg0);
void func_80800C18_chcactusofstrength(Actor* arg0);

void func_80800024_chcactusofstrength(Actor* arg0);
void func_80800108_chcactusofstrength(s32 arg0);
s32 func_808001C4_chcactusofstrength(Actor* arg0, s32 msg, s32 arg2);
void func_80800200_chcactusofstrength(Actor* arg0);
void func_808003EC_chcactusofstrength(Actor* arg0);
s32 func_80800440_chcactusofstrength(Actor* arg0, s32 msg, s32 arg2);
void func_80800A44_chcactusofstrength(Actor* arg0);
void func_80800B24_chcactusofstrength(Actor* arg0);
s32 func_80800B90_chcactusofstrength(Actor* arg0, s32 msg, s32 arg2);

u32 D_80800CE0_chcactusofstrength[8] = {0x0,        0x0,      0x3EB33333, 0xD40044,
                                        0x3E99999A, 0xD40002, 0x3E800000, 0xD50002};
ActorData D_80800D00_chcactusofstrength = {395, 313, 0x754, 1, D_80800CE0_chcactusofstrength, func_80800024_chcactusofstrength,
    func_80105834, func_80101870, 0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, func_80108ED0,
    0, 0, func_80800108_chcactusofstrength, func_80107C2C, {{-32768, 11264}}, func_808001C4_chcactusofstrength,
    0, 0};
ActorData D_80800D48_chcactusofstrength = {397, 315, 0x78E, 1, NULL, func_80800200_chcactusofstrength, func_80105834, func_80101870,
    0x1F4, 0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_808003EC_chcactusofstrength,
    func_80107C2C, {{-32768, 1026}}, func_80800440_chcactusofstrength, 0, 0};
ActorData D_80800D90_chcactusofstrength = {396, 314, 0x77C, 1, NULL, func_80800A44_chcactusofstrength, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_80800B24_chcactusofstrength,
    func_80107C2C, {{-32768, 11266}}, func_80800B90_chcactusofstrength, 0, 0};
s32 D_80800DD8_chcactusofstrength[12] = {0x1D09E6, 0x2B0059, 0x730022, 0x4C0066, 0x190026, 0x150000, 0x800027, 0xFF9CFF9C,
    0x640064, 0x2D00E1, 0x12C011A, 0};
s16 D_80800E08_chcactusofstrength[8] = {19, 1197, 1, 200, 2500, 3, 0, 0};
s32 D_80800E18_chcactusofstrength[3] = {0x13051A, 0x166D60, 0};
s32 D_80800E24_chcactusofstrength[16] = {0x411001D, 0x9DD002B, 0x6000800, 0x220180, 0x2000480, 0x6000015, 38, 0x190000, 0x7002D,
    0x9600FA, 0x208E75, 0x16C0000A, 0xFF9C0019, 0xFF9C0064, 0x4B0064, 0};
s32 D_80800E64_chcactusofstrength[3] = {0x130413, 0xA00E6, 0};

ActorData* chcactusofstrength_entrypoint_0()
{
    return &D_80800D00_chcactusofstrength;
}
ActorData* chcactusofstrength_entrypoint_1()
{
    return &D_80800D48_chcactusofstrength;
}
ActorData* chcactusofstrength_entrypoint_2()
{
    return &D_80800D90_chcactusofstrength;
}
void func_80800024_chcactusofstrength(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 2:
            if (func_80101DDC(arg0)) {
                if (arg0->unk6C_0) {
                    arg0->unk6C_0--;
                } else {
                    func_80102424(arg0, 3);
                    arg0->unk6C_0 = func_800D9058(0.5f);
                }
            }
            break;
        case 3:
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 1);
                _gcaudiolist_entrypoint_0(0);
                func_80103110(arg0, 0);
            }
            break;
    }
}

void func_80800108_chcactusofstrength(s32 arg0) 
{
}
void func_80800110_chcactusofstrength(Actor* arg0, s32 arg1)
{
    s32 type;

    if (arg0->unk70_10 == 1) {
        switch (func_8008FCC8((s32)arg0->unk0)) {
            case 1:
                type = 1;
                break;
            case 0xB:
                type = 2;
                break;
            default:
                type = 4;
                break;
        }
        if (type != -1) {
            func_80102424(arg0, 2);
            _gcaudiolist_entrypoint_0(0);
            func_80103110(arg0, 1);
            arg0->unk6C_0 = 8;
            event_sendToActorsOfType(0x13B, 0xA, type);
        }
    }
}

s32 func_808001C4_chcactusofstrength(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x40:
            func_80800110_chcactusofstrength(arg0, *(s32*)&arg2);
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800200_chcactusofstrength(Actor* arg0)
{
    f32 sp34[3];

    ml_vec3f_copy(sp34, arg0->position);
    ml_translateAngleDist(sp34, 135.0f, -55.0f);
    _sudeflect_entrypoint_0(sp34, 60.0f, 75.0f, 2);
    func_8080094C_chcactusofstrength(arg0);
    switch (arg0->unk70_10) {
        case 1:
            func_808006BC_chcactusofstrength(arg0);
            break;
        case 2:
            func_80800824_chcactusofstrength(arg0, 20.0f);
            if (0.0f < arg0->unk58) {
                if (timer_reachedZero(&arg0->unk58)) {
                }
            } else {
                arg0->position[1] += CACTUS_DATA(arg0)->unkC;
                if (CACTUS_DATA(arg0)->unk14 <= arg0->position[1]) {
                    arg0->position[1] = CACTUS_DATA(arg0)->unk14;
                    func_80800718_chcactusofstrength(arg0);
                    arg0->unk64_16 = FALSE;
                    func_80101FDC(arg0, 4);
                } else {
                    CACTUS_DATA(arg0)->unkC -= 5.0f;
                    if (CACTUS_DATA(arg0)->unkC <= 0.0f) {
                        func_80101FDC(arg0, 1);
                    }
                }
            }
            break;
        case 3:
            func_80800824_chcactusofstrength(arg0, -20.0f);
            arg0->position[1] += CACTUS_DATA(arg0)->unkC;
            CACTUS_DATA(arg0)->unkC -= (0 < CACTUS_DATA(arg0)->unkC) ? 10.0f : 5.0f;
            if (CACTUS_DATA(arg0)->unkC < -50.0f) {
                CACTUS_DATA(arg0)->unkC = -50.0f;
            }
            if (arg0->position[1] <= CACTUS_DATA(arg0)->unk10) {
                arg0->position[1] = CACTUS_DATA(arg0)->unk10;
                func_80800780_chcactusofstrength(arg0);
            }
            break;
    }
}

void func_808003EC_chcactusofstrength(Actor* arg0)
{
    *(s32*)&arg0->unk50 = 0;
    CACTUS_DATA(arg0)->unk10 = arg0->position[1];
    CACTUS_DATA(arg0)->unk14 = 1200.0f;
    if (collectable_isSpawned(WW_CACTUS_OF_STRENGTH, TYPE_1_JIGGY)) {
        actor_mark_delete(arg0);
    }
}

s32 func_80800440_chcactusofstrength(Actor* arg0, s32 msg, s32 arg2)
{
    Actor* found;

    switch (msg) {
        case 0xA:
            func_808004F8_chcactusofstrength(arg0, arg2);
            break;
        case 0xB:
            if (arg2 == 2) {
                actor_mark_delete(arg0);
            }
            func_800F7F98(character_getActiveIndex(), 0);
            return 3;
        case EVENT_95_ACTOR_SPAWNED:
            found = _subaddiefind_entrypoint_0(arg0->position, 0x13A, -1, 0);
            if (found != NULL) {
                arg0->unk3C = found->unk0;
            }
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

void func_808004F8_chcactusofstrength(Actor* arg0, s32 arg1)
{
    f32 height;
    f32 range;
    s32 flags;

    height = 0.0f;
    flags = *(s32*)&arg0->unk50;
    range = CACTUS_DATA(arg0)->unk14 - CACTUS_DATA(arg0)->unk10;
    if (flags != 0 && !func_800CEAA8(0)) {
        return;
    }
    if (*(s32*)&arg0->unk50 & arg1) {
        return;
    }
    switch (arg1) {
        case 1:
            *(s32*)&arg0->unk50 |= 1;
            height = range * 0.25f;
            break;
        case 2:
            *(s32*)&arg0->unk50 |= 2;
            height = range * 0.25f;
            break;
        case 4:
            *(s32*)&arg0->unk50 |= 4;
            height = range * 0.50001f;
            break;
    }
    if (flags == 0) {
        func_800CE8D8(0, 20.0f, 0x14);
        func_800CE88C(0, 1);
        _subaddieDll_entrypoint_4(arg0, 1);
    }
    func_80101FDC(arg0, 2);
    CACTUS_DATA(arg0)->unkC = sqrtf(10.0f * height);
    if ((*(s32*)&arg0->unk50 & 7) != 7) {
        func_800FC618(0xE, -1);
        arg0->unk58 = 0.2f;
        _capod_entrypoint_13(arg0->unk0, NULL, 0xAA, 0x800);
        func_800F7F98(character_getActiveIndex(), 1);
    } else {
        func_800FC618(0x10, -1);
        _capod_entrypoint_13(arg0->unk0, NULL, 2, 0x800);
        func_800F7F98(character_getActiveIndex(), 1);
    }
}

void func_808006BC_chcactusofstrength(Actor* arg0)
{
    if (*(s32*)&arg0->unk50 != 0 && func_800CEAD0(0)) {
        if (func_800CEAA8(0)) {
            func_800CE88C(0, 0);
        }
        func_80101FDC(arg0, 3);
    }
}

void func_80800718_chcactusofstrength(Actor* arg0)
{
    Actor* child;

    child = func_80106790(arg0->unk3C);
    func_80101FDC(child, 2);
    func_80103110(child, 1);
    child->unk58 = 2.5f;
    _mlwave_entrypoint_0((MlWave*)func_80100074(child, 1, sizeof(MlWave)), 100.0f, 80.0f);
}

void func_80800780_chcactusofstrength(Actor* arg0)
{
    func_800B4470(arg0->position, NULL, NULL, 1, 0.5f, 0.0f, 0x7D, 0xFA, 0);
    func_800C4104(0x417, 1.0f, 0x7D00, arg0->position, 1250.0f, 2500.0f);
    func_80101FDC(arg0, 1);
    *(s32*)&arg0->unk50 = 0;
    _subaddieDll_entrypoint_4(arg0, 1);
}

void func_80800824_chcactusofstrength(Actor* arg0, f32 arg1)
{
    s32 i;
    f32 vec[3];
    f32 pos[3];
    f32 target[3];
    s32 id;

    ml_vec3f_copy(pos, arg0->position);
    ml_vec3f_copy(target, pos);
    target[1] += arg1;
    id = func_800B53A4(2);
    for (i = 0; i < 2; i++) {
        ml_vec3f_getVecFromYaw(vec, rand_fBounded(0.0f, 270.0f), 20.0f);
        ml_vec3f_add(vec, pos);
        func_800BABB8(id, vec, target, 1.0f, D_80800DD8_chcactusofstrength);
    }
}

void func_8080094C_chcactusofstrength(Actor* arg0)
{
    f32* pos;
    f32 speed;

    if (arg0->unk70_10 == 2 || arg0->unk70_10 == 3) {
        if (arg0->unk5F == 0) {
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800E08_chcactusofstrength);
        }
        if (arg0->unk5F != 0) {
            pos = arg0->position;
            speed = mlAbsF(CACTUS_DATA(arg0)->unkC);
            speed = ml_max_f(5.0f, ml_min_f(speed, 20.0f));
            speed = ml_map_f(speed, 5.0f, 20.0f, 1.1f, 1.4f);
            func_800C4350(arg0->unk5F, pos, NULL);
            func_800C31DC(arg0->unk5F, speed);
            func_800C3BDC(arg0->unk5F);
        }
    } else {
        _subaddieaudioloop_entrypoint_2(arg0);
    }
}

void func_80800A44_chcactusofstrength(Actor* arg0)
{
    s32 pad;
    MlWave* wave;
    f32 sp24[3];

    if (arg0->unk70_10 == 2) {
        wave = actor_getAdditionalMem(arg0, 1);
        _mlwave_entrypoint_1(wave);
        arg0->rotation[2] = _mlwave_entrypoint_5(wave, -20.0f, 20.0f);
        if (_mlwave_entrypoint_8(wave, 0.75f) || _mlwave_entrypoint_8(wave, 0.25f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800E18_chcactusofstrength);
        }
        if (timer_reachedZero(&arg0->unk58)) {
            ml_vec3f_copy(sp24, CACTUS_DATA(arg0)->unk0);
            ml_translateAngleDist(sp24, arg0->rotation[1], -60.0f);
            sp24[1] -= 40.0f;
            _chexploder_entrypoint_3(arg0, sp24, 3);
        }
    }
}

void func_80800B24_chcactusofstrength(Actor* arg0)
{
    if (collectable_isSpawned(WW_CACTUS_OF_STRENGTH, TYPE_1_JIGGY)) {
        actor_mark_delete(arg0);
    } else {
        ml_vec3f_copy(CACTUS_DATA(arg0)->unk0, arg0->position);
        arg0->position[1] += 225.0f;
    }
}

s32 func_80800B90_chcactusofstrength(Actor* arg0, s32 msg, s32 arg2)
{
    Actor* found;

    switch (msg) {
        case 0x90:
            func_80800C18_chcactusofstrength(arg0);
            actor_mark_delete(arg0);
            break;
        case EVENT_95_ACTOR_SPAWNED:
            found = _subaddiefind_entrypoint_0(arg0->position, 0x13B, -1, 0);
            if (found != NULL) {
                arg0->unk3C = found->unk0;
            }
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800C18_chcactusofstrength(Actor* arg0)
{
    Actor* child;

    child = func_80106790(arg0->unk3C);
    func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800E24_chcactusofstrength);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800E64_chcactusofstrength);
    collectable_spawnItem(WW_CACTUS_OF_STRENGTH, TYPE_1_JIGGY, NULL, 1, NULL);
    *(s32*)&child->unk50 = 0;
    if (func_800CEAA8(0)) {
        func_800CE88C(0, 0);
    }
}
