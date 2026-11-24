#include "ch/tnt/hut.h"

void func_80800170_chtnthut(Actor* arg0);

void func_80800014_chtnthut(Actor* arg0);
void func_8080000C_chtnthut(s32 arg0);
s32 func_808000B0_chtnthut(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800220_chtnthut = {344, 330, 0x6A8, 1, NULL, func_80800014_chtnthut, func_80105834, func_80101870,
    0, 0xBB8, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_8080000C_chtnthut,
    func_80107C2C, {{-32768, 11266}}, func_808000B0_chtnthut, 0, 0};
s32 D_80800268_chtnthut[28] = {0x410001D, 0x9DD002B, 0x8000A00, 0x220200, 0x2800600, 0x8000015, 38, 0x190000, 0x7002C,
    0xFFEC0014, 0xFFEC0014, 0x280014, 0x20DEA7, 0x71C0000A, 0xFF060032, 0xFF0600FA,
    0xC800FA, 0x41A0F10, 0x1D06A3, 0x14002D, 0x1F402EE, 0x2200B3, 0xCC0066, 0x99001E,
    0x500050, 0xD0064, 0x5FEA7, 0xF1A0000};
s16 D_808002D8_chtnthut[12] = {42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, -1};

ActorData* chtnthut_entrypoint_0()
{
    return &D_80800220_chtnthut;
}
void func_8080000C_chtnthut(s32 arg0) 
{
}
void func_80800014_chtnthut(Actor* arg0)
{
    if (arg0->unk70_10 == 2)
    {
        arg0->unk58 += time_getDelta();
        if (arg0->unk58 > 0.5f)
        {
            func_800C4104(0x43F, 0.9f, 0x6D60, arg0->position, 1250.0f, 2500.0f);
            actor_mark_delete(arg0);
        }
    }
}

s32 func_808000B0_chtnthut(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];

    switch (msg)
    {
    case 5:
        ml_vec3f_copy(pos, arg0->position);
        ml_translateAngleDist(pos, arg0->rotation[1], -100.0f);
        pos[1] += 75.0f;
        _chexploder_entrypoint_3(arg0, pos, 0);
        break;
    case 0x90:
        func_80800170_chtnthut(arg0);
        break;
    case EVENT_95_ACTOR_SPAWNED:
        _chtntdetonator_entrypoint_1(arg0, FLAG_084_UNK);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void func_80800170_chtnthut(Actor* arg0)
{
    Actor* exploder;

    exploder = func_80106790(func_80101080());
    _chexploder_entrypoint_12(exploder, 0x3C);
    _chexploder_entrypoint_13((s32)exploder, 4);
    _chexploder_entrypoint_10(exploder, D_808002D8_chtnthut);
    func_800BABB8(0, arg0->position, (f32*)exploder->actorData, arg0->scale, D_80800268_chtnthut);
    func_80101FDC(arg0, 2);
    func_80103110(arg0, 1);
    flag_setValueTrue(FLAG_084_UNK);
}
