#include "ch/vandoor.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 padC;
    /* 0x10 */ f32 unk10[3];
} VanDoorData;

#define VANDOOR_DATA(a) ((VanDoorData*)((a)->actorData))

void func_80800388_chvandoor(Actor* arg0, s32 state);
s32 func_8080044C_chvandoor(Actor* arg0);

void func_80800104_chvandoor(Actor* arg0);
void func_8080000C_chvandoor(Actor* arg0);
s32 func_80800280_chvandoor(Actor* arg0, s32 msg, s32 arg2);

Actor* B_80800690_chvandoor[8];
ActorData D_80800640_chvandoor = {MARKER_0AC_DOOR, PROP_3CC_VAN_DOOR, ASSET_7A5_MODEL_WW_VAN_DOOR, 1, NULL, func_80800104_chvandoor, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{16384, 2048}}, NULL, NULL, 0, 0, func_8080000C_chvandoor,
    actor_new, {{-32768, 11282}}, func_80800280_chvandoor, NULL};
s16 D_80800688_chvandoor[4] = {19, SFX_507_UNKNOWN, 0, 0};

ActorData* chvandoor_entrypoint_0(void)
{
    return &D_80800640_chvandoor;
}
void func_8080000C_chvandoor(Actor* arg0)
{
    s32 flag;

    flag = arg0->unk74_7 + 0xA08;
    ml_vec3f_copy(VANDOOR_DATA(arg0)->unk0, arg0->position);
    ml_vec3f_copy(VANDOOR_DATA(arg0)->unk10, arg0->position);
    VANDOOR_DATA(arg0)->unk10[1] += arg0->scale * 300.0f;
    arg0->unk50s = flag;
    if (!character_includedInTransformMask(character_getActiveIndex(), ALLOW_VAN)) {
        flag_setValueFalse(flag);
    }
    if (flag_getValue(flag)) {
        func_80800388_chvandoor(arg0, 3);
        ml_vec3f_copy(arg0->position, VANDOOR_DATA(arg0)->unk10);
    } else {
        func_80800388_chvandoor(arg0, 1);
    }
    func_8010A800(arg0, 0);
    if (map_getCurrent() == MAP_E7_WW_INFERNO) {
        _subaddieDll_entrypoint_0(arg0);
    }
}

void func_80800104_chvandoor(Actor* arg0)
{
    s32 moving;
    s32 done;
    s32 pad;
    s32 done2;

    moving = FALSE;
    switch (arg0->unk70_10) {
        case 1:
            break;

        case 2:
            done = timer_reachedZero(&arg0->unk58);
            ml_vec3f_interpolate(arg0->position, VANDOOR_DATA(arg0)->unk0, VANDOOR_DATA(arg0)->unk10, ml_map_f(arg0->unk58, 0.0f, 2.0f, 1.0f, 0.0f));
            if (done) {
                func_80800388_chvandoor(arg0, 3);
            }
            moving = !done;
            break;

        case 3:
            if (func_8080044C_chvandoor(arg0)) {
                event_sendToActorsOfType(PROP_3CC_VAN_DOOR, EVENT_08_DEACTIVATE, arg0->unk74_7);
            }
            break;

        case 4:
            done2 = timer_reachedZero(&arg0->unk58);
            ml_vec3f_interpolate(arg0->position, VANDOOR_DATA(arg0)->unk0, VANDOOR_DATA(arg0)->unk10, ml_map_f(arg0->unk58, 0.0f, 2.0f, 0.0f, 1.0f));
            if (done2) {
                func_80800388_chvandoor(arg0, 1);
            }
            moving = !done2;
            break;
    }
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, moving, D_80800688_chvandoor);
}

s32 func_80800280_chvandoor(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];

    switch (msg) {
        case EVENT_19_VAN_HORN:
            if (arg0->unk70_10 == 1) {
                character_getCoords(arg2, pos);
                if (ml_vec3f_distance_sq(pos, arg0->position) < 250000.0f) {
                    event_sendToActorsOfType(PROP_3CC_VAN_DOOR, EVENT_07_ACTIVATE, arg0->unk74_7);
                }
            }
            break;

        case EVENT_07_ACTIVATE:
            if (arg2 != arg0->unk74_7) {
                return FALSE;
            }
            func_80800388_chvandoor(arg0, 2);
            break;

        case EVENT_08_DEACTIVATE:
            if (arg2 != arg0->unk74_7) {
                return FALSE;
            }
            func_80800388_chvandoor(arg0, 4);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800388_chvandoor(Actor* arg0, s32 state)
{
    func_80101FDC(arg0, state);
    switch (state) {
        case 1:
            func_80103110(arg0, 0);
            flag_setValueFalse(arg0->unk50s);
            break;

        case 2:
            func_80103110(arg0, 1);
            arg0->unk58 = 2.0f;
            flag_setValueTrue(arg0->unk50s);
            break;

        case 3:
            func_80103110(arg0, 1);
            break;

        case 4:
            arg0->unk58 = 2.0f;
            break;
    }
}

s32 func_8080044C_chvandoor(Actor* arg0)
{
    f32 pos[3];
    Actor* door;
    s32 iter;
    Actor* tmp;
    s32 player;
    s32 count;
    s32 i;
    s32 j;

    player = func_8010D290(0x10000);
    count = 0;
    if (player == -1) {
        return FALSE;
    }
    character_getCoords(player, pos);
    for (door = _subaddiefind_entrypoint_2(PROP_3CC_VAN_DOOR, &iter); door != NULL; door = _subaddiefind_entrypoint_3(PROP_3CC_VAN_DOOR, &iter)) {
        if (arg0->unk74_7 == door->unk74_7) {
            B_80800690_chvandoor[count++] = door;
        }
    }
    for (i = 1; i < count; i++) {
        for (j = i; j > 0 && ml_vec3f_distance_sq(B_80800690_chvandoor[j]->position, pos) < ml_vec3f_distance_sq(B_80800690_chvandoor[j - 1]->position, pos); j--) {
            tmp = B_80800690_chvandoor[j];
            B_80800690_chvandoor[j] = B_80800690_chvandoor[j - 1];
            B_80800690_chvandoor[j - 1] = tmp;
        }
    }
    if (arg0 != B_80800690_chvandoor[0]) {
        return FALSE;
    }
    return ml_vec3f_distance_sq(B_80800690_chvandoor[0]->position, pos) > 2250000.0f;
}
