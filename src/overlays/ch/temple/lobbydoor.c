#include "ch/temple/lobbydoor.h"

extern s32 D_808003E8_chtemplelobbydoor[];
extern s16 D_808003EC_chtemplelobbydoor;
extern s16 D_808003EE_chtemplelobbydoor;

void func_808000E4_chtemplelobbydoor(s32 actor);
void func_808000BC_chtemplelobbydoor(Actor* arg0);
void func_808000B4_chtemplelobbydoor(s32 arg0);
void func_8080000C_chtemplelobbydoor(Actor* arg0);
s32 func_80800248_chtemplelobbydoor(Actor* arg0, s32 msg, s32 arg2);

void *D_808003A0_chtemplelobbydoor = (void *) 0x00AC02B5;
static u32 D_808003A0_chtemplelobbydoor_rest[17] = {0x8490004,
                                                    0x0,
                                                    (u32) func_808000BC_chtemplelobbydoor,
                                                    (u32) func_80105834,
                                                    (u32) func_80101870,
                                                    0x0,
                                                    0x0,
                                                    0x0,
                                                    0x20800,
                                                    (u32) func_808000B4_chtemplelobbydoor,
                                                    0x0,
                                                    0x0,
                                                    (u32) func_8080000C_chtemplelobbydoor,
                                                    (u32) func_80107C2C,
                                                    0x80002402,
                                                    (u32) func_80800248_chtemplelobbydoor,
                                                    0x0};

ActorData* chtemplelobbydoor_entrypoint_0()
{
    return &D_808003A0_chtemplelobbydoor;
}
void func_8080000C_chtemplelobbydoor(Actor* arg0)
{
    s32 lowCount;
    s32 notBanjo;

    if (func_800EA090() == 1)
    {
        lowCount = func_800D035C(5) < 0x14;
        notBanjo = character_getTransform(0) != TRANSFORM_1_BK;
        if (lowCount || notBanjo)
        {
            func_80101FDC(arg0, 1);
        }
    }
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 180.0f, 8, -1))
    {
        _chdoormake_entrypoint_5(arg0, 1.5f);
        _chdoormake_entrypoint_8(arg0, 5);
    }
}

void func_808000B4_chtemplelobbydoor(s32 arg0) 
{
}
void func_808000BC_chtemplelobbydoor(Actor* arg0)
{
    func_808000E4_chtemplelobbydoor(arg0);
    _chdoor_entrypoint_0(arg0);
}
void func_808000E4_chtemplelobbydoor(s32 actor)
{
    static struct {
        s32 w;
        s16 a;
        u16 b;
        s16 rest[16];
    } D_808003E8_chtemplelobbydoor = {0x190, 0xF37, 0xF38, 0,   0x101, 0x120A,
                                      0,     0xB2,  0,     0xA, 0x4000};

    if (ability_getValue(0x15)) {
        D_808003E8_chtemplelobbydoor.a = 0xF39;
        D_808003E8_chtemplelobbydoor.b = 0xF39;
    }
    _subaddiedialog_entrypoint_7(actor, actor + 4, &D_808003E8_chtemplelobbydoor);
}

void func_80800134_chtemplelobbydoor(Actor* arg0, s32 arg1)
{
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    *mem = 0;
    switch (func_800EA090())
    {
    case 1:
        if (ability_getValue(ABILITY_15_BREEGULL_BLASTER))
        {
            if ((func_8009E958() == 1) && !func_800DA9E4(FLAG2_6B8_UNK, 1))
            {
                *mem = 1;
                _capod_entrypoint_13(arg0->unk0, NULL, 3, 0x2020);
                func_800F49D4(character_getActiveIndex(), _bsfirstp_entrypoint_18, 0);
            }
        }
        break;
    case 2:
        if (!flag_getValue(FLAG_36F_UNK))
        {
            func_800C9CD0(0.8f, arg0->unk0, 0xF50, 2, NULL, 0xB2);
            _capod_entrypoint_13(arg0->unk0, NULL, 1, 0x2020);
        }
        break;
    }
}

s32 func_80800248_chtemplelobbydoor(Actor* arg0, s32 msg, s32 arg2)
{
    u8* mem;
    s32 player;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (msg)
    {
    case 0x49:
        func_80800134_chtemplelobbydoor(arg0, arg2);
        return TRUE;
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        switch (*(s16*)&arg2)
        {
        case 0xF39:
            event_sendToActor(arg0, 7, 0);
            return TRUE;
        case 0xF50:
            func_800F7B9C(character_getActiveIndex(), 0x73);
            func_800F7F98(character_getActiveIndex(), 0);
            _capod_entrypoint_14();
            func_800F7B9C(character_getActiveIndex(), 0x99);
            return TRUE;
        }
    case 0x77:
        if (*mem == 1)
        {
            player = arg2;
            *mem = 0;
            func_800F7B9C(player, 0x73);
            _capod_entrypoint_14();
            func_800F7B9C(character_getActiveIndex(), 0x99);
            return TRUE;
        }
        break;
    }
    return _chdoor_entrypoint_1(arg0, msg, arg2);
}
