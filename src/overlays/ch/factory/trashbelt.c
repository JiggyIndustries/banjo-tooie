#include "ch/factory/trashbelt.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4[7];
} TrashBeltData;

void func_80800000_chfactorytrashbelt(Actor* arg0);
void func_808001EC_chfactorytrashbelt(Actor* arg0, GraphicsBuffers* arg1);
s32 func_8080041C_chfactorytrashbelt(Actor* arg0, s32 arg1, s32 arg2);

u32 D_808005C0_chfactorytrashbelt[5] = {0x130527, 0xA0080, 0x164650, 0x100C8, 0x17700000};
Vec3f D_808005D4_chfactorytrashbelt = {{-7e+02f, 0.0f, 0.0f}};
Vec3f D_808005E0_chfactorytrashbelt = {{0.0f, 9e+01f, 0.0f}};
ActorData D_808005EC_chfactorytrashbelt = {344, 1027, 0x87D, 1, NULL, func_80800000_chfactorytrashbelt, func_80105834, func_808001EC_chfactorytrashbelt,
    0, 0, 0.0f, 0, 0, {{0, 1024}}, NULL, NULL, 0x14, 0, NULL, func_80107C2C, {{-32768,
    1026}}, func_8080041C_chfactorytrashbelt, 0, 0};

void func_80800000_chfactorytrashbelt(Actor* arg0)
{
    f32 pos[3];
    f32 wave;
    f32 timer;
    f32 period;

    character_getCoords(character_getActiveIndex(), pos);
    if (pos[0] < 500.0f && -500.0f < pos[0] && pos[2] < 600.0f && -600.0f < pos[2] && character_isStable(character_getActiveIndex()))
    {
        wave = func_800138D0(ml_map_f(pos[0], -700.0f, 700.0f, 0.0f, 1.5f) * 360.0f * 7.0f);
        ml_vec3f_assign_value(pos, 200.0f / (arg0->unk74_7 / 70.0f), wave * 1.5f * 5.0f, 0.0f);
        func_800F48BC(character_getActiveIndex(), pos);
    }
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808005C0_chfactorytrashbelt);
    timer = timer_countUp(&arg0->unk58);
    period = arg0->unk74_7 / 70.0f;
    if (period <= timer)
    {
        arg0->unk58 -= period;
    }
}

void func_808001EC_chfactorytrashbelt(Actor* arg0, GraphicsBuffers* arg1)
{
    TrashBeltData* data;
    f32 offset;
    f32 t;
    s32 i;
    Vec3f pos;
    Vec3f rot;

    data = (TrashBeltData*)actor_getAdditionalMem(arg0, 0);
    offset = ml_map_f(arg0->unk58, 0.0f, arg0->unk74_7 / 70.0f, 0.0f, 200.0f);
    for (i = 0; i < 7; i++)
    {
        pos = D_808005D4_chfactorytrashbelt;
        rot = D_808005E0_chfactorytrashbelt;
        pos.f[0] += i * 200.0f + offset;
        t = ml_map_f(pos.f[0], -700.0f, 700.0f, 0.0f, 1.0f);
        pos.f[1] = arg0->position[1] + func_800138D0(t * 360.0f * 7.0f) * 1.5f;
        rot.f[0] = func_800138D0(t * 360.0f * 7.0f);
        data->unk0 = i;
        func_800DF830(1);
        func_800DF47C(func_801017D0, arg0);
        func_800DE498(arg1, pos.f, rot.f, 1.0f, NULL, func_8010347C(arg0->unk0));
    }
}

s32 func_8080041C_chfactorytrashbelt(Actor* arg0, s32 arg1, s32 arg2)
{
    TrashBeltData* data;
    s16 model;
    s32 temp;
    s32 i;
    s32 j;

    data = (TrashBeltData*)actor_getAdditionalMem(arg0, 0);
    switch (arg1)
    {
    case EVENT_95_ACTOR_SPAWNED:
        for (j = 0; j < 7; j++)
        {
            data->unk4[j] = 0;
        }
        break;
    case 0x29:
        temp = *(s32*)&arg2;
        for (i = 0; i < 7; i++)
        {
            data->unk4[i] = func_80100D24(temp, arg0->unk0->unk14, 1, 1, arg0->unk0->unk16, 0);
        }
        return 1;
    case 0x2A:
        for (j = 0; j < 7; j++)
        {
            if (data->unk4[j] != 0)
            {
                func_80100E18(data->unk4[j]);
                data->unk4[j] = 0;
            }
        }
        return 1;
    case 0x1F:
        model = data->unk4[data->unk0];
        func_800DF818(func_80100A74(model, 0));
        func_800DF660(2, -2, NULL, arg0->alpha);
        func_800DF720(func_80100AC4(model));
        return 1;
    default:
        return 0;
    }
    return 1;
}

ActorData* chfactorytrashbelt_entrypoint_0()
{
    return &D_808005EC_chfactorytrashbelt;
}
