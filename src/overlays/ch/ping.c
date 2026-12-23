#include "ch/ping.h"

typedef struct {
    /* 0x00 */ s32 character;
    /* 0x04 */ f32 timer;
} PingData;

void func_808001B8_chping(Actor* arg0);
void func_80800000_chping(Actor* arg0, GraphicsBuffers* arg1);

ActorData D_80800410_chping = {MARKER_27B_PING, PROP_169_PING, ASSET_6DF_MODEL_SUBMARINE_PING, 1, NULL, func_808001B8_chping, func_80105834, func_80800000_chping,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 8, 0, NULL, actor_new, {{0,
    0}}, NULL, NULL};

void func_80800000_chping(Actor* arg0, GraphicsBuffers* arg1)
{
    PingData* data;
    ModelBin *model;
    s32 i;
    f32 t;
    f32 rotation[3];
    f32 scale;
    f32 size;
    f32 wave;

    data = actor_getAdditionalMem(arg0, 0);
    model = actor_getModel(arg0->unk0);
    viewport_getRotation_vec3f(rotation);
    for (i = 0; i < 3; i++) {
        t = data->timer;
        t -= i * 0.4f;
        if (t < 0.0f || 3.0f < t) {
            continue;
        }
        scale = ml_map_f(t, 0.0f, 3.0f, 0.5f, 30.0f);
        size = ml_map_f(data->timer, 0.0f, 3.0f, 40.0f, 0.0f);
        wave = ml_sin_deg(ml_quotient_fractional_f(data->timer, 0.5) * 360.0f);
        modelRender_setAlpha(10.0f + size + size * wave);
        modelRender_setDepthMode(2);
        func_800DE448(arg0->position, rotation, scale, NULL, model);
    }
}

void func_808001B8_chping(Actor* arg0)
{
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 radius;
    f32 timer;
    f32 pos[3];
    s32 character;
    PingData* data;

    data = actor_getAdditionalMem(arg0, 0);
    character = data->character;
    character_getCoords(character, pos);
    pos[1] += 60.0f;
    ml_vec3f_copy(arg0->position, pos);
    timer = data->timer;
    sp5C = ml_quotient_fractional_f(timer, 0.5f);
    sp58 = ml_sin_deg(sp5C * 360.0f);
    sp54 = ml_sin_deg(sp5C * 360.0f + 180.0f);
    sp50 = ml_map_f(timer, 0.0f, 3.0f, 3.0f, 0.01f);
    func_800C4B90(func_800A940C(character), sp58 * sp50, sp54 * sp50);
    if (timer < 3.0f) {
        radius = ml_map_f(timer, 0.0f, 3.0f, 14.0f, 840.0f);
        actor_enableCollision(arg0);
        func_800CB840(5, (s32) arg0);
        func_80109CC4(arg0->position, radius, arg0->unk0);
        func_800CB870();
        actor_disableCollision(arg0);
    }
    data->timer += time_getDelta();
    if (4.2f < data->timer) {
        actorMarker_mark_delete(arg0->unk0);
    }
}

ActorMarker* chping_entrypoint_0(s32 character)
{
    Actor* actor;
    f32 pos[3];
    PingData* data;

    character_getCoords(character, pos);
    actor = actor_spawnWithYaw_f32(PROP_169_PING, pos, 0);
    data = actor_getAdditionalMem(actor, 0);
    data->timer = 0.0f;
    data->character = character;
    actor_disableCollision(actor);
    return actor->unk0;
}

ActorData* chping_entrypoint_1(void)
{
    return &D_80800410_chping;
}
