#include "ch/floater.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
} FloaterData;

typedef struct {
    /* 0x00 */ PropLookupKey unk0;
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

void func_808000C0_chfloater(Actor *actor);
void func_8080000C_chfloater(Actor* arg0);

ActorData D_808002A0_chfloater = {MARKER_2AB_FLOATER, PROP_349_FLOATER, 0xFFFF, 1, NULL, func_8080000C_chfloater, func_80102EC0, actor_draw,
    0x28A, 0, 0.0f, 0, 0, {{0, 18436}}, NULL, NULL, 0x54, 0, func_808000C0_chfloater,
    actor_new, {{-32768, 17426}}, NULL, NULL};

ActorData* chfloater_entrypoint_0(void)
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
    MlWave *waves;
    Cube *unk_0;
    FloaterRecord *found;
    s32 pos[3];
    FloaterRecord *prop;
    waves = actor_getAdditionalMem(actor, 0);
    ml_vec3f_to_vec3i(pos, actor->position);
    if (_gccubesearch_entrypoint_16(pos, &unk_0, (Prop **) &found, 2, 500)) {
        prop = found;
        prop->unkB_5 = 1;
        prop->unkB_4 = 0;
        ml_vec3s_to_vec3f(actor->position, prop->position);
        actor->rotation[1] = ml_normalizeAngle_f(2.0f * prop->unk2);
        actor->rotation[0] = ml_normalizeAngle_f(2.0f * prop->unk3);
        FLOATER_DATA(actor)->unk14 = actor->rotation[0];
        FLOATER_DATA(actor)->unk10 = 0.0f;
        FLOATER_DATA(actor)->unk18 = actor->position[1];
        func_80102FDC(actor, prop->unkA * 0.01f);
        func_80103140(actor, _gsproplookup_entrypoint_0(&prop->unk0), 0);
        _mlwave_entrypoint_0(&waves[0], 100.0f, 30.0f);
        _mlwave_entrypoint_0(&waves[1], 100.0f, 20.0f);
        _mlwave_entrypoint_0(&waves[2], 100.0f, 20.0f);
        _mlwave_entrypoint_2(&waves[0], 0.0f, 5.0f);
        _mlwave_entrypoint_2(&waves[1], 5.0f, 10.0f);
        _mlwave_entrypoint_2(&waves[2], 3.0f, 7.0f);
        func_8010A800(actor, 2);
        func_80104E78(actor);
    }
}
