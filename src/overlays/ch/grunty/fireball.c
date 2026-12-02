#include "ch/grunty/fireball.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ f32 unk10[3];
} GruntyFireballData;

#define GRUNTYFIREBALL_DATA(a) ((GruntyFireballData *) (a)->actorData)

void func_80800260_chgruntyfireball(Actor*);
void func_808003D8_chgruntyfireball(Actor*);

void func_80800030_chgruntyfireball(Actor* actor);
void func_8080000C_chgruntyfireball(Actor* actor);
s32 func_80800130_chgruntyfireball(Actor* actor, s32 arg1, s32 arg2);

ActorData D_80800480_chgruntyfireball = {MARKER_1BB_GRUNTY_FIREBALL, PROP_4F2_GRUNTY_FIREBALL, ASSET_6FB_MODEL_UNKNOWN, 1, NULL, func_80800030_chgruntyfireball, func_80102EC0, func_8010A73C,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, func_8080000C_chgruntyfireball,
    actor_new, {{-32768, 2}}, func_80800130_chgruntyfireball, NULL};
s16 D_808004C8_chgruntyfireball[12] = {19, SFX_52E_SPARK_LOOP, 24, 1, 1000, 8000, 14, 192, 217, 358, 0, 0};
s32 D_808004E0_chgruntyfireball[2][3] = {{192, 255, 124}, {255, 255, 255}};
s16 D_808004F8_chgruntyfireball[10] = {19, SFX_48F_GRUNTY_SPELL_ATTACK_1, 24, 13, 243, 268, 1, 1000, 8000, 0};
f32 D_8080050C_chgruntyfireball[2] = {350.0f, 550.0f};
s16 D_80800514_chgruntyfireball[8] = {19, SFX_491_GRUNTY_SPELL_LANDING, 24, 1, 1000, 6000, 0, 0};
s16 D_80800524_chgruntyfireball[24] = {
    29, ASSET_9E1_SPRITE_GREEN_SPARKLE, 21, 12, 153, 34, 256, 256, 102, 102, 39, 100, 100, 200, 200, 43, 89, 140, 45, 200,
    300, 282, 0, 0
};
s16 D_80800554_chgruntyfireball[26] = {
    29, ASSET_9E1_SPRITE_GREEN_SPARKLE, 14, 50, 60, 21, 25, 153, 34, 256, 256, 102, 102, 39, 100, 100, 200, 200, 43, 64, 89,
    45, 200, 300, 0, 0
};
s16 D_80800588_chgruntyfireball[44] = {
    29, ASSET_9B9_SPRITE_PROP_UNKNOWN, 25, 1, 5, 27, 305, 578, 45, 9, 15, 14, 10, 20, 22, 1536, 38, -268, -218, -217, 227,
    205, 247, 34, 460, 512, 64, 89, 21, 25, 153, 43, 102, 128, 47, 23, 25, 25, 0, 0, 0, 238, 0, 0
};

ActorData* chgruntyfireball_entrypoint_0(void)
{
    return &D_80800480_chgruntyfireball;
}

void func_8080000C_chgruntyfireball(Actor* actor)
{
    GRUNTYFIREBALL_DATA(actor)->unkC = 0;
    func_80109EEC(actor, 0x40);
}

void func_80800030_chgruntyfireball(Actor* actor)
{
    _subaddieaudioloop_entrypoint_4(actor, actor->position, 1U, D_808004C8_chgruntyfireball);
    switch (actor->unk70_10)
    {
    case 1:
        func_808003D8_chgruntyfireball(actor);
        break;
    case 2:
        if (func_8010B990(actor, 0x400007) & 0x20)
        {
            func_80018820(0, 1.0f, 0.18f);
            func_800E15CC(0, 22.0f, 0.8f);
            func_80800260_chgruntyfireball(actor);
        }
        else
        {
            func_808003D8_chgruntyfireball(actor);
        }
        break;
    }
    if (GRUNTYFIREBALL_DATA(actor)->unkC != 0)
    {
        light_setPosition(GRUNTYFIREBALL_DATA(actor)->unkC, actor->position);
        light_setColors(GRUNTYFIREBALL_DATA(actor)->unkC, D_808004E0_chgruntyfireball[globalTimer_getTimeMasked(1)]);
    }
}

s32 func_80800130_chgruntyfireball(Actor* actor, s32 arg1, s32 arg2)
{
    f32 sp34[3];
    s32 temp_v0;
    u32* temp_a0;

    switch (arg1)
    {
    case EVENT_0A_TRIGGER:
        actor_enableCollision(actor);
        func_80101FDC(actor, 2U);
        func_8010D09C((arg2 >> 0x10) & 0xFFFF, sp34, 0);
        temp_a0 = &actor->actorData[4];
        sp34[1] += 50.0f;
        ml_getdiff_vec3f((f32*)temp_a0, sp34, actor->position);
        ml_vec3f_set_length((f32*)temp_a0, (f32)(arg2 & 0xFFFF));
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_808004F8_chgruntyfireball);
        break;
    case EVENT_40_ACTOR_KILLED:
        func_80800260_chgruntyfireball(actor);
        break;
    case EVENT_95_ACTOR_SPAWNED:
        temp_v0 = light_createNew();
        GRUNTYFIREBALL_DATA(actor)->unkC = temp_v0;
        light_setPosition(temp_v0, actor->position);
        func_800C8D4C(GRUNTYFIREBALL_DATA(actor)->unkC, D_8080050C_chgruntyfireball);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800260_chgruntyfireball(Actor* actor)
{
    f32 sp7C[3];
    f32 sp70[3];
    Emitter *temp_s5;
    s32 var_s1;

    actor_disableCollision(actor);
    _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80800514_chgruntyfireball);
    ml_vec3f_copy(sp7C, actor->position);
    sp7C[1] += -10.0f;
    temp_s5 = func_800B53A4(0xA);
    for (var_s1 = 0; var_s1 < 0xA; var_s1++)
    {
        ml_vec3f_getVecFromYaw(sp70, (f32)var_s1 * 36.0f, rand_fBounded(60.0f, 80.0f));
        ml_vec3f_add(sp70, actor->position);
        func_800BABB8(temp_s5, sp70, sp7C, 1.0f, D_80800524_chgruntyfireball);
    }
    if (GRUNTYFIREBALL_DATA(actor)->unkC != 0)
    {
        GRUNTYFIREBALL_DATA(actor)->unkC = _chlightfader_entrypoint_1(GRUNTYFIREBALL_DATA(actor)->unkC, 1.5f, 2);
    }
    actor_mark_delete(actor);
}

void func_808003D8_chgruntyfireball(Actor* actor)
{
    f32 sp2C[3];
    func_800BBCB8(actor->position, actor->position, 1.0f, 1, D_80800588_chgruntyfireball);
    ml_vec3f_copy(sp2C, GRUNTYFIREBALL_DATA(actor)->unk10);
    ml_vec3f_set_length(sp2C, 100.0f);
    ml_vec3f_apply_scale(sp2C, -1.0f);
    ml_vec3f_add(sp2C, actor->position);
    func_800BBCB8(sp2C, actor->position, 0.8f, 1, D_80800554_chgruntyfireball);
}
