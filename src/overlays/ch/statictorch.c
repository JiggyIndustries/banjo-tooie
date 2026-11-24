#include "ch/statictorch.h"

typedef struct {
    /* 0x00 */ f32 flamePos[3];
} StaticTorchData;

#define TORCH_DATA(a) ((StaticTorchData*)(a)->actorData)

void func_80800140_chstatictorch(Actor* arg0);

void func_80800090_chstatictorch(Actor* arg0);
void func_80800000_chstatictorch(Actor* arg0, void* arg1);
void func_808000EC_chstatictorch(Actor* arg0);
void func_808000E4_chstatictorch(s32 arg0);
s32 func_80800180_chstatictorch(Actor* arg0, s32 msg, s32 arg2);

u32 D_80800230_chstatictorch[6] = {0x130483, 0x162710, 0xE0133, 0x1700180, 0x101F4, 0x5DC0000};
ActorData D_80800248_chstatictorch = {526, 686, 0x674, 1, NULL, func_80800090_chstatictorch, func_80105834, func_80800000_chstatictorch,
    0, 0, 0.0f, 0, 0, {{0, 35}}, func_808000EC_chstatictorch, NULL, 0, 0, func_808000E4_chstatictorch,
    func_80107C2C, {{0, 0}}, func_80800180_chstatictorch, 0, 0};

void func_80800000_chstatictorch(Actor* arg0, void* arg1)
{
    func_80101870(arg0, arg1);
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

void func_808000E4_chstatictorch(s32 arg0) 
{
}

void func_808000EC_chstatictorch(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 1)) {
        _suflamefx_entrypoint_1(arg0, 1);
    }
    if (arg0->unk5F) {
        func_800C2FDC(arg0->unk5F);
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
        case 0x95:
            _suflamefx_entrypoint_0(arg0, 1, 0xF, 0x9EB);
            _suflamefx_entrypoint_7(actor_getAdditionalMem(arg0, 1), arg0->position, 0.4f, 0.5f, 11.0f, 3, 0.95f);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chstatictorch_entrypoint_0()
{
    return &D_80800248_chstatictorch;
}
