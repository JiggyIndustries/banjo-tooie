#include "ch/temple/lobbydoor.h"

void func_808000E4_chtemplelobbydoor(Actor *actor);
void func_808000BC_chtemplelobbydoor(Actor* arg0);
void func_808000B4_chtemplelobbydoor(Actor *arg0);
void func_8080000C_chtemplelobbydoor(Actor* arg0);
s32 chtemplelobbydoor_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808003A0_chtemplelobbydoor = {
    MARKER_0AC_DOOR, PROP_2B5_MT_TEMPLE_LOBBY_DOOR, ASSET_849_MODEL_MT_TARGITZAN_TEMPLE_LOBBY_DOOR, 4, NULL, func_808000BC_chtemplelobbydoor, func_80105834, actor_draw, 0, 0,
    0.0f, 0, 0, {{2, 2048}}, func_808000B4_chtemplelobbydoor, NULL, 0, 0,
    func_8080000C_chtemplelobbydoor, actor_new, {{-0x8000, 9218}},
    chtemplelobbydoor_eventHandler, NULL
};

ActorData* chtemplelobbydoor_entrypoint_0(void)
{
    return &D_808003A0_chtemplelobbydoor;
}
void func_8080000C_chtemplelobbydoor(Actor* arg0)
{
    s32 lowCount;
    s32 notBanjo;

    if (map_getCurrentExit() == 1)
    {
        lowCount = collectable_getCollectedTotal(TYPE_5_JADE_TOTEM) < 0x14;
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

void func_808000B4_chtemplelobbydoor(Actor *arg0) 
{
}
void func_808000BC_chtemplelobbydoor(Actor* arg0)
{
    func_808000E4_chtemplelobbydoor(arg0);
    _chdoor_update(arg0);
}
void func_808000E4_chtemplelobbydoor(Actor *actor)
{
    static subaddiedialog_UnkStruct0 D_808003E8_chtemplelobbydoor = {0, 0x190, 0xF37, 0xF38, 0x101, 0x120A, 0,
                                                                     ZOOMBOX_SPRITE_B2_TARGITZAN, 0, 0xA, 0x40, 0, 0};

    if (ability_getValue(ABILITY_15_BREEGULL_BLASTER)) {
        D_808003E8_chtemplelobbydoor.unk4 = ASSET_F39_DIALOG_TARGITZAN_TEMPLE_DOOR_OPEN;
        D_808003E8_chtemplelobbydoor.unk6 = ASSET_F39_DIALOG_TARGITZAN_TEMPLE_DOOR_OPEN;
    }
    _subaddiedialog_entrypoint_7(actor, actor->position, &D_808003E8_chtemplelobbydoor);
}

void func_80800134_chtemplelobbydoor(Actor* arg0, s32 arg1)
{
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    *mem = 0;
    switch (map_getCurrentExit())
    {
    case 1:
        if (ability_getValue(ABILITY_15_BREEGULL_BLASTER))
        {
            if ((func_8009E958() == 1) && !flag_getAndSetValue(FLAG2_6B8_MT_TARGITZAN_TEMPLE_LOBBY_BREEGULL_BLASTER_CUTSCENE, 1))
            {
                *mem = 1;
                _capod_entrypoint_13(arg0->unk0, NULL, 3, 0x2020);
                func_800F49D4(character_getActiveIndex(), (s32 (*)()) _bsfirstp_entrypoint_18, 0);
            }
        }
        break;
    case 2:
        if (!flag_getValue(FLAG_36F_MT_TARGITZAN_DEFEATED))
        {
            func_800C9CD0(0.8f, arg0->unk0, ASSET_F50_DIALOG_TARGITZAN_COWARD, 2, NULL, ZOOMBOX_SPRITE_B2_TARGITZAN);
            _capod_entrypoint_13(arg0->unk0, NULL, 1, 0x2020);
        }
        break;
    }
}

// func_80800248_chtemplelobbydoor
s32 chtemplelobbydoor_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    u8* mem;
    s32 player;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (msg)
    {
    case EVENT_49_MAP_LOADED:
        func_80800134_chtemplelobbydoor(arg0, arg2);
        return TRUE;
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        switch (*(s16*)&arg2)
        {
        case ASSET_F39_DIALOG_TARGITZAN_TEMPLE_DOOR_OPEN:
            event_sendToActor(arg0, EVENT_07_ACTIVATE, 0);
            return TRUE;
        case ASSET_F50_DIALOG_TARGITZAN_COWARD:
            func_800F7B9C(character_getActiveIndex(), 0x73);
            func_800F7F98(character_getActiveIndex(), 0);
            _capod_entrypoint_14();
            func_800F7B9C(character_getActiveIndex(), 0x99);
            return TRUE;
        }
    case EVENT_77_PLAYER_ENTERED_FIRST_PERSON:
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
    return _chdoor_eventHandler(arg0, msg, arg2);
}
