#include "ch/billdrillplate.h"

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
} BillDrillPlateConfig;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
} BillDrillPlateData;

typedef struct {
    /* 0x00 */ BaddieLink link;
    /* 0x08 */ f32 unk8;
} BillDrillPlateMem;

#define PLATE_DATA(a) ((BillDrillPlateData*)(a)->actorData)

void func_808002A0_chbilldrillplate(Actor* arg0);
Actor* func_80800978_chbilldrillplate(Actor* arg0);
void func_80800B9C_chbilldrillplate(Actor* arg0);
s32 __chbilldrillplate_findFloor(Actor* arg0, f32* arg1, f32 arg2);
BillDrillPlateConfig* func_80800FCC_chbilldrillplate(void);
BillDrillPlateConfig* func_80801020_chbilldrillplate(void);

void func_808000B0_chbilldrillplate(Actor* arg0);
void func_80800024_chbilldrillplate(Actor* arg0);
s32 func_80800240_chbilldrillplate(Actor* arg0, s32 msg, s32 arg2);
void func_80800408_chbilldrillplate(Actor* arg0);
void func_80800924_chbilldrillplate(Actor* arg0, GraphicsBuffers *arg1);
void func_80800358_chbilldrillplate(Actor* arg0);
s32 func_80800738_chbilldrillplate(Actor* arg0, s32 msg, s32 arg2);
void func_80800DA4_chbilldrillplate(Actor* arg0);
void func_80800D5C_chbilldrillplate(Actor* arg0);
s32 func_80800F24_chbilldrillplate(Actor* arg0, s32 msg, s32 arg2);

BillDrillPlateConfig D_808010A0_chbilldrillplate[3] = {{0x106, 0x101, 0x3E8, ASSET_7A8_MODEL_GI_FLOOR_2_PLATFORM, 9, 0x19, FLAG_1C2_GI_FLOOR_2_PLATFORM_UNSCREWED, 0x3D, 0, 1, 0}, {0x10E, 0x10B, 0x1A4,
    ASSET_7A9_MODEL_GI_PLATFORM, 7, 8, FLAG_1C3_GI_FLOOR_5_PLATFORM_UNSCREWED, 0x3E, PROP_210_SHOCK_SPRING_PAD, 0, 1}, {0x109, 0x107, 0x2BC, ASSET_7A9_MODEL_GI_PLATFORM, 0xE, 0xC,
    FLAG_1C4_GI_BOILER_PLANT_PLATFORM_UNSCREWED, 0x3F, PROP_2B0_MUMBO_PAD, 0, 0}};
ActorData D_808010DC_chbilldrillplate = {MARKER_0A2_GI_PLATFORM_SCREW, PROP_3DC_GI_PLATFORM_SCREW, ASSET_79F_MODEL_GI_PLATFORM_SCREW, 1, NULL, func_808000B0_chbilldrillplate, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_80800024_chbilldrillplate,
    actor_new, {{-32760, 3088}}, func_80800240_chbilldrillplate, NULL};
ActorData D_80801124_chbilldrillplate = {MARKER_0A3_GI_FALLING_PLATFORM, PROP_3DD_GI_FALLING_PLATFORM, ASSET_7A9_MODEL_GI_PLATFORM, 1, NULL, func_80800408_chbilldrillplate, func_80105834, func_80800924_chbilldrillplate,
    0, 0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0xC, 0, func_80800358_chbilldrillplate,
    actor_new, {{-32760, 3090}}, func_80800738_chbilldrillplate, NULL};
ActorData D_8080116C_chbilldrillplate = {MARKER_0A4_GI_SCREWED_PLATFORM, PROP_3DE_GI_SCREWED_PLATFORM, ASSET_7AD_MODEL_GI_SCREWED_PLATFORM, 1, NULL, func_80800DA4_chbilldrillplate, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_80800D5C_chbilldrillplate,
    actor_new, {{-32760, 3090}}, func_80800F24_chbilldrillplate, NULL};
s16 D_808011B4_chbilldrillplate[8] = {19, SFX_632_UNKNOWN, 13, 243, 268, 22, 25000, 0};
s16 D_808011C4_chbilldrillplate[8] = {19, SFX_633_GI_PLATFORM_SHAKE, 13, 243, 268, 22, 25000, 0};
s16 D_808011D4_chbilldrillplate[6] = {19, SFX_4A1_GRIMLET_SQUEAK, 13, 243, 268, 0};
s16 D_808011E0_chbilldrillplate[8] = {19, SFX_4A0_METAL_BREAK, 13, 192, 217, 24, 2, 0};
s16 D_808011F0_chbilldrillplate[24] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 32, -16192, -16256, 22, 8, 34, 307, 358, 460, 563, 21, 0, 153, 43, 256, 307, 45, 200,
    300, 282, 0, 0
};
s16 D_80801220_chbilldrillplate[10] = {19, SFX_628_GI_CHAIN_LINKS_EXPLODE, 13, 243, 268, 2, 22, 28000, 0, 0};
s16 D_80801234_chbilldrillplate[8] = {19, SFX_4C8_BREAK, 13, 217, 243, 24, 2, 0};
s16 D_80801244_chbilldrillplate[30] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 32, -16192, -16256, 22, 8, 34, 307, 358, 460, 563, 21, 0, 153, 43, 256, 307, 45, 200,
    300, 282, 0, 0, 0, 0, 0, 0, 0, 0
};

ActorData* chbilldrillplate_entrypoint_0(void)
{
    return &D_808010DC_chbilldrillplate;
}
ActorData* chbilldrillplate_entrypoint_1(void)
{
    return &D_80801124_chbilldrillplate;
}
ActorData* chbilldrillplate_entrypoint_2(void)
{
    return &D_8080116C_chbilldrillplate;
}

void func_80800024_chbilldrillplate(Actor* arg0)
{
    if (flag_getValue(func_80800FCC_chbilldrillplate()->unkC))
    {
        actor_mark_delete(arg0);
        return;
    }
    _subaddiefade_entrypoint_14(arg0);
    PLATE_DATA(arg0)->unk10 = (rand_percentChance(0.5f) ? -1.0f : 1.0f) * 200.0f;
}

void func_808000B0_chbilldrillplate(Actor* arg0)
{
    switch (arg0->unk70_10)
    {
        case 1:
            break;

        case 2:
            if (timer_reachedZero_dupe(&((f32*)arg0->actorData)[5]))
            {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808011B4_chbilldrillplate);
                ((f32*)arg0->actorData)[5] = 0.4f;
            }
            arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1] + time_getDelta() * 600.0f);
            arg0->position[1] += time_getDelta() * 50.0f;
            if (_subaddieDll_entrypoint_6(arg0, 0xB))
            {
                _chbounce_entrypoint_3(arg0->rotation[1]);
                _chbounce_entrypoint_5(0x1B, arg0);
                func_80101FDC(arg0, 3);
                func_8010A624(arg0);
                actor_disableCollision(arg0);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808011B4_chbilldrillplate);
                PLATE_DATA(arg0)->unk18 = 1.2f;
            }
            break;

        case 3:
            arg0->rotation[0] = ml_normalizeAngle_f(arg0->rotation[0] + time_getDelta() * ((f32*)arg0->actorData)[4]);
            if (timer_reachedZero(&PLATE_DATA(arg0)->unk18))
            {
                func_808002A0_chbilldrillplate(arg0);
            }
            if (!arg0->unk78_3)
            {
                _subaddiefade_entrypoint_3(arg0);
                func_80101FDC(arg0, 4);
                func_80103110(arg0, 0);
            }
            break;
    }
}

s32 func_80800240_chbilldrillplate(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg)
    {
        case EVENT_3F_ACTOR_HIT:
            if (_subaddieDll_entrypoint_5(arg0, *(Unk80132ED0**)&arg2))
            {
                func_80103110(arg0, 1);
                func_80101FDC(arg0, 2);
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808002A0_chbilldrillplate(Actor* arg0)
{
    Actor* plates[4];
    s32 count;
    s32 i;
    s32 remaining;
    BillDrillPlateConfig* config;

    count = _subaddiefind_entrypoint_4(PROP_3DC_GI_PLATFORM_SCREW, plates, 4);
    remaining = count;
    for (i = 0; i < count; i++)
    {
        if ((s32)plates[i]->unk70_10 >= 3)
        {
            remaining--;
        }
    }
    if (remaining == 3 || remaining == 0)
    {
        config = func_80800FCC_chbilldrillplate();
        if (remaining == 0)
        {
            flag_setValueTrue(config->unkC);
        }
        _glcutDll_entrypoint_6(config->unk2, config->unkE);
    }
}

void func_80800358_chbilldrillplate(Actor* arg0)
{
    BillDrillPlateConfig* config;
    BillDrillPlateMem* mem;

    config = func_80801020_chbilldrillplate();
    mem = actor_getAdditionalMem(arg0, 0);
    PLATE_DATA(arg0)->unk1C = 600.0f;
    PLATE_DATA(arg0)->unk10 = arg0->position[1];
    arg0->position[1] += config->unk4;
    _subaddielink_entrypoint_0(&mem->link);
    _subaddiefade_entrypoint_14(arg0);
    if (config->unk10)
    {
        mem->unk8 = 25.0f;
    }
}

void func_80800408_chbilldrillplate(Actor* arg0)
{
    BillDrillPlateMem* mem;
    f32 floorY;
    f32 delta;
    f32 pos[3];
    s32 i;
    Emitter *particles;
    Actor* linked;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10)
    {
        case 1:
            break;

        case 2:
            if (!arg0->unk64_20)
            {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808011C4_chbilldrillplate);
                arg0->unk64_20 = TRUE;
            }
            _subaddieDll_entrypoint_7(arg0, 8);
            if (_subaddielink_entrypoint_2(&mem->link))
            {
                _subaddieDll_entrypoint_7(_subaddielink_entrypoint_4(&mem->link), 8);
            }
            if (timer_reachedZero(&arg0->unk58))
            {
                func_80800B9C_chbilldrillplate(arg0);
                func_80101FDC(arg0, 4);
            }
            break;

        case 3:
            if (!arg0->unk64_20)
            {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808011C4_chbilldrillplate);
                arg0->unk64_20 = TRUE;
            }
            if (timer_reachedZero(&PLATE_DATA(arg0)->unk18))
            {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808011D4_chbilldrillplate);
            }
            _subaddieDll_entrypoint_7(arg0, 8);
            if (_subaddielink_entrypoint_2(&mem->link))
            {
                _subaddieDll_entrypoint_7(_subaddielink_entrypoint_4(&mem->link), 8);
            }
            if (timer_reachedZero(&arg0->unk58))
            {
                func_80101FDC(arg0, 1);
                func_80103110(arg0, 0);
            }
            break;

        case 4:
            delta = time_getDelta();
            arg0->position[1] -= PLATE_DATA(arg0)->unk1C * delta;
            PLATE_DATA(arg0)->unk1C += 2500.0f * delta;
#ifdef AVOID_UB
            // The probe sets floorY only when it hits the floor; on a miss the plate keeps falling.
            floorY = arg0->position[1];
#endif
            __chbilldrillplate_findFloor(arg0, &floorY, PLATE_DATA(arg0)->unk1C * delta);
            if (arg0->position[1] < floorY)
            {
                arg0->position[1] = floorY;
                PLATE_DATA(arg0)->unk1C = 600.0f;
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808011E0_chbilldrillplate);
                particles = func_800B53A4(8);
                for (i = 0; i < 8; i++)
                {
                    ml_vec3f_copy(pos, arg0->position);
                    ml_translateAngleDist(pos, i * 45.0f, rand_fBounded(100.0f, 120.0f));
                    func_800BABB8(particles, pos, arg0->position, 1.5f, D_808011F0_chbilldrillplate);
                }
                func_800E15CC(0, 30.0f, 0.9f);
                func_80018820(0, 2.0f, 0.3f);
                func_80101FDC(arg0, 5);
                func_80103110(arg0, 0);
            }
            if (_subaddielink_entrypoint_2(&mem->link))
            {
                linked = _subaddielink_entrypoint_4(&mem->link);
                linked->position[1] = arg0->position[1] + mem->unk8;
                func_80103014(linked);
            }
            break;
    }
}

s32 func_80800738_chbilldrillplate(Actor* arg0, s32 msg, s32 arg2)
{
    BillDrillPlateConfig* config;
    BillDrillPlateMem* mem;
    BillDrillPlateConfig* entry;
    Actor* other;

    if (msg == EVENT_49_MAP_LOADED)
    {
        config = func_80801020_chbilldrillplate();
        if (arg2 == config->unkE)
        {
            func_80103110(arg0, 1);
            if (flag_getValue(config->unkC))
            {
                func_80101FDC(arg0, 2);
                arg0->unk58 = 1.0f;
                func_800FC660(0x10);
                other = func_80800978_chbilldrillplate(arg0);
                PLATE_DATA(other)->unk14 = 0;
                _capod_entrypoint_13(other->unk0, NULL, config->unk8, 0x900);
                return TRUE;
            }
            PLATE_DATA(arg0)->unk14 = 1;
            PLATE_DATA(arg0)->unk18 = 0.5f;
            func_80101FDC(arg0, 3);
            arg0->unk58 = 1.0f;
            _capod_entrypoint_13(arg0->unk0, NULL, config->unkA, 0x900);
            return TRUE;
        }
    }
    if (msg == EVENT_95_ACTOR_SPAWNED)
    {
        mem = actor_getAdditionalMem(arg0, 0);
        entry = func_80801020_chbilldrillplate();
        if (entry->unk12)
        {
            _subaddieDll_entrypoint_0(arg0);
        }
        func_80103140(arg0, entry->unk6, arg0->unk0->unk16);
        _subaddielink_entrypoint_0(&mem->link);
        if (entry->unk10)
        {
            other = _subaddiefind_entrypoint_0(arg0->position, entry->unk10, -1, 0);
            if (other != NULL)
            {
                _subaddielink_entrypoint_1(&mem->link, other->unk0);
            }
        }
        if (!_glcutDll_entrypoint_19(entry->unkE))
        {
            if (flag_getValue(entry->unkC))
            {
                PLATE_DATA(arg0)->unk14 = 0;
                arg0->position[1] = PLATE_DATA(arg0)->unk10;
            }
            else
            {
                PLATE_DATA(arg0)->unk14 = 1;
            }
        }
        other = _subaddielink_entrypoint_4(&mem->link);
        if (other != NULL)
        {
            other->position[1] = arg0->position[1] + mem->unk8;
            func_80103014(other);
        }
    }
    return FALSE;
}

void func_80800924_chbilldrillplate(Actor* arg0, GraphicsBuffers *arg1)
{
    modelRender_setAppendageVisibility(1, func_80801020_chbilldrillplate()->unk13 ? 0 : PLATE_DATA(arg0)->unk14);
    actor_draw(arg0, arg1);
}

Actor* func_80800978_chbilldrillplate(Actor* arg0)
{
    f32 pos[3];
    f32 pos2[3];

    switch (map_getCurrent())
    {
        case MAP_101_GI_FLOOR_1:
            ml_vec3f_assign_value(pos, 180.0f, 480.0f, 180.0f);
            ml_vec3f_add(pos, arg0->position);
            func_80108528(PROP_473_EXPLODING_CHAIN_LINKS, pos, 0, &arg0);
            ml_vec3f_assign_value(pos, -180.0f, 480.0f, 180.0f);
            ml_vec3f_add(pos, arg0->position);
            func_80108528(PROP_473_EXPLODING_CHAIN_LINKS, pos, 0, &arg0);
            ml_vec3f_assign_value(pos, 180.0f, 480.0f, -180.0f);
            ml_vec3f_add(pos, arg0->position);
            func_80108528(PROP_473_EXPLODING_CHAIN_LINKS, pos, 0, &arg0);
            ml_vec3f_assign_value(pos, -180.0f, 480.0f, -180.0f);
            ml_vec3f_add(pos, arg0->position);
            func_80108528(PROP_473_EXPLODING_CHAIN_LINKS, pos, 0, &arg0);
            break;

        case MAP_107_GI_FLOOR_2_ELECTROMAGNET_CHAMBER:
            ml_vec3f_assign_value(pos2, 130.0f, 20.0f, 130.0f);
            ml_vec3f_add(pos2, arg0->position);
            func_80108528(PROP_473_EXPLODING_CHAIN_LINKS, pos2, 0, &arg0);
            ml_vec3f_assign_value(pos2, -130.0f, 20.0f, 130.0f);
            ml_vec3f_add(pos2, arg0->position);
            func_80108528(PROP_473_EXPLODING_CHAIN_LINKS, pos2, 0, &arg0);
            ml_vec3f_assign_value(pos2, 130.0f, 20.0f, -130.0f);
            ml_vec3f_add(pos2, arg0->position);
            func_80108528(PROP_473_EXPLODING_CHAIN_LINKS, pos2, 0, &arg0);
            ml_vec3f_assign_value(pos2, -130.0f, 20.0f, -130.0f);
            ml_vec3f_add(pos2, arg0->position);
            func_80108528(PROP_473_EXPLODING_CHAIN_LINKS, pos2, 0, &arg0);
            break;
    }
    return arg0;
}

void func_80800B9C_chbilldrillplate(Actor* arg0)
{
    f32 pos[3];
    f32 pos2[3];

    switch (map_getCurrent())
    {
        case MAP_101_GI_FLOOR_1:
            ml_vec3f_assign_value(pos, 180.0f, 680.0f, 180.0f);
            ml_vec3f_add(pos, arg0->position);
            event_setVec3(pos);
            event_sendToActorsOfType(PROP_473_EXPLODING_CHAIN_LINKS, EVENT_05_EXPLODE, 0);
            _subaddieaudioquick_entrypoint_2(arg0, pos, D_80801220_chbilldrillplate);
            break;

        case MAP_107_GI_FLOOR_2_ELECTROMAGNET_CHAMBER:
            ml_vec3f_assign_value(pos2, 130.0f, 220.0f, 130.0f);
            ml_vec3f_add(pos2, arg0->position);
            event_setVec3(pos2);
            event_sendToActorsOfType(PROP_473_EXPLODING_CHAIN_LINKS, EVENT_05_EXPLODE, 0);
            _subaddieaudioquick_entrypoint_2(arg0, pos2, D_80801220_chbilldrillplate);
            break;
    }
}

// func_80800C98_chbilldrillplate
s32 __chbilldrillplate_findFloor(Actor* arg0, f32* arg1, f32 arg2)
{
    f32 start[3];
    f32 end[3];
    f32 normal[3];
    s32 hit;

    ml_vec3f_copy(start, arg0->position);
    ml_vec3f_copy(end, arg0->position);
    start[1] += 20.0f + arg2;
    end[1] -= 20.0f;
    func_8010A624(arg0);
    hit = func_800C6A7C(start, end, normal, 0x20020) ? TRUE : FALSE;
    func_8010A63C(arg0);
    if (hit)
    {
        *arg1 = end[1];
    }
    return hit;
}

void func_80800D5C_chbilldrillplate(Actor* arg0)
{
    if (flag_getValue(func_80800FCC_chbilldrillplate()->unkC))
    {
        actor_mark_delete(arg0);
        return;
    }
    _subaddiefade_entrypoint_14(arg0);
}

void func_80800DA4_chbilldrillplate(Actor* arg0)
{
    f32 center[3];
    f32 pos[3];
    Emitter *particles;
    s32 i;

    if (arg0->unk70_10 == 2 && timer_reachedZero(&arg0->unk58))
    {
        ml_vec3f_copy(center, arg0->position);
        center[1] -= 150.0f;
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801234_chbilldrillplate);
        particles = func_800B53A4(5);
        for (i = 0; i < 5; i++)
        {
            ml_vec3f_copy(pos, arg0->position);
            ml_translateAngleDist(pos, i * 72.0f, rand_fBounded(100.0f, 120.0f));
            func_800BABB8(particles, pos, center, 1.4f, D_80801244_chbilldrillplate);
        }
        _chexploder_entrypoint_3(arg0, center, 8);
    }
}

s32 func_80800F24_chbilldrillplate(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg)
    {
        case EVENT_95_ACTOR_SPAWNED:
            if (flag_getValue(func_80800FCC_chbilldrillplate()->unkC))
            {
                func_80101FDC(arg0, 2);
                arg0->unk58 = 0.16f;
                func_80103110(arg0, 1);
            }
            break;

        case EVENT_90_EXPLODER_CREATED:
            _chexploder_entrypoint_6(actorList_getFromMarker(event_getPointer()), 500.0f, 600.0f);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

BillDrillPlateConfig* func_80800FCC_chbilldrillplate(void)
{
    s32 map;
    s32 i;

    map = map_getCurrent();
    for (i = 0; i < 3; i++)
    {
        if (map == D_808010A0_chbilldrillplate[i].unk0)
        {
            return &D_808010A0_chbilldrillplate[i];
        }
    }
    return NULL;
}

BillDrillPlateConfig* func_80801020_chbilldrillplate(void)
{
    s32 map;
    s32 i;

    map = map_getCurrent();
    for (i = 0; i < 3; i++)
    {
        if (map == D_808010A0_chbilldrillplate[i].unk2)
        {
            return &D_808010A0_chbilldrillplate[i];
        }
    }
    return NULL;
}
