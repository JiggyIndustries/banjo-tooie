#include "ch/boggy.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
} BoggyData;

#define BOGGY_DATA(a) ((BoggyData*)((a)->actorData))

void func_80800554_chboggy(Actor* arg0);

void func_80800220_chboggy(Actor* arg0);
void func_80800504_chboggy(Actor* arg0);
void func_80800000_chboggy(Actor* arg0);
s32 func_808000EC_chboggy(Actor* arg0, s32 arg1, s32 arg2);
void func_80800634_chboggy(Actor* arg0);

u32 D_808006A0_chboggy[4] = {0x13049E, 0xA00CC, 0x163A98, 0};
u32 D_808006B0_chboggy[2] = {0x1304A4, 0x180000};
u32 D_808006B8_chboggy[4] = {0x130402, 0xD00CC, 0xE60016, 0x3A980000};
u32 D_808006C8_chboggy[4] = {0x130402, 0xD00CC, 0xE60016, 0x23280000};
u32 D_808006D8_chboggy[4] = {0x13049F, 0xD00CC, 0xE60016, 0x3A980000};
u32 D_808006E8_chboggy[4] = {0x130430, 0xA00E6, 0x162710, 0};
u32 D_808006F8_chboggy[3] = {0x130613, 0x163A98, 0};
u32 D_80800704_chboggy[3] = {0x1305BB, 0x163A98, 0};
u32 D_80800710_chboggy[4] = {0x130663, 0xA00CC, 0x162328, 0};
u32 D_80800720_chboggy[4] = {0x3E4B0F28, 0x3E843FE6, 0x3EA2F838, 0xBF800000};
u32 D_80800730_chboggy[4] = {0x3E40D1B7, 0x3E69C77A, 0x3E895E9E, 0xBF800000};
u32 D_80800740_chboggy[3] = {0x3E75C28F, 0x3EB33333, 0xBF800000};
u32 D_8080074C_chboggy[5] = {0x3F384B5E, 0x3F4A36E3, 0x3F59930C, 0x3F63D07D, 0xBF800000};
u32 D_80800760_chboggy[4] = {0x3EB33333, 0x3EF0A3D7, 0x3F07AE14, 0xBF800000};
u32 D_80800770_chboggy[8] = {0x0,        0x0,       0x41100000, 0x4410001,
                             0x41100000, 0x4420002, 0x40ACCCCD, 0x4430001};
s32 D_80800790_chboggy[14] = {1, 0x12BF0100, 1, 0x12C00200, 512, 0x12DC0100, 512, 0x12C00200, 1024, 0x12DD0100,
    1024, 0x12DE0200, 0xFFFEDFFF, 0x120B0300};
s32 D_808007C8_chboggy[14] = {1, 0x12C10100, 1, 0x12C20200, 512, 0x12C10100, 512, 0x12C20200, 1024, 0x12C10100,
    1024, 0x12C20200, 0xFFFEDFFF, 0x120B0300};
s32 D_80800800_chboggy[4] = {0x4370000, 0x1900047, 12, 0x3640000};
s32 D_80800810_chboggy[4] = {0x4390000, 0x1900047, 12, 0x3640000};
s32 D_80800820_chboggy[4] = {0x130430, 0xA0133, 0x167FBC, 0};
s16 D_80800830_chboggy[8] = {774, 19, 1638, 23, 8000, 9000, 15, 0};
ActorData D_80800840_chboggy = {889, 1189, 0x8F1, 1, D_80800770_chboggy, func_80800220_chboggy, func_80105834, func_80800504_chboggy,
    0, 0, 0.0f, 0, 0, {{0, 1290}}, NULL, NULL, 0x14, 0, func_80800000_chboggy, func_80107C2C,
    {{-32768, 13318}}, func_808000EC_chboggy, 0, 0};
ActorData D_80800888_chboggy = {344, 1328, 0x5EE, 1, NULL, func_80102EC0, func_80105834, func_80101870, 0, 0, 0.0f,
    0, 0, {{2, 2048}}, NULL, NULL, 0, 0, func_80800634_chboggy, func_80107C2C, {{-32760,
    11266}}, NULL, 0, 0};

void func_80800000_chboggy(Actor* arg0)
{
    arg0->scale = 0.18f;
    if (flag_getValue(FLAG_439_UNK) || _glcutDll_entrypoint_20())
    {
        func_80101FDC(arg0, 3);
    }
}

void func_80800054_chboggy(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 first;
    s32 second;

    first = _subaddiedialog_entrypoint_9(arg0, arg1, (s32)D_80800790_chboggy, 7);
    second = _subaddiedialog_entrypoint_9(arg0, arg1, (s32)D_808007C8_chboggy, 7);
    if (first == 1)
    {
        func_80101FDC(arg0, 1);
        flag_setValueTrue(FLAG_447_UNK);
    }
    else if (second == 1)
    {
        func_800F82D4(character_getActiveIndex(), 0);
    }
}

s32 func_808000EC_chboggy(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        func_80800054_chboggy(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case EVENT_1F_ACTOR_ONSCREEN:
        func_800DF3E0();
        func_801015D0(arg0);
        func_800DF744(3, (arg0->unk70_10 == 1) ? 1 : 2);
        return 1;
    case 0x7D:
        func_80101FDC(arg0, 2);
        return 1;
    case 0x3D:
        if (arg2 == 0x22B)
        {
            _subaddieaudioquick_entrypoint_2(arg0, &BOGGY_DATA(arg0)->unk10, D_80800820_chboggy);
            BOGGY_DATA(arg0)->unk0[1] -= 60.0f;
            _chbounce_entrypoint_9(func_80106790(func_800D10D4(HFP_BOGGY, TYPE_1_JIGGY, BOGGY_DATA(arg0)->unk0, 0, NULL)))[1] = 0.0f;
        }
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800220_chboggy(Actor* arg0)
{
    _sudeflect_entrypoint_0(arg0->position, 175.0f, 175.0f, 0xE);
    func_80800554_chboggy(arg0);
    switch (arg0->unk70_10)
    {
    case 1:
        _subaddieaudioquick_entrypoint_3(arg0, &BOGGY_DATA(arg0)->unk10, D_808006A0_chboggy, 0.1298f);
        _subaddieaudioquick_entrypoint_4(arg0, &BOGGY_DATA(arg0)->unk10, D_80800704_chboggy, D_80800740_chboggy);
        _subaddieaudioquick_entrypoint_3(arg0, &BOGGY_DATA(arg0)->unk10, D_80800710_chboggy, 0.42f);
        _subaddieaudioquick_entrypoint_3(arg0, &BOGGY_DATA(arg0)->unk10, D_808006F8_chboggy, 0.58f);
        _subaddieaudioquick_entrypoint_4(arg0, &BOGGY_DATA(arg0)->unk10, D_808006C8_chboggy, D_8080074C_chboggy);
        if (flag_getValue(FLAG_447_UNK))
        {
            func_800902E4(arg0->position, 400.0f, 0x4D7, &arg0);
            if ((func_800F640C(character_getActiveIndex(), 0x4D7) || (func_8008FE14() == 0x4D7)) && func_80090818())
            {
                func_80090768(arg0->actorData);
                inventory_showValue(0x51);
                func_800F8300(character_getActiveIndex(), 2, arg0->position);
            }
        }
        if (flag_getValue(FLAG_439_UNK))
        {
            flag_setValueTrue(FLAG_437_HFP_BOGGY);
        }
        _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)D_80800800_chboggy, (s32)D_80800790_chboggy, 7);
        break;
    case 2:
        _subaddieaudioquick_entrypoint_3(arg0, &BOGGY_DATA(arg0)->unk10, D_808006B0_chboggy, 0.05f);
        _subaddieaudioquick_entrypoint_4(arg0, &BOGGY_DATA(arg0)->unk10, D_808006E8_chboggy, D_80800760_chboggy);
        _subaddieaudioquick_entrypoint_4(arg0, &BOGGY_DATA(arg0)->unk10, D_808006B8_chboggy, D_80800730_chboggy);
        if (func_80101E14(arg0, 0.6f) && !collectable_isCollected(HFP_BOGGY, TYPE_1_JIGGY) && !collectable_isSpawned(HFP_BOGGY, TYPE_1_JIGGY))
        {
            func_80108B04(arg0, 0x22B);
        }
        if (func_80101E14(arg0, 0.99f))
        {
            func_80101FDC(arg0, 3);
        }
        break;
    case 3:
        _subaddieaudioquick_entrypoint_3(arg0, &BOGGY_DATA(arg0)->unk10, D_808006D8_chboggy, 0.22f);
        _subaddieaudioquick_entrypoint_4(arg0, &BOGGY_DATA(arg0)->unk10, D_808006B8_chboggy, D_80800720_chboggy);
        _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)D_80800810_chboggy, (s32)D_808007C8_chboggy, 7);
        break;
    }
}

void func_80800504_chboggy(Actor* arg0)
{
    func_801018A4(arg0);
    if (arg0->unk7C_12)
    {
        func_800DBEFC((void*)func_80104130(), 4, (f32*)arg0->actorData);
    }
}

void func_80800554_chboggy(Actor* arg0)
{
    s32 frame;
    IdGlowa* glow;
    u8 id;

    glow = _idworld_entrypoint_0(0x35C);
    if (glow != NULL)
    {
        frame = _idglowa_entrypoint_1(glow) * 32.0f;
        if (frame == 0x13)
        {
            flag_setValueTrue(FLAG3_A2E_UNK);
        }
        if ((frame == 0x12) && flag_getValue(FLAG3_A2E_UNK))
        {
            id = func_800C4350(0, NULL, D_80800830_chboggy);
            func_800C36F4(id, 1);
            func_800C3A40(id, 1.0f, 1.4f, 1.0f);
            func_800C3BDC(id);
            flag_setValueFalse(FLAG3_A2E_UNK);
        }
    }
}

ActorData* chboggy_entrypoint_0()
{
    return &D_80800840_chboggy;
}
void func_80800634_chboggy(Actor* arg0)
{
    arg0->rotation[0] = arg0->unk74_7;
    arg0->rotation[2] = arg0->scale * 100.0f;
    arg0->scale = 2.0f;
}

ActorData* chboggy_entrypoint_1()
{
    return &D_80800888_chboggy;
}
