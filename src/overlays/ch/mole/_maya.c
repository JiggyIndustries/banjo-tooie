#include "ch/mole.h"

void func_80800090_chmole_maya(Actor* a0);
void func_80800024_chmole_maya(Actor* a0);
s32 func_80800000_chmole_maya(Actor* a0, s32 a1, s32 a2);
void func_808000C0_chmole_maya(Actor* actor);
void func_80800144_chmole_maya(Actor *arg0);
void func_8080014C_chmole_maya(Actor* actor);
s32 func_80800180_chmole_maya(Actor* actor, s32 eventId, s32 arg2);

MoveData D_808001E0_chmole_maya[3] = {{1, 0xD44, 3394, 0xD43, 20, 0xFF, 0x23, 0xE, 0}, {1, 0xD47, 3397, 0xD46, 21, 0xFF,
    0x1E, 0xF, 0}, {1, 0xD4A, 3400, 0xD49, 22, 0xFF, 0x19, 0x10, 0}};
ActorData D_80800210_chmole_maya = {746, 423, 0, 1, NULL, func_80800090_chmole_maya, NULL, func_8010A730, 0x1F4, 0,
    0.0f, 0, 0, {{8, 4}}, NULL, NULL, 0, 0, func_80800024_chmole_maya, func_80107C2C,
    {{-32768, 8706}}, func_80800000_chmole_maya, NULL};
ActorData D_80800258_chmole_maya = {344, 779, 0, 1, NULL, func_808000C0_chmole_maya, func_80105834, func_8010A730, 0x1388,
    0, 0.0f, 0, 0, {{8, 5}}, func_80800144_chmole_maya, NULL, 0, 0, func_8080014C_chmole_maya,
    func_80107C2C, {{-32768, 2}}, func_80800180_chmole_maya, NULL};

s32 func_80800000_chmole_maya(Actor* a0, s32 a1, s32 a2)
{
	return _sumole_entrypoint_3(a0, a1, a2, D_808001E0_chmole_maya);
}

void func_80800024_chmole_maya(Actor* a0)
{
	_sumole_entrypoint_0(a0, 0);
	a0->unk74_7 = a0->unk74_7 - 0x32;
	a0->unk54 = a0->unk74_7;
}

void func_80800090_chmole_maya(Actor* a0)
{
	_sumole_entrypoint_4(a0, D_808001E0_chmole_maya);
}

ActorData* chmole_maya_entrypoint_0(void)
{
	return &D_80800210_chmole_maya;
}

void func_808000C0_chmole_maya(Actor* actor)
{
    if ((func_8010C500(actor) != 0) && (func_8008FA2C(-1, 0) != 0))
    {
        actor->unk7C_14 = 0;
        flag_setValueTrue(FLAG_506_FTT_CS_JAMJARS);
        _subaddiedialog_entrypoint_11(actor->unk0, 0xDBFU, 0xCU, actor->position, 0x6FU);
        _capod_entrypoint_13(actor->unk0, NULL, 0xBU, 0x20U);
    }
}

void func_80800144_chmole_maya(Actor *arg0) 
{

}

void func_8080014C_chmole_maya(Actor* actor)
{
    if (flag_getValue(FLAG_506_FTT_CS_JAMJARS) != 0)
    {
        actor_mark_delete(actor);
    }
}

s32 func_80800180_chmole_maya(Actor* actor, s32 eventId, s32 arg2)
{
    switch (eventId)
    {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
        {
            _capod_entrypoint_14();
            actor_mark_delete(actor);
            break;
        }
        default:
            return 0;
    }
    return 1;
}

ActorData* chmole_maya_entrypoint_1(void)
{
    return &D_80800258_chmole_maya;
}
