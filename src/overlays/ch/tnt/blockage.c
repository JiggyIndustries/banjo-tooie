#include "ch/tnt/blockage.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
} TntBlockageData;

#define TNTBLOCKAGE_DATA(a) ((TntBlockageData *) (a)->actorData)

void func_80800184_chtntblockage(Actor* arg0);

void func_8080000C_chtntblockage(Actor* arg0);
void func_80800088_chtntblockage(Actor* arg0);
s32 func_808000B8_chtntblockage(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800240_chtntblockage = {MARKER_158_GENERIC, PROP_145_TNT_BLOCKAGE, ASSET_692_MODEL_GGM_TNT_BLOCKAGE, 1, NULL, func_8080000C_chtntblockage, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2052}}, NULL, NULL, 0, 0, func_80800088_chtntblockage,
    actor_new, {{-32760, 11266}}, func_808000B8_chtntblockage, NULL};
s16 D_80800288_chtntblockage[10] = {19, SFX_43F_HEAVY_STUFF_FALLING, 10, 230, 22, 28000, 1, 1250, 2500, 0};
s16 D_8080029C_chtntblockage[58] = {
    1296, 29, ASSET_9DD_SPRITE_SMOKE_1, 43, 2048, 2560, 34, 384, 512, 1152, 1536, 21, 0, 38, 25, 0, 7, 45, 50, 75, 32,
    -8537, 29120, 10, -100, 25, -100, 100, 75, 100, 1306, 3856, 22, 2, 29, ASSET_688_MODEL_GGM_ROCK_PIECE, 20, 45, 600, 800,
    27, -800, -600, 34, 896, 1536, 512, 768, 30, 100, 100, 13, 100, 3866, 0, 0, 0, 0
};

ActorData* chtntblockage_entrypoint_0(void)
{
    return &D_80800240_chtntblockage;
}
void func_8080000C_chtntblockage(Actor* arg0)
{
    if (arg0->unk70_10 == 2)
    {
        arg0->unk58 += time_getDelta();
        if (arg0->unk58 > 0.5f)
        {
            sfx_playCommandList(arg0->position, D_80800288_chtntblockage);
            actor_mark_delete(arg0);
        }
    }
}

void func_80800088_chtntblockage(Actor* arg0)
{
    _subaddiefade_entrypoint_14(arg0);
}

s32 func_808000A8_chtntblockage(Actor* arg0)
{
    return arg0->unk74_7 - 0x32 + FLAG_07E_GGM_CANARY_CAVE_ENTRANCE_CLEARED;
}

s32 func_808000B8_chtntblockage(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];

    switch (msg)
    {
    case EVENT_05_EXPLODE:
        ml_vec3f_copy(pos, arg0->position);
        ml_translateAngleDist(pos, arg0->rotation[1], -300.0f);
        pos[1] -= 110.0f;
        _chexploder_entrypoint_3(arg0, pos, 0);
        break;
    case EVENT_90_EXPLODER_CREATED:
        func_80800184_chtntblockage(arg0);
        break;
    case EVENT_95_ACTOR_SPAWNED:
        _chtntdetonator_entrypoint_1(arg0, func_808000A8_chtntblockage(arg0));
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void func_80800184_chtntblockage(Actor* arg0)
{
    Actor* exploder;

    exploder = actorList_getFromMarker(event_getPointer());
    _chexploder_entrypoint_12(exploder, 0x32);
    _chexploder_entrypoint_6(exploder, 1200.0f, 1400.0f);
    _chexploder_entrypoint_13(exploder, 4);
    _chexploder_entrypoint_15(exploder, 1, 1.2f);
    func_800BABB8(0, arg0->position, TNTBLOCKAGE_DATA(exploder)->unk0, arg0->scale, D_8080029C_chtntblockage);
    flag_setValueTrue(func_808000A8_chtntblockage(arg0));
    func_80101FDC(arg0, 2);
    func_80103110(arg0, 1);
}
