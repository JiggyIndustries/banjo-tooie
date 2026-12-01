#include "ch/wandglow.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 timer;
    /* 0x14 */ f32 alpha;
    /* 0x18 */ void (*callback)(Unk80132ED0*, s32);
} WandGlowData;

#define WANDGLOW_DATA(a) ((WandGlowData*)(a)->actorData)

void func_80800218_chwandglow(Actor* arg0);
void func_80800000_chwandglow(Actor* arg0, GraphicsBuffers* arg1);
void func_808000E8_chwandglow(Actor* arg0);

ActorData D_80800410_chwandglow = {MARKER_276_WAND_GLOW, PROP_164_WAND_GLOW, ASSET_6B6_MODEL_WAND_GLOW, 1, NULL, func_80800218_chwandglow, func_80105834, func_80800000_chwandglow,
    0x7D0, 0, 0.0f, 0, 0, {{2, 4}}, func_808000E8_chwandglow, NULL, 0, 0, NULL, actor_new,
    {{-32768, 2}}, NULL, NULL};

void func_80800000_chwandglow(Actor* arg0, GraphicsBuffers* arg1)
{
    f32 playerPos[3];
    f32 rotation[3];
    f32 wandPos[3];

    character_getCoords(arg0->unk6C_0, playerPos);
    func_800F5A2C(arg0->unk6C_0, 6, wandPos);
    if (!ml_vec3f_is_equal(playerPos, wandPos)) {
        ml_vec3f_copy(arg0->position, wandPos);
    }
    ml_vec3f_assign_value(rotation, 0.0f, 0.0f, 0.0f);
    modelRender_setAlpha(ml_map_f(WANDGLOW_DATA(arg0)->alpha, 0.0f, 1.0f, 0.0f, 255.0f));
    modelRender_setDepthMode(2);
    func_800DE448(arg0->position, rotation, arg0->scale, NULL, actor_getModel(arg0->unk0));
}

void func_808000E8_chwandglow(Actor* arg0)
{
    WANDGLOW_DATA(arg0)->callback(arg0->unk0, arg0->unk6C_0);
}

void func_8080011C_chwandglow(Actor* arg0, s32 state)
{
    switch (state) {
        case 2:
            WANDGLOW_DATA(arg0)->timer = 0.4f;
            WANDGLOW_DATA(arg0)->alpha = 0.0f;
            break;

        case 3:
            WANDGLOW_DATA(arg0)->alpha = 1.0f;
            arg0->scale = 1.0f;
            break;

        case 4:
            arg0->scale = 1.0f;
            WANDGLOW_DATA(arg0)->timer = ml_map_f(WANDGLOW_DATA(arg0)->alpha, 0.0f, 1.0f, 0.0f, 0.3f);
            if (WANDGLOW_DATA(arg0)->timer == 0.0f) {
                WANDGLOW_DATA(arg0)->timer += 0.01f;
            }
            break;

        case 5:
            WANDGLOW_DATA(arg0)->alpha = 0.0f;
            break;
    }
    arg0->unk70_10 = state;
}

void func_80800218_chwandglow(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 2:
            WANDGLOW_DATA(arg0)->alpha = ml_map_f(WANDGLOW_DATA(arg0)->timer, 0.0f, 0.4f, 1, 0.0f);
            if (timer_reachedZero(&WANDGLOW_DATA(arg0)->timer)) {
                func_8080011C_chwandglow(arg0, 3);
            }
            break;

        case 3:
            arg0->scale = (arg0->scale == 1.0f) ? 0.75f : 1.0f;
            break;

        case 4:
            WANDGLOW_DATA(arg0)->alpha = ml_map_f(WANDGLOW_DATA(arg0)->timer, 0.0f, 0.3f, 0.0f, 1);
            if (timer_reachedZero(&WANDGLOW_DATA(arg0)->timer)) {
                func_8080011C_chwandglow(arg0, 5);
            }
            break;

        case 5:
            actorMarker_mark_delete(arg0->unk0);
            break;
    }
}

Unk80132ED0* chwandglow_entrypoint_0(s32 arg0, void (*arg1)(Unk80132ED0*, s32))
{
    Actor* actor;
    f32 position[3];

    func_800F5A2C(arg0, 6, position);
    actor = actor_spawnWithYaw_f32(PROP_164_WAND_GLOW, position, 0);
    actor->unk6C_0 = arg0;
    WANDGLOW_DATA(actor)->callback = arg1;
    func_8080011C_chwandglow(actor, 2);
    return actor->unk0;
}

void chwandglow_entrypoint_1(Unk80132ED0* arg0)
{
    actorMarker_mark_delete(arg0);
}

void chwandglow_entrypoint_2(Unk80132ED0* arg0)
{
    func_8080011C_chwandglow(actorList_getFromMarker(arg0), 4);
}

ActorData* chwandglow_entrypoint_3(void)
{
    return &D_80800410_chwandglow;
}
