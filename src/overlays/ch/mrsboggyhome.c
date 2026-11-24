#include "ch/mrsboggyhome.h"

void func_80800174_chmrsboggyhome(Actor* arg0);

void func_8080005C_chmrsboggyhome(Actor* arg0);
void func_808000D0_chmrsboggyhome(Actor* arg0);
void func_8080000C_chmrsboggyhome(Actor* arg0);
s32 func_808000F0_chmrsboggyhome(Actor* arg0, s32 msg, s32 arg2);

s32 D_808001B0_chmrsboggyhome[8] = {513, 0x12BB0100, 1537, 0x12BC0200, 1024, 0x12BB0100, 0xFFFEDFFF, 0x120B0300};
u32 D_808001D0_chmrsboggyhome[8] = {0x0,        0x0,       0x40066666, 0x3EE0000,
                                    0x40066666, 0x3EE0000, 0x40066666, 0x3EE0001};
ActorData D_808001F0_chmrsboggyhome = {344, 1072, 0x6B7, 1, D_808001D0_chmrsboggyhome, func_8080005C_chmrsboggyhome, func_80105834,
    func_80101870, 0, 0, 1.75f, 0, 0, {{0, 288}}, func_808000D0_chmrsboggyhome, NULL,
    0, 0, func_8080000C_chmrsboggyhome, func_80107C2C, {{-32768, 1026}}, func_808000F0_chmrsboggyhome,
    0, 0};
s32 D_80800238_chmrsboggyhome[6] = {0x8B0000, 0x190003E, 12, 0x63C0200, 0, 0};

ActorData* chmrsboggyhome_entrypoint_0()
{
    return &D_808001F0_chmrsboggyhome;
}

void func_8080000C_chmrsboggyhome(Actor* arg0)
{
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 3);
    } else if (!flag_getValue(FLAG_1CD_UNK)) {
        actor_mark_delete(arg0);
    }
}

void func_8080005C_chmrsboggyhome(Actor* arg0)
{
    _sudeflect_entrypoint_1(arg0->position, 200.0f, 0.0f, 100.0f, 10);
    _suexpression_entrypoint_10((u32*)_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
    if (arg0->unk70_10 == 1) {
        func_80800174_chmrsboggyhome(arg0);
    }
}

void func_808000D0_chmrsboggyhome(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}

s32 func_808000F0_chmrsboggyhome(Actor* arg0, s32 msg, s32 arg2)
{
    s32 expression;

    switch (msg) {
        case 0x2E:
            func_80102424(arg0, 1);
            break;

        case 0x95:
            expression = _suexpression_entrypoint_7(arg0, 1, 0x3E);
            _suexpression_entrypoint_12((void*)expression, 60.0f, 20.0f);
            _suexpression_entrypoint_17(expression, 1000);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800174_chmrsboggyhome(Actor* arg0)
{
    _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)D_80800238_chmrsboggyhome, (s32)D_808001B0_chmrsboggyhome, 4);
}
