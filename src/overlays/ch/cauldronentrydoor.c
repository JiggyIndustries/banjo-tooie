#include "ch/cauldronentrydoor.h"

typedef struct {
    f32 unk0;   /* 0x18: frames since the drawbridge started opening */
    f32 angle;  /* 0x1C: 270 closed .. 360 open */
    f32 speed;  /* 0x20 */
    f32 unkC;   /* 0x24 */
    f32 unk10;  /* 0x28: timer (timer_reachedZero) */
} CauldronEntryDoorData;

#define DOOR_DATA(a) ((CauldronEntryDoorData*)((a)->actorData))

void func_808000C8_chcauldronentrydoor(Actor* arg0);
void func_80800370_chcauldronentrydoor(Actor *arg0);
void func_80800000_chcauldronentrydoor(Actor* arg0);
s32 func_80800168_chcauldronentrydoor(Actor* arg0, s32 arg1, s32 arg2);
void func_80800398_chcauldronentrydoor(Actor* arg0);
void func_808001FC_chcauldronentrydoor(Actor* arg0);
s32 func_80800274_chcauldronentrydoor(Actor* arg0, s32 arg1, s32 arg2);

s16 D_80800520_chcauldronentrydoor[10] = {19, SFX_5B7_FORCE_FIELD_LOOP, 14, 243, 268, 25, 22, 32700, 0, 0};
s16 D_80800534_chcauldronentrydoor[6] = {19, SFX_4C7_HEAVYDOOR_SLAM, 24, 2, 0, 0};
s16 D_80800540_chcauldronentrydoor[8] = {19, SFX_507_UNKNOWN, 24, 2, 10, 140, 0, 0};
ActorData D_80800550_chcauldronentrydoor = {MARKER_331_ELECTRIC_BARRIER, PROP_395_CAULDRON_KEEP_LASER_GRID, ASSET_8ED_MODEL_CAULDRON_KEEP_LASER_GRID, 1, NULL, func_808000C8_chcauldronentrydoor, func_80105834, actor_draw,
    0, 0, 0.0f, FLAG_58E_CK_LASER_GRID_DEACTIVATED, 0, {{0, 7168}}, func_80800370_chcauldronentrydoor, func_80108ED0,
    0, 0x18, func_80800000_chcauldronentrydoor, actor_new, {{-32768, 1024}},
    func_80800168_chcauldronentrydoor, NULL};
ActorData D_80800598_chcauldronentrydoor = {MARKER_0AC_DOOR, PROP_49F_CK_DRAWBRIDGE, ASSET_8EE_MODEL_CK_DRAWBRIDGE, 1, NULL, func_80800398_chcauldronentrydoor, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 3072}}, func_80800370_chcauldronentrydoor, NULL, 0, 0,
    func_808001FC_chcauldronentrydoor, actor_new, {{-32768, 1026}}, func_80800274_chcauldronentrydoor,
    NULL};

void func_80800000_chcauldronentrydoor(Actor* arg0)
{
    f32* temp_s1;

    temp_s1 = actor_getAdditionalMem(arg0, 1);
    if (_chdoormake_entrypoint_4(arg0, 1, 0x58E) != 0)
    {
        _chdoormake_entrypoint_5(arg0, 1.0f);
        _chdoormake_entrypoint_6(arg0, 2.0f);
        _chdoormake_entrypoint_8(arg0, 0xB);
        _chdoormake_entrypoint_9(arg0, 0, 0x56, 0x14);
    }
    func_8010A800(arg0, 0);
    func_80104004(arg0, temp_s1, temp_s1 + 3);
    temp_s1[5] = temp_s1[2] + 40.0f;
    if (_glcutDll_entrypoint_19(0x5B) != 0)
    {
        actor_mark_delete(arg0);
    }
}

void func_808000C8_chcauldronentrydoor(Actor* arg0)
{
    f32* temp_v0;

    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800520_chcauldronentrydoor);
    if (timer_reachedZero(&DOOR_DATA(arg0)->unk10) != 0)
    {
        actor_enableCollision(arg0);
    }
    if (arg0->unk7C_12 && (flag_getValue(FLAG_436_CK_DRAWBRIDGE_OPEN) != 0) && (rand_percentChance(0.2f) != 0))
    {
        temp_v0 = actor_getAdditionalMem(arg0, 1);
        _chelectricfence_entrypoint_2(arg0, temp_v0, temp_v0 + 3);
    }
    _chdoor_update(arg0);
}

s32 func_80800168_chcauldronentrydoor(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 pad;
    f32 sp20[3];

    switch (arg1)
    {
    case EVENT_07_ACTIVATE:
        comusic_playTrack(0xE);
        return _chdoor_eventHandler(arg0, arg1, arg2);
    case EVENT_3F_ACTOR_HIT:
        /* arg2 is the message payload, a float or an int */
        func_800EC75C(*(Unk80132ED0 **)&arg2, sp20);
        _chelectricfence_entrypoint_1(arg0, sp20);
        actor_disableCollision(arg0);
        DOOR_DATA(arg0)->unk10 = 0.2f;
        return 1;
    }
    return 0;
}

void func_808001FC_chcauldronentrydoor(Actor* arg0)
{
    arg0->unk6C_0 = 0;
    DOOR_DATA(arg0)->unk0 = 0.0f;
    if (flag_getValue(FLAG_436_CK_DRAWBRIDGE_OPEN) != 0)
    {
        DOOR_DATA(arg0)->angle = 360.0f;
    }
    else
    {
        DOOR_DATA(arg0)->angle = 270.0f;
    }
    DOOR_DATA(arg0)->speed = 0.5f;
    arg0->rotation[0] = DOOR_DATA(arg0)->angle;
}

s32 func_80800274_chcauldronentrydoor(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 temp_v1;
    s32 var_v0;

    if (arg1 == EVENT_95_ACTOR_SPAWNED)
    {
        arg0->rotation[0] = DOOR_DATA(arg0)->angle;
        return 1;
    }
    if (flag_getValue(FLAG_436_CK_DRAWBRIDGE_OPEN) != 0)
    {
        return 0;
    }
    if ((arg1 >= 0x68) && (arg1 < 0x6C))
    {
        temp_v1 = arg1 - 0x68;
        var_v0 = (temp_v1 & 2) ? 2 : 1;
        arg0->unk6C_0 = (arg0->unk6C_0 & (3 - var_v0)) + ((temp_v1 & 1) * var_v0);
        if (arg0->unk6C_0 == 3)
        {
            flag_setValueTrue(FLAG_436_CK_DRAWBRIDGE_OPEN);
            _capod_entrypoint_13(arg0->unk0, NULL, 4, 0x10);
            comusic_playTrack(0xE);
        }
        return 1;
    }
    return 0;
}

void func_80800370_chcauldronentrydoor(Actor *arg0)
{
}
void chcauldronentrydoor_entrypoint_0(s32 arg0)
{
    func_800E1720(arg0);
}

void func_80800398_chcauldronentrydoor(Actor* arg0)
{
    if (arg0->unk6C_0 == 3)
    {
        switch (arg0->unk70_10)
        {
        case 1:
            DOOR_DATA(arg0)->unk0 += 1.0f;
            if (DOOR_DATA(arg0)->unk0 > 25.0f)
            {
                func_80101FDC(arg0, 2);
            }
            break;
        case 2:
            if (DOOR_DATA(arg0)->angle < 360.0f)
            {
                DOOR_DATA(arg0)->angle += DOOR_DATA(arg0)->speed;
                DOOR_DATA(arg0)->speed *= 1.16f;
                if (DOOR_DATA(arg0)->angle > 360.0f)
                {
                    DOOR_DATA(arg0)->angle = 360.0f;
                }
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800540_chcauldronentrydoor);
            }
            else
            {
                func_80101FDC(arg0, 3);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800534_chcauldronentrydoor);
                timedFunc_set_1(0.7f, _chcauldronentrydoor_entrypoint_0, func_800E15CC(0, 20.0f, 1.0f));
            }
            break;
        }
    }
    arg0->rotation[0] = DOOR_DATA(arg0)->angle;
}

ActorData* chcauldronentrydoor_entrypoint_1(void)
{
    return &D_80800550_chcauldronentrydoor;
}
ActorData* chcauldronentrydoor_entrypoint_2(void)
{
    return &D_80800598_chcauldronentrydoor;
}
