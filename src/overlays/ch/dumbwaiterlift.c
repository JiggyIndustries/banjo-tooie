#include "ch/dumbwaiterlift.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 unk10[3];
} DumbwaiterLiftData;

typedef struct {
    /* 0x00 */ s16 map;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 flag;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 unk7;
} DumbwaiterLiftEntry;

extern u32 _gcnewoption_entrypoint_16;

#define DUMBWAITERLIFT_DATA(a) ((DumbwaiterLiftData*)(a)->actorData)

void func_808003C4_chdumbwaiterlift(Actor* arg0);
void func_80800608_chdumbwaiterlift(Actor* arg0, NewOptionMenu* arg1, s32 arg2, s32 arg3);
void func_80800770_chdumbwaiterlift(Actor* arg0);
void func_80800804_chdumbwaiterlift(Actor* arg0);
s32 func_808008B4_chdumbwaiterlift(void);
s32 func_8080094C_chdumbwaiterlift(void);
s32 func_808009B8_chdumbwaiterlift(s32 arg0);
void func_80800A8C_chdumbwaiterlift(Actor* arg0);
void func_80800B40_chdumbwaiterlift(Actor* arg0);

void func_80800044_chdumbwaiterlift(Actor *actor);
void func_8080035C_chdumbwaiterlift(Actor* arg0, GraphicsBuffers* arg1);
void func_80800268_chdumbwaiterlift(Actor* arg0);
void func_8080000C_chdumbwaiterlift(Actor* arg0);
s32 func_808002C0_chdumbwaiterlift(Actor* arg0, s32 arg1, s32 arg2);

DumbwaiterLiftEntry D_80800BC0_chdumbwaiterlift[5] = {{257, 15, FLAG3_A09_GI_SERVICE_ELEVATOR_FROM_FLOOR_1, 0x1C, ZOOMBOX_SPRITE_8E_SKIVVY_WASHED}, {262, 15, FLAG3_A0A_GI_SERVICE_ELEVATOR_FROM_FLOOR_2, 5, ZOOMBOX_SPRITE_40_WUMBA}, {264, 9, FLAG3_A0B_GI_SERVICE_ELEVATOR_FROM_FLOOR_3, 2, ZOOMBOX_SPRITE_10_MUMBO},
    {267, 9, FLAG3_A0C_GI_SERVICE_ELEVATOR_FROM_FLOOR_4, 3, ZOOMBOX_SPRITE_04_WASHING_MACHINE_TRANSFORMATION}, {270, 9, FLAG3_A0D_GI_SERVICE_ELEVATOR_FROM_FLOOR_5, 1, ZOOMBOX_SPRITE_0C_BANJO}};
ActorData D_80800BE8_chdumbwaiterlift = {MARKER_0A6_DUMBWAITER_LIFT, PROP_3E0_DUMBWAITER_LIFT, ASSET_7AB_MODEL_GI_SERVICE_ELEVATOR, 1, NULL, func_80800044_chdumbwaiterlift, func_80105834, func_8080035C_chdumbwaiterlift,
    0x1F4, 0, 0.0f, 0, 0, {{8192, 2052}}, func_80800268_chdumbwaiterlift, NULL, 0,
    0, func_8080000C_chdumbwaiterlift, actor_new, {{-32760, 1042}}, func_808002C0_chdumbwaiterlift,
    NULL};
s16 D_80800C30_chdumbwaiterlift[8] = {19, SFX_5B9_MACHINE_MOVE_LOOP, 2, 14, 243, 268, 25, 0};
s16 D_80800C40_chdumbwaiterlift[8] = {19, SFX_4C7_HEAVYDOOR_SLAM, 24, 2, 0, 0, 0, 0};

ActorData* chdumbwaiterlift_entrypoint_0(void)
{
    return &D_80800BE8_chdumbwaiterlift;
}

void func_8080000C_chdumbwaiterlift(Actor* arg0)
{
    ml_vec3f_copy(DUMBWAITERLIFT_DATA(arg0)->unk10, arg0->position);
    func_8010A828(arg0, 2);
}

void func_80800044_chdumbwaiterlift(Actor *actor)
{
    s32 is_moving;
    s32 arrive_done;
    DumbwaiterLiftEntry *dest;
    s32 depart_done;
    is_moving = actor->unk70_10 == 2 || actor->unk70_10 == 6;
    if (is_moving || (!is_moving && actor->unk5F)) {
        _subaddieaudioloop_entrypoint_4(actor, actor->position, is_moving,
                                        D_80800C30_chdumbwaiterlift);
    }
    switch (actor->unk70_10) {
        case 1:
            func_80800770_chdumbwaiterlift(actor);
            return;
        case 2:
            arrive_done = timer_reachedZero(&actor->unk58);
            ml_vec3f_interpolate(actor->position, DUMBWAITERLIFT_DATA(actor)->unk10,
                          DUMBWAITERLIFT_DATA(actor)->unk0,
                          ml_map_f(actor->unk58, 0.0f, 3.0f, 1.0f, 0.0f));
            if (arrive_done) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_80800C40_chdumbwaiterlift);
                func_80101FDC(actor, 1);
                _subaddieDll_entrypoint_4(actor, 0);
                _capod_entrypoint_22();
            }
            break;
        case 3:
            func_80800804_chdumbwaiterlift(actor);
            return;
        case 4:
            _gcnewoption_entrypoint_0(actor_getAdditionalMem(actor, 0));
            return;
        case 5:
            _gcnewoption_entrypoint_6(actor, 0);
            func_80101FDC(actor, 1);
            func_8010A828(actor, 2);
            return;
        case 6:
            depart_done = timer_reachedZero(&actor->unk58);
            ml_vec3f_interpolate(actor->position, DUMBWAITERLIFT_DATA(actor)->unk10,
                          DUMBWAITERLIFT_DATA(actor)->unk0,
                          ml_map_f(actor->unk58, 0.0f, 3.0f, 1.0f, 0.0f));
            if (depart_done) {
                flag_setValueTrue(
                    D_80800BC0_chdumbwaiterlift[func_808008B4_chdumbwaiterlift()].flag);
                _subaddieDll_entrypoint_4(actor, 0);
                dest = &D_80800BC0_chdumbwaiterlift[actor->unk6C_0];
                _gcgoto_entrypoint_1(dest->map, dest->unk2);
            }
    }
}

void func_80800268_chdumbwaiterlift(Actor* arg0)
{
    if (arg0->unk70_10 == 6) {
        func_800C53EC(0, 0);
    }
    if (actor_getAdditionalMem(arg0, 0) != NULL) {
        _gcnewoption_entrypoint_6(arg0, 0);
    }
}

s32 func_808002C0_chdumbwaiterlift(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800B40_chdumbwaiterlift(arg0);
            func_80101FDC(arg0, 1);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            func_808003C4_chdumbwaiterlift(arg0);
            break;

        case EVENT_20_OPTION_MENU_CALLBACK:
            func_80800608_chdumbwaiterlift(arg0, event_getPointer(), *(s16*)&arg2, *((s16*)&arg2 + 1));
            break;

        default:
            return 0;
    }
    return 1;
}

void func_8080035C_chdumbwaiterlift(Actor* arg0, GraphicsBuffers* arg1)
{
    if (func_800EB854() == 3) {
        if (arg0->unk70_10 == 4) {
            _gcnewoption_entrypoint_1(actor_getAdditionalMem(arg0, 0), arg1);
        }
    } else {
        actor_draw(arg0, arg1);
    }
}

void func_808003C4_chdumbwaiterlift(Actor* arg0)
{
    s32 character;
    s32 exit;
    s32 index;
    s32 from;

    character = character_getActiveIndex();
    exit = map_getCurrentExit();
    index = func_808008B4_chdumbwaiterlift();
    if (exit == D_80800BC0_chdumbwaiterlift[index].unk2) {
        from = func_8080094C_chdumbwaiterlift();
        ml_vec3f_copy(DUMBWAITERLIFT_DATA(arg0)->unk0, arg0->position);
        arg0->position[1] += (from < index) ? -150.0f : 150.0f;
        ml_vec3f_copy(DUMBWAITERLIFT_DATA(arg0)->unk10, arg0->position);
        arg0->unk58 = 3.0f;
        func_80101FDC(arg0, 2);
        _subaddieDll_entrypoint_4(arg0, 1);
        func_800F608C(character, 1);
        func_800F8294(character, arg0->position);
        character_setRotation(character, arg0->rotation);
        _capod_entrypoint_21(arg0->unk0, NULL, D_80800BC0_chdumbwaiterlift[index].unk6, 0x2010);
    }
}

void func_808004E8_chdumbwaiterlift(Actor* arg0, NewOptionMenu* arg1)
{
    _gcnewoption_entrypoint_14(arg1, 0, 1, 4, 4.0f);
    _gcnewoption_entrypoint_40(arg1, 0x41, 0x22, 0x20, 0.8f, 1.0f);
    _gcnewoption_entrypoint_32(arg1, ZOOMBOX_SPRITE_A3_MR_TANNOY);
}

void func_80800560_chdumbwaiterlift(NewOptionMenu* arg0)
{
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < 5; i++) {
        if (map_getCurrent() != D_80800BC0_chdumbwaiterlift[i].map) {
            _gcnewoption_entrypoint_12(arg0, count, i + 10);
            _gcnewoption_entrypoint_21(arg0, count);
            _gcnewoption_entrypoint_31(arg0, count, D_80800BC0_chdumbwaiterlift[i].unk7);
            count++;
        }
    }
}

void func_80800608_chdumbwaiterlift(Actor* arg0, NewOptionMenu* arg1, s32 arg2, s32 arg3)
{
    s32 dest;
    s32 index;

    switch (arg3) {
        case 0:
            func_80800560_chdumbwaiterlift(arg1);
            break;

        case 2:
            func_80800B40_chdumbwaiterlift(arg0);
            func_80101FDC(arg0, 5);
            break;

        case 3:
            dest = func_808009B8_chdumbwaiterlift(arg2);
            index = func_808008B4_chdumbwaiterlift();
            arg0->unk6C_0 = dest;
            ml_vec3f_copy(DUMBWAITERLIFT_DATA(arg0)->unk10, arg0->position);
            ml_vec3f_copy(DUMBWAITERLIFT_DATA(arg0)->unk0, arg0->position);
            DUMBWAITERLIFT_DATA(arg0)->unk0[1] += (dest < index) ? -150.0f : 150.0f;
            arg0->unk58 = 3.0f;
            func_80101FDC(arg0, 6);
            func_800F8418(character_getActiveIndex(), arg0->position);
            character_setIdealRotation(character_getActiveIndex(), arg0->rotation);
            func_80800B40_chdumbwaiterlift(arg0);
            _capod_entrypoint_21(arg0->unk0, NULL, D_80800BC0_chdumbwaiterlift[index].unk6, 0x2010);
            _subaddieDll_entrypoint_4(arg0, 1);
            break;
    }
}

void func_80800770_chdumbwaiterlift(Actor* arg0)
{
    if (_subaddiedialog_entrypoint_4(arg0->position, 0x50, 0)) {
        if (activePlayer_includedInTransformMask(ALLOW_WASHINGMACHINE) == 0) {
            _chmrtannoy_entrypoint_0();
            func_80800A8C_chdumbwaiterlift(arg0);
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_133F_DIALOG_MR_TANNOY_SERVICE_ELEVATOR_DENIED, 0xF, NULL, ZOOMBOX_SPRITE_A3_MR_TANNOY);
            func_80101FDC(arg0, 7);
        } else {
            func_80101FDC(arg0, 3);
        }
    }
}

void func_80800804_chdumbwaiterlift(Actor* arg0)
{
    NewOptionMenu* option;

    _gcnewoption_entrypoint_4(arg0, 0, (void (*)(ActorMarker *, NewOptionMenu *, s32, s32)) &_gcnewoption_entrypoint_16, _gcnewoption_entrypoint_35, ASSET_184E_DIALOG_GI_ELEVATOR_FLOOR_MENU);
    option = actor_getAdditionalMem(arg0, 0);
    _gcnewoption_entrypoint_8(option, 4);
    _gcnewoption_entrypoint_9(option, 4);
    _gcnewoption_entrypoint_10(option, 0);
    func_808004E8_chdumbwaiterlift(arg0, option);
    _gcnewoption_entrypoint_11(option);
    func_80101FDC(arg0, 4);
    func_80800A8C_chdumbwaiterlift(arg0);
    func_8010A828(arg0, 0xA);
}

s32 func_808008B4_chdumbwaiterlift(void)
{
    MapId map;
    s32 i;

    map = map_getCurrent();
    for (i = 0; i < 5; i++) {
        if (map == D_80800BC0_chdumbwaiterlift[i].map) {
            return i;
        }
    }
    return -1;
}

s32 func_8080094C_chdumbwaiterlift(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (flag_getValue(D_80800BC0_chdumbwaiterlift[i].flag)) {
            flag_setValueFalse(D_80800BC0_chdumbwaiterlift[i].flag);
            return i;
        }
    }
    return -1;
}

s32 func_808009B8_chdumbwaiterlift(s32 arg0)
{
    MapId map;
    s32 i;
    s32 count;

    map = map_getCurrent();
    count = 0;
    for (i = 0; i < 5; i++) {
        if (map != D_80800BC0_chdumbwaiterlift[i].map) {
            if (arg0 == count) {
                return i;
            }
            count++;
        }
    }
    return -1;
}

void func_80800A8C_chdumbwaiterlift(Actor* arg0)
{
    f32 rotation[3];

    if (!arg0->unk64_20) {
        ml_vec3f_assign_value(rotation, 0.0f, arg0->rotation[1], 0.0f);
        character_setIdealRotation(character_getActiveIndex(), rotation);
        _capod_entrypoint_2(arg0->unk0, 0x1B, 0x10);
        _capod_entrypoint_8(1);
        _gcdialogcamera_entrypoint_8();
        _capod_entrypoint_11(1, rotation);
        _capod_entrypoint_7(5, 0);
        _subaddieDll_entrypoint_4(arg0, 1);
        arg0->unk64_20 = 1;
    }
}

void func_80800B40_chdumbwaiterlift(Actor* arg0)
{
    if (arg0->unk64_20) {
        _capod_entrypoint_3(0);
        _subaddieDll_entrypoint_4(arg0, 0);
        arg0->unk64_20 = 0;
    }
}
