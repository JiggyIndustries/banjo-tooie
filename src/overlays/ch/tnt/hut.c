#include "ch/tnt/hut.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
} TntHutData;

#define TNTHUT_DATA(a) ((TntHutData *) (a)->actorData)

void func_80800170_chtnthut(Actor* arg0);

void func_80800014_chtnthut(Actor* arg0);
void func_8080000C_chtnthut(Actor *arg0);
s32 func_808000B0_chtnthut(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800220_chtnthut = {MARKER_158_GENERIC, PROP_14A_TNT_HUT, ASSET_6A8_MODEL_GGM_TNT_HUT, 1, NULL, func_80800014_chtnthut, func_80105834, actor_draw,
    0, 0xBB8, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_8080000C_chtnthut,
    actor_new, {{-32768, 11266}}, func_808000B0_chtnthut, NULL};
s16 D_80800268_chtnthut[56] = {
    1040, 29, ASSET_9DD_SPRITE_SMOKE_1, 43, 2048, 2560, 34, 512, 640, 1536, 2048, 21, 0, 38, 25, 0, 7, 44, -20, 20, -20,
    20, 40, 20, 32, -8537, 29120, 10, -250, 50, -250, 250, 200, 250, 1050, 3856, 29, ASSET_6A3_MODEL_CRATE_PIECE, 20, 45,
    500, 750, 34, 179, 204, 102, 153, 30, 80, 80, 13, 100, 5, -345, 3866, 0
};
s16 D_808002D8_chtnthut[12] = {42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, -1};

ActorData* chtnthut_entrypoint_0(void)
{
    return &D_80800220_chtnthut;
}
void func_8080000C_chtnthut(Actor *arg0) 
{
}
void func_80800014_chtnthut(Actor* arg0)
{
    if (arg0->unk70_10 == 2)
    {
        arg0->unk58 += time_getDelta();
        if (arg0->unk58 > 0.5f)
        {
            func_800C4104(SFX_43F_HEAVY_STUFF_FALLING, 0.9f, 0x6D60, arg0->position, 1250.0f, 2500.0f);
            actor_mark_delete(arg0);
        }
    }
}

s32 func_808000B0_chtnthut(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];

    switch (msg)
    {
    case EVENT_05_EXPLODE:
        ml_vec3f_copy(pos, arg0->position);
        ml_translateAngleDist(pos, arg0->rotation[1], -100.0f);
        pos[1] += 75.0f;
        _chexploder_entrypoint_3(arg0, pos, 0);
        break;
    case EVENT_90_EXPLODER_CREATED:
        func_80800170_chtnthut(arg0);
        break;
    case EVENT_95_ACTOR_SPAWNED:
        _chtntdetonator_entrypoint_1(arg0, FLAG_084_GGM_TNT_HUT_BLOWN_UP);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void func_80800170_chtnthut(Actor* arg0)
{
    Actor* exploder;

    exploder = actorList_getFromMarker(event_getPointer());
    _chexploder_entrypoint_12(exploder, 0x3C);
    _chexploder_entrypoint_13(exploder, 4);
    _chexploder_entrypoint_10(exploder, D_808002D8_chtnthut);
    func_800BABB8(0, arg0->position, TNTHUT_DATA(exploder)->unk0, arg0->scale, D_80800268_chtnthut);
    func_80101FDC(arg0, 2);
    func_80103110(arg0, 1);
    flag_setValueTrue(FLAG_084_GGM_TNT_HUT_BLOWN_UP);
}
