#include "core2/1EAEB40.h"

typedef struct {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ s16 unk2;
} Struct_8012B430;

extern Struct_8012B430 D_8012B430;

// TU-NOTE: the .data of this file is defined here in C. Its tables hold pointers to functions of
// this file; IDO's assembler schedules some of these functions differently unless the tables are
// defined in the same unit. Values are taken from the ROM.
extern void _gcgoto_entrypoint_9();
extern void _gcgoto_entrypoint_10();
extern void _gcgoto_entrypoint_11();
extern void _chcoderoombits_entrypoint_1();
extern void _chpotogoldgame_entrypoint_2();
extern void _chprisonbits_entrypoint_5();
extern void _gcgoto_entrypoint_7();

void func_800D5300(s32 arg0, s32 arg1);
void func_800D530C(s32 arg0, s32 arg1);

void (*D_8011B680[80])(Prop*, void*) = {func_800D5300, func_800D5300, _gcgoto_entrypoint_9, _gcgoto_entrypoint_10, _gcgoto_entrypoint_11,
    func_800D5300, func_800D5300, func_800D5300, _chcoderoombits_entrypoint_1, func_800D5300,
    func_800D5300, func_800D5300, func_800D5300, func_800D5300, func_800D5300, func_800D5300,
    func_800D5300, func_800D5300, func_800D5300, func_800D5300, func_800D5300, func_800D5300,
    func_800D5300, _chpotogoldgame_entrypoint_2, func_800D5300, func_800D5300, func_800D5300,
    func_800D5300, _chprisonbits_entrypoint_5, _gcgoto_entrypoint_7, func_800D5300,
    func_800D5300, func_800D5300, func_800D5300, func_800D5300, func_800D5300, func_800D5300,
    func_800D5300, func_800D5300, func_800D5300, func_800D5300, func_800D5300, func_800D5300,
    func_800D5300, func_800D5300, func_800D5300, func_800D5300, func_800D5300, func_800D5300,
    func_800D5300, func_800D5300, func_800D5300, func_800D5300, func_800D5300, func_800D5300,
    func_800D5300, func_800D5300, func_800D5300, func_800D5300, func_800D5300, func_800D5300,
    func_800D5300, func_800D5300, func_800D5300, func_800D5300, func_800D5300, func_800D5300,
    func_800D5300, func_800D5300, func_800D5300, func_800D5300, func_800D5300, func_800D5300,
    func_800D5300, func_800D5300, func_800D5300, func_800D5300, func_800D5300, func_800D5300,
    func_800D5300};
void (*D_8011B7C0[80])(Prop*, void*) = {func_800D530C, func_800D530C, func_800D530C, func_800D530C, func_800D530C, func_800D530C,
    func_800D530C, func_800D530C, func_800D530C, func_800D530C, func_800D530C, func_800D530C,
    func_800D530C, func_800D530C, func_800D530C, func_800D530C, func_800D530C, func_800D530C,
    func_800D530C, func_800D530C, func_800D530C, func_800D530C, func_800A5598, func_800A5598,
    func_800A5598, func_800A5598, func_800A5598, func_800A5598, func_800A5598, func_800A5598,
    func_800A5598, func_800A5598, func_800A5598, func_800A5598, func_800A5598, func_800A5598,
    func_800A5598, func_800A5598, func_800A5598, func_800A5598, func_800A5598, func_800A5598,
    func_800A5550, func_80090038, func_800D530C, func_800D530C, func_800D530C, func_800D530C,
    func_800D530C, func_800D530C, func_800D530C, func_800D530C, func_800D530C, func_800D530C,
    func_800D530C, func_800D530C, func_800D530C, func_800D530C, func_800D530C, func_800D530C,
    func_800D530C, func_800D530C, func_800D530C, func_800D530C, func_800D530C, func_800D530C,
    func_800D530C, func_800D530C, func_800D530C, func_800D530C, func_800D530C, func_800D530C,
    func_800D530C, func_800D530C, func_800D530C, func_800D530C, func_800D530C, func_800D530C,
    NULL, NULL};

void func_800D5250()
{
    func_800D52B0();
}

void func_800D5270(void)
{
    D_8012B430.unk1 = 0;
}

void func_800D527C(s32 arg0)
{
    D_8012B430.unk0 = arg0 + 1;
    D_8012B430.unk1 = 1;
}

u8 func_800D5298(void)
{
    return D_8012B430.unk1;
}

u8 func_800D52A4(void)
{
    return D_8012B430.unk0;
}

void func_800D52B0()
{
    D_8012B430.unk1 = 0;
    D_8012B430.unk2 = -1;
    D_8012B430.unk0 = 0;
}

void func_800D52CC(s32 arg0)
{
    func_800D52B0();
    D_8012B430.unk2 = arg0;
}

s16 func_800D52F4(void)
{
    return D_8012B430.unk2;
}

void func_800D5300(s32 arg0, s32 arg1) {
}
void func_800D530C(s32 arg0, s32 arg1) {
}

void func_800D5318(Prop* prop, void* arg1)
{
    s32 time;

    switch (_gspropctrl_entrypoint_2(prop))
    {
    case 3:
        time = func_8001211C();
        if ((s32)(_gspropctrl_entrypoint_3(prop) + 1) != time)
        {
            D_8011B680[_gspropctrl_entrypoint_4(prop)](prop, arg1);
        }
        _gspropctrl_entrypoint_5(prop, time);
        break;
    case 5:
        _gcsectionskip_entrypoint_1(prop, prop->PropID + 0xA0, prop->unkC_0, prop->unkA_0, arg1);
        break;
    case 4:
        D_8011B7C0[_gspropctrl_entrypoint_4(prop)](prop, arg1);
        break;
    }
}

s32 func_800D5424(s32 arg0)
{
    return arg0 - 0x16;
}

s32 func_800D542C(s32 arg0)
{
    return arg0 + 0x9A;
}
