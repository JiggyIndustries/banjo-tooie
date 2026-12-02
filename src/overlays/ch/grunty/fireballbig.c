#include "ch/grunty/fireballbig.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ f32 unk10[3];
} GruntyFireballbigData;

#define GRUNTYFIREBALLBIG_DATA(a) ((GruntyFireballbigData *) (a)->actorData)

void func_8080034C_chgruntyfireballbig(Actor* actor);
void func_808004C4_chgruntyfireballbig(Actor* actor);
void func_80800590_chgruntyfireballbig(Actor* actor);

void func_80800030_chgruntyfireballbig(Actor* actor);
void func_8080000C_chgruntyfireballbig(Actor* actor);
s32 func_808001B4_chgruntyfireballbig(Actor* actor, s32 arg1, s32 arg2);

ActorData D_80800680_chgruntyfireballbig = {MARKER_2B0_GRUNTY_FIREBALL_BIG, PROP_4F6_GRUNTY_FIREBALL_BIG, ASSET_6FB_MODEL_UNKNOWN, 1, NULL, func_80800030_chgruntyfireballbig, func_80102EC0, func_8010A73C,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, func_8080000C_chgruntyfireballbig,
    actor_new, {{-32768, 2}}, func_808001B4_chgruntyfireballbig, NULL};
s16 D_808006C8_chgruntyfireballbig[12] = {19, SFX_52E_SPARK_LOOP, 24, 1, 1000, 8000, 14, 217, 243, 358, 0, 0};
s32 D_808006E0_chgruntyfireballbig[2][3] = {{255, 96, 255}, {255, 255, 255}};
s16 D_808006F8_chgruntyfireballbig[10] = {19, SFX_490_GRUNTY_SPELL_ATTACK_2, 13, 243, 268, 24, 1, 1000, 8000, 0};
f32 D_8080070C_chgruntyfireballbig[2] = {350.0f, 550.0f};
s16 D_80800714_chgruntyfireballbig[8] = {19, SFX_491_GRUNTY_SPELL_LANDING, 24, 1, 1000, 6000, 0, 0};
s16 D_80800724_chgruntyfireballbig[24] = {
    29, ASSET_9E9_SPRITE_DARK_PURPLE_SPARKLE, 21, 12, 153, 34, 256, 256, 102, 102, 39, 100, 100, 200, 200, 43, 89, 140, 45, 200,
    300, 282, 0, 0
};
s16 D_80800754_chgruntyfireballbig[26] = {
    29, ASSET_9E9_SPRITE_DARK_PURPLE_SPARKLE, 14, 50, 60, 21, 25, 153, 34, 256, 256, 102, 102, 39, 100, 100, 200, 200, 43, 64, 89,
    45, 200, 300, 0, 0
};
s16 D_80800788_chgruntyfireballbig[44] = {
    29, ASSET_9BC_SPRITE_PROP_UNKNOWN, 25, 1, 5, 27, 305, 578, 45, 9, 15, 14, 10, 20, 22, 1536, 38, -268, -218, -217, 227,
    205, 247, 34, 460, 512, 64, 89, 21, 25, 153, 43, 102, 128, 47, 23, 25, 25, 0, 0, 0, 238, 0, 0
};

ActorData* chgruntyfireballbig_entrypoint_0(void)
{
    return &D_80800680_chgruntyfireballbig;
}

void func_8080000C_chgruntyfireballbig(Actor* actor)
{
    GRUNTYFIREBALLBIG_DATA(actor)->unkC = 0;
    func_80109EEC(actor, 0x40);
}

void func_80800030_chgruntyfireballbig(Actor* actor)
{
    f32 sp2C;

    _subaddieaudioloop_entrypoint_4(actor, actor->position, 1U, D_808006C8_chgruntyfireballbig);
    switch (actor->unk70_10)
    {
    case 1:
        func_808004C4_chgruntyfireballbig(actor);
        break;
    case 2:
        func_80800590_chgruntyfireballbig(actor);
        if (func_8010B990(actor, 0x400007) & 0x20)
        {
            func_80018820(0, 1.2f, 0.22f);
            func_800E15CC(0, 24.0f, 0.84f);
            func_8080034C_chgruntyfireballbig(actor);
        }
        else
        {
            func_808004C4_chgruntyfireballbig(actor);
        }
        break;
    case 3:
        sp2C = time_getDelta();
        func_808004C4_chgruntyfireballbig(actor);
        actor->position[1] -= GRUNTYFIREBALLBIG_DATA(actor)->unk8 * sp2C;
        GRUNTYFIREBALLBIG_DATA(actor)->unk8 = GRUNTYFIREBALLBIG_DATA(actor)->unk8 + (800.0f * sp2C);
        if (actor->position[1] <= GRUNTYFIREBALLBIG_DATA(actor)->unk4)
        {
            actor_mark_delete(actor);
        }
        break;
    }
    if (GRUNTYFIREBALLBIG_DATA(actor)->unkC != 0)
    {
        light_setPosition(GRUNTYFIREBALLBIG_DATA(actor)->unkC, actor->position);
        light_setColors(GRUNTYFIREBALLBIG_DATA(actor)->unkC, D_808006E0_chgruntyfireballbig[globalTimer_getTimeMasked(1)]);
    }
}

s32 func_808001B4_chgruntyfireballbig(Actor* actor, s32 arg1, s32 arg2)
{
    f32 sp34[3];
    u32* temp_a0;

    switch (arg1)
    {
    case EVENT_0A_TRIGGER:
        actor->unk6C_0 = (arg2 >> 0x10) & 0xFFFF;
        GRUNTYFIREBALLBIG_DATA(actor)->unk0 = event_getFloat();
        actor_enableCollision(actor);
        func_80101FDC(actor, 2U);
        character_getCoords(actor->unk6C_0, sp34);
        temp_a0 = &actor->actorData[4];
        sp34[1] += 50.0f;
        ml_getdiff_vec3f((f32*)temp_a0, sp34, actor->position);
        ml_vec3f_set_length((f32*)temp_a0, (f32)(arg2 & 0xFFFF));
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_808006F8_chgruntyfireballbig);
        break;
    case EVENT_40_ACTOR_KILLED:
        func_8080034C_chgruntyfireballbig(actor);
        break;
    case EVENT_95_ACTOR_SPAWNED:
        GRUNTYFIREBALLBIG_DATA(actor)->unkC = light_createNew();
        light_setPosition(GRUNTYFIREBALLBIG_DATA(actor)->unkC, actor->position);
        func_800C8D4C(GRUNTYFIREBALLBIG_DATA(actor)->unkC, D_8080070C_chgruntyfireballbig);
        break;
    case EVENT_9B_SPELL_DROPPED:
        func_80101FDC(actor, 3U);
        GRUNTYFIREBALLBIG_DATA(actor)->unk4 = arg2;
        GRUNTYFIREBALLBIG_DATA(actor)->unk8 = -150.0f;
        if (GRUNTYFIREBALLBIG_DATA(actor)->unkC != 0)
        {
            GRUNTYFIREBALLBIG_DATA(actor)->unkC = _chlightfader_entrypoint_1(GRUNTYFIREBALLBIG_DATA(actor)->unkC, 1.5f, 2);
        }
        break;
    default:
        return 0;
    }
    return 1;
}

void func_8080034C_chgruntyfireballbig(Actor* actor)
{
    f32 sp7C[3];
    f32 sp70[3];
    Emitter *temp_s5;
    s32 var_s1;
    actor_disableCollision(actor);
    _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80800714_chgruntyfireballbig);
    ml_vec3f_copy(sp7C, actor->position);
    sp7C[1] += -10.0f;
    temp_s5 = func_800B53A4(0xA);
    for (var_s1 = 0; var_s1 < 0xA; var_s1++)
    {
        ml_vec3f_getVecFromYaw(sp70, (f32)var_s1 * 36.0f, rand_fBounded(60.0f, 80.0f));
        ml_vec3f_add(sp70, actor->position);
        func_800BABB8(temp_s5, sp70, sp7C, 1.0f, D_80800724_chgruntyfireballbig);
    }

    if (GRUNTYFIREBALLBIG_DATA(actor)->unkC)
    {
        GRUNTYFIREBALLBIG_DATA(actor)->unkC = _chlightfader_entrypoint_1(GRUNTYFIREBALLBIG_DATA(actor)->unkC, 1.5f, 2);
    }
    actor_mark_delete(actor);
}

void func_808004C4_chgruntyfireballbig(Actor* actor)
{
    f32 sp2C[3];

    func_800BBCB8(actor->position, actor->position, actor->scale * 1.2f, 1, D_80800788_chgruntyfireballbig);
    ml_vec3f_copy(sp2C, GRUNTYFIREBALLBIG_DATA(actor)->unk10);
    ml_vec3f_set_length(sp2C, 100.0f);
    ml_vec3f_apply_scale(sp2C, -1.0f);
    ml_vec3f_add(sp2C, actor->position);
    func_800BBCB8(sp2C, actor->position, actor->scale * 0.8f, 1, D_80800754_chgruntyfireballbig);
}

void func_80800590_chgruntyfireballbig(Actor* actor)
{
    f32 sp3C[3];
    f32 sp34[2];
    s32 pad;

    if (!(actor->unk64_20) && (func_800F6438(actor->unk6C_0) != 0))
    {
        character_getCoords(actor->unk6C_0, sp3C);
        sp3C[1] += 50.0f;
        if (ml_vec3f_distance_sq(actor->position, sp3C) < (GRUNTYFIREBALLBIG_DATA(actor)->unk0 * GRUNTYFIREBALLBIG_DATA(actor)->unk0))
        {
            actor->unk64_20 = 1;
            return;
        }
        func_800F18FC(actor->position, sp3C, sp34);
        func_800EEBF0(GRUNTYFIREBALLBIG_DATA(actor)->unk10, sp34, ml_vec3f_magnitude(GRUNTYFIREBALLBIG_DATA(actor)->unk10));
    }
}
