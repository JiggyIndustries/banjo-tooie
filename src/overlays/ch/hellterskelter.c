#include "ch/hellterskelter.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 unk10[3];
} HellterSkelterData;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} HellterSkelterPath;

#define HS_DATA(a) ((HellterSkelterData*)(a)->actorData)

void func_808004D0_chhellterskelter(Actor* arg0);
void func_80800540_chhellterskelter(Actor* arg0);
void func_808005E0_chhellterskelter(Actor* arg0);
void func_80800680_chhellterskelter(Actor* arg0, s32 arg1);

extern u8 D_8011A270[];

void func_808000A8_chhellterskelter(Actor* arg0);
void func_80800024_chhellterskelter(Actor* arg0);
s32 func_80800158_chhellterskelter(Actor* arg0, s32 msg, s32 arg2);
void func_80800274_chhellterskelter(s32 arg0);
void func_80800294_chhellterskelter(Actor* arg0, s32 arg1, s32 arg2);
void func_808002F0_chhellterskelter(Actor* arg0);
void func_808002E8_chhellterskelter(s32 arg0);

u32 D_808007B0_chhellterskelter[6] = {0x0, 0x0, 0x41287AE1, 0x1000400, 0x41287AE1, 0x1000000};
ActorData D_808007C8_chhellterskelter = {672, 825, 0, 1, NULL, func_808000A8_chhellterskelter, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0, 0, func_80800024_chhellterskelter,
    func_80107C2C, {{-32768, 1538}}, func_80800158_chhellterskelter, 0, 0};
ActorData D_80800810_chhellterskelter = {835, 827, 0x752, 1, D_8011A270, _chswitch_entrypoint_6, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_80800274_chhellterskelter,
    func_80107C2C, {{-32768, 11266}}, func_80800294_chhellterskelter, 0, 0};
ActorData D_80800858_chhellterskelter = {673, 826, 0x6B8, 1, D_808007B0_chhellterskelter, func_80102EC0, func_808002F0_chhellterskelter,
    func_80101870, 0, 0, 0.0f, 0, 0, {{2, 4384}}, NULL, func_80108ED0, 0, 0, func_808002E8_chhellterskelter,
    func_80107C2C, {{-32768, 1024}}, NULL, 0, 0};
s32 D_808008A0_chhellterskelter[3] = {0x13063C, 0xD00F3, 0x10C0000};
s32 D_808008AC_chhellterskelter[5] = {0x130410, 0xD00C0, 0xD90018, 0x1012C, 0x4B00000};
s32 D_808008C0_chhellterskelter[13] = {0x1D09DD, 0x1B0096, 0xFA0020, 0xC0C0C07F, 0x160008, 0x220099, 0xB300D9, 0xE60015,
    128, 0x1E0005, 0xA002B, 0xC00133, 0};
s32 D_808008F4_chhellterskelter[12] = {0x1D09D3, 0x140016, 7, 0x10016, 0x1000002D, 0x1900258, 0x220019, 0x33000C, 0x19000B,
    0xA0028, 0xAFFF6, 0};
s32 D_80800924_chhellterskelter[5] = {0x13060F, 0xD00F3, 0x10C0001, 0x1F407D0, 0};
s32 D_80800938_chhellterskelter[15] = {0x810001D, 0x9DD002D, 0x2580320, 0xB0014, 0x32000A, 31, 0xC0C0C000, 0x220099, 0x1000200,
    0x2800015, 153, 0x2A0000, 0xA00CC, 0x100000F, 0};
s32 D_80800974_chhellterskelter[7] = {0x1304DC, 0xD00CC, 0xE60015, 0x800066, 0x330001, 0x1F407D0, 0};

ActorData* chhellterskelter_entrypoint_0()
{
    return &D_808007C8_chhellterskelter;
}
ActorData* chhellterskelter_entrypoint_1()
{
    return &D_80800810_chhellterskelter;
}
ActorData* chhellterskelter_entrypoint_2()
{
    return &D_80800858_chhellterskelter;
}
void func_80800024_chhellterskelter(Actor* arg0)
{
    Prop* propA;
    Prop* propB;

    propA = _gccubesearch_entrypoint_0(0x154, arg0);
    propB = _gccubesearch_entrypoint_0(0x320, arg0);
    ml_vec3s_to_vec3f(HS_DATA(arg0)->unk0, propA->position);
    ml_vec3s_to_vec3f(HS_DATA(arg0)->unk10, propB->position);
    if (flag_getValue(FLAG3_A4B_UNK)) {
        arg0->unk64_20 = FALSE;
        func_80108B04(arg0, 0x210);
    }
}

void func_808000A8_chhellterskelter(Actor* arg0)
{
    if (arg0->unk64_19 && !flag_getValue(FLAG3_A4B_UNK)) {
        if (!func_800DA9E4(FLAG2_6A2_UNK, 1)) {
            _capod_entrypoint_13(arg0->unk0, NULL, 5, 0x10);
        }
        _chshockjump_entrypoint_2(arg0->unk3C);
        arg0->unk3C = NULL;
        arg0->unk64_19 = FALSE;
    }
    if (timer_reachedZero_dupe(&arg0->unk58)) {
        func_80108B04(arg0, 0x33A);
        arg0->unk58 = rand_fBounded(6.0f, 8.0f);
    }
}

s32 func_80800158_chhellterskelter(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x3D:
            func_80800680_chhellterskelter(arg0, arg2);
            break;

        case 0xE:
            if (arg2 == 1 && _capod_entrypoint_17(0.9f)) {
                arg0->unk64_20 = TRUE;
                func_80108B04(arg0, 0x210);
            }
            return 3;

        case 0xA:
            if (!func_800DA9E4(FLAG2_6A1_UNK, 1)) {
                _capod_entrypoint_13(arg0->unk0, NULL, 1, 0x10);
            } else {
                arg0->unk64_20 = FALSE;
                func_80108B04(arg0, 0x210);
            }
            break;

        case 0x95:
            if (arg0->unk3C == NULL) {
                _subaddiefind_entrypoint_10(arg0, 0x210, 0);
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800274_chhellterskelter(s32 arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG3_A4B_UNK);
}

void func_80800294_chhellterskelter(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 7) {
        event_sendToActorsOfType(0x339, 0xA, 0);
    }
    _chswitch_entrypoint_10(arg0, arg1, arg2);
}

void func_808002E8_chhellterskelter(s32 arg0)
{
}
void func_808002F0_chhellterskelter(Actor* arg0)
{
    f32 prevY;
    s32 player;
    s32 inRange;
    HellterSkelterPath* path;

    prevY = arg0->position[1];
    player = character_getActiveIndex();
    if (character_includedInTransformMask(player, 0x8000) || !func_800F6478(player)) {
        func_800F4F34(player, arg0->position, 50.0f, 80.0f);
    }
    func_80105834(arg0);
    func_808004D0_chhellterskelter(arg0);
    if (!arg0->unk64_20 && func_8010CAC0(arg0->position, 400)) {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808008A0_chhellterskelter);
        arg0->unk64_20 = TRUE;
    }
    switch (arg0->unk70_10) {
        case 1:
            inRange = func_8010CAC0(arg0->position, 0x5DC);
            path = func_80105494(arg0);
            if (inRange || (!inRange && arg0->unk5F)) {
                _subaddieaudioloop_entrypoint_5(arg0, arg0->position, inRange, 0x4B0, D_808008AC_chhellterskelter);
            }
            if (path->unkC > 0.94f) {
                func_80101FDC(arg0, 2);
            }
            break;

        case 2:
            if (-110.0f < prevY && arg0->position[1] <= -110.0f) {
                func_80800540_chhellterskelter(arg0);
            }
            if (func_80105998(arg0, 0.985f)) {
                func_808005E0_chhellterskelter(arg0);
            }
            if (func_80105A5C(arg0)) {
                actor_mark_delete(arg0);
            }
            break;
    }
}

void func_808004D0_chhellterskelter(Actor* arg0)
{
    if (((HellterSkelterPath*)func_80105494(arg0))->unkC > 0.9f) {
        return;
    }
    if (rand_percentChance(0.1f)) {
        func_800BBCB8(arg0->position, NULL, 1.0f, 1, D_808008C0_chhellterskelter);
    }
}

void func_80800540_chhellterskelter(Actor* arg0)
{
    f32 pos[3];

    ml_vec3f_copy(pos, arg0->position);
    pos[1] -= 100.0f;
    ml_translateAngleDist(pos, arg0->rotation[1] + 180.0f, 50.0f);
    func_800BBCB8(arg0->position, pos, 1.0f, 10, D_808008F4_chhellterskelter);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800924_chhellterskelter);
}

void func_808005E0_chhellterskelter(Actor* arg0)
{
    f32 pos[3];

    ml_vec3f_copy(pos, arg0->position);
    pos[1] -= 100.0f;
    ml_translateAngleDist(pos, arg0->rotation[1] + 180.0f, 50.0f);
    func_800BABB8(0, arg0->position, pos, 1.0f, D_80800938_chhellterskelter);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800974_chhellterskelter);
}

void func_80800680_chhellterskelter(Actor* arg0, s32 arg1)
{
    f32 rotation[2];
    Actor* child;
    Unk80132ED0* marker;
    Actor* spawned;

    switch (arg1) {
        case 0x33A:
            marker = arg0->unk0;
            rotation[0] = 0.0f;
            rotation[1] = arg0->rotation[1];
            child = func_8010856C(arg1, HS_DATA(arg0)->unk0, rotation);
            arg0 = func_80106790(marker);
            func_80102FDC(child, arg0->scale);
            func_80105A9C(child, 700.0f);
            break;

        case 0x210:
            spawned = func_80108528(arg1, HS_DATA(arg0)->unk10, 0, &arg0);
            func_80102FDC(spawned, 0.7f);
            if (arg0->unk64_20) {
                _subaddiefade_entrypoint_2(spawned);
                _chappearfx_entrypoint_1(spawned, 0x22, 1, 1.0f);
            }
            arg0->unk64_20 = FALSE;
            arg0->unk64_19 = TRUE;
            arg0->unk3C = spawned->unk0;
            break;
    }
}
