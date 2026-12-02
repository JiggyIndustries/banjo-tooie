#include "ch/chompaslunch.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 pad8[2];
} ChompasLunchVariant;

void func_8080017C_chchompaslunch(Actor* arg0);
void func_80800250_chchompaslunch(Actor* arg0);
void func_8080037C_chchompaslunch(Actor* arg0);

void func_80800070_chchompaslunch(Actor* arg0);
void func_8080000C_chchompaslunch(Actor* arg0);
s32 func_80800118_chchompaslunch(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_808003C0_chchompaslunch[4] = {{0.0f, 0, 0}, {4.0f, ASSET_2EE_ANIM_UNGA_BUNGA_UNKNOWN, 1}, {1.4f, ASSET_2EF_ANIM_UNGA_BUNGA_SCARED, 2}, {0.66f, ASSET_2F0_ANIM_UNGA_BUNGA_RUN, 1}};
ActorData D_808003E0_chchompaslunch = {MARKER_158_GENERIC, PROP_501_CHOMPAS_LUNCH, ASSET_7EE_MODEL_UNGA_BUNGA, 1, D_808003C0_chchompaslunch, func_80800070_chchompaslunch, func_80102EC0,
    actor_drawWithPreDrawEvent, 0, 0, 0.0f, 0, 0, {{0, 296}}, NULL, NULL, 0, 0, func_8080000C_chchompaslunch,
    actor_new, {{-32768, 1026}}, func_80800118_chchompaslunch, NULL};
ChompasLunchVariant D_80800428_chchompaslunch[3] = {{1, 1, 1, 3, {0, 0}}, {2, 2, 2, 1, {0, 0}}, {3, 2, 2, 2, {0, 0}}};
s16 D_8080044C_chchompaslunch[6] = {19, SFX_417_HITTING_AN_ENEMY_3, 13, 192, 217, 0};
f32 D_80800458_chchompaslunch[4] = {0.64f, 0.73f, 0.82f, -1.0f};
f32 D_80800468_chchompaslunch[4] = {0.0f, 0.23f, 0.32f, 0.42f};
f32 D_80800478_chchompaslunch[4] = {0.9f, 1.1f, 1.05f, 1.0f};
s16 D_80800488_chchompaslunch[4] = {SFX_5BE_CAVEMAN_TALK_3, SFX_5BC_CAVEMAN_TALK_1, SFX_5BD_CAVEMAN_TALK_2, SFX_5BD_CAVEMAN_TALK_2};
s16 D_80800490_chchompaslunch[4] = {32000, 22000, 22000, 22000};
s16 D_80800498_chchompaslunch[6] = {774, 1, 200, 3000, 7, 0};
s16 D_808004A4_chchompaslunch[14] = {19, SFX_5B6_CAVEMAN_SCARED, 13, 243, 268, 24, 0, 0, 0, 0, 0, 0, 0, 0};

ActorData* chchompaslunch_entrypoint_0(void)
{
    return &D_808003E0_chchompaslunch;
}

void func_8080000C_chchompaslunch(Actor* arg0)
{
    if (!_glcutDll_entrypoint_20()) {
        actor_mark_delete(arg0);
    }
    arg0->unk58 = 8.0f;
    arg0->unk6C_0 = rand_iBounded(0, 3);
}

void func_80800070_chchompaslunch(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 1:
            func_80800250_chchompaslunch(arg0);
            if (timer_reachedZero(&arg0->unk58)) {
                func_80102424(arg0, 2);
            }
            break;

        case 2:
            func_8080037C_chchompaslunch(arg0);
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 3);
            }
            break;

        case 3:
            func_80105230(arg0, NULL);
            break;
    }
}

s32 func_80800118_chchompaslunch(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_1F_ACTOR_PRE_DRAW:
            func_8080017C_chchompaslunch(arg0);
            break;

        case EVENT_BC_CHOMPAS_LUNCH_EATEN:
            actor_mark_delete(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080017C_chchompaslunch(Actor* arg0)
{
    actor_predrawMethod(arg0);
    modelRender_setAppendageVisibility(4, D_80800428_chchompaslunch[arg0->unk6C_0].unk0);
    modelRender_setAppendageVisibility(5, D_80800428_chchompaslunch[arg0->unk6C_0].unk2);
    modelRender_setAppendageVisibility(6, D_80800428_chchompaslunch[arg0->unk6C_0].unk4);
    modelRender_setAppendageVisibility(7, 0);
    modelRender_setAppendageVisibility(8, D_80800428_chchompaslunch[arg0->unk6C_0].unk6);
}

void func_80800250_chchompaslunch(Actor* arg0)
{
    s32 i;

    if (arg0->unk5F == 0) {
        arg0->unk5F = sfxsource_runCommandList(0, arg0->position, D_80800498_chchompaslunch);
    }
    for (i = 0; i < 4; i++) {
        if (func_80101E14(arg0, D_80800468_chchompaslunch[i])) {
            sfxsource_setSfxId(arg0->unk5F, D_80800488_chchompaslunch[i]);
            sfxsource_setPitch(arg0->unk5F, D_80800478_chchompaslunch[i] + rand_fBounded(-0.02f, 0.02f));
            sfxsource_setVolume(arg0->unk5F, D_80800490_chchompaslunch[i]);
            func_800C3BDC(arg0->unk5F);
            break;
        }
    }
    if (arg0->unk6C_0 == 0) {
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_8080044C_chchompaslunch, D_80800458_chchompaslunch);
    }
}

void func_8080037C_chchompaslunch(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808004A4_chchompaslunch, 0.0f);
}
