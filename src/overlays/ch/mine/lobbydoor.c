#include "ch/mine/lobbydoor.h"

void func_808000D0_chminelobbydoor(Actor *door);
void func_808000A8_chminelobbydoor(Actor* arg0);
void func_8080000C_chminelobbydoor(Actor* arg0);
s32 func_8080018C_chminelobbydoor(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808001F0_chminelobbydoor = {MARKER_0AC_DOOR, PROP_2B9_GGM_LOBBY_DOOR, ASSET_850_MODEL_GGM_ORDNANCE_STORAGE_ENTRANCE_DOOR, 4, NULL, func_808000A8_chminelobbydoor, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{16386, 2048}}, NULL, NULL, 0, 0, func_8080000C_chminelobbydoor,
    actor_new, {{-32760, 9234}}, func_8080018C_chminelobbydoor, NULL};

ActorData* chminelobbydoor_entrypoint_0(void)
{
    return &D_808001F0_chminelobbydoor;
}

void func_8080000C_chminelobbydoor(Actor* arg0)
{
    if (map_getCurrentExit() == 1 && (!collectable_isSpawned(JIGGY_F_GGM_ORDNANCE_STORAGE, TYPE_1_JIGGY) || func_8009E958() != 1)) {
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
    _chdoor_update(arg0);
}

// Picks the talk dialogs from the learned moves (bit 0 = 0x15, bit 1 = 0x1A).
void func_808000D0_chminelobbydoor(Actor *door)
{
    static subaddiedialog_UnkStruct0 D_80800238_chminelobbydoor = {0, 0x190, 0xFAA, 0xFAA, 0x101, 0x120A, 0,
                                                                   ZOOMBOX_SPRITE_3F_BULLION_BILL, 0, 0xA, 0x40, 0, 0};
    s32 moves;

    moves = ability_getValue(ABILITY_15_BREEGULL_BLASTER) ? 1 : 0;
    moves += ability_getValue(ABILITY_1A_BEAK_BAYONET) ? 2 : 0;
    switch (moves) {
        case 0:
        case 2:
            break;
        case 1:
            D_80800238_chminelobbydoor.unk4 = ASSET_F9F_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_NO_BEAK_BAYONET;
            D_80800238_chminelobbydoor.unk6 = ASSET_FA0_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_NO_BEAK_BAYONET_REMINDER;
            break;
        case 3:
            D_80800238_chminelobbydoor.unk4 = ASSET_FA1_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_INSTRUCTIONS;
            D_80800238_chminelobbydoor.unk6 = ASSET_FA1_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_INSTRUCTIONS;
    }
    _subaddiedialog_entrypoint_7(door, door->position, &D_80800238_chminelobbydoor);
}

s32 func_8080018C_chminelobbydoor(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            if (*(s16*)&arg2 == ASSET_FA1_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_INSTRUCTIONS) {
                event_sendToActor(arg0, EVENT_07_ACTIVATE, 0);
                return TRUE;
            }
            return TRUE;
    }
    return _chdoor_eventHandler(arg0, msg, arg2);
}
