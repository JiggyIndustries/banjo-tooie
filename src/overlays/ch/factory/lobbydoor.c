#include "ch/factory/lobbydoor.h"

void func_808000D0_chfactorylobbydoor(Actor* arg0);

void func_808000A8_chfactorylobbydoor(Actor* arg0);
void func_8080000C_chfactorylobbydoor(Actor* arg0);
s32 chfactorylobbydoor_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800160_chfactorylobbydoor = {MARKER_0AC_DOOR, PROP_2C2_GI_LOBBY_DOOR, ASSET_84F_MODEL_GI_FLOOR_4_SEWER_ENTRANCE_DOOR, 4, NULL, func_808000A8_chfactorylobbydoor, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{16384, 2048}}, NULL, NULL, 0, 0, func_8080000C_chfactorylobbydoor,
    actor_new, {{-32760, 9234}}, chfactorylobbydoor_eventHandler, NULL};
subaddiedialog_UnkStruct0 D_808001A8_chfactorylobbydoor = {0, 400, ASSET_1370_DIALOG_MR_TANNOY_CLINKERS_CAVERN_INTRO, ASSET_1370_DIALOG_MR_TANNOY_CLINKERS_CAVERN_INTRO, 256, ASSET_1223_DIALOG_NPC_REFUSE_TOO_DANGEROUS, 0, ZOOMBOX_SPRITE_A3_MR_TANNOY, 0, 10, 64, 0, 0};

ActorData* chfactorylobbydoor_entrypoint_0(void)
{
    return &D_80800160_chfactorylobbydoor;
}

void func_8080000C_chfactorylobbydoor(Actor* arg0)
{
    if (map_getCurrentExit() == 1 && (!collectable_isSpawned(JIGGY_35_GI_CLINKERS_CAVERN, TYPE_1_JIGGY) || func_8009E958() != 1)) {
        func_80101FDC(arg0, 1);
    }
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 200.0f, 8, -1)) {
        _chdoormake_entrypoint_5(arg0, 1.5f);
        _chdoormake_entrypoint_8(arg0, 5);
    }
}

void func_808000A8_chfactorylobbydoor(Actor* arg0)
{
    func_808000D0_chfactorylobbydoor(arg0);
    _chdoor_update(arg0);
}

void func_808000D0_chfactorylobbydoor(Actor* arg0)
{
    if (_subaddiedialog_entrypoint_7(arg0, arg0->position, &D_808001A8_chfactorylobbydoor)) {
        _chmrtannoy_entrypoint_0();
    }
}

// func_80800108_chfactorylobbydoor
s32 chfactorylobbydoor_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            if (*(s16*)&arg2 == ASSET_1370_DIALOG_MR_TANNOY_CLINKERS_CAVERN_INTRO) {
                event_sendToActor(arg0, EVENT_07_ACTIVATE, 0);
            }
            return TRUE;
    }
    return _chdoor_eventHandler(arg0, msg, arg2);
}
