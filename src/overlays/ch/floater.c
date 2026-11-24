#include "ch/floater.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
} FloaterData;

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u32 unk2 : 8;
    /* 0x03 */ u32 unk3 : 8;
    /* 0x04 */ s16 position[3];
    /* 0x0A */ u32 unkA : 8;
    /* 0x0B */ u32 unkB_6 : 2;
    /* 0x0B */ u32 unkB_5 : 1;
    /* 0x0B */ u32 unkB_4 : 1;
    /* 0x0B */ u32 unkB_0 : 4;
} FloaterRecord;

#define FLOATER_DATA(a) ((FloaterData*)(a)->actorData)

typedef struct {
    u8 pad_0[8];
    u32 pad_8 : 26;
    u32 unk_8 : 1;
    u32 unk_8_1 : 1;
    u32 pad_8_2 : 4;
} FloaterNodeFlags;

void func_808000C0_chfloater(Actor *actor);
void func_8080000C_chfloater(Actor* arg0);
s32 _gsproplookup_entrypoint_0_raw();
s32 func_80103140_raw();

ActorData D_808002A0_chfloater = {683, 841, 0xFFFF, 1, NULL, func_8080000C_chfloater, func_80102EC0, func_80101870,
    0x28A, 0, 0.0f, 0, 0, {{0, 18436}}, NULL, NULL, 0x54, 0, func_808000C0_chfloater,
    func_80107C2C, {{-32768, 17426}}, NULL, 0, 0};

ActorData* chfloater_entrypoint_0()
{
    return &D_808002A0_chfloater;
}

void func_8080000C_chfloater(Actor* arg0)
{
    MlWave* waves;

    waves = actor_getAdditionalMem(arg0, 0);
    _mlwave_entrypoint_1(&waves[0]);
    _mlwave_entrypoint_1(&waves[1]);
    _mlwave_entrypoint_1(&waves[2]);
    arg0->rotation[2] = ml_normalizeAngle_f(_mlwave_entrypoint_5(&waves[1], -7.5f, 7.5f) + FLOATER_DATA(arg0)->unk10);
    arg0->rotation[0] = ml_normalizeAngle_f(_mlwave_entrypoint_5(&waves[0], -3.0f, 3.0f) + FLOATER_DATA(arg0)->unk14);
    arg0->position[1] = _mlwave_entrypoint_5(&waves[2], -20.0f, 20.0f) + FLOATER_DATA(arg0)->unk18;
}

// Init: snap to the nearest cube node prop within 500 units and take model, yaw, pitch and scale from it.
void func_808000C0_chfloater(Actor *actor)
{
    u8 *waves;
    s32 unk_0;
    u8 *found;
    s32 pos[3];
    u8 *prop;
    waves = actor_getAdditionalMem(actor, 0);
    ml_vec3f_to_vec3i(pos, actor->position);
    if (_gccubesearch_entrypoint_16(pos, &unk_0, &found, 2, 500)) {
        prop = found;
        ((FloaterNodeFlags *) prop)->unk_8 = 1;
        ((FloaterNodeFlags *) prop)->unk_8_1 = 0;
        ml_vec3s_to_vec3f(actor->position, prop + 4);
        actor->rotation[1] = ml_normalizeAngle_f(2.0f * (f32) (u32) prop[2]);
        actor->rotation[0] = ml_normalizeAngle_f(2.0f * (f32) (u32) prop[3]);
        ((f32 *) actor->actorData)[5] = actor->rotation[0];
        ((f32 *) actor->actorData)[4] = 0.0f;
        ((f32 *) actor->actorData)[6] = actor->position[1];
        func_80102FDC(actor, (f32) (u32) prop[0xA] * 0.01f);
        func_80103140_raw(actor, _gsproplookup_entrypoint_0_raw(prop) & 0xFFFF, 0);
        _mlwave_entrypoint_0(waves, 100.0f, 30.0f);
        prop = waves + 0x1C;
        _mlwave_entrypoint_0(prop, 100.0f, 20.0f);
        _mlwave_entrypoint_0(waves + 0x38, 100.0f, 20.0f);
        _mlwave_entrypoint_2(waves, 0.0f, 5.0f);
        _mlwave_entrypoint_2(prop, 5.0f, 10.0f);
        _mlwave_entrypoint_2(waves + 0x38, 3.0f, 7.0f);
        func_8010A800(actor, 2);
        func_80104E78(actor);
    }
}
