#include "ch/amazongoldhordeofficial.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
} AmazonGoldHordeOfficialData;

typedef struct {
    /* 0x00 */ s16 bounds[4];
    /* 0x08 */ s16 target[2];
    /* 0x0C */ s16 x[15];
    /* 0x2A */ s16 z[15];
    /* 0x48 */ u8 count;
    /* 0x49 */ u8 unk49[15];
    /* 0x58 */ u8 unk58[15];
    /* 0x67 */ u8 index;
    /* 0x68 */ u8 unk68;
    /* 0x6A */ s16 unk6A;
    /* 0x6C */ SubGame game;
} AmazonGoldHordeOfficialMem;

#define GOLDHORDEOFFICIAL_DATA(a) ((AmazonGoldHordeOfficialData*)(a)->actorData)
#define GOLDHORDEOFFICIAL_MEM(a) ((AmazonGoldHordeOfficialMem*)actor_getAdditionalMem(a, 0))

void func_80800690_chamazongoldhordeofficial(Actor* arg0);
void func_80800A84_chamazongoldhordeofficial(Actor* arg0);
int func_80800C18_chamazongoldhordeofficial(void);
s32 func_80800C60_chamazongoldhordeofficial(Actor* arg0);
void func_80800CD8_chamazongoldhordeofficial(Actor* arg0, s32 arg1, s32 arg2);
void func_80800DB4_chamazongoldhordeofficial(Actor* arg0, s32 arg1);
void func_80800E18_chamazongoldhordeofficial(Actor* arg0);
void func_80800E64_chamazongoldhordeofficial(Actor* arg0);
void func_80800E94_chamazongoldhordeofficial(Actor* arg0);
int func_80800F40_chamazongoldhordeofficial(Actor* arg0, s32 x, s32 z);
void func_80801060_chamazongoldhordeofficial(Actor* arg0);

void func_80800150_chamazongoldhordeofficial(Actor* arg0);
void func_80800630_chamazongoldhordeofficial(Actor* arg0);
void func_8080000C_chamazongoldhordeofficial(Actor* arg0);
s32 func_808006F8_chamazongoldhordeofficial(Actor* arg0, s32 msg, s32 arg2);

f32 D_808011C0_chamazongoldhordeofficial[4] = {2.3e+02f, 1.5e+02f, 1e+02f, 1e+02f};
u32 D_808011D0_chamazongoldhordeofficial[4] = {0x1304BC, 0xD00D9, 0x1260016, 0x3A980000};
u32 D_808011E0_chamazongoldhordeofficial[24] = {
    0x0,        0x0,       0x3F19999A, 0x1B40001, 0x3F19999A, 0x1B40001, 0x3F19999A, 0x1B40001,
    0x40E00000, 0x1B50002, 0x3F19999A, 0x1B40001, 0x40400000, 0x1B60001, 0x40C33333, 0x3E30001,
    0x3F333333, 0x1D60001, 0x40C33333, 0x3E30001, 0x40C33333, 0x3E30001, 0x40C33333, 0x3E30001};
ActorData D_80801240_chamazongoldhordeofficial = {350, 277, 0x66B, 2, D_808011E0_chamazongoldhordeofficial, func_80800150_chamazongoldhordeofficial,
    func_80105834, func_80101870, 0, 0, 2.0f, 0, 0, {{0, 352}}, func_80800630_chamazongoldhordeofficial,
    NULL, 0x84, 0, func_8080000C_chamazongoldhordeofficial, func_80107C2C, {{-32768,
    130}}, func_808006F8_chamazongoldhordeofficial, 0, 0};
u32 D_80801288_chamazongoldhordeofficial[3] = {0x1304B8, 0x167FF8, 0};
u32 D_80801294_chamazongoldhordeofficial[3] = {0x1304B9, 0x167FF8, 0};
u32 D_808012A0_chamazongoldhordeofficial[7] = {0x3E99999A, 0x3EBC6A7F, 0x3EE353F8, 0x3F051EB8, 0x3F19999A, 0x3F2B851F, 0xBF800000};
u32 D_808012BC_chamazongoldhordeofficial[5] = {0x3EBAE148, 0x3EE66666, 0x3F08F5C3, 0x3F1EB852, 0xBF800000};
s16 D_808012D0_chamazongoldhordeofficial[6] = {4, 5, 4, 5, 4, 5};
f32 D_808012DC_chamazongoldhordeofficial[6] = {0.33f, 0.4f, 0.478f, 0.55f, 0.63f, 0.7f};
s16 D_808012F4_chamazongoldhordeofficial[4] = {1626, 1627, 1628, -1};
s32 D_808012FC_chamazongoldhordeofficial[10] = {0x210001B, 0xF7CCF7CC, 0x2A0300, 0x3000300, 0x3000015, 0x20002, 0x70002, 0x50000, 0x40099, 0};
s32 D_80801324_chamazongoldhordeofficial[7] = {500, 3887, 513, 0xF580000, 0x310000, 0xC0000, 0x7000000};
s32 D_80801340_chamazongoldhordeofficial[7] = {0x5A01F4, 3886, 513, 0x12080000, 0x310000, 0xC0000, 0};
u32 D_8080135C_chamazongoldhordeofficial[3] = {0x3ED70A3D, 0x3F6B851F, 0xBF800000};
u32 D_80801368_chamazongoldhordeofficial[6] = {0x3E4CCCCD, 0x3EAE147B, 0x3EF5C28F, 0x3F23D70A, 0x3F4CCCCD, 0xBF800000};
s32 D_80801380_chamazongoldhordeofficial[4] = {0x130612, 0xD010C, 0x1260000, 0};

ActorData* chamazongoldhordeofficial_entrypoint_0()
{
    return &D_80801240_chamazongoldhordeofficial;
}
void func_8080000C_chamazongoldhordeofficial(Actor* arg0)
{
    Prop* props[15];
    AmazonGoldHordeOfficialMem* mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    func_8010A3E8(arg0, 0.65f);
    _subaddieDll_entrypoint_10(0x125, mem->bounds);
    mem->target[0] = -999;
    mem->unk6A = 1;
    mem->count = _gccubesearch_entrypoint_9(0x122, props, 15);
    for (i = 0; i < mem->count; i++)
    {
        mem->x[i] = props[i]->position[0];
        mem->z[i] = props[i]->position[2];
        mem->unk49[i] = props[i]->unk6_7;
        mem->unk58[i] = props[i]->FlagOrRotation / 2;
    }
    func_80800DB4_chamazongoldhordeofficial(arg0, -1);
    _gspropctrl_entrypoint_11(_gccubesearch_entrypoint_1(0x127, arg0->position), GOLDHORDEOFFICIAL_DATA(arg0)->unk0);
    _susubgame_entrypoint_0(arg0, &GOLDHORDEOFFICIAL_MEM(arg0)->game, 0);
    _susubgame_entrypoint_12(&GOLDHORDEOFFICIAL_MEM(arg0)->game, D_808011C0_chamazongoldhordeofficial);
}

void func_80800150_chamazongoldhordeofficial(Actor* arg0)
{
    AmazonGoldHordeOfficialMem* mem;
    s32 character;
    f32 pos[3];
    f32 pos2[3];

    mem = actor_getAdditionalMem(arg0, 0);
    _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    _sudeflect_entrypoint_0(arg0->position, 150.0f, 150.0f, 0xA);
    switch (arg0->unk70_10)
    {
    case 1:
        func_80800E64_chamazongoldhordeofficial(arg0);
        if (mem->target[0] == -999)
        {
            _subaddieDll_entrypoint_12(mem->bounds, mem->target);
        }
        if (func_80800F40_chamazongoldhordeofficial(arg0, mem->target[0], mem->target[1]))
        {
            func_80800E18_chamazongoldhordeofficial(arg0);
        }
        func_80800C60_chamazongoldhordeofficial(arg0);
        break;
    case 2:
        func_80800E64_chamazongoldhordeofficial(arg0);
        if (func_80800F40_chamazongoldhordeofficial(arg0, mem->x[mem->index], mem->z[mem->index]))
        {
            func_80102424(arg0, 3);
        }
        func_80800C60_chamazongoldhordeofficial(arg0);
        break;
    case 3:
        func_80800E64_chamazongoldhordeofficial(arg0);
        func_80102924(arg0, mem->unk58[mem->index] * 2);
        func_80102B2C(arg0, time_getDelta() * 180.0f);
        if (func_80102CF4(arg0, 10.0f))
        {
            func_80102424(arg0, 4);
        }
        func_80800C60_chamazongoldhordeofficial(arg0);
        break;
    case 4:
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801288_chamazongoldhordeofficial, D_808012A0_chamazongoldhordeofficial);
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801294_chamazongoldhordeofficial, D_808012BC_chamazongoldhordeofficial);
        func_80800A84_chamazongoldhordeofficial(arg0);
        if (func_80101DDC(arg0))
        {
            func_80102424(arg0, 5);
        }
        func_80800C60_chamazongoldhordeofficial(arg0);
        break;
    case 5:
        func_80800E64_chamazongoldhordeofficial(arg0);
        func_80102924(arg0, mem->unk58[mem->index] * 2 + mem->unk6A * 120);
        func_80102B2C(arg0, time_getDelta() * 630.0f);
        if (func_80102CF4(arg0, 10.0f))
        {
            mem->unk6A = (mem->unk6A == 1) ? -1 : 1;
            func_80102424(arg0, 1);
        }
        func_80800C60_chamazongoldhordeofficial(arg0);
        break;
    case 6:
        func_80800C60_chamazongoldhordeofficial(arg0);
        func_80800E94_chamazongoldhordeofficial(arg0);
        break;
    case 7:
        func_8010CEAC(arg0);
        break;
    case 9:
        func_8010CEAC(arg0);
        break;
    case 10:
        character = character_getActiveIndex();
        func_8010CEAC(arg0);
        if (!arg0->unk64_19 && func_800F5F7C(character) < 10.0f && func_800F56AC(character) != 0x12 && character_includedInTransformMask(character, ALLOW_BK))
        {
            ml_vec3f_getVecFromYaw(pos, func_8010CD28(arg0), 400.0f);
            ml_vec3f_add(pos, arg0->position);
            func_8008F8B0();
            func_8008F904(func_8010D5DC, (s32)arg0->unk0);
            func_8008F8D8(1);
            func_8008F990((s32)pos, 300.0f);
            _susubgame_entrypoint_6(arg0, &GOLDHORDEOFFICIAL_MEM(arg0)->game, 0x12, 0x60, NULL);
            func_80102424(arg0, 7);
            arg0->unk64_19 = 1;
        }
        break;
    case 11:
        func_8010CEAC(arg0);
        func_80800E94_chamazongoldhordeofficial(arg0);
        func_800902E4(arg0->position, 500.0f, 0x1D9, &arg0);
        if (func_8008FE14() == 0x1D9 && func_80090818())
        {
            ml_vec3f_getVecFromYaw(pos2, func_8010CD28(arg0), 200.0f);
            ml_vec3f_add(pos2, arg0->position);
            func_80090768(pos2);
            flag_setValueTrue(FLAG_05A_PHYSICAL_MT_GoldRelicReturned);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xF2D, 0xE, arg0->position, 0x31);
            func_80102424(arg0, 6);
        }
        break;
    }
}

void func_80800630_chamazongoldhordeofficial(Actor* arg0)
{
    _suexpression_entrypoint_8(arg0, 1);
    if (_susubgame_entrypoint_2(arg0, &GOLDHORDEOFFICIAL_MEM(arg0)->game))
    {
        _susubgame_entrypoint_4(arg0, &GOLDHORDEOFFICIAL_MEM(arg0)->game);
    }
}

void func_80800690_chamazongoldhordeofficial(Actor* arg0)
{
    Prop* prop;

    prop = _gccubesearch_entrypoint_15(arg0->unk6C_9, arg0->unk6C_21, arg0->position);
    _gspropctrl_entrypoint_11(prop, arg0->position);
    arg0->rotation[1] = _gspropctrl_entrypoint_12(prop);
}

s32 func_808006F8_chamazongoldhordeofficial(Actor* arg0, s32 msg, s32 arg2)
{
    f32 rotation[3];
    f32 pos[3];

    switch (msg)
    {
    case 0x3D:
        func_80801060_chamazongoldhordeofficial(arg0);
        return TRUE;
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        func_80800CD8_chamazongoldhordeofficial(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return TRUE;
    case 0xB:
        if (arg2 == 4)
        {
            _capod_entrypoint_14();
            _glcutDll_entrypoint_6(0x119, 0x34);
            return 4;
        }
        return 3;
    case 0x52:
        ml_vec3f_assign_value(rotation, 0.0f, func_8010CD28(arg0), 0.0f);
        _gcdialogcamera_entrypoint_3(D_808011C0_chamazongoldhordeofficial, arg0->scale);
        _gcdialogcamera_entrypoint_5(rotation);
        return TRUE;
    case 0x57:
        return _susubgame_entrypoint_3(arg0, &GOLDHORDEOFFICIAL_MEM(arg0)->game, arg2 & 0xFFFF, (u32)(arg2 & 0xFFFF0000) >> 0x10);
    case EVENT_95_ACTOR_SPAWNED:
        _suexpression_entrypoint_7(arg0, 1, 0x31);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 80.0f, 10.0f);
        if (flag_getValue(FLAG_05A_PHYSICAL_MT_GoldRelicReturned) || _glcutDll_entrypoint_20())
        {
            func_80102424(arg0, 6);
            if (!_glcutDll_entrypoint_20())
            {
                func_80108B04(arg0, 0);
            }
            if (!flag_getValue(FLAG_59C_PHYSICAL_MT_TreasureChamberOpen_Top) && !_glcutDll_entrypoint_20())
            {
                _susubgame_entrypoint_5(arg0, &GOLDHORDEOFFICIAL_MEM(arg0)->game, 3, 1, 0x2000);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0xF59, 0xE, arg0->position, 0x31);
            }
        }
        else if (func_80800C18_chamazongoldhordeofficial() && activePlayer_getTransformation() == TRANSFORM_1_BK)
        {
            func_80800690_chamazongoldhordeofficial(arg0);
            func_80102424(arg0, 10);
        }
        else if (func_800EA090() == 1 && !flag_getValue(FLAG_59C_PHYSICAL_MT_TreasureChamberOpen_Top) && activePlayer_getTransformation() == TRANSFORM_1_BK)
        {
            func_80800690_chamazongoldhordeofficial(arg0);
            ml_vec3f_getVecFromYaw(pos, arg0->rotation[1], 300.0f);
            ml_vec3f_add(pos, arg0->position);
            func_8008F8B0();
            func_8008F904(func_8010D5DC, (s32)arg0->unk0);
            func_8008F8D8(1);
            func_8008F990((s32)pos, 300.0f);
            _susubgame_entrypoint_6(arg0, &GOLDHORDEOFFICIAL_MEM(arg0)->game, 0xF, 0x60, NULL);
            func_80102424(arg0, 9);
        }
        else
        {
            func_80800E18_chamazongoldhordeofficial(arg0);
        }
        break;
    case 0x32:
        func_800904C8(0x8D);
        if (arg0->unk70_10 == 9)
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xF0D, 0xE, arg0->position, 0x31);
            return TRUE;
        }
        func_80102424(arg0, 0xB);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void func_80800A84_chamazongoldhordeofficial(Actor* arg0)
{
    f32 yaw[2];
    f32 pos[3];
    u32 i;
    s32 fx;

    if (arg0->unk7C_12)
    {
        for (i = 0; i < 6; i++)
        {
            if (func_80101E14(arg0, D_808012DC_chamazongoldhordeofficial[i]))
            {
                _subaddieskeleton_entrypoint_2(arg0->unk0, D_808012D0_chamazongoldhordeofficial[i], pos);
                yaw[0] = ml_normalizeAngle_f(arg0->rotation[1] + 180.0f - 45.0f);
                yaw[1] = ml_normalizeAngle_f(yaw[0] + 90.0f);
                for (i = 0; D_808012F4_chamazongoldhordeofficial[i] != -1; i++)
                {
                    fx = func_800BABB8(0, pos, NULL, 1.0f, D_808012FC_chamazongoldhordeofficial);
                    func_800BA994((unkStruct800BA198*)fx, 0x118, yaw[0], 0x258, 0x140, yaw[1], 0x320);
                    func_800BA670((unkStruct800BA198*)fx, D_808012F4_chamazongoldhordeofficial[i]);
                    func_800BA22C(fx, 2);
                }
                return;
            }
        }
    }
}

int func_80800C18_chamazongoldhordeofficial(void)
{
    return func_800F640C(character_getActiveIndex(), 0x1D9) || func_8008FE14() == 0x1D9;
}

s32 func_80800C60_chamazongoldhordeofficial(Actor* arg0)
{
    if (func_800F56AC(character_getActiveIndex()) == 0x12)
    {
        return FALSE;
    }
    if (flag_getValue(FLAG_05A_PHYSICAL_MT_GoldRelicReturned))
    {
        return _subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, D_80801340_chamazongoldhordeofficial);
    }
    return _subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, D_80801324_chamazongoldhordeofficial);
}

void func_80800CD8_chamazongoldhordeofficial(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0xF2D:
        _susubgame_entrypoint_4(arg0, &GOLDHORDEOFFICIAL_MEM(arg0)->game);
        collectable_spawnItem(MT_TREASURE_CHAMBER, TYPE_1_JIGGY, NULL, 1, NULL);
        _capod_entrypoint_13(arg0->unk0, NULL, 4, 0x2830);
        break;
    case 0xF0D:
    case 0xF59:
        _susubgame_entrypoint_4(arg0, &GOLDHORDEOFFICIAL_MEM(arg0)->game);
        flag_setValueTrue(FLAG_59C_PHYSICAL_MT_TreasureChamberOpen_Top);
        _glcutDll_entrypoint_6(0xB8, 0xD);
        break;
    case 0xF2E:
        break;
    default:
        func_80800E18_chamazongoldhordeofficial(arg0);
        break;
    }
}

void func_80800DB4_chamazongoldhordeofficial(Actor* arg0, s32 arg1)
{
    AmazonGoldHordeOfficialMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    do
    {
        mem->index = rand_iBounded(0, mem->count - 1);
    } while (arg1 == mem->index);
    GOLDHORDEOFFICIAL_DATA(arg0)->unkC = 700.0f;
}

void func_80800E18_chamazongoldhordeofficial(Actor* arg0)
{
    AmazonGoldHordeOfficialMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80800DB4_chamazongoldhordeofficial(arg0, mem->index);
    func_80102424(arg0, 2);
    mem->target[0] = -999;
}

void func_80800E64_chamazongoldhordeofficial(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808011D0_chamazongoldhordeofficial, D_8080135C_chamazongoldhordeofficial);
}

void func_80800E94_chamazongoldhordeofficial(Actor* arg0)
{
    AmazonGoldHordeOfficialMem* mem;

    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808011D0_chamazongoldhordeofficial, D_80801368_chamazongoldhordeofficial);
    if (func_80101E14(arg0, 0.5f))
    {
        mem = actor_getAdditionalMem(arg0, 0);
        mem->unk68++;
        if (mem->unk68 > (_glcutDll_entrypoint_20() ? 1 : 5))
        {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801380_chamazongoldhordeofficial);
            mem->unk68 = 0;
        }
    }
}

int func_80800F40_chamazongoldhordeofficial(Actor* arg0, s32 x, s32 z)
{
    f32 target[3];
    f32 speed;
    s32 inRange;

    target[0] = x;
    target[1] = arg0->position[1];
    target[2] = z;
    if (func_800F0064(arg0->position, 200.0f, target))
    {
        speed = time_getDelta() * 630.0f;
    }
    else
    {
        speed = time_getDelta() * 180.0f;
    }
    func_80102924(arg0, func_80102D78(arg0, target));
    func_80102B2C(arg0, speed);
    inRange = func_800F0064(arg0->position, 80.0f, target);
    if (!inRange)
    {
        func_8010B990(arg0, 0x201005);
    }
    return func_80102CF4(arg0, 10.0f) && inRange;
}

void func_80801060_chamazongoldhordeofficial(Actor* arg0)
{
    f32 pos[3];
    Actor* other;

    ml_vec3f_getVecFromYaw(pos, arg0->rotation[1], 200.0f);
    ml_vec3f_add(pos, arg0->position);
    other = func_80108528(0x1D9, pos, 0, &arg0);
    other->rotation[1] = func_800F1DCC(arg0->rotation[1], 180.0f);
}
