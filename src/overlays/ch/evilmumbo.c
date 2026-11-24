#include "ch/evilmumbo.h"

typedef struct {
    f32 unk0[1][3];
    s8 padC[0x6C];
    f32 unk78[3];
    u8 unk84;
    u8 unk85;
    u8 unk86;
    u8 unk87;
    u8 unk88;
    u8 unk89;
    u8 unk8A;
    u8 unk8B;
    u8 unk8C;
    u8 unk8D;
    u8 unk8E;
    u8 unk8F;
    u8 unk90;
    u8 unk91;
    u8 unk92;
    u8 unk93;
    u8 unk94;
    u8 unk95;
    u8 unk96;
}CHEVILMUMBO;

void func_808000BC_chevilmumbo(Actor*);
void func_80800ECC_chevilmumbo(Actor*, s32);
void func_8080362C_chevilmumbo(Actor*, s32);

typedef struct {
    u8 pad_0[0x78];
    f32 position[3];
    u8 field_84;
    u8 field_85;
    u8 field_86;
    u8 field_87;
    u8 field_88;
    u8 field_89;
    u8 field_8A;
    u8 field_8B;
    u8 field_8C;
    u8 field_8D;
    u8 field_8E;
    u8 field_8F;
    u8 field_90;
    u8 field_91;
    u8 field_92;
    u8 field_93;
    u8 field_94;
    u8 field_95;
} EvilMumboData;
typedef struct {
    u8 pad_0[0x70];
    u32 pad_4 : 9;
    u32 flag_70_22 : 1;
    u32 pad_5 : 22;
    u32 pad_1 : 28;
    u32 mode : 4;
    u32 pad_2 : 18;
    u32 direction : 2;
    u32 frame : 3;
    u32 pad_3 : 9;
} EvilMumboActorBits;
extern u8 D_1FFFF[];

void func_80800000_chevilmumbo(Actor* actor);
void func_80800144_chevilmumbo(Actor* arg0, s32 arg1, s32 arg2);
void func_808001F4_chevilmumbo(Actor* arg0, s32 arg1, s32 arg2, Unk80132ED0* arg3);
void func_80800290_chevilmumbo(Actor* arg0);
void func_808003DC_chevilmumbo(Actor* arg0, s32 arg1);
void func_80800774_chevilmumbo(Actor* actor);
void func_808007C4_chevilmumbo(Actor* arg0, s32 arg1);
void func_80800C50_chevilmumbo(Actor* actor);
s32 func_80800E50_chevilmumbo(Actor* actor);
void func_80800FF8_chevilmumbo(Actor* arg0);
void func_808010C4_chevilmumbo(Actor* actor);
void func_808011F4_chevilmumbo(Actor* actor);
void func_8080129C_chevilmumbo();
void func_8080241C_chevilmumbo();
s32 func_80802618_chevilmumbo(Actor *actor, s32 event, s32 event_data);
void func_808023E8_chevilmumbo(Actor* arg0);
void func_808030AC_chevilmumbo(Actor* arg0);
void func_808035A8_chevilmumbo(Actor* arg0, s32 arg1);
void func_80803358_chevilmumbo(Actor* arg0);
void func_80803388_chevilmumbo(Actor* arg0);
s32 func_808034C8_chevilmumbo(Actor* arg0, s32 eventId, s32 arg2);
void func_80803700_chevilmumbo(Actor* arg0);
void func_80803918_chevilmumbo(s32 arg0);
void func_80803920_chevilmumbo(Actor* arg0);
s32 func_8080395C_chevilmumbo(s32 arg0, s32 arg1, s32 arg2);
void func_80803B50_chevilmumbo(Actor* arg0);
void func_8080398C_chevilmumbo(Actor* arg0, s32 arg1);
void func_80803B48_chevilmumbo(s32 arg0);
void func_80803B28_chevilmumbo(Actor* arg0);
s32 func_80803C88_chevilmumbo(Actor* arg0, s32 eventId, s32 arg2);
s32 _gcdialogcamera_entrypoint_3_raw();
void _subaddieskeleton_entrypoint_2_raw(Unk80132ED0 *, s32, f32 *);
s32 _suexpression_entrypoint_7_raw();
void func_8008FB10_raw(f32 *, f32, f32, f32);
s32 func_80800354_chevilmumbo_raw();

u8 D_80804090_chevilmumbo[176] = {
    0x0,  0x0,  0x0,  0x0,  0x0, 0x0,  0x0, 0x0,  0x40, 0x40, 0x0,  0x0,  0x1, 0xAF, 0x0, 0x1,
    0x40, 0x40, 0x0,  0x0,  0x1, 0xAF, 0x0, 0x1,  0x40, 0x80, 0x0,  0x0,  0x1, 0xB0, 0x0, 0x2,
    0x40, 0xDA, 0xA7, 0xF0, 0x3, 0x1,  0x0, 0x1,  0x40, 0x7D, 0x70, 0xA4, 0x0, 0xCE, 0x0, 0x2,
    0x3F, 0xE6, 0x66, 0x66, 0x0, 0xCF, 0x2, 0x2,  0x40, 0x20, 0x0,  0x0,  0x3, 0x6E, 0x0, 0x1,
    0x3F, 0x33, 0x33, 0x33, 0x0, 0x9F, 0x0, 0x42, 0x40, 0x20, 0x0,  0x0,  0x3, 0x6E, 0x0, 0x1,
    0x40, 0x58, 0x0,  0x0,  0x3, 0x6C, 0x0, 0x42, 0x3F, 0xB9, 0x99, 0x9A, 0x3, 0x6D, 0x0, 0x44,
    0x3F, 0xB9, 0x99, 0x9A, 0x3, 0x6D, 0x0, 0x42, 0x40, 0x20, 0x0,  0x0,  0x3, 0x6E, 0x0, 0x1,
    0x3F, 0xA0, 0x0,  0x0,  0x3, 0x77, 0x0, 0x42, 0x40, 0x70, 0x0,  0x0,  0x3, 0x78, 0x0, 0x1,
    0x40, 0x58, 0x0,  0x0,  0x3, 0x79, 0x0, 0x42, 0x40, 0x20, 0x0,  0x0,  0x3, 0x6E, 0x0, 0x1,
    0x3F, 0xFA, 0xE1, 0x48, 0x4, 0x80, 0x0, 0x1,  0x3F, 0xFA, 0xE1, 0x48, 0x4, 0x80, 0x0, 0x1,
    0x40, 0x20, 0x0,  0x0,  0x3, 0x6E, 0x0, 0x1,  0x40, 0x20, 0x0,  0x0,  0x3, 0x6E, 0x0, 0x1};
s32 D_80804140_chevilmumbo = 0x1305FF;
s32 D_80804144_chevilmumbo[2] = {0x166D60, 0};
s32 D_8080414C_chevilmumbo = 0x1305FD;
s32 D_80804150_chevilmumbo[3] = {0xD00F3, 0x10C0016, 0x46500000};
u8 D_8080415C_chevilmumbo[16] = {0x0, 0x13, 0x5, 0xFE, 0x0,  0xD,  0x0, 0xF3,
                                 0x1, 0xC,  0x0, 0x16, 0x46, 0x50, 0x0, 0x0};
u8 D_8080416C_chevilmumbo[12] = {0x0, 0x13, 0x4, 0x41, 0x0, 0x16, 0x17, 0x70, 0x0, 0x0, 0x0, 0x0};
u8 D_80804178_chevilmumbo[12] = {0x0, 0x13, 0x4, 0x42, 0x0, 0x16, 0x17, 0x70, 0x0, 0x0, 0x0, 0x0};
u8 D_80804184_chevilmumbo[12] = {0x0, 0x13, 0x5, 0x4D, 0x0, 0x16, 0x46, 0x50, 0x0, 0x0, 0x0, 0x0};
s32 D_80804190_chevilmumbo = 0x1305FB;
s32 D_80804194_chevilmumbo[1] = {0x180000};
s32 D_80804198_chevilmumbo = 0x1305FC;
s32 D_8080419C_chevilmumbo[2] = {0xA0100, 0x180000};
u8 D_808041A4_chevilmumbo[28] = {0x0, 0x13, 0x6,  0x91, 0x0, 0xC,  0x0,  0x0,  0x3, 0x0,
                                 0x0, 0xCC, 0x1,  0x0,  0x0, 0x16, 0x46, 0x50, 0x0, 0x1,
                                 0xD, 0xAC, 0x13, 0x88, 0x0, 0x0,  0x0,  0x0};
s32 D_808041C0_chevilmumbo = 0x1305FA;
s32 D_808041C4_chevilmumbo[3] = {0xD00F3, 0x10C0016, 0x6D600000};
u8 D_808041D0_chevilmumbo[12] = {0x0, 0x13, 0x4, 0x4, 0x0, 0x16, 0x46, 0x50, 0x0, 0x0, 0x0, 0x0};
u8 D_808041DC_chevilmumbo[12] = {0x0, 0x13, 0x5, 0x11, 0x0, 0x16, 0x46, 0x50, 0x0, 0x0, 0x0, 0x0};
u8 D_808041E8_chevilmumbo[16] = {0x0, 0x13, 0x6, 0x2B, 0x0,  0xD,  0x0, 0xF3,
                                 0x1, 0xC,  0x0, 0x16, 0x46, 0x50, 0x0, 0x0};
u8 D_808041F8_chevilmumbo[16] = {0x0, 0x13, 0x5, 0xAF, 0x0,  0xD,  0x0, 0xF3,
                                 0x1, 0xC,  0x0, 0x16, 0x46, 0x50, 0x0, 0x0};
u32 D_80804208_chevilmumbo = 0x13052E;
s32 D_8080420C_chevilmumbo[5] = {0x161F40, 0x103E8, 0x1F40000E, 0xC000D9, 0x1800000};
s32 D_80804220_chevilmumbo = 0x130413;
s32 D_80804224_chevilmumbo[4] = {0x162EE0, 0x2000D, 0x1260140, 0};
u32 D_80804234_chevilmumbo = 0x1304AD;
s32 D_80804238_chevilmumbo[3] = {0x164650, 0x107D0, 0x13880000};
u8 D_80804244_chevilmumbo[16] = {0x0, 0x13, 0x5, 0xC4, 0x0,  0x16, 0x46, 0x50,
                                 0x0, 0x1,  0x1, 0xF4, 0x13, 0x88, 0x0,  0x0};
u8 D_80804254_chevilmumbo[24] = {0x0,  0x13, 0x6,  0x62, 0x0, 0xD, 0x0, 0xF3, 0x1,  0xC,  0x0, 0x19,
                                 0x46, 0x50, 0x5D, 0xC0, 0x0, 0x1, 0x9, 0xC4, 0x13, 0x88, 0x0, 0x0};
u8 D_8080426C_chevilmumbo[16] = {0x0, 0x13, 0x3, 0xFF, 0x0, 0x16, 0x4E, 0x20,
                                 0x0, 0x1,  0x0, 0xFA, 0x9, 0xC4, 0x0,  0x0};
f32 D_8080427C_chevilmumbo[3] = {0.0f, -3e+01f, -275.0f};
f32 D_80804288_chevilmumbo[3] = {0.0f, 67.0f, -4.4e+02f};
s32 D_80804294_chevilmumbo = 0;
static u32 D_80804294_chevilmumbo_rest[2] = {0xC2880000, 0xC2960000};
s32 D_808042A0_chevilmumbo = 0x810001D;
s32 D_808042A4_chevilmumbo[11] = {0x9DD001B, 0xFDDAFD76, 0x2040FF, 0x40FF0022, 0x190023,
    0x280033, 0x150000, 0xE6002A, 0xA, 0x2000280, 0};
s32 D_808042D0_chevilmumbo = 0x110001D;
s32 D_808042D4_chevilmumbo[8] = {0x81D002B, 0x4000480, 0x220080, 0xB30A00, 0xF000015,
    0x190080, 0x330003, 0};
s32 D_808042F4_chevilmumbo = 0x13041F;
s32 D_808042F8_chevilmumbo[3] = {0x18000D, 0xA600C0, 0};
s32 D_80804304_chevilmumbo = 0x1D09E9;
s32 D_80804308_chevilmumbo[17] = {0x160200, 0x150000, 0x99002B, 0xE60180, 0x220019,
    0x4C000C, 0x19000B, 0x28003C, 0x19004B, 0x1BFE70, 0xFE0C0027, 0xFF06FF06, 0xFA00FA,
    0x2EFFD3, 0x15E, 0xFFD30167, 0x15E0000};
s32 D_8080434C_chevilmumbo = 0x1D09E9;
s32 D_80804350_chevilmumbo[14] = {0x160200, 0x150000, 0x99002B, 0x6600A6, 0x220019,
    0x4C000C, 0x19000B, 0x140014, 0x32009B, 0x1BFCE0, 0xFEA20027, 0xFF06FF06, 0xFA00FA,
    0};
u8 D_80804388_chevilmumbo[16] = {0x3E, 0xF5, 0xA8, 0x58, 0x3F, 0x5,  0x1E, 0xB8,
                                 0x3F, 0xF,  0x5C, 0x29, 0xBF, 0x80, 0x0,  0x0};
u8 D_80804398_chevilmumbo[12] = {0x3E, 0x8F, 0x9D, 0xB2, 0x3E, 0xEB,
                                 0x85, 0x1F, 0xBF, 0x80, 0x0,  0x0};
u8 D_808043A4_chevilmumbo[16] = {0x3E, 0x42, 0x8F, 0x5C, 0x3E, 0xB3, 0x33, 0x33,
                                 0x3F, 0x28, 0xF5, 0xC3, 0xBF, 0x80, 0x0,  0x0};
u8 D_808043B4_chevilmumbo[16] = {0x3E, 0x75, 0xC2, 0x8F, 0x3E, 0xCC, 0xCC, 0xCD,
                                 0x3F, 0x11, 0xEB, 0x85, 0xBF, 0x80, 0x0,  0x0};
u8 D_808043C4_chevilmumbo[16] = {0x3E, 0xE1, 0x47, 0xAE, 0x3F, 0x4C, 0xCC, 0xCD,
                                 0x3D, 0xF5, 0xC2, 0x8F, 0xBF, 0x80, 0x0,  0x0};
u8 D_808043D4_chevilmumbo[16] = {0x3E, 0x19, 0x99, 0x9A, 0x3E, 0xA3, 0xD7, 0xA,
                                 0x3F, 0xC,  0xCC, 0xCD, 0xBF, 0x80, 0x0,  0x0};
u8 D_808043E4_chevilmumbo[16] = {0x43, 0x93, 0x80, 0x0, 0x43, 0x61, 0x0, 0x0,
                                 0x43, 0x61, 0x0,  0x0, 0x42, 0xDC, 0x0, 0x0};
u8 D_808043F4_chevilmumbo[12] = {0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xC3, 0xC8, 0x0, 0x0};
u8 D_80804400_chevilmumbo[12] = {0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0};
u8 D_8080440C_chevilmumbo[8] = {0x0, 0xE, 0x0, 0x8, 0x0, 0x10, 0xFF, 0xFF};
u8 D_80804414_chevilmumbo[8] = {0x0, 0x1C, 0x0, 0x16, 0x0, 0x1E, 0xFF, 0xFF};
u8 D_8080441C_chevilmumbo[12] = {0x0, 0xA, 0x0, 0xC, 0x0, 0x6, 0x0, 0x3D, 0xFF, 0xFF, 0x0, 0x0};
u8 D_80804428_chevilmumbo[8] = {0x0, 0x18, 0x0, 0x1A, 0x0, 0x14, 0xFF, 0xFF};
u8 D_80804430_chevilmumbo[4] = {0x0, 0x12, 0xFF, 0xFF};
u8 D_80804434_chevilmumbo[4] = {0x0, 0x12, 0xFF, 0xFF};
u32 D_80804438_chevilmumbo[1] = {(u32) &D_1FFFF};
u8 D_8080443C_chevilmumbo[4] = {0x0, 0x12, 0xFF, 0xFF};
u8 D_80804440_chevilmumbo[32] = {0x0, 0x1,  0x0, 0x12, 0x0, 0x18, 0x0, 0x1A, 0x0,  0x14, 0x0,
                                 0xA, 0x0,  0xC, 0x0,  0x6, 0x0,  0xE, 0x0,  0x8,  0x0,  0x10,
                                 0x0, 0x1C, 0x0, 0x16, 0x0, 0x1E, 0x0, 0x3D, 0xFF, 0xFF};
ActorData D_80804460_chevilmumbo = {91, 892, 0x665, 1, D_80804090_chevilmumbo, func_8080129C_chevilmumbo, func_80105834,
    func_801018A4, 0, 0, 0.0f, 0, 0, {{128, 356}}, func_808023E8_chevilmumbo, func_80108ED0,
    0x98, 0, func_8080241C_chevilmumbo, func_80107C2C, {{-32768, 1024}}, func_80802618_chevilmumbo,
    0, 0};
s32 D_808044A8_chevilmumbo = 0x1D09E9;
s32 D_808044AC_chevilmumbo[14] = {0x160200, 0x150000, 0x99002B, 0xC00100, 0x2200CC,
    0x1000040, 0x59002D, 0x6400C8, 0xE0028, 0x3C001B, 0xFF6AFF9C, 0x27FF38, 0xFF3800C8,
    0xC80000};
u32 D_808044E4_chevilmumbo = 0xFF;
s32 D_808044E8_chevilmumbo[2] = {0x60, 0xFF};
ActorData D_808044F0_chevilmumbo = {92, 893, 0x69D, 1, NULL, func_808030AC_chevilmumbo, func_80105834, func_808035A8_chevilmumbo,
    0, 0, 0.0f, 0, 0, {{2, 4100}}, func_80803358_chevilmumbo, func_80108ED0, 0, 0,
    func_80803388_chevilmumbo, func_80107C2C, {{0, 0}}, func_808034C8_chevilmumbo,
    0, 0};
f32 D_80804538_chevilmumbo = 661.0f;
s32 D_8080453C_chevilmumbo[2] = {0, 0x439B0000};
ActorData D_80804544_chevilmumbo = {93, 894, 0x823, 1, NULL, func_80803700_chevilmumbo, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 3076}}, func_80803918_chevilmumbo, NULL, 0, 0, func_80803920_chevilmumbo,
    func_80107C2C, {{-32768, 2}}, func_8080395C_chevilmumbo, 0, 0};
ActorData D_8080458C_chevilmumbo = {344, 896, 0x6B6, 1, NULL, func_80803B50_chevilmumbo, func_80105834, func_8080398C_chevilmumbo,
    0x7D0, 0, 0.0f, 0, 0, {{2, 4}}, func_80803B48_chevilmumbo, NULL, 0, 0, func_80803B28_chevilmumbo,
    func_80107C2C, {{-32768, 2}}, func_80803C88_chevilmumbo, 0, 0};

void func_80800000_chevilmumbo(Actor* actor)
{
    CHEVILMUMBO* temp_v0;
    f32 sp20[3];

    temp_v0 = (CHEVILMUMBO*)actor_getAdditionalMem(actor, 0U);
    if ((temp_v0->unk95 == 3) && (func_800F6C88(character_getActiveIndex()) == 0))
    {
        ml_vec3f_copy(sp20, actor->position);
        sp20[1] += 100.0f;
        if (_plcamera_entrypoint_9(character_getActiveIndex(), sp20, 0.25f) == 0)
        {
            temp_v0->unk95 = 0;
            func_808000BC_chevilmumbo(actor);
        }
    }
}

void func_80800098_chevilmumbo(Actor* arg0) {
    _capod_entrypoint_3(0U);
}

void func_808000BC_chevilmumbo(Actor* actor)
{
    CHEVILMUMBO* sp1C;

    sp1C = (CHEVILMUMBO*)actor_getAdditionalMem(actor, 0U);
    switch (sp1C->unk95)
    {
    case 1:
    case 2:
        func_80800098_chevilmumbo(actor);
    case 0:
    case 3:
        sp1C->unk95 = 3U;
        func_800F4AF4(character_getActiveIndex(), 0x14);
        break;
    }
    func_80800000_chevilmumbo(actor);
}

void func_80800144_chevilmumbo(Actor* arg0, s32 arg1, s32 arg2)
{
    CHEVILMUMBO* sp1C;

    sp1C = (CHEVILMUMBO*)actor_getAdditionalMem(arg0, 0U);
    switch (sp1C->unk95)
    {
    case 3:
        func_800F4B20(character_getActiveIndex());
    case 0:
        _capod_entrypoint_2(arg0->unk0, 3U, 0);
    case 1:
        _capod_entrypoint_8(1);
        sp1C->unk95 = 2;
        _gcdialogcamera_entrypoint_6(arg0->unk0);
        _gcdialogcamera_entrypoint_8();
    case 2:
        _capod_entrypoint_7(arg1, arg2);
        break;
    }

}
void func_808001F4_chevilmumbo(Actor* arg0, s32 arg1, s32 arg2, Unk80132ED0* arg3)
{
    CHEVILMUMBO* sp1C;

    sp1C = (CHEVILMUMBO*)actor_getAdditionalMem(arg0, 0U);
    switch (sp1C->unk95)
    {
    case 3:
        func_800F4B20(character_getActiveIndex());
    case 0:
        _capod_entrypoint_2(arg0->unk0, 3U, arg2);
    case 2:
        sp1C->unk95 = 1;
    case 1:
        _capod_entrypoint_6(arg3, arg1, arg2);
        break;
    }
}

void func_80800290_chevilmumbo(Actor* arg0)
{
    CHEVILMUMBO* sp1C;
    sp1C = (CHEVILMUMBO*)actor_getAdditionalMem(arg0, 0U);
    switch (sp1C->unk95)
    {
    case 3:
        func_800F4B20(character_getActiveIndex());
        break;
    case 1:
    case 2:
        func_80800098_chevilmumbo((s32)arg0);
    }
    sp1C->unk95 = 0;
}

void func_80800300_chevilmumbo(Actor* arg0)
{
    func_8008F8B0();
    func_8008F8D8(1);
    func_8008F938(1);
    func_8008F904(func_8010D5DC, arg0->unk0);
    func_8008F990((s32)&D_80804294_chevilmumbo, 200.0f);
}

void func_80800354_chevilmumbo(Actor* arg0, s16 arg1, s32 arg2)
{
    s32 var_a1;
    s32 var_v0;

    if (arg0->unk64_20)
    {
        var_v0 = 0x77;
    }
    else
    {
        var_v0 = 0x10;
    }
    if (arg2 != 0)
    {
        var_v0 = arg2;
    }
    if (arg1 == 0xCEB)
    {
        var_a1 = 0x46;
    }
    else
    {
        var_a1 = 7;
    }
    func_800C05B8((s32)arg1, var_a1, arg0->position, arg0->unk0, 0, 0, var_v0);
    arg0->unk74_30 = 1;
}

void func_808003DC_chevilmumbo(Actor* arg0, s32 arg1)
{
    CHEVILMUMBO* sp3C;
    f32 sp30[3];

    sp3C = (CHEVILMUMBO*)actor_getAdditionalMem(arg0, 0U);
    switch (sp3C->unk90)
    {
        case 1:
            func_80090708(0);
            break;
        case 4:
            _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1U), 60.0f, 0.0f);
            break;
        case 8:
            func_800F4CC0(character_getActiveIndex());
            func_800FDC28(0xAU);
            func_80800ECC_chevilmumbo(arg0, 1);
            break;
    }
    sp3C->unk90 = (s8)arg1;
    switch (sp3C->unk90)
    {
        case 1:
            func_80090734(2, arg0->position);
            func_800F4CEC(character_getActiveIndex(), 0x3FU);
            func_808001F4_chevilmumbo(arg0, 7, 0x20, NULL);
            return;
        case 10:
            func_80800354_chevilmumbo(arg0, 0x11E0, 0);
            return;
        case 6:
            flag_setValueTrue(FLAG3_A33_UNK);
            if (sp3C->unk96 == 0)
            {
                func_808001F4_chevilmumbo(arg0, 1, 0x20, NULL);
                return;
            }
        default:
            return;
        case 8:
            func_80800354_chevilmumbo(arg0, 0x11E3, 0);
            return;
        case 4:
            actor_disableCollision(arg0);
            if (func_800D395C() == 0)
            {
                collectable_spawnItem(0x47U, TYPE_1_JIGGY, NULL, 1U, arg0->unk0);
                func_808001F4_chevilmumbo(arg0, 0xF, 0x20, NULL);
                arg0->unk58 = 2.0f;
                return;
            }
            func_808003DC_chevilmumbo(arg0, 9);
            return;
        case 9:
            func_808001F4_chevilmumbo(arg0, 9, 0x20, NULL);
            ml_vec3f_copy(sp30, arg0->position);
            sp30[1] -= 100.0f;
            _chexploder_entrypoint_3(arg0, sp30, 3U);
            return;
        case 5:
            if (func_800D395C() != 0) {
                _gcfrontend_entrypoint_10();
            }
            else {
                func_80800290_chevilmumbo(arg0);
                func_80090708(0);
            }
            actor_mark_delete(arg0);
            return;
        case 7:
            flag_setValueTrue(FLAG3_A32_UNK);
            func_808001F4_chevilmumbo(arg0, 3, 0x20, NULL);
            break;
    }
}

void func_80800670_chevilmumbo(Actor* actor)
{
    f32 sp44[3];
    CHEVILMUMBO* temp_s1;

    temp_s1 = (CHEVILMUMBO*)actor_getAdditionalMem(actor, 0U);
    ml_vec3f_copy(sp44, actor->position);

    while (ml_vec3f_is_equal(sp44, actor->position) || ml_vec3f_distance_sq(sp44, (f32*)actor->actorData) < 62500.0f)
    {
        ml_vec3f_copy(sp44, temp_s1->unk0[rand_iBounded(0, temp_s1->unk91)]);
    }

    ml_vec3f_copy(actor->position, &sp44);
}

void func_80800774_chevilmumbo(Actor* actor)
{
    func_801032B0(actor, 0x816, actor->unk0->unk16);
    actor->unk64_20 = 1;
    _suexpression_entrypoint_4(actor_getAdditionalMem(actor, 1U), 0x77);
}

void func_808007C4_chevilmumbo(Actor* arg0, s32 arg1)
{
    CHEVILMUMBO* sp2C;

    sp2C = (CHEVILMUMBO*)actor_getAdditionalMem(arg0, 0U);
    switch (arg0->unk70_10)
    {
        case 6:
            func_80800774_chevilmumbo(arg0);
            arg0->unk6C_0 = 0;
            _chintrotext_entrypoint_1(0x18B9, 8, 1, 0);
            func_800FDC28(1U);
            break;
        case 4:
            arg0->unk74_29 = 0;
            break;
        case 9:
        case 19:
            arg0->unk74_29 = 0;
            break;
        case 12:
            func_8010A800(arg0, 1);
            break;
        case 11:
            actor_enableCollision(arg0);
            arg0->unk64_16 = 1;
            break;
    }
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10)
    {
        case 21:
            sp2C->unk84 = 2;
            sp2C->unk85 = 1;
            sp2C->unk86 = 2;
            sp2C->unk87 = 1;
            sp2C->unk88 = 2;
            sp2C->unk89 = 2;
            sp2C->unk8A = 1;
            sp2C->unk8B = 2;
            sp2C->unk8C = 2;
            sp2C->unk8D = 2;
            ml_vec3f_copy(arg0->position, D_8080427C_chevilmumbo);
            func_80800774_chevilmumbo(arg0);
            arg0->unk74_29 = 1;
            return;
        case 2:
            func_80800300_chevilmumbo((s32*)arg0);
            return;
        case 1:
            _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1U), 0.0f, 0.0f);
            return;
        case 5:
            func_808001F4_chevilmumbo(arg0, 5, 0x20, NULL);
            return;
        case 4:
            arg0->unk74_29 = 1;
            return;
        case 7:
        case 13:
            arg0->unk74_29 = 1;
            return;
        case 8:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_8080414C_chevilmumbo);
            arg0->unk6C_0--;
            return;
        case 10:
            func_8010A800(arg0, 2);
            func_80101EE4(arg0, 0.677f);
            func_80101CDC(arg0, 0.75f);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80804140_chevilmumbo);
            return;
        case 9:
            if ((s32)sp2C->unk93 < 5)
            {
                arg0->unk58 = 0.0f;
                return;
            }
            arg0->unk58 = 0.5f;
            return;
        case 19:
            if ((s32)sp2C->unk93 < 5)
            {
                arg0->unk58 = 2.0f;
            }
            else
            {
                arg0->unk58 = 3.0f;
            }
            arg0->unk74_29 = 0;
            return;
        case 14:
            ml_vec3f_copy((f32*)&arg0->actorData[4], arg0->position);
            ((f32*)arg0->actorData)[3] = 500.0f;
            if (rand_percentChance(0.5f) != 0)
            {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80804190_chevilmumbo);
                return;
            }
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80804198_chevilmumbo);
            return;
        case 18:
            func_808001F4_chevilmumbo(arg0, 0xD, 0x30, NULL);
            func_80800354_chevilmumbo(arg0, 0x11E5, 0);
            return;
        case 12:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80804140_chevilmumbo);
            func_80800670_chevilmumbo(arg0);
            arg0->rotation[1] = func_800F1DF4(arg0->position, (f32*)arg0->actorData);
            func_80101CDC(arg0, 0.75f);
            return;
        case 11:
            arg0->unk58 = 0.0f;
            actor_disableCollision(arg0);
            arg0->unk64_16 = 0;
            return;
        case 15:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808041C0_chevilmumbo);
            func_80090734(2, arg0->position);
            sp2C->unk92 = 0;
            func_80800144_chevilmumbo(arg0, 3, 1);
            func_80800354_chevilmumbo(arg0, 0x11E1, 0);
            arg0->unk50 = arg0->rotation[1];
            ((f32*)arg0->actorData)[3] = 4.5f;
            return;
        case 16:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808041C0_chevilmumbo);
            arg0->unk58 = 7.0f;
            return;
        case 20:
            if (sp2C->unk95)
            {
                func_80800290_chevilmumbo(arg0);
            }
            func_800FDC28(0U);
        default:
            return;
    }
}

void func_80800C50_chevilmumbo(Actor* actor)
{
    CHEVILMUMBO* sp1C;
    sp1C = (CHEVILMUMBO*)actor_getAdditionalMem(actor, 0U);
    actor->unk79_4++;
    sp1C->unk93--;
    switch (actor->unk79_4)
    {
        case 1:
            if (rand_f() != 0.0f)
            {
                sp1C->unk87 = 2;
                sp1C->unk94 = 0;
            }
            else
            {
                sp1C->unk88 = 2;
                sp1C->unk85 = 1;
                sp1C->unk94 = 1;
            }
            break;
        case 2:
            if (rand_f() != 0.0f)
            {
                sp1C->unk89 = 2;
                sp1C->unk94 = 2;
            }
            else
            {
                sp1C->unk8A = 2;
                sp1C->unk94 = 3;
            }
            break;
        case 3:
            if (sp1C->unk88 == 2)
            {
                sp1C->unk87 = 2;
                sp1C->unk94 = 0;
            }
            else
            {
                sp1C->unk88 = 2U;
                sp1C->unk85 = 1;
                sp1C->unk94 = 1;
            }
            break;
        case 4:
            sp1C->unk86 = 2;
            sp1C->unk94 = 5;
            break;
        case 5:
            sp1C->unk8B = 2;
            sp1C->unk8C = 2;
            sp1C->unk94 = 6;
            break;
        case 6:
            if (sp1C->unk8A == 2)
            {
                sp1C->unk89 = 2;
                sp1C->unk94 = 2;
            }
            else
            {
                sp1C->unk8A = 2U;
                sp1C->unk94 = 3;
            }
            break;
        case 7:
            sp1C->unk86 = 3;
            sp1C->unk94 = 4;
            break;
        case 8:
            sp1C->unk94 = 7;
            break;
    }
    if (sp1C->unk93 > 0)
    {
        func_808007C4_chevilmumbo(actor, 0xE);
        _chexploder_entrypoint_3(actor, actor->position, 3U);
        return;
    }
    func_808007C4_chevilmumbo(actor, 0xF);
}

s32 func_80800E50_chevilmumbo(Actor* actor)
{
    f32 temp_f0;
    s32 var_v0;

    temp_f0 = func_800F1DCC(actor->unk54, actor->rotation[1]);

    if ((temp_f0 < -3.0f) || (temp_f0 > 3.0f))
    {

        actor->rotation[1] += temp_f0 * 0.1f;
        return 0;
    }
    else
    {
        return 1;
    }
}

void func_80800ECC_chevilmumbo(Actor* actor, s32 arg1) 
{
    if (((CHEVILMUMBO*)actor_getAdditionalMem(actor, 0U))->unk93 < 5)
    {
        if (!(actor->unk6C_0))
        {
            actor->unk6C_0 = 4;
        }
    }
    else
    {
        actor->unk6C_0 = 4;
    }
    if (arg1 != 0)
    {
        func_808007C4_chevilmumbo(actor, 7);
        return;
    }
    func_808007C4_chevilmumbo(actor, 8);
}

void func_80800F60_chevilmumbo(Actor* arg0, f32* arg1, f32* arg2)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    ml_vec3f_copy(sp34, arg1);
    ml_vec3f_copy(sp28, arg1);
    sp34[1] += 50.0f;
    sp28[1] -= 50.0f;
    if (func_800BEF00(sp34, sp28, sp1C, arg0->unk14) != 0)
    {
        arg1[1] = sp28[1];
        func_800F1B78(arg2, sp1C, arg0->rotation[1], 1.0f);
    }
}

void func_80800FF8_chevilmumbo(Actor* arg0)
{
    f32 sp34[3];
    s32 sp30;

    _subaddieskeleton_entrypoint_2(arg0->unk0, 0xC, sp34);
    sp30 = func_800BABB8(0, sp34, NULL, arg0->scale, &D_808042A0_chevilmumbo);
    func_800BA994((unkStruct800BA198*)sp30, -0x4B, arg0->unk50, 0x96, -0x4B, arg0->unk50, 0xFA);
    func_800BA22C(sp30, 8);
    arg0->unk50 += ((f32*)arg0->actorData)[3];
    if (rand_percentChance(0.2f) != 0)
    {
        ((f32*)arg0->actorData)[3] = (f32)-((f32*)arg0->actorData)[3];
    }
}

void func_808010C4_chevilmumbo(Actor* actor)
{
    f32 sp3C[3];
    f32 sp30[3];
    s32 temp_v0;

    _subaddieskeleton_entrypoint_2(actor->unk0, 0xC, sp30);
    sp3C[1] = actor->rotation[1];
    sp3C[0] = 0.0f;
    sp3C[2] = 0.0f;
    func_80800F60_chevilmumbo(actor, sp30, sp3C);
    temp_v0 = func_800BABB8(0, &sp30, NULL, actor->scale * 0.25f, &D_808042D0_chevilmumbo);
    func_800BA77C(temp_v0, sp3C[0], sp3C[1], sp3C[2]);
    func_800BA22C(temp_v0, 1);
    _subaddieaudioquick_entrypoint_2(actor, &sp30, &D_808042F4_chevilmumbo);
}

void func_808011B8_chevilmumbo(Actor* arg0)
{
    func_800BBCB8(arg0->position, arg0->position, 1.0f, 1, &D_80804304_chevilmumbo);
}
void func_808011F4_chevilmumbo(Actor* actor)
{
    s32 sp34;
    f32 sp28[3];
    f32 tempf;

    sp34 = func_800B53A4(4);
    tempf = actor->unk58 * 720.0f;
    ml_vec3f_getVecFromYaw(sp28, tempf, 30);
    ml_vec3f_add(sp28, actor->position);
    func_800BABB8(sp34, sp28, NULL, 1.0f, &D_8080434C_chevilmumbo);
    func_800BA22C(sp34, 4);
    if (rand_percentChance(0.4f) != 0)
    {
        func_808011B8_chevilmumbo(actor);
    }
}


// Boss update: per-state behaviour.
void func_8080129C_chevilmumbo(actor) Actor *actor;
{
    extern u8 D_8080415C_chevilmumbo[];
    extern u8 D_8080416C_chevilmumbo[];
    extern u8 D_80804178_chevilmumbo[];
    extern u8 D_80804184_chevilmumbo[];
    extern u8 D_808041A4_chevilmumbo[];
    extern u8 D_808041D0_chevilmumbo[];
    extern u8 D_808041DC_chevilmumbo[];
    extern u8 D_808041E8_chevilmumbo[];
    extern u8 D_808041F8_chevilmumbo[];
    extern u8 D_80804244_chevilmumbo[];
    extern u8 D_80804254_chevilmumbo[];
    extern u8 D_8080426C_chevilmumbo[];
    extern u8 D_80804388_chevilmumbo[];
    extern u8 D_80804398_chevilmumbo[];
    extern u8 D_808043A4_chevilmumbo[];
    extern u8 D_808043B4_chevilmumbo[];
    extern u8 D_808043C4_chevilmumbo[];
    extern u8 D_808043D4_chevilmumbo[];

    f32 delta_time;
    EvilMumboData *data;
    f32 player_pos[3];
    f32 value;

    delta_time = time_getDelta();
    data = actor_getAdditionalMem(actor, 0);

    if (actor->unk7C_12) {
        if (data->field_85 == 1) {
            _subaddieskeleton_entrypoint_2_raw(actor->unk0, 0xB, data->position);
        } else {
            _subaddieskeleton_entrypoint_2_raw(actor->unk0, 0xA, data->position);
        }
    }

    if (func_8010D23C() != 0) {
        if (func_8010D278() != 0x11) {
            func_8010D254((f32 *) actor->actorData);
        }
    }

    actor->unk54 = func_800F1DF4(actor->position, (f32 *) actor->actorData);

    func_8008FB10_raw(actor->position, actor->scale * 300.0f, actor->scale * -25.0f,
                  actor->scale * 150.0f);

    _suexpression_entrypoint_10(actor_getAdditionalMem(actor, 1), actor->unk0, 0);

    switch (actor->unk70_10) {
        default:
            break;

        case 1:
            ((EvilMumboActorBits *) actor)->mode = 2;

            data->field_8F = 1;
            data->field_8E = 0;

            if (func_80101E14(actor, 0.3f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_8080416C_chevilmumbo);
            } else if (func_80101E14(actor, 0.7f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_80804178_chevilmumbo);
            }

            if (data->field_90 == 0 && activePlayer_includedInTransformMask(1)) {
                if (_subaddiedialog_entrypoint_3(actor->position, (s32) actor->rotation[1],
                                                 0x1F4, 0x5A, 6)) {
                    func_808007C4_chevilmumbo(actor, 2);
                }
            }
            break;

        case 2:
            ((EvilMumboActorBits *) actor)->mode = 2;

            data->field_8F = 1;
            data->field_8E = 0;

            if (func_80101E14(actor, 0.3f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_8080416C_chevilmumbo);
            } else if (func_80101E14(actor, 0.7f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_80804178_chevilmumbo);
            }

            if (data->field_90 == 1 && func_80101E14(actor, 0.999f)) {
                func_808003DC_chevilmumbo(actor, 0);

                ((EvilMumboActorBits *) actor)->mode = 1;

                ((EvilMumboActorBits *) actor)->frame = 3;

                ((EvilMumboActorBits *) actor)->direction = 3;
                actor->unk6C_0 = 0;
                ((EvilMumboActorBits *) actor)->flag_70_22 = 1;

                func_808007C4_chevilmumbo(actor, 3);
            }
            break;

        case 3:
            if (func_80101E14(actor, 0.2f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_80804184_chevilmumbo);
            }

            if (actor->unk6C_0 < 100) {
                actor->unk6C_0++;
                if (actor->unk6C_0 < 20) {
                    ((EvilMumboActorBits *) actor)->frame = 3;
                } else if (actor->unk6C_0 < 40) {
                    ((EvilMumboActorBits *) actor)->frame = 2;
                } else if (actor->unk6C_0 < 60) {
                    ((EvilMumboActorBits *) actor)->frame = 1;
                } else {
                    ((EvilMumboActorBits *) actor)->frame = 0;
                    ((EvilMumboActorBits *) actor)->direction = 1;
                }
            } else if (rand_percentChance(0.3f) && (s32) ((EvilMumboActorBits *) actor)->frame < 3) {
                ((EvilMumboActorBits *) actor)->direction = 1;
            } else if (rand_percentChance(0.05f) && (s32) ((EvilMumboActorBits *) actor)->frame > 0) {
                ((EvilMumboActorBits *) actor)->direction = 2;
            }

            if (func_80101E14(actor, 0.999f)) {
                ((EvilMumboActorBits *) actor)->mode = 1;

                func_80800354_chevilmumbo_raw(actor, 0x11DF, 0);
                func_80800144_chevilmumbo(actor, 3, 1);
                func_808007C4_chevilmumbo(actor, 4);
            }
            break;

        case 5:
            if (func_80101DDC(actor)) {
                data->field_8F = 0;
                func_808007C4_chevilmumbo(actor, 6);
                ml_vec3f_copy(actor->position, ((f32 *)&D_8080427C_chevilmumbo));
            } else if (func_80101E14(actor, 0.87f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_808041D0_chevilmumbo);
            } else if (func_80101E14(actor, 0.76f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_808041DC_chevilmumbo);
            } else if (func_80101E4C(actor, D_80804388_chevilmumbo)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_808041E8_chevilmumbo);
            }
            break;

        case 17:
            if (!actor->unk74_30) {
                func_8010D254(player_pos);

                if (player_pos[1] >= -70.0f && func_8008FA60(1, 0) && func_80090248()) {
                    func_800FDC28(1);
                    func_80090734(1, actor->position);

                    func_808001F4_chevilmumbo(actor, 0xB, 0x20, 0);

                    func_80800354_chevilmumbo_raw(actor, 0x11E2, 0);

                    flag_setValueTrue(0xA33);
                }
            }
            break;

        case 6:
            if (func_80101E14(actor, 0.79f)) {
                data->field_8E = 1;
            }

            if (rand_percentChance(0.2f)) {
                if (data->field_8D == 1) {
                    data->field_8D = 2;
                } else {
                    data->field_8D = 1;
                }
            }

            if (func_80101DDC(actor)) {
                _gcfrontend_entrypoint_9(0x2B);
                flag_setValueTrue(0x408);
                func_808007C4_chevilmumbo(actor, 8);
            } else if (func_80101E4C(actor, D_80804398_chevilmumbo)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_808041F8_chevilmumbo);
            }
            break;

        case 7:
            func_80800E50_chevilmumbo(actor);

            if (data->field_90 == 3) {
                actor->unk74_29 = 0;

                if (func_80800E50_chevilmumbo(actor)) {
                    func_808003DC_chevilmumbo(actor, 0);
                    func_808007C4_chevilmumbo(actor, 8);
                }
            } else {
                actor->unk74_29 = 1;

                if (func_80101E14(actor, 0.999f)) {
                    func_808003DC_chevilmumbo(actor, 3);
                }
            }
            break;

        case 8:
            if (func_80101E14(actor, 0.25f)) {
                func_80108B04(actor, 2);
            } else if (func_80101E14(actor, 0.52f)) {
                func_80108B04(actor, 1);

                func_800C4140(((((s32) rand_fBounded(18000.0f, 24000.0f) >> 5) & 0x3FF) << 11) +
                                  ((u16) (u32) (rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) +
                                  0x48F,
                              actor->position, 0x138809C4);
            } else if (func_80101E14(actor, 0.3f)) {
                func_800C4140(((((s32) rand_fBounded(18000.0f, 24000.0f) >> 5) & 0x3FF) << 11) +
                                  ((u16) (u32) (rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) +
                                  0x5F9,
                              actor->position, 0x138809C4);
            } else if (func_80101DDC(actor)) {
                if (!actor->unk64_19) {
                    func_808003DC_chevilmumbo(actor, 2);
                    func_808007C4_chevilmumbo(actor, 0xD);
                } else {
                    if (actor->unk6C_0 != 0) {
                        func_808007C4_chevilmumbo(actor, 9);
                    } else {
                        func_808007C4_chevilmumbo(actor, 0x13);
                    }
                }
            }

            func_80800E50_chevilmumbo(actor);
            break;

        case 13:
            switch (data->field_90) {
                case 8:
                case 10:
                    break;
                case 2:
                    if (!flag_getValue(0x6AD)) {
                        func_808003DC_chevilmumbo(actor, 0xA);
                    }
                    break;

                case 6:
                    if (flag_getValue(0xA33)) {
                        func_808003DC_chevilmumbo(actor, 8);
                    }
            }
            break;

        case 9:
            if (data->field_90 == 0) {
                if (actor->unk58 >= 0.0f) {
                    actor->unk58 -= delta_time;
                } else {
                    if (data->field_93 >= 5) {
                        func_808007C4_chevilmumbo(actor, 8);
                    } else {
                        func_808007C4_chevilmumbo(actor, 0xA);
                    }
                }
            }

            func_80800E50_chevilmumbo(actor);
            break;

        case 19:
            switch (data->field_90) {
                case 2:
                    break;
                case 0:
                    if (actor->unk58 >= 0.0f) {
                        actor->unk58 -= delta_time;
                    } else {
                        // Matching: both branches are identical on purpose.
                        if (data->field_93 >= 5) {
                            func_808007C4_chevilmumbo(actor, 0xA);
                        } else {
                            func_808007C4_chevilmumbo(actor, 0xA);
                        }
                    }
            }

            func_80800E50_chevilmumbo(actor);
            break;

        case 10:
            actor->unk58 += delta_time;

            if (func_80101DDC(actor)) {
                func_808007C4_chevilmumbo(actor, 0xB);
                _subaddiefade_entrypoint_1(actor, 0);
            } else {
                value = ml_map_f(func_80101F24(actor), 0.66f, 0.95f, 255.0f, 0.0f);

                _subaddiefade_entrypoint_1(actor, (s32) value);

                _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80804244_chevilmumbo,
                                                 0.19f);
            }

            if (func_80101F24(actor) < 0.95f) {
                func_808011F4_chevilmumbo(actor);
            }
            break;

        case 11:
            actor->unk58 += delta_time;

            if (actor->unk58 >= 1.0f) {
                func_808007C4_chevilmumbo(actor, 0xC);
            }
            break;

        case 12:
            actor->unk58 += delta_time;

            if (func_80101DDC(actor)) {
                _subaddiefade_entrypoint_8(actor, 0xFF);
                func_80800ECC_chevilmumbo(actor, 0);
                break;
            } else {
                value = ml_map_f(func_80101F24(actor), 0.0f, 0.8f, 0, 255.0f);

                _subaddiefade_entrypoint_1(actor, (s32) value);
            }

            if (func_80101F24(actor) < 0.75f) {
                func_808011F4_chevilmumbo(actor);
            }
            break;

        case 14:
            if (*(f32 *) ((char *) actor + 0x24) > 0.0f ||
                *(f32 *) ((char *) actor + 0x2C) < actor->position[1]) {
                actor->position[1] += *(f32 *) ((char *) actor + 0x24) * delta_time;

                *(f32 *) ((char *) actor + 0x24) -= 2500.0f * delta_time;
            }

            if (actor->position[1] < *(f32 *) ((char *) actor + 0x2C)) {
                actor->position[1] = *(f32 *) ((char *) actor + 0x2C);
            }

            if (actor->position[1] == *(f32 *) ((char *) actor + 0x2C) &&
                func_80101DDC(actor)) {
                if (!func_800DA9E4(0x423, 1)) {
                    func_808007C4_chevilmumbo(actor, 0x12);
                } else {
                    func_808007C4_chevilmumbo(actor, 0xA);
                }
            }
            break;

        case 18:
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80804244_chevilmumbo,
                                             0.19f);
            break;

        case 15:
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80804244_chevilmumbo,
                                             D_808043A4_chevilmumbo);
            break;

        case 16:
            switch (data->field_90) {
                case 4:
                case 9:
                    break;
                case 0:
                    value = func_80101F24(actor);

                    if (value > 0.25f && value < 0.6f) {
                        _subaddieaudioloop_entrypoint_4(actor, actor->position, 1,
                                                        D_808041A4_chevilmumbo);
                    }

                    if (func_80101E14(actor, 0.6f)) {
                        _chexploder_entrypoint_3(actor, actor->position, 0);
                    }

                    if (actor->unk7C_12) {
                        if (func_80101F24(actor) > 0.38f) {
                            if (func_8001210C(1)) {
                                func_80800FF8_chevilmumbo(actor);
                            }
                        }

                        if (func_80101E14(actor, 0.9f)) {
                            func_808010C4_chevilmumbo(actor);
                        }
                    }

                    if (func_80101E14(actor, 0.8f)) {
                        func_800FDC28(0);
                    }

                    actor->unk58 -= time_getDelta();

                    if (func_80101DDC(actor) && actor->unk58 <= 0.0f) {
                        func_808003DC_chevilmumbo(actor, 4);
                    }
                    break;

                case 7:
                    if (!flag_getValue(0xA32)) {
                        func_808003DC_chevilmumbo(actor, 5);
                    }
            }

        case 20:
            break;
    }

    switch (func_801022E4(actor)) {
        case 0x36E:
            if (actor->unk74_29) {
                _subaddieaudioquick_entrypoint_4(actor, actor->position, D_8080415C_chevilmumbo,
                                                 D_808043B4_chevilmumbo);
            }

            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_8080426C_chevilmumbo,
                                             0.78f);
            break;
        case 0x480:
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80804254_chevilmumbo,
                                             D_808043C4_chevilmumbo);
            break;
        case 0x36C:
            if (func_80101E4C(actor, D_808043D4_chevilmumbo)) {
                _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80804254_chevilmumbo,
                                                 D_808043D4_chevilmumbo);
            }
    }

    if ((s32) actor->unk70_10 >= 7) {
        if (((EvilMumboActorBits *) actor)->frame == 3) {
            data->field_8D = 2;
        }
    }

    if (data->field_92 == 1) {
        func_800D2498(0xFB, data->field_93, 0);
    }

    func_80800000_chevilmumbo(actor);
}

void func_808023E8_chevilmumbo(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
void func_8080241C_chevilmumbo(actor) Actor *actor;
{
    Prop *props[10];
    u8 *state;
    s32 unk_2;
    s32 i;

    state = actor_getAdditionalMem(actor, 0);
    unk_2 = _glcutDll_entrypoint_20();
    ml_vec3f_copy(actor->position, D_80804288_chevilmumbo);
    if (collectable_isSpawned(0x47, 1) && !unk_2 && !func_800D395C()) {
        _chintrotext_entrypoint_2(1);
        actor_mark_delete(actor);
        return;
    }
    state[0x91] = _gccubesearch_entrypoint_9(0x226, props, 10);
    i = 0;
    if (state[0x91] > 0) {
        do {
            ml_vec3s_to_vec3f(((f32(*)[3]) state)[i], props[i]->position);
            i++;
        } while (i < state[0x91]);
    }
    actor->scale = 0.5f;
    state[0x84] = 1;
    state[0x85] = 0;
    state[0x86] = 1;
    state[0x87] = 1;
    state[0x88] = 1;
    state[0x89] = 1;
    state[0x8A] = 1;
    state[0x8B] = 1;
    state[0x8C] = 1;
    state[0x8D] = 1;
    _suexpression_entrypoint_7_raw(actor, 1, 16);
    if (!unk_2) {
        func_80108B04(actor, 0);
    }
    flag_setValueFalse(0xA32);
    flag_setValueFalse(0xA33);
    state[0x93] = 8;
    state[0x92] = 0;
    actor->unk64_19 = flag_getValue(0x408);
    if (unk_2) {
        func_808007C4_chevilmumbo(actor, 21);
        return;
    }
    if (flag_getValue(0x408)) {
        func_80800774_chevilmumbo(actor);
        func_808007C4_chevilmumbo(actor, 17);
        state[0x96] = 1;
        ml_vec3f_copy(actor->position, ((f32 *)&D_8080427C_chevilmumbo));
        return;
    }
    func_808007C4_chevilmumbo(actor, 1);
}

s32 func_80802618_chevilmumbo(Actor *actor, s32 event, s32 event_data)
{
    extern u8 D_808043E4_chevilmumbo[];
    extern u8 D_808043F4_chevilmumbo[];
    extern u8 D_80804400_chevilmumbo[];
    extern u8 D_8080440C_chevilmumbo[];
    extern u8 D_80804414_chevilmumbo[];
    extern u8 D_8080441C_chevilmumbo[];
    extern u8 D_80804428_chevilmumbo[];
    extern u8 D_80804430_chevilmumbo[];
    extern u8 D_80804434_chevilmumbo[];
    extern u32 D_80804438_chevilmumbo[];
    extern u8 D_8080443C_chevilmumbo[];
    extern u8 D_80804440_chevilmumbo[];

    char *state;
    s32 arg_lo;
    s32 arg_hi;

    state = (char *) actor_getAdditionalMem(actor, 0);

    switch (event) {
        case 0x32:
            func_808003DC_chevilmumbo(actor, 1);
            break;

        case 0x96:
            if (!func_800D395C()) {
                return 0;
            }

            func_80800354_chevilmumbo_raw(actor, 0xCEB, 0);

            break;

        case 0x9F:
            func_808007C4_chevilmumbo(actor, 0x14);
            break;

        case 0x2E:
            switch (((s16 *) &event_data)[0]) {
                case 0x11DF:
                    func_808007C4_chevilmumbo(actor, 5);
                    break;

                case 0x11E2:
                    *(u8 *) (state + 0x92) = 1;
                    func_80800ECC_chevilmumbo(actor, 1);
                    func_80090708(0);
                    func_800FDC28(0xA);
                    func_808000BC_chevilmumbo(actor);
                    break;

                case 0x11E0:
                    actor->unk64_19 = 1;
                    *(u8 *) (state + 0x92) = 1;
                    func_808003DC_chevilmumbo(actor, 6);
                    break;

                case 0x11E1:
                    func_80800144_chevilmumbo(actor, 2, 1);
                    func_808003DC_chevilmumbo(actor, 0);
                    func_808007C4_chevilmumbo(actor, 0x10);
                    func_808001F4_chevilmumbo(actor, 0x11, 0x20, 0);
                    break;

                case 0x11E3:
                    func_800A51C0();
                    func_808003DC_chevilmumbo(actor, 0);
                    func_808000BC_chevilmumbo(actor);
                    break;

                case 0x11E5:
                    func_808000BC_chevilmumbo(actor);
                    func_808007C4_chevilmumbo(actor, 0xA);
                    break;
                case 0xCEB:
                    if (((s16 *) &event_data)[1] == 1) {
                        _gcfrontend_entrypoint_11();
                    } else {
                        _gcfrontend_entrypoint_10();
                    }
            }

            actor->unk74_30 = 0;
            break;

        case 0x0B:
            switch (event_data) {
                case 1:
                    func_80800144_chevilmumbo(actor, 3, 1);
                    return 4;

                case 3:
                    func_80800290_chevilmumbo(actor);
                    return 4;

                case 0xF:
                    func_808003DC_chevilmumbo(actor, 9);
                    return 4;

                case 9:
                    func_808003DC_chevilmumbo(actor, 7);
                    return 4;

                case 2:
                default:
                    return 3;
            }

        case 0x52:
            _gcdialogcamera_entrypoint_3_raw(D_808043E4_chevilmumbo,
                                         *(s32 *) ((char *) actor + 0x38));

            if ((s32) actor->unk70_10 < 5) {
                _gcdialogcamera_entrypoint_4(D_808043F4_chevilmumbo);
            }

            break;

        case 0x57:
            arg_lo = event_data & 0xFFFF;
            arg_hi = ((u32) event_data & 0xFFFF0000) >> 16;

            if (_gcdialogcamera_entrypoint_0(arg_lo, arg_hi)) {
                func_80800144_chevilmumbo(actor, arg_lo, arg_hi);
            }

            break;

        case 0x40:
            switch (actor->unk70_10) {
                case 7:
                case 8:
                case 9:
                case 19:
                    func_80800C50_chevilmumbo(actor);
                    break;

                case 10:
                    if (func_80101F24(actor) < 0.75f) {
                        func_80800C50_chevilmumbo(actor);
                    }
                    break;

                case 12:
                    if (func_80101F24(actor) > 0.25f) {
                        func_80800C50_chevilmumbo(actor);
                    }
            }

            break;

        case 0x3D:
            switch (event_data) {
                case 2: {
                    Actor *spawned;
                    if (actor->unk7C_12) {
                        spawned = func_801084B0(0x380, &actor);
                        spawned->unk3C = actor->unk0;
                    }
                    break;
                }
                case 1: {
                    Actor *spawned;
                    f32 spawn_pos[3];
                    if (actor->unk7C_12) {
                        ml_vec3f_copy(spawn_pos, state + 0x78);
                    } else {
                        ml_vec3f_copy(spawn_pos, actor->position);
                        spawn_pos[1] += 100.0f;
                    }

                    spawned = func_80108528(0x37D, spawn_pos, 0, &actor);
                    spawned->unk3C = actor->unk0;
                    break;
                }

                case 0: {
                    Actor *spawned;
                    spawned = func_80108528(0x37E, D_80804400_chevilmumbo, 0, &actor);
                    spawned->unk3C = actor->unk0;
                }
            }

            break;

        case 0x90: {
            Actor *exploder;
            exploder = func_80106790(func_80101080());

            actor->unk64_16 = 1;

            _chexploder_entrypoint_9(exploder, 0x15, 0);

            switch (*(u8 *) (state + 0x94)) {
                case 0:
                    _chexploder_entrypoint_10(exploder, D_8080440C_chevilmumbo);
                    _chexploder_entrypoint_9(exploder, 0xA, 3);
                    _chexploder_entrypoint_15(exploder, 3, 0.25f);
                    break;

                case 1:
                    _chexploder_entrypoint_10(exploder, D_80804414_chevilmumbo);
                    _chexploder_entrypoint_9(exploder, 0xB, 3);
                    _chexploder_entrypoint_15(exploder, 3, 0.25f);
                    break;

                case 2:
                    _chexploder_entrypoint_10(exploder, D_8080441C_chevilmumbo);
                    _chexploder_entrypoint_9(exploder, 0xD, 3);
                    _chexploder_entrypoint_15(exploder, 3, 0.25f);
                    break;

                case 3:
                    _chexploder_entrypoint_10(exploder, D_80804428_chevilmumbo);
                    _chexploder_entrypoint_9(exploder, 0xC, 3);
                    _chexploder_entrypoint_15(exploder, 3, 0.25f);
                    break;

                case 4:
                    _chexploder_entrypoint_10(exploder, D_80804430_chevilmumbo);
                    _chexploder_entrypoint_9(exploder, 8, 5);
                    _chexploder_entrypoint_15(exploder, 3, 0.5f);
                    break;

                case 5:
                    _chexploder_entrypoint_10(exploder, D_80804434_chevilmumbo);
                    _chexploder_entrypoint_9(exploder, 8, 4);
                    _chexploder_entrypoint_15(exploder, 3, 0.5f);
                    break;

                case 6:
                    _chexploder_entrypoint_10(exploder, D_80804438_chevilmumbo);
                    _chexploder_entrypoint_9(exploder, 0xE, 3);
                    _chexploder_entrypoint_15(exploder, 3, 0.4f);
                    break;

                case 7:
                    _chexploder_entrypoint_16(exploder, 0x697);
                    _chexploder_entrypoint_10(exploder, D_8080443C_chevilmumbo);
                    _chexploder_entrypoint_15(exploder, 2, 0.4f);
                    _chexploder_entrypoint_6(exploder, 600.0f, 800.0f);
                    _chexploder_entrypoint_13(exploder, 7);
                    _chexploder_entrypoint_14(exploder, 4);
                    _chexploder_entrypoint_12(exploder, 0x3C);

                    func_800C4140(0x7FF19413, actor->position, 0x138801F4);

                    *(u8 *) (state + 0x94) = 8;
                    break;

                case 8:
                    func_800C4140(0x7FFF4413, actor->position, 0x138801F4);

                    _chexploder_entrypoint_9(exploder, 0xA, 4);
                    _chexploder_entrypoint_9(exploder, 0xB, 4);
                    _chexploder_entrypoint_9(exploder, 0xD, 4);
                    _chexploder_entrypoint_9(exploder, 0xC, 4);
                    _chexploder_entrypoint_9(exploder, 8, 0);
                    _chexploder_entrypoint_9(exploder, 0xE, 4);
                    _chexploder_entrypoint_15(exploder, 2, 0.35f);

                    _chexploder_entrypoint_10(exploder, D_80804440_chevilmumbo);

                    _chexploder_entrypoint_6(exploder, 600.0f, 800.0f);

                    func_800C9C70(0.4f, 0x5F3, 1.0f, 0x7FFF, actor->position, 2.5e+02f, 5400.0f);

                    actor->unk64_16 = 0;
            }

            break;
        }

        case 0x1F:
            func_800DF3E0();
            func_801015D0(actor);

            if (actor->unk64_20) {
                func_800DF744(0x21, actor->unk7A_9 + 1);
                func_800DF744(4, *(u8 *) (state + 0x84));
                func_800DF744(0x14, *(u8 *) (state + 0x85));
                func_800DF744(8, *(u8 *) (state + 0x86));
                func_800DF744(0xA, *(u8 *) (state + 0x87));
                func_800DF744(0xB, *(u8 *) (state + 0x88));
                func_800DF744(0xD, *(u8 *) (state + 0x89));
                func_800DF744(0xC, *(u8 *) (state + 0x8A));
                func_800DF744(0xE, *(u8 *) (state + 0x8B));
                func_800DF744(0x15, *(u8 *) (state + 0x8C));
                func_800DF744(0x11, *(u8 *) (state + 0x8D));
                func_800DF744(0x16, 1);
            } else {
                if (*(u8 *) (state + 0x8F) != 0) {
                    func_800DF744(5, 1);
                    func_800DF744(6, 1);
                } else {
                    func_800DF744(5, 0);
                    func_800DF744(6, 0);
                }

                if (*(u8 *) (state + 0x8E) != 0) {
                    func_800DF744(4, 1);
                } else {
                    func_800DF744(4, 0);
                }
            }

            break;

        default:
            return 0;
    }
    return 1;
}

ActorData* chevilmumbo_entrypoint_0()
{
    return &D_80804460_chevilmumbo;
}
void func_8080300C_chevilmumbo(Actor* arg0)
{
    if (arg0->unk6C_0 != 0)
    {
        arg0->unk6C_0 = _chlightfader_entrypoint_1(arg0->unk6C_0, 1.4f, 3);
    }
    func_800BBCB8(arg0->position, arg0->position, 1.0f, 0xC, &D_808044A8_chevilmumbo);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80804220_chevilmumbo);
    actor_disableCollision(arg0);
    actor_mark_delete(arg0);
}

void func_808030AC_chevilmumbo(Actor* arg0)
{
    f32 sp44;
    Actor* sp40;
    CHEVILMUMBO* sp3C;
    f32 sp30[3];
    f32 sp2C;

    sp44 = time_getDelta();
    sp40 = func_80106790(arg0->unk3C);
    sp3C = actor_getAdditionalMem(sp40, 0U);
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1U, &D_80804208_chevilmumbo);
    if (sp3C) {}
    ((f32*)arg0->actorData)[0] += (sp44 * 500.0f);
    if (arg0->unk70_10 == 1)
    {
        func_800C8E54(arg0->unk6C_0, arg0->scale * 400.0f, arg0->scale * 1000.0f);
        func_800C8E84(arg0->unk6C_0, &D_808044E4_chevilmumbo);
        func_800C8CB8(arg0->unk6C_0, arg0->position);
        if (collectable_isSpawned(0x47, TYPE_1_JIGGY) == 0)
        {
            ml_vec3f_copy(sp30, (f32*)sp40->actorData);
            sp30[1] += 100.0f;
            arg0->unk54 = func_800F1DF4(arg0->position, sp30);
            arg0->unk50 = func_800F1828(arg0->position, sp30);
            sp2C = ((f32*)arg0->actorData)[7] * func_800F1DCC(arg0->unk54, arg0->rotation[1]);
            arg0->rotation[1] += sp2C;
            arg0->rotation[0] += func_800F1DCC(arg0->unk50, arg0->rotation[0]) * ((f32*)arg0->actorData)[7];
            if (!(arg0->unk79_0))
            {
                ((f32*)arg0->actorData)[1] += sp2C > 0.0f ? sp2C : -sp2C;
                if (((f32*)arg0->actorData)[1] > 720.0f)
                {
                    _subaddiefade_entrypoint_3(arg0);
                }
            }
            if (((f32*)arg0->actorData)[2] > 0.0f)
            {
                ((f32*)arg0->actorData)[2] -= sp44;
            }
            else
            {
                ((f32*)arg0->actorData)[7] *= 0.5f;
            }
        }
        func_800EEC30((f32*)&arg0->actorData[4], arg0->rotation[0], arg0->rotation[1], ((f32*)arg0->actorData)[3]);
        if (func_8010B990(arg0, 0x400007) & 0x20) {
            func_8080300C_chevilmumbo(arg0);
        }
        ((f32*)arg0->actorData)[3] -= (200.0f * sp44);
        if (arg0->unk58 > 0.0f) {
            arg0->unk58 = arg0->unk58 - sp44;
            return;
        }
        actor_mark_delete(arg0);
    }
}

void func_80803358_chevilmumbo(Actor* arg0)
{
    if (arg0->unk6C_0 != 0)
    {
        func_800C8B84(arg0->unk6C_0);
    }
}

void func_80803388_chevilmumbo(Actor* arg0)
{
    Actor* sp34;
    CHEVILMUMBO* sp30;
    f32 sp24[3];

    sp34 = func_80106790(arg0->unk3C);
    sp30 = (CHEVILMUMBO*)actor_getAdditionalMem(sp34, 0U);
    arg0->scale = 0.4f;
    arg0->unk6C_0 = func_800C8A98();
    if (sp30->unk93 < 5)
    {
        ((f32*)arg0->actorData)[3] = 1000.0f;
    }
    else
    {
        ((f32*)arg0->actorData)[3] = 1000.0f;
    }
    arg0->unk58 = 2.5f;
    if (sp30->unk93 < 5)
    {
        ((f32*)arg0->actorData)[2] = 0.5f;
    }
    else
    {
        ((f32*)arg0->actorData)[2] = 0.25f;
    }
    if (sp30->unk93 < 5)
    {
        ((f32*)arg0->actorData)[7] = 0.7999878f;
    }
    else
    {
        ((f32*)arg0->actorData)[7] = 0.3999939f;
    }
    ml_vec3f_copy(sp24, (f32*)sp34->actorData);
    sp24[1] += 100.0f;
    arg0->rotation[1] = func_800F1DF4(arg0->position, sp24);
    arg0->rotation[0] = func_800F1828(arg0->position, sp24);
}

s32 func_808034C8_chevilmumbo(Actor* arg0, s32 eventId, s32 arg2)
{
    s32 pad2;
    s32 sp38;
    f32 sp2C[3];
    s32 pad;
    f32 sp1C[3];
    switch (eventId)
    {
        case 0x40:
            func_8080300C_chevilmumbo(arg0);
            break;
        case 0x1C:
            if (func_80106790(arg0->unk3C)->unk64_19)
            {
                return 2;
            }
            else
            {
                return 1;
            }
            break;
        case EVENT_1F_ACTOR_ONSCREEN:
            sp38 = func_801040D0();
            func_801015D0(arg0);
            func_800DF41C(sp38);
            ml_vec3f_assign_value(sp2C, ((f32*)arg0->actorData)[0], 0.0f, 0.0f);
            func_800D93A0(sp1C, sp2C);
            func_800DFF2C(sp38, 0x2A, sp1C);
            break;

        default:
            return 0;
    }
    return 1;
}

void func_808035A8_chevilmumbo(Actor* arg0, s32 arg1)
{
    arg0->rotation[0] = -arg0->rotation[0];
    func_80101970(arg0);
    func_800DF830(2);
    func_800DE448(arg0->position, arg0->rotation, arg0->scale, NULL, asset_load(0x69E));
    func_801018A4(arg0, arg1);
    arg0->rotation[0] = -arg0->rotation[0];
}

ActorData* chevilmumbo_entrypoint_1()
{
    return &D_808044F0_chevilmumbo;
}
void func_8080362C_chevilmumbo(Actor* arg0, s32 arg1)
{
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10)
    {
        case 4:
            arg0->unk64_19 = 1;
            break;
        case 2:
            arg0->unk64_16 = 1;
            arg0->unk64_19 = 1;
            break;
        case 3:
            flag_setValueFalse(FLAG3_A33_UNK);
            ml_vec3f_assign_value(arg0->position, 0.0f, 0.0f, 0.0f);
            break;

        case 1:
            flag_setValueFalse(FLAG3_A32_UNK);
            ml_vec3f_copy(arg0->position, (f32*)arg0->actorData);
            arg0->unk64_16 = 0;
            break;
    }

    arg0->unk58 = 0.0f;
}

void func_80803700_chevilmumbo(Actor* arg0)
{
    f32 sp2C;
    f32 temp_f12;
    f32 temp_f12_2;

    sp2C = time_getDelta();
    switch (arg0->unk70_10)
    {
    case 1:
        if (flag_getValue(FLAG3_A33_UNK) != 0)
        {
            func_8080362C_chevilmumbo(arg0, 2);
            return;
        }
        return;
    case 2:
        temp_f12 = arg0->unk58;
        if (temp_f12 <= 2.5f)
        {
            ml_getScaledVec3f(arg0->position, (f32*)arg0->actorData, ml_map_f(temp_f12, 0.0f, 2.5f, 1.0f, 0.0f));
            arg0->unk58 += sp2C;
            _subaddieaudioloop_entrypoint_4(arg0, &D_80804538_chevilmumbo, 1U, &D_80804234_chevilmumbo);
            return;
        }
        if (arg0->unk64_19)
        {
            func_800C4140(0x665194CCU, &D_80804538_chevilmumbo, 0x138809C4U);
            arg0->unk64_19 = 0;
        }
        func_8080362C_chevilmumbo(arg0, 3);
        return;
    case 3:
        if (flag_getValue(FLAG3_A32_UNK) != 0) {
            func_8080362C_chevilmumbo(arg0, 4);
            return;
        }
        break;
    case 4:
        temp_f12_2 = arg0->unk58;
        if (temp_f12_2 <= 3.0f) {
            ml_getScaledVec3f(arg0->position, (f32*)arg0->actorData, ml_map_f(temp_f12_2, 0.0f, 3.0f, 0.0f, 1.0f));
            arg0->unk58 += sp2C;
            _subaddieaudioloop_entrypoint_4(arg0, &D_80804538_chevilmumbo, 1U, &D_80804234_chevilmumbo);
            return;
        }
        if (arg0->unk64_19) {
            func_800C4140(0x7FEBBCCCU, &D_80804538_chevilmumbo, 0x138809C4U);
            arg0->unk64_19 = 0;
        }
        func_8080362C_chevilmumbo(arg0, 1);
        break;
    }
}

void func_80803918_chevilmumbo(s32 arg0) 
{
}
void func_80803920_chevilmumbo(Actor* arg0)
{
    ml_vec3f_assign_value((f32*)arg0->actorData, -130.0f, 0.0f, -430.0f);
    func_8080362C_chevilmumbo(arg0, 1);
}

s32 func_8080395C_chevilmumbo(s32 arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0xB)
    {
        return 3;
    }
    return 0;
}

ActorData* chevilmumbo_entrypoint_2()
{
    return &D_80804544_chevilmumbo;
}

void func_8080398C_chevilmumbo(Actor* arg0, s32 arg1)
{
    s32 pad;
    f32 sp38[3];
    CHEVILMUMBO* temp_v0;
    temp_v0 = (CHEVILMUMBO*)actor_getAdditionalMem(func_80106790(arg0->unk3C), 0U);
    ml_vec3f_copy(arg0->position, temp_v0->unk78);
    ml_vec3f_assign_value(sp38, 0.0f, 0.0f, 0.0f);
    func_800DF47C(func_801017D0, arg0);
    func_800DE448(arg0->position, sp38, arg0->scale, NULL, func_801039E4(arg0->unk0));
}

void func_80803A24_chevilmumbo(Actor* arg0, s32 arg1)
{
    f32 temp_f0;

    switch (arg1)
    {
    case 2:
        ((f32*)arg0->actorData)[4] = 0.3f;
        ((f32*)arg0->actorData)[5] = 0.0f;
        break;
    case 3:
        ((f32*)arg0->actorData)[5] = 1.0f;
        arg0->scale = 1.0f;
        ((f32*)arg0->actorData)[4] = 0.15f;
        break;
    case 4:
        arg0->scale = 1.0f;
        temp_f0 = ml_map_f(((f32*)arg0->actorData)[5], 0.0f, 1.0f, 0.0f, 0.2f);
        ((f32*)arg0->actorData)[4] = temp_f0;
        if (temp_f0 == 0.0f)
        {
            ((f32*)arg0->actorData)[4] += +0.01f;
        }
        break;
    case 5:
        ((f32*)arg0->actorData)[5] = 0.0f;
        break;
    }
    arg0->unk70_10 = arg1;
}

void func_80803B28_chevilmumbo(Actor* arg0)
{
    func_80803A24_chevilmumbo(arg0,0x2);
}

void func_80803B48_chevilmumbo(s32 arg0) 
{
}
void func_80803B50_chevilmumbo(Actor* arg0)
{

    switch (arg0->unk70_10)
    {
    case 2:
        ((f32*)arg0->actorData)[5] = ml_map_f(((f32*)arg0->actorData)[4], 0.0f, 0.3f, 1, 0.0f);
        if (timer_reachedZero(&((f32*)arg0->actorData)[4]) != 0)
        {
            func_80803A24_chevilmumbo(arg0, 3);
            return;
        }
        return;
    case 3:
        if (arg0->scale == 1.0f)
        {
            arg0->scale = 0.75f;
        }
        else
        {
            arg0->scale = 1.0f;
        }
        if (timer_reachedZero(&((f32*)arg0->actorData)[4]) != 0)
        {
            func_80803A24_chevilmumbo(arg0, 4);
            return;
        }
        break;
    case 4:
        ((f32*)arg0->actorData)[5] = ml_map_f(((f32*)arg0->actorData)[4], 0, 0.2f, 0, 1);
        if (timer_reachedZero(&((f32*)arg0->actorData)[4]) != 0)
        {
            func_80803A24_chevilmumbo(arg0, 5);
            return;
        }
        break;
    case 5:
        actor_mark_delete(arg0);
        break;
    }
}
s32 func_80803C88_chevilmumbo(Actor* arg0, s32 eventId, s32 arg2)
{
    switch (eventId)
    {
        case EVENT_1F_ACTOR_ONSCREEN:
        {
            func_800DF410((s32)ml_map_f(((f32*)arg0->actorData)[5], 0.0f, 1.0f, 0.0f, 255.0f));
            func_800DF830(2);
            break;
        }
        default:
            return 0;
    }
    return 1;
}

ActorData* chevilmumbo_entrypoint_3()
{
    return &D_8080458C_chevilmumbo;
}
