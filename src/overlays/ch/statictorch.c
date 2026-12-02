#include "ch/statictorch.h"

typedef struct {
    /* 0x00 */ f32 flamePos[3];
} StaticTorchData;

#define TORCH_DATA(a) ((StaticTorchData*)(a)->actorData)

void func_80800140_chstatictorch(Actor* arg0);

void func_80800090_chstatictorch(Actor* arg0);
void func_80800000_chstatictorch(Actor* arg0, GraphicsBuffers *arg1);
void func_808000EC_chstatictorch(Actor* arg0);
void func_808000E4_chstatictorch(Actor *arg0);
s32 func_80800180_chstatictorch(Actor* arg0, s32 msg, s32 arg2);

s16 D_80800230_chstatictorch[12] = {19, SFX_483_FIRE_CRACKING, 22, 10000, 14, 307, 368, 384, 1, 500, 1500, 0};
ActorData D_80800248_chstatictorch = {MARKER_20E_STATIC_TORCH, PROP_2AE_STATIC_TORCH, ASSET_674_MODEL_ENEMY_TORCH, 1, NULL, func_80800090_chstatictorch, func_80105834, func_80800000_chstatictorch,
    0, 0, 0.0f, 0, 0, {{0, 35}}, func_808000EC_chstatictorch, NULL, 0, 0, func_808000E4_chstatictorch,
    actor_new, {{0, 0}}, func_80800180_chstatictorch, NULL};

void func_80800000_chstatictorch(Actor* arg0, GraphicsBuffers *arg1)
{
    actor_draw(arg0, arg1);
    if (arg0->unk7C_12) {
        func_800DBEFC(func_80104130(), 5, TORCH_DATA(arg0)->flamePos);
        TORCH_DATA(arg0)->flamePos[1] += 10.0f;
        if (actor_getAdditionalMem(arg0, 1)) {
            _suflamefx_entrypoint_3(actor_getAdditionalMem(arg0, 1), arg1);
        }
    }
}

void func_80800090_chstatictorch(Actor* arg0)
{
    func_8008FB10(arg0->position, 40.0f, 0.0f, 1.0f);
    _suflamefx_entrypoint_2(actor_getAdditionalMem(arg0, 1), TORCH_DATA(arg0)->flamePos);
    func_80800140_chstatictorch(arg0);
}

void func_808000E4_chstatictorch(Actor *arg0) 
{
}

void func_808000EC_chstatictorch(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 1)) {
        _suflamefx_entrypoint_1(arg0, 1);
    }
    if (arg0->unk5F) {
        sfxsource_freeSfxsourceByIndex(arg0->unk5F);
        arg0->unk5F = 0;
    }
}

void func_80800140_chstatictorch(Actor* arg0)
{
    _subaddieaudioloop_entrypoint_4(arg0, arg0->unk7C_12 ? TORCH_DATA(arg0)->flamePos : arg0->position, 1, D_80800230_chstatictorch);
}

s32 func_80800180_chstatictorch(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            _suflamefx_entrypoint_0(arg0, 1, 0xF, ASSET_9EB_SPRITE_RED_CIRCLE);
            _suflamefx_entrypoint_7(actor_getAdditionalMem(arg0, 1), arg0->position, 0.4f, 0.5f, 11.0f, 3, 0.95f);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chstatictorch_entrypoint_0(void)
{
    return &D_80800248_chstatictorch;
}
