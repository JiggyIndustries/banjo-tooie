#include "ch/mole.h"

void func_80800160_chmole_overworld(Actor* arg0);
void func_808000F4_chmole_overworld(Actor* arg0);
s32 func_80800000_chmole_overworld(Actor* arg0, s32 eventId, s32 arg2);

MoveData D_80800190_chmole_overworld = {1, 0xDB8, 3499, 0xDAC, 44, 0xFF, 0x2D, 1, 0};
s32 D_808001A0_chmole_overworld[16] = {1, 0xDB90DAD, 0xDAE2DFF, 0x6E0200, 1, 0xDBA0DAF,
    0xDB02EFF, 0x13B0300, 1, 0xDBB0DB1, 0xDB22FFF, 0xC80400, 1, 0xD4B, 0x18FF, 0x550B00};
s32 D_808001E0_chmole_overworld[4] = {65, 67, 68, 66};
ActorData D_808001F0_chmole_overworld = {746, 785, 0, 1, NULL, func_80800160_chmole_overworld, NULL, func_8010A730, 0x1F4,
    0, 0.0f, 0, 0, {{8, 4}}, NULL, NULL, 0, 0, func_808000F4_chmole_overworld, func_80107C2C,
    {{-32768, 8706}}, func_80800000_chmole_overworld, NULL};

s32 func_80800000_chmole_overworld(Actor* arg0, s32 eventId, s32 arg2)
{
    switch (eventId)
    {
    case 0x2F:
    {
        if (((s16*)&arg2)[1] == 3)
        {
            inventory_addValue(D_808001E0_chmole_overworld[(s32)arg0->unk54], func_800D1A6C(D_808001E0_chmole_overworld[(s32)arg0->unk54]) - inventory_getValue(D_808001E0_chmole_overworld[(s32)arg0->unk54]));
            break;
        }
        _sumole_entrypoint_3(arg0, eventId, (s32)arg2, &D_80800190_chmole_overworld);
        return;
    }
    default:
        _sumole_entrypoint_3(arg0, eventId, (s32)arg2, &D_80800190_chmole_overworld);
        return;
    }
    return 1;
}

void func_808000F4_chmole_overworld(Actor* arg0) 
{
    _sumole_entrypoint_0(arg0, 0);
    arg0->unk74_7 = arg0->unk74_7 - 0x32;
    arg0->unk54 = arg0->unk74_7;
}

void func_80800160_chmole_overworld(Actor* arg0) {
    _sumole_entrypoint_4(arg0, &D_80800190_chmole_overworld);
}

ActorData* chmole_overworld_entrypoint_0()
{
    return &D_808001F0_chmole_overworld;
}
