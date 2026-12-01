#include "ch/smalltrexdoor.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ f32 timer;
} SmallTRexDoorData;

#define SMALLTREXDOOR_DATA(a) ((SmallTRexDoorData*)(a)->actorData)


void func_80800150_chsmalltrexdoor(Actor* arg0);
void func_80800000_chsmalltrexdoor(Actor* arg0);
s32 func_80800244_chsmalltrexdoor(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808002E0_chsmalltrexdoor = {
    MARKER_0AC_DOOR, PROP_28F_SMALL_T_REX_DOOR, ASSET_888_MODEL_TDL_SMALL_T_REX_DOOR, 1, NULL, func_80800150_chsmalltrexdoor, func_80105834, actor_draw, 0x1388,
    0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_80800000_chsmalltrexdoor, actor_new,
    {{-0x8000, 25602}}, func_80800244_chsmalltrexdoor, NULL
};

void func_80800000_chsmalltrexdoor(Actor* arg0)
{
    f32 sp44[3];
    f32 sp38[3];

    if (character_getTransform(character_getActiveIndex()) == TRANSFORM_12_T_REX_SMALL) {
        character_getCoords(character_getActiveIndex(), sp44);
        if (ml_vec3f_distance(sp44, arg0->position) < 500.0f) {
            arg0->unk64_20 = TRUE;
            func_80101FDC(arg0, 4);
        }
    }
    ml_vec3f_copy(sp44, arg0->position);
    sp44[1] += 100.0f;
    arg0->position[1] -= 100.0f;
    mapModel_intersectLine(sp44, arg0->position, sp38, 0);
    arg0->position[1] += func_80103EAC(arg0);
    _chdoormake_entrypoint_2(arg0, arg0->rotation[1] + 90.0f, 0.0f, arg0->scale * 200.0f, 10, -1);
    _chdoormake_entrypoint_5(arg0, 1.0f);
    _chdoormake_entrypoint_6(arg0, 0.5f);
    _chdoormake_entrypoint_8(arg0, 5);
}

void func_80800150_chsmalltrexdoor(Actor* arg0)
{
    f32 sp2C[3];
    f32 yaw;

    if (arg0->unk70_10 == 4 && timer_reachedZero_dupe(&SMALLTREXDOOR_DATA(arg0)->timer)) {
        character_getCoords(character_getActiveIndex(), sp2C);
        yaw = func_800F1DF4(arg0->position, sp2C);
        if (ml_vec3f_distance(sp2C, arg0->position) < 400.0f) {
            if (func_800F2094(arg0->rotation[1] - 90.0f, yaw) > 30.0f) {
                event_sendToActor(arg0, EVENT_08_DEACTIVATE, 0);
            }
        } else {
            event_sendToActor(arg0, EVENT_08_DEACTIVATE, 0);
        }
    }
    _chdoor_update(arg0);
}

s32 func_80800244_chsmalltrexdoor(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_1D_T_REX_SHORT_ROAR || msg == EVENT_1E_T_REX_LONG_ROAR) {
        if (func_800F52B8(character_getActiveIndex(), arg0->unk0) == 0x18) {
            SMALLTREXDOOR_DATA(arg0)->timer = 4.0f;
            return _chdoor_eventHandler(arg0, EVENT_07_ACTIVATE, 0);
        }
    }
    return _chdoor_eventHandler(arg0, msg, arg2);
}

ActorData* chsmalltrexdoor_entrypoint_0(void)
{
    return &D_808002E0_chsmalltrexdoor;
}
