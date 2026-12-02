#include "ch/factory/stationdoors.h"

typedef struct {
    u8 pad0[0x1C];
    f32 baseY;  /* Actor 0x34: closed height */
} StationDoorsData;

#define STATIONDOORS_DATA(a) ((StationDoorsData*)(a)->actorData)

void chfactorystationdoors_update(Actor* arg0);
void func_80800158_chfactorystationdoors(Actor* arg0, GraphicsBuffers *arg1);
void func_80800000_chfactorystationdoors(Actor* arg0);
s32 chfactorystationdoors_eventHandler(Actor* arg0, s32 msg, s32 arg2);

s16 D_80800250_chfactorystationdoors[6] = {19, SFX_5B0_DOOR_MOVE_LOOP, 2, 10, 307, 0};
s16 D_8080025C_chfactorystationdoors[6] = {19, SFX_4C7_HEAVYDOOR_SLAM, 24, 2, 0, 0};
ActorData D_80800268_chfactorystationdoors = {MARKER_164_GI_STATION_DOORS, PROP_406_GI_STATION_DOORS, ASSET_87C_MODEL_GI_ENTRANCE_DOOR, 1, NULL, chfactorystationdoors_update, func_80105834, func_80800158_chfactorystationdoors,
    0, 0, 0.0f, 0, 0, {{0, 3076}}, NULL, NULL, 0, 0, func_80800000_chfactorystationdoors,
    actor_new, {{-32768, 1026}}, chfactorystationdoors_eventHandler, NULL};

void func_80800000_chfactorystationdoors(Actor* arg0)
{
    if (!_glcutDll_entrypoint_19(0x44)) {
        if (flag_getValue(FLAG_163_GI_TRAIN_STATION_UNLOCKED)) {
            actor_mark_delete(arg0);
        } else {
            func_80101FDC(arg0, 1);
        }
    }
}

// func_80800054_chfactorystationdoors
void chfactorystationdoors_update(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 1:
            func_80103110(arg0, 0);
            break;

        case 2:
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                _subaddieaudioloop_entrypoint_2(arg0);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_8080025C_chfactorystationdoors);
                func_80101FDC(arg0, 3);
            } else {
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800250_chfactorystationdoors);
            }
            arg0->position[1] = ml_map_f(arg0->unk58, 9.0f, 0.0f, 0.0f, func_80103EF4(arg0) * 1.65f) + STATIONDOORS_DATA(arg0)->baseY;
            break;

        case 3:
            func_80103110(arg0, 0);
            break;
    }
}

void func_80800158_chfactorystationdoors(Actor* arg0, GraphicsBuffers *arg1)
{
    func_800DF500(1.07f, 1.65f, 1.0f);
    actor_draw(arg0, arg1);
}

// func_8080019C_chfactorystationdoors
s32 chfactorystationdoors_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_49_MAP_LOADED && _glcutDll_entrypoint_19(0x44)) {
        STATIONDOORS_DATA(arg0)->baseY = arg0->position[1];
        func_80101FDC(arg0, 2);
        arg0->unk58 = 9.0f;
        if (arg0->rotation[1] == 90.0f) {
            _capod_entrypoint_13(arg0->unk0, NULL, 5, 0x900);
        }
        return TRUE;
    }
    return FALSE;
}

ActorData* chfactorystationdoors_entrypoint_0(void)
{
    return &D_80800268_chfactorystationdoors;
}
