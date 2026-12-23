#include "ch/digger/bossdoor.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 offsetY;
} DiggerBossDoorData;

#define BOSSDOOR_DATA(a) ((DiggerBossDoorData*)(a)->actorData)

void func_80800370_chdiggerbossdoor(Actor* arg0);

void chdiggerbossdoor_update(Actor* arg0);
void func_808002A8_chdiggerbossdoor(Actor* arg0);
void func_8080000C_chdiggerbossdoor(Actor* arg0);
s32 chdiggerbossdoor_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800430_chdiggerbossdoor = {MARKER_0AC_DOOR, PROP_4F1_HAG_1_BOSS_DOOR, 0, 1, NULL, chdiggerbossdoor_update, func_80102EC0, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 0}}, func_808002A8_chdiggerbossdoor, NULL, 0, 0, func_8080000C_chdiggerbossdoor,
    actor_new, {{-32768, 1026}}, chdiggerbossdoor_eventHandler, NULL};
s16 D_80800478_chdiggerbossdoor[12] = {19, SFX_4AD_MOVE_LOOP, 22, 28000, 1, 1000, 8000, 0, 0, 0, 0, 0};

ActorData* chdiggerbossdoor_entrypoint_0(void)
{
    return &D_80800430_chdiggerbossdoor;
}

void func_8080000C_chdiggerbossdoor(Actor* arg0)
{
    BOSSDOOR_DATA(arg0)->offsetY = 0.0f;
    if (map_getCurrentExit() == 6) {
        BOSSDOOR_DATA(arg0)->offsetY = -500.0f;
        if (flag_getValue(FLAG_043_CK_HAG_1_DEFEATED)) {
            func_80800370_chdiggerbossdoor(arg0);
            event_sendToActor(arg0, EVENT_07_ACTIVATE, 0);
            func_800F8294(character_getActiveIndex(), arg0->position);
            _capod_entrypoint_21(arg0->unk0, NULL, 0x55, 0x2010);
            arg0->unk6C_0 = 1;
        }
    }
}

// func_808000B0_chdiggerbossdoor
void chdiggerbossdoor_update(Actor* arg0)
{
    s32 moving;
    s32 player;
    f32 pos[3];

    moving = FALSE;
    player = character_getActiveIndex();
    switch (arg0->unk70_10) {
        case 2:
            if (timer_reachedZero(&arg0->unk58)) {
                if (flag_getValue(FLAG_043_CK_HAG_1_DEFEATED)) {
                    _capod_entrypoint_22();
                    arg0->unk6C_0 = 0;
                }
                func_80101FDC(arg0, 3);
            } else {
                moving = TRUE;
            }
            BOSSDOOR_DATA(arg0)->offsetY = func_800F12D4(arg0->unk58, 0.0f, 6.0f, 0.0f, -500.0f);
            ml_vec3f_copy(pos, arg0->position);
            pos[1] += BOSSDOOR_DATA(arg0)->offsetY;
            func_800F8294(player, pos);
            break;

        case 4:
            if (timer_reachedZero(&arg0->unk58)) {
                _gcgoto_entrypoint_1(0x15D, 5);
                func_80101FDC(arg0, 1);
            } else {
                moving = TRUE;
            }
            BOSSDOOR_DATA(arg0)->offsetY = func_800F12D4(arg0->unk58, 0.0f, 6.0f, -500.0f, 0.0f);
            break;

        case 3:
            if ((character_getFloorProperties(player) & 0x10000000) && (controller_getHeldFrames(0, 1) == 1) && func_800F4BB8(player, -1, 0)) {
                _capod_entrypoint_21(arg0->unk0, NULL, 0x54, 0x10);
                func_80101FDC(arg0, 4);
                arg0->unk6C_0 = 1;
                arg0->unk58 = 6.0f;
            }
            break;
    }
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, moving, D_80800478_chdiggerbossdoor);
    func_80800370_chdiggerbossdoor(arg0);
}

void func_808002A8_chdiggerbossdoor(Actor* arg0)
{
    if (arg0->unk6C_0) {
        _capod_entrypoint_22();
        arg0->unk6C_0 = 0;
    }
}

// func_808002E8_chdiggerbossdoor
s32 chdiggerbossdoor_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_07_ACTIVATE:
            if (arg0->unk70_10 == 1) {
                func_80101FDC(arg0, 2);
                arg0->unk58 = 6.0f;
            }
            break;

        case EVENT_95_ACTOR_SPAWNED:
            func_80800370_chdiggerbossdoor(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800370_chdiggerbossdoor(Actor* arg0)
{
    GlIdMake *id;

    id = func_800BEA88(0);
    if (id) {
        _glid_entrypoint_0(id, 1, (GlIdRunFunc) _chdiggerbossdoor_entrypoint_1, arg0->unk0);
    }
}

void chdiggerbossdoor_entrypoint_1(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4)
{
    Vtx* end;
    s16 offset;

    offset = BOSSDOOR_DATA(actorList_getFromMarker(arg4))->offsetY;
    for (end = src + count; src < end; src++, dst++) {
        dst->v.ob[1] = src->v.ob[1] + offset;
    }
}
