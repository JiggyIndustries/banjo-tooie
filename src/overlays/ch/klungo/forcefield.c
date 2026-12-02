#include "ch/klungo/forcefield.h"

#define FORCEFIELD_DATA(arg0) ((KlungoForcefieldData*)(arg0)->actorData)

void chklungoforcefield_update(Actor* arg0);
void func_80800288_chklungoforcefield(Actor* arg0, GraphicsBuffers* arg1);
void func_808001D4_chklungoforcefield(Actor* arg0);
void func_8080000C_chklungoforcefield(Actor* arg0);
s32 chklungoforcefield_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800400_chklungoforcefield = {MARKER_0B4_KLUNGO_FORCE_FIELD, PROP_421_KLUNGO_FORCE_FIELD, ASSET_822_MODEL_KLUNGO_FORCE_FIELD, 1, NULL, chklungoforcefield_update, func_80105834, func_80800288_chklungoforcefield,
    0, 0, 0.0f, 0, 0, {{16, 1028}}, func_808001D4_chklungoforcefield, func_80108ED0,
    0, 0, func_8080000C_chklungoforcefield, actor_new, {{-32768, 8192}}, chklungoforcefield_eventHandler,
    NULL};
f32 D_80800448_chklungoforcefield[6] = {0.0f, 0.0f, 0.5f, 1.0f, 1.0f, 0.0f};
s32 D_80800460_chklungoforcefield[3] = {0x20, 0xE0, 0xFF};
s16 D_8080046C_chklungoforcefield[10] = {19, SFX_5B7_FORCE_FIELD_LOOP, 14, 243, 268, 25, 22, 8000, 0, 0};

ActorData* chklungoforcefield_entrypoint_0(void)
{
    return &D_80800400_chklungoforcefield;
}

void func_8080000C_chklungoforcefield(Actor* arg0)
{
    f32 dir;

    if (rand_percentChance(0.5f)) {
        dir = 1.0f;
    } else {
        dir = -1.0f;
    }
    FORCEFIELD_DATA(arg0)->unk8 = rand_fBounded(30.0f, 45.0f) * dir;
    FORCEFIELD_DATA(arg0)->unk0 = light_createNew();
    light_setPosition(FORCEFIELD_DATA(arg0)->unk0, arg0->position);
    light_setColors(FORCEFIELD_DATA(arg0)->unk0, D_80800460_chklungoforcefield);
    FORCEFIELD_DATA(arg0)->unkC = func_800E8B74(0);
    func_800E8DB0(FORCEFIELD_DATA(arg0)->unkC, 0xFF);
    func_800E8D28(FORCEFIELD_DATA(arg0)->unkC, 1.0f);
    func_800E8D5C(FORCEFIELD_DATA(arg0)->unkC, D_80800448_chklungoforcefield, 3);
    _subaddiefade_entrypoint_2(arg0);
    func_8010A828(arg0, 0x40);
}

// func_808000F0_chklungoforcefield
void chklungoforcefield_update(Actor* arg0)
{
    f32 range;

    FORCEFIELD_DATA(arg0)->unk4 += FORCEFIELD_DATA(arg0)->unk8 * time_getDelta();
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_8080046C_chklungoforcefield);
    _subaddieaudioloop_entrypoint_1(arg0, func_800F12D4(_subaddiefade_entrypoint_0(arg0), 0.0f, 255.0f, 8000.0f, 32767.0f));
    if (FORCEFIELD_DATA(arg0)->unk0 != 0) {
        range = func_800F12D4(_subaddiefade_entrypoint_0(arg0), 0.0f, 255.0f, 300.0f, 800.0f);
        func_800C8E54(FORCEFIELD_DATA(arg0)->unk0, range, range + range);
    }
}

void func_808001D4_chklungoforcefield(Actor* arg0)
{
    if (FORCEFIELD_DATA(arg0)->unk0 != 0) {
        func_800C8B84(FORCEFIELD_DATA(arg0)->unk0);
        FORCEFIELD_DATA(arg0)->unk0 = 0;
    }
    if (FORCEFIELD_DATA(arg0)->unkC != 0) {
        func_800E8C08(FORCEFIELD_DATA(arg0)->unkC);
        FORCEFIELD_DATA(arg0)->unkC = 0;
    }
}

// func_80800228_chklungoforcefield
s32 chklungoforcefield_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_2C_REMOVE) {
        if (FORCEFIELD_DATA(arg0)->unk0 != 0) {
            FORCEFIELD_DATA(arg0)->unk0 = _chlightfader_entrypoint_1(FORCEFIELD_DATA(arg0)->unk0, 2.4f, 2);
        }
        _subaddiefade_entrypoint_3(arg0);
        return TRUE;
    }
    return FALSE;
}

void func_80800288_chklungoforcefield(Actor* arg0, GraphicsBuffers* arg1)
{
    f32 rotation[3];
    f32 alphaScale;
    s32 alpha;

    alpha = arg0->alpha;
    alphaScale = ml_map_f(func_800E8C58(FORCEFIELD_DATA(arg0)->unkC), 0.0f, 255.0f, 0.6f, 1.0f);
    viewport_getRotation_vec3f(rotation);
    func_80101970(arg0);
    rotation[2] += FORCEFIELD_DATA(arg0)->unk4;
    arg0->alpha = alpha * alphaScale;
    modelRender_setPreDrawCallback((void (*)(void *)) actor_predrawMethod, arg0);
    func_800DE448(arg0->position, rotation, arg0->scale, func_801018D8(arg0), func_8010347C(arg0->unk0));
    arg0->alpha = alpha;
}
