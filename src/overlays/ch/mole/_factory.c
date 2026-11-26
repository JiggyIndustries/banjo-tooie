#include "ch/mole.h"

void func_80800090_chmole_factory(Actor* a0);
void func_80800024_chmole_factory(Actor* a0);
s32 func_80800000_chmole_factory(Actor* a0, s32 a1, s32 a2);

MoveData D_808000C0_chmole_factory[3] = {{1, 0xD9E, 3484, 0xD9D, 37, 0xFF, 0x1F9, 0x16, 0}, {0x200, 0xDA1, 3487, 0xDA0, 35,
    0xFF, 0x20D, 0x17, 0}, {0x400, 0xDA4, 3490, 0xDA3, 36, 0xFF, 0x221, 0x18, 0}};
ActorData D_808000F0_chmole_factory = {746, 389, 0, 1, NULL, func_80800090_chmole_factory, NULL, func_8010A730, 0x1F4,
    0, 0.0f, 0, 0, {{8, 4}}, NULL, NULL, 0, 0, func_80800024_chmole_factory, func_80107C2C,
    {{-32768, 8706}}, func_80800000_chmole_factory, NULL};

s32 func_80800000_chmole_factory(Actor* a0, s32 a1, s32 a2)
{
	return _sumole_entrypoint_3(a0, a1, a2, D_808000C0_chmole_factory);
}

void func_80800024_chmole_factory(Actor* a0)
{
	_sumole_entrypoint_0(a0, 0);
	a0->unk74_7 = a0->unk74_7 - 0x32;
	a0->unk54 = a0->unk74_7;
}

void func_80800090_chmole_factory(Actor* a0)
{
	_sumole_entrypoint_4(a0, D_808000C0_chmole_factory);
}

ActorData* chmole_factory_entrypoint_0(void)
{
	return &D_808000F0_chmole_factory;
}

