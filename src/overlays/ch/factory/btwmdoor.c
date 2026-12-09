#include "ch/factory/btwmdoor.h"

typedef struct {
    u8 pad0[0xC];
    f32 timer;
    u8 pad10[0xC];
    f32 baseY;
} BtwmDoorData;

#define BTWMDOOR_DATA(a) ((BtwmDoorData*)(a)->actorData)

void func_80800068_chfactorybtwmdoor(Actor* arg0);
void func_80800000_chfactorybtwmdoor(Actor* arg0);

s16 D_80800320_chfactorybtwmdoor[6] = {19, SFX_528_UNKNOWN, 10, 192, 0, 0};
s16 D_8080032C_chfactorybtwmdoor[6] = {19, SFX_4A0_METAL_BREAK, 10, 153, 0, 0};
s16 D_80800338_chfactorybtwmdoor[6] = {19, SFX_4CE_SLAM, 22, 32000, 0, 0};
ActorData D_80800344_chfactorybtwmdoor = {MARKER_11E_GI_BTWM_DOOR, PROP_3F7_GI_BTWM_DOOR, ASSET_70C_MODEL_GI_WASHING_MACHINE_DOOR, 1, NULL, func_80800068_chfactorybtwmdoor, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{16384, 3073}}, NULL, NULL, 0, 0, func_80800000_chfactorybtwmdoor,
    actor_new, {{-32760, 1042}}, NULL, NULL};

void func_80800000_chfactorybtwmdoor(Actor* arg0)
{
    BTWMDOOR_DATA(arg0)->baseY = arg0->position[1];
    if (func_8010C500(arg0) && character_includedInTransformMask(character_getActiveIndex(), ALLOW_WASHINGMACHINE)) {
        arg0->unk58 = 3.0f;
    } else {
        arg0->unk58 = 0.0f;
    }
}

void func_80800068_chfactorybtwmdoor(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 1:
            if (timer_reachedZero_dupe(&BTWMDOOR_DATA(arg0)->timer)) {
                BTWMDOOR_DATA(arg0)->timer = 0.5f;
                if (func_8010C500(arg0) && arg0->unk58 != 3.0f) {
                    if (character_includedInTransformMask(character_getActiveIndex(), ALLOW_WASHINGMACHINE)) {
                        if (!arg0->unk74_30) {
                            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1336_DIALOG_MR_TANNOY_WASHING_MACHINE_DOOR_GRANTED, 7, arg0->position, ZOOMBOX_SPRITE_A3_MR_TANNOY);
                            arg0->unk74_30 = TRUE;
                            _chmrtannoy_entrypoint_0();
                        }
                        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800338_chfactorybtwmdoor);
                        func_80101FDC(arg0, 2);
                    } else if (!arg0->unk74_29) {
                        _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1335_DIALOG_MR_TANNOY_WASHING_MACHINE_DOOR_DENIED, 7, arg0->position, ZOOMBOX_SPRITE_A3_MR_TANNOY);
                        arg0->unk74_29 = TRUE;
                        _chmrtannoy_entrypoint_0();
                    }
                } else if ((!func_8010C500(arg0) || !character_includedInTransformMask(character_getActiveIndex(), ALLOW_WASHINGMACHINE)) && arg0->unk58 != 0.0f) {
                    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800338_chfactorybtwmdoor);
                    func_80101FDC(arg0, 3);
                }
            }
            break;

        case 2:
            if (timer_reachedValueInc(&arg0->unk58, 3.0f)) {
                BTWMDOOR_DATA(arg0)->timer = 0.5f;
                _subaddieaudioloop_entrypoint_2(arg0);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_8080032C_chfactorybtwmdoor);
                func_80101FDC(arg0, 1);
            } else {
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800320_chfactorybtwmdoor);
            }
            break;

        case 3:
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                BTWMDOOR_DATA(arg0)->timer = 0.5f;
                _subaddieaudioloop_entrypoint_2(arg0);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_8080032C_chfactorybtwmdoor);
                func_80101FDC(arg0, 1);
            } else {
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800320_chfactorybtwmdoor);
            }
            break;
    }
    arg0->position[1] = ml_map_f(arg0->unk58, 0.0f, 3.0f, 0.0f, func_80103EF4(arg0)) + BTWMDOOR_DATA(arg0)->baseY;
}

ActorData* chfactorybtwmdoor_entrypoint_0(void)
{
    return &D_80800344_chfactorybtwmdoor;
}
