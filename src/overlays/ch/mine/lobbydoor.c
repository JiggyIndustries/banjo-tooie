#include "ch/mine/lobbydoor.h"

extern s32 D_80800238_chminelobbydoor;
extern s16 D_8080023C_chminelobbydoor;
extern u16 D_8080023E_chminelobbydoor;

void func_808000D0_chminelobbydoor(Actor *door);
void func_808000A8_chminelobbydoor(Actor* arg0);
void func_8080000C_chminelobbydoor(Actor* arg0);
s32 func_8080018C_chminelobbydoor(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808001F0_chminelobbydoor = {172, 697, 0x850, 4, NULL, func_808000A8_chminelobbydoor, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{16386, 2048}}, NULL, NULL, 0, 0, func_8080000C_chminelobbydoor,
    func_80107C2C, {{-32760, 9234}}, func_8080018C_chminelobbydoor, 0, 0};

ActorData* chminelobbydoor_entrypoint_0()
{
    return &D_808001F0_chminelobbydoor;
}

void func_8080000C_chminelobbydoor(Actor* arg0)
{
    if (func_800EA090() == 1 && (!collectable_isSpawned(0xF, TYPE_1_JIGGY) || func_8009E958() != 1)) {
        func_80101FDC(arg0, 1);
    }
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 200.0f, 8, -1)) {
        _chdoormake_entrypoint_5(arg0, 1.5f);
        _chdoormake_entrypoint_8(arg0, 0xE);
    }
}

void func_808000A8_chminelobbydoor(Actor* arg0)
{
    func_808000D0_chminelobbydoor(arg0);
    _chdoor_entrypoint_0(arg0);
}

// Picks the talk dialogs from the learned moves (bit 0 = 0x15, bit 1 = 0x1A).
void func_808000D0_chminelobbydoor(Actor *door)
{
    static struct {
        s32 w;
        s16 a;
        u16 b;
        s16 rest[16];
    } D_80800238_chminelobbydoor = {0x190, 0xFAA, 0xFAA, 0, 0x101, 0x120A, 0, 0x3F, 0, 0xA, 0x4000};
    s32 moves;

    moves = ability_getValue(0x15) ? 1 : 0;
    moves += ability_getValue(0x1A) ? 2 : 0;
    switch (moves) {
        case 0:
        case 2:
            break;
        case 1:
            D_80800238_chminelobbydoor.a = 0xF9F;
            D_80800238_chminelobbydoor.b = 0xFA0;
            break;
        case 3:
            D_80800238_chminelobbydoor.a = 0xFA1;
            D_80800238_chminelobbydoor.b = 0xFA1;
    }
    _subaddiedialog_entrypoint_7(door, door->position, &D_80800238_chminelobbydoor);
}

s32 func_8080018C_chminelobbydoor(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x2E:
            if (*(s16*)&arg2 == 0xFA1) {
                event_sendToActor(arg0, 7, 0);
                return TRUE;
            }
            return TRUE;
    }
    return _chdoor_entrypoint_1(arg0, msg, arg2);
}
