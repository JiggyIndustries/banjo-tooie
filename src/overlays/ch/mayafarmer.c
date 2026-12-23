#include "ch/mayafarmer.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 velocity[3];
} MayaFarmerData;

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ s16 unkC;
} MayaFarmerArea;

#define MAYAFARMER_DATA(a) ((MayaFarmerData*)(a)->actorData)

void func_80800000_chmayafarmer(Actor* arg0, s32 arg1, s32 arg2);
void func_808000B0_chmayafarmer(Actor* arg0, s32 arg1, s32 arg2, Unk80132ED0* arg3);
void func_80800138_chmayafarmer(Actor* arg0);
void func_80800180_chmayafarmer(Actor* arg0, s32 arg1, s32 arg2);
void func_808001CC_chmayafarmer(Actor* arg0, s32 arg1);
s32 func_80800C58_chmayafarmer(Actor* arg0);
void func_80800D18_chmayafarmer(Actor* arg0);
void func_80800D60_chmayafarmer(Actor* arg0, Actor* farmer);
void func_80801040_chmayafarmer(Actor* arg0);
void func_808010DC_chmayafarmer(Actor* arg0);

void func_80800540_chmayafarmer(Actor* arg0);
void func_80800520_chmayafarmer(Actor* arg0);
void func_8080085C_chmayafarmer(Actor* arg0);
s32 func_80800228_chmayafarmer(Actor* arg0, s32 msg, s32 arg2);
void func_808009A0_chmayafarmer(Actor* arg0);
void func_80800B9C_chmayafarmer(Actor* arg0);
s32 func_808008F8_chmayafarmer(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_808011E0_chmayafarmer[6] = {{0.0f, 0, 0}, {0.75f, ASSET_197_ANIM_BOVINA_IDLE, 1}, {0.75f, ASSET_197_ANIM_BOVINA_IDLE, 1}, {6.9f, ASSET_19D_ANIM_BOVINA_UNKNOWN, 2}, {0.9f, ASSET_198_ANIM_BOVINA_WIN, 1}, {0.9f, ASSET_198_ANIM_BOVINA_WIN, 1}};
s16 D_80801210_chmayafarmer[8] = {19, SFX_3FF_CLAW_SWIPE, 13, 204, 358, 22, 22000, 0};
s16 D_80801220_chmayafarmer[8] = {19, SFX_402_BANJO_LANDING_02, 10, 409, 22, 16000, 0, 0};
s16 D_80801230_chmayafarmer[6] = {19, SFX_4B3_GLOBBLE_DIE, 22, 22000, 0, 0};
s16 D_8080123C_chmayafarmer[8] = {19, SFX_41F_ORANGE_SPLAT, 10, 358, 22, 22000, 0, 0};
f32 D_8080124C_chmayafarmer[4] = {625.0f, 375.0f, 2.5e+02f, 3.5e+02f};
f32 D_8080125C_chmayafarmer[4] = {7.5e+02f, 375.0f, 2.5e+02f, 2.5e+02f};
f32 D_8080126C_chmayafarmer[3] = {3369.0f, 3e+03f, -5688.0f};
ActorData D_80801278_chmayafarmer = {MARKER_230_BOVINA, PROP_19B_BOVINA, ASSET_660_MODEL_BOVINA, 1, D_808011E0_chmayafarmer, func_80800540_chmayafarmer, NULL, actor_draw,
    0xDAC, 0, 5.3333335f, 0, 0, {{128, 352}}, func_80800520_chmayafarmer, NULL, 0,
    0, func_8080085C_chmayafarmer, actor_new, {{-31232, 25730}}, func_80800228_chmayafarmer,
    NULL};
ActorAnimation D_808012C0_chmayafarmer[5] = {{0.0f, 0, 0}, {0.75f, ASSET_19E_ANIM_GLOBBLE_FLY, 1}, {0.75f, ASSET_19E_ANIM_GLOBBLE_FLY, 1}, {0.4f, ASSET_19F_ANIM_GLOBBLE_HIT, 65}, {0.9f, ASSET_1A0_ANIM_GLOBBLE_DIE, 66}};
s16 D_808012E8_chmayafarmer[10] = {19, SFX_49B_HONEYCOMB_TALKING, 22, 5000, 14, 230, 281, 384, 0, 0};
ActorData D_808012FC_chmayafarmer = {MARKER_2BD_GLOBBLE, PROP_2F8_GLOBBLE, ASSET_662_MODEL_GLOBBLE, 1, D_808012C0_chmayafarmer, func_808009A0_chmayafarmer, func_80105834,
    actor_draw, 0xBB8, 0, 0.0f, 0, 0, {{32, 13}}, NULL, func_80108ED0, 0, 0, func_80800B9C_chmayafarmer,
    actor_new, {{-32224, 16512}}, func_808008F8_chmayafarmer, NULL};

void func_80800000_chmayafarmer(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg0->unk6C_0)
    {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 8, 0);
    case 1:
        _capod_entrypoint_8(1);
        arg0->unk6C_0 = 2;
        _gcdialogcamera_entrypoint_3(D_8080124C_chmayafarmer, arg0->scale);
        _gcdialogcamera_entrypoint_4(arg0->position);
        _gcdialogcamera_entrypoint_5(arg0->rotation);
        _gcdialogcamera_entrypoint_8();
    case 2:
        _capod_entrypoint_7(arg1, arg2);
        return;
    }
}

void func_808000B0_chmayafarmer(Actor* arg0, s32 arg1, s32 arg2, Unk80132ED0* arg3)
{
    switch (arg0->unk6C_0)
    {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 8, arg2);
    case 2:
        arg0->unk6C_0 = 1;
    case 1:
        _capod_entrypoint_6(arg3, arg1, arg2);
        return;
    }
}

void func_80800138_chmayafarmer(Actor* arg0)
{
    if (arg0->unk6C_0)
    {
        _capod_entrypoint_3(0);
        arg0->unk6C_0 = 0;
    }
}

void func_80800180_chmayafarmer(Actor* arg0, s32 arg1, s32 arg2)
{
    arg2 |= 4;
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, ZOOMBOX_SPRITE_2A_BOVINA);
    arg0->unk74_30 = 1;
}

void func_808001CC_chmayafarmer(Actor* arg0, s32 arg1)
{
    func_80102424(arg0, arg1);
    if (arg0->unk70_10 == 4)
    {
        func_800FC660(0x10);
        func_80800180_chmayafarmer(arg0, ASSET_F07_DIALOG_BOVINA_COMPLETE, 0xB);
        arg0->unk58 = 0.0f;
    }
}

s32 func_80800228_chmayafarmer(Actor* arg0, s32 msg, s32 arg2)
{
    s32 id;
    s32 i;

    switch (msg)
    {
    case EVENT_95_ACTOR_SPAWNED:
        _suexpression_entrypoint_7(arg0, 1, 0x2A);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 80.0f, 30.0f);
        actor_queueSpawnCall(arg0, 0);
        break;
    case EVENT_11_GLOBBLE_NEARBY:
        if (arg0->unk70_10 == 1)
        {
            func_808001CC_chmayafarmer(arg0, 3);
        }
        break;
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        arg0->unk74_30 = 0;
        switch (((s16*)&arg2)[0])
        {
        case ASSET_F07_DIALOG_BOVINA_COMPLETE:
            func_800C01A8(100, 0);
            func_808000B0_chmayafarmer(arg0, 4, 0x2010, arg0->unk0);
            collectable_spawnItem(JIGGY_4_MT_BOVINA, TYPE_1_JIGGY, NULL, 1, NULL);
            break;
        case ASSET_F06_DIALOG_BOVINA_FIRST_MEET:
            func_80800138_chmayafarmer(arg0);
            break;
        }
        break;
    case EVENT_2F_ACTOR_DIALOG_EVENT:
        if (((s16*)&arg2)[0] == ASSET_F06_DIALOG_BOVINA_FIRST_MEET && !func_800C07F4())
        {
            flag_setValueTrue(MT_SPECIFIC_FLAG_5_BOVINA_FLY_CAMERA_REQUESTED);
        }
        break;
    case EVENT_0B_CAMERA_PATH_ENDED:
        switch (arg2)
        {
        case 0xF:
            func_80800000_chmayafarmer(arg0, 2, 1);
            return 4;
        case 4:
            func_80800138_chmayafarmer(arg0);
            return 4;
        }
        return 3;
    case EVENT_52_DIALOG_CAMERA_FRAMING:
        _gcdialogcamera_entrypoint_3(D_8080125C_chmayafarmer, arg0->scale);
        break;
    case EVENT_40_ACTOR_KILLED:
        arg0->unk74_7--;
        if ((s32)arg0->unk74_7 <= 0)
        {
            func_808001CC_chmayafarmer(arg0, 4);
        }
        break;
    case EVENT_3D_SPAWN_QUEUE_CALL:
        id = func_800CBC3C(D_8080126C_chmayafarmer);
        if ((s32)arg0->unk74_7 >= 9)
        {
            arg0->unk74_7 = 8;
        }
        for (i = 0; i < (s32)arg0->unk74_7; i++)
        {
            func_800CD08C(id, D_8080126C_chmayafarmer);
            func_80108528(PROP_2F8_GLOBBLE, D_8080126C_chmayafarmer, (s32)rand_fBounded(0.0f, 360.0f), &arg0)->unk3C = arg0->unk0;
        }
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void func_80800520_chmayafarmer(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
void func_80800540_chmayafarmer(Actor* arg0)
{
    f32 playerPos[3];
    s32 pad;

    func_8010D254(playerPos);
    if (!arg0->unk64_19 && playerPos[1] < 2000.0f)
    {
        arg0->unk64_16 = 0;
        return;
    }
    arg0->unk64_16 = 1;
    _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    _sudeflect_entrypoint_1(arg0->position, 140.0f, 0.0f, 110.0f, 0xE);
    if (!arg0->unk74_30 && activePlayer_includedInTransformMask(ALLOW_BK) && !collectable_isSpawned(JIGGY_4_MT_BOVINA, TYPE_1_JIGGY))
    {
        if (_subaddiedialog_entrypoint_3(arg0->position, (s32)arg0->rotation[1], 0x15E, 0x46, 6) && !flag_getAndSetValue(FLAG_04D_DIALOG_MT_BOVINA, 1))
        {
            func_80800000_chmayafarmer(arg0, 2, 0);
            func_80800180_chmayafarmer(arg0, ASSET_F06_DIALOG_BOVINA_FIRST_MEET, 0xB);
        }
        else if (_subaddiedialog_entrypoint_6(arg0->position, (s32)arg0->rotation[1], 0x15E, 0x46, 6))
        {
            func_80800180_chmayafarmer(arg0, ASSET_F08_DIALOG_BOVINA_REMINDER, 0xB);
        }
    }
    switch (arg0->unk70_10)
    {
    case 1:
        if ((s32)arg0->unk74_7 <= 0)
        {
            func_808001CC_chmayafarmer(arg0, 4);
        }
        break;
    case 3:
        arg0->unk54 *= 0.9f;
        if (func_80101E14(arg0, 0.06f) || func_80101E14(arg0, 0.8f))
        {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801210_chmayafarmer);
        }
        if (func_80101E14(arg0, 0.999f))
        {
            _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 80.0f, 30.0f);
            if ((s32)arg0->unk74_7 <= 0)
            {
                func_808001CC_chmayafarmer(arg0, 4);
            }
            else
            {
                func_808001CC_chmayafarmer(arg0, 1);
            }
        }
        break;
    case 4:
        arg0->unk58 += 1.0f;
        if (arg0->unk58 > 120.0f)
        {
            func_808001CC_chmayafarmer(arg0, 5);
        }
        if (func_80101E14(arg0, 0.75f))
        {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801220_chmayafarmer);
        }
        break;
    case 5:
        if (func_80101E14(arg0, 0.75f))
        {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801220_chmayafarmer);
        }
        break;
    }
}

void func_8080085C_chmayafarmer(Actor* arg0)
{
    arg0->scale = 0.375f;
    if (collectable_isSpawned(JIGGY_4_MT_BOVINA, TYPE_1_JIGGY))
    {
        arg0->unk74_7 = 0;
        func_808001CC_chmayafarmer(arg0, 5);
    }
    if (_glcutDll_entrypoint_20())
    {
        arg0->unk74_7 = 0;
        func_808001CC_chmayafarmer(arg0, 5);
        arg0->unk64_19 = 1;
    }
}

ActorData* chmayafarmer_entrypoint_0(void)
{
    return &D_80801278_chmayafarmer;
}
s32 func_808008F8_chmayafarmer(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];

    switch (msg)
    {
    case EVENT_40_ACTOR_KILLED:
        func_800EC398((Unk80132ED0 *) arg2, pos);
        func_800EFCD8(MAYAFARMER_DATA(arg0)->velocity, func_800F1DF4(pos, arg0->position), 25.0f);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801230_chmayafarmer);
        func_80102424(arg0, 3);
        actor_disableCollision(arg0);
        event_sendToActorByMarker(arg0->unk3C, msg, arg2);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void func_808009A0_chmayafarmer(Actor* arg0)
{
    Actor* farmer;
    f32 playerPos[3];
    f32 shadow[3];

    func_8010D254(playerPos);
    if (playerPos[1] < 2000.0f)
    {
        if (arg0->unk70_10 == 1 || arg0->unk70_10 == 2)
        {
            func_808010DC_chmayafarmer(arg0);
        }
        arg0->unk64_16 = 0;
        return;
    }
    arg0->unk64_16 = 1;
    farmer = actorList_getFromMarker(arg0->unk3C);
    if (position_isWithinRangeOf(arg0->position, 500.0f, farmer->position))
    {
        event_sendToActorByMarker(arg0->unk3C, EVENT_11_GLOBBLE_NEARBY, 0);
    }
    switch (arg0->unk70_10)
    {
    case 1:
    case 2:
        if (flag_getAndSetValue(MT_SPECIFIC_FLAG_5_BOVINA_FLY_CAMERA_REQUESTED, 0))
        {
            func_808000B0_chmayafarmer(farmer, 0xF, 0x418, arg0->unk0);
        }
        func_80800D60_chmayafarmer(arg0, farmer);
        ml_vec3f_add(arg0->position, MAYAFARMER_DATA(arg0)->velocity);
        func_808010DC_chmayafarmer(arg0);
        break;
    case 3:
        if (arg0->unk58 < arg0->position[1])
        {
            func_80801040_chmayafarmer(arg0);
            func_808010DC_chmayafarmer(arg0);
        }
        else
        {
            MAYAFARMER_DATA(arg0)->velocity[1] = 0.0f;
            ml_vec3f_add(arg0->position, MAYAFARMER_DATA(arg0)->velocity);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_8080123C_chmayafarmer);
            func_80102424(arg0, 4);
        }
        break;
    case 4:
        if (func_80101E14(arg0, 0.75f))
        {
            _subaddiefade_entrypoint_3(arg0);
        }
        break;
    }
    ml_vec3f_copy(shadow, arg0->position);
    shadow[1] = 2608.0f;
    _chbadshad_entrypoint_1(arg0, shadow, arg0->scale * 1.4f);
}

void func_80800B9C_chmayafarmer(Actor* arg0)
{
    MayaFarmerArea* area;
    f32 dist;
    f32 angle;

    area = func_800CC63C(arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    ml_vec3f_copy(arg0->position, area->position);
    angle = rand_fBounded(0.0f, 360.0f);
    dist = rand_fBounded(area->unkC * 0.3f, area->unkC);
    ml_translateAngleDist(arg0->position, angle, dist);
    arg0->unk58 = 2605.0f;
    arg0->scale = 0.5f;
}

s32 func_80800C58_chmayafarmer(Actor* arg0)
{
    f32 pos[3];
    s32 index;

    func_800EEC30(pos, arg0->rotation[0], arg0->rotation[1], 200.0f);
    ml_vec3f_add(pos, arg0->position);
    if (pos[1] < arg0->unk58 + 250.0f)
    {
        return FALSE;
    }
    index = func_800CC338(pos, arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    if (index != -1)
    {
        arg0->unk70_4 = index + 1;
        return TRUE;
    }
    return FALSE;
}

void func_80800D18_chmayafarmer(Actor* arg0)
{
    ml_vec3f_copy(MAYAFARMER_DATA(arg0)->target, func_800CC63C(arg0->unk70_25 - 1, arg0->unk70_4 - 1));
}

void func_80800D60_chmayafarmer(Actor* arg0, Actor* farmer)
{
    switch (arg0->unk70_10)
    {
    case 1:
        if (MAYAFARMER_DATA(arg0)->speed < 8.0f)
        {
            MAYAFARMER_DATA(arg0)->speed += 1.0f;
        }
        if (!func_80800C58_chmayafarmer(arg0))
        {
            func_80800D18_chmayafarmer(arg0);
            func_80102424(arg0, 2);
        }
        if (rand_f() < 0.05f)
        {
            arg0->unk50 = rand_fBounded(-25.0f, 25.0f);
        }
        if (rand_f() < 0.05f)
        {
            arg0->unk54 += rand_fBounded(-90.0f, 90.0f);
        }
        break;
    case 2:
        if (func_80800C58_chmayafarmer(arg0))
        {
            func_80102424(arg0, 1);
        }
        if (MAYAFARMER_DATA(arg0)->speed > 6.0f)
        {
            MAYAFARMER_DATA(arg0)->speed -= 2.0f;
        }
        arg0->unk54 = func_800F1DF4(arg0->position, MAYAFARMER_DATA(arg0)->target);
        arg0->unk50 = -func_800F1828(arg0->position, MAYAFARMER_DATA(arg0)->target);
        break;
    }
    if (!func_80102CF4(arg0, 16.0f))
    {
        if (arg0->rotation[1] < arg0->unk54)
        {
            if (arg0->rotation[2] < 15.0f)
            {
                arg0->rotation[2] += 1.0f;
            }
        }
        else if (arg0->rotation[2] > -15.0f)
        {
            arg0->rotation[2] -= 1.0f;
        }
    }
    else
    {
        arg0->rotation[2] *= 0.75f;
    }
    if (farmer->unk6C_0 == 1)
    {
        MAYAFARMER_DATA(arg0)->speed = 2.0f;
        arg0->rotation[1] += arg0->rotation[2] * 0.02f;
        arg0->rotation[0] = 0.0f;
    }
    else
    {
        if (!func_80102D4C(arg0, 2.0f))
        {
            func_80102B6C(arg0, 2.0f);
        }
        arg0->rotation[1] += arg0->rotation[2] * 0.2f;
    }
    func_800EF4E4(MAYAFARMER_DATA(arg0)->velocity, arg0->rotation[0], arg0->rotation[1], 0.0f, 0.0f, MAYAFARMER_DATA(arg0)->speed);
}

void func_80801040_chmayafarmer(Actor* arg0)
{
    if (!func_80102EC8(arg0, arg0->position))
    {
        MAYAFARMER_DATA(arg0)->velocity[0] = 0.0f;
        MAYAFARMER_DATA(arg0)->velocity[2] = 0.0f;
    }
    ml_vec3f_add(arg0->position, MAYAFARMER_DATA(arg0)->velocity);
    MAYAFARMER_DATA(arg0)->velocity[1] -= 5.0f;
    if (arg0->position[1] < arg0->unk58)
    {
        arg0->position[1] = arg0->unk58;
    }
    if (!func_80102CF4(arg0, 6.0f))
    {
        func_80102B2C(arg0, 4.0f);
    }
}

void func_808010DC_chmayafarmer(Actor* arg0)
{
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808012E8_chmayafarmer);
}

ActorData* chmayafarmer_entrypoint_1(void)
{
    return &D_808012FC_chmayafarmer;
}
