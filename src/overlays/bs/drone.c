#include "bs/drone.h"
typedef struct unkbsdrone {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    void* (*unk4)(PlayerState*);
    void* (*unk8)(PlayerState*);
    void* (*unkC)(PlayerState*);
    void* (*unk10)(PlayerState*);
} UNKBSDRONE;

// TU-NOTE: the overlay's .data is defined here, taken from the ROM. The table points to functions
// of other bs/drone units; IDO schedules some functions differently unless it is in this unit.
// D_80800184/88/8C/90_bsdrone are linker aliases (undefined_syms.us.txt) for D_80800180_bsdrone
// + 0x4/0x8/0xC/0x10.
extern void _bsdronegoto_entrypoint_0();
extern void _bsdronegoto_entrypoint_1();
extern void _bsdronegoto_entrypoint_2();
extern void _bsdronegoto_entrypoint_3();
extern void _bsdronelook_entrypoint_1();
extern void _bsdronelook_entrypoint_3();
extern void _bsdronelook_entrypoint_0();
extern void _bsdronelook_entrypoint_4();
extern void _bsdronesuckunder_entrypoint_1();
extern void _bsdronesuckunder_entrypoint_3();
extern void _bsdronesuckunder_entrypoint_0();
extern void _bsdronesuckunder_entrypoint_2();
extern void _bsdronexform_entrypoint_2();
extern void _bsdronexform_entrypoint_3();
extern void _bsdronexform_entrypoint_1();
extern void _bsdronevanish_entrypoint_0();
extern void _bsdronevanish_entrypoint_1();
extern void _bsdronevanish_entrypoint_2();
extern void _bsdroneslide_entrypoint_0();
extern void _bsdroneslide_entrypoint_1();
extern void _bsdroneslide_entrypoint_2();
extern void _bsdronejump_entrypoint_2();
extern void _bsdronejump_entrypoint_4();
extern void _bsdronejump_entrypoint_1();
extern void _bsdronejump_entrypoint_3();
extern void _bsdronefired_entrypoint_1();
extern void _bsdronefired_entrypoint_3();
extern void _bsdronefired_entrypoint_0();
extern void _bsdronefired_entrypoint_2();
extern void _bsdronebubbled_entrypoint_1();
extern void _bsdronebubbled_entrypoint_3();
extern void _bsdronebubbled_entrypoint_0();
extern void _bsdronebubbled_entrypoint_2();
extern void _bsdronebubbled_entrypoint_5();
extern void _bsdronebubbled_entrypoint_7();
extern void _bsdronebubbled_entrypoint_4();
extern void _bsdronebubbled_entrypoint_6();
extern void _bsdronewaitbabykaz_entrypoint_1();
extern void _bsdronewaitbabykaz_entrypoint_3();
extern void _bsdronewaitbabykaz_entrypoint_0();
extern void _bsdronewaitbabykaz_entrypoint_2();
extern void _bsdronefalldie_entrypoint_1();
extern void _bsdronefalldie_entrypoint_3();
extern void _bsdronefalldie_entrypoint_0();
extern void _bsdronefalldie_entrypoint_2();

UNKBSDRONE D_80800180_bsdrone[16] = {{1, 0, 0, 0, _bsdronegoto_entrypoint_0, _bsdronegoto_entrypoint_1, _bsdronegoto_entrypoint_2,
    _bsdronegoto_entrypoint_3}, {2, 0, 0, 0, _bsdronelook_entrypoint_1, _bsdronelook_entrypoint_3,
    _bsdronelook_entrypoint_0, _bsdronelook_entrypoint_4}, {3, 0, 0, 0, _bsdronesuckunder_entrypoint_1,
    _bsdronesuckunder_entrypoint_3, _bsdronesuckunder_entrypoint_0, _bsdronesuckunder_entrypoint_2},
    {4, 0, 0, 0, _bsdronexform_entrypoint_2, _bsdronexform_entrypoint_3, _bsdronexform_entrypoint_1,
    func_80099AA8}, {5, 0, 0, 0, NULL, NULL, NULL, NULL}, {6, 0, 0, 0, _bsdronevanish_entrypoint_0,
    _bsdronevanish_entrypoint_1, _bsdronevanish_entrypoint_2, func_80099AA8}, {7,
    0, 0, 0, _bsdronebitten_entrypoint_1, _bsdronebitten_entrypoint_3, _bsdronebitten_entrypoint_0,
    func_80099AA8}, {8, 0, 0, 0, _bsdronebitten_entrypoint_7, _bsdronebitten_entrypoint_9,
    _bsdronebitten_entrypoint_6, _bsdronebitten_entrypoint_8}, {9, 0, 0, 0, _bsdroneslide_entrypoint_0,
    _bsdroneslide_entrypoint_1, _bsdroneslide_entrypoint_2, func_80099B94}, {0xA,
    0, 0, 0, _bsdronejump_entrypoint_2, _bsdronejump_entrypoint_4, _bsdronejump_entrypoint_1,
    _bsdronejump_entrypoint_3}, {0xB, 0, 0, 0, _bsdronefired_entrypoint_1, _bsdronefired_entrypoint_3,
    _bsdronefired_entrypoint_0, _bsdronefired_entrypoint_2}, {0xC, 0, 0, 0, _bsdronebubbled_entrypoint_1,
    _bsdronebubbled_entrypoint_3, _bsdronebubbled_entrypoint_0, _bsdronebubbled_entrypoint_2},
    {0xD, 0, 0, 0, _bsdronebubbled_entrypoint_5, _bsdronebubbled_entrypoint_7, _bsdronebubbled_entrypoint_4,
    _bsdronebubbled_entrypoint_6}, {0xE, 0, 0, 0, _bsdronewaitbabykaz_entrypoint_1,
    _bsdronewaitbabykaz_entrypoint_3, _bsdronewaitbabykaz_entrypoint_0, _bsdronewaitbabykaz_entrypoint_2},
    {0xF, 0, 0, 0, _bsdronefalldie_entrypoint_1, _bsdronefalldie_entrypoint_3, _bsdronefalldie_entrypoint_0,
    _bsdronefalldie_entrypoint_2}, {0, 0, 0, 0, NULL, NULL, NULL, NULL}};

s32 func_80800000_bsdrone(PlayerState* self)
{
    s32 temp_v0;
    s32 var_a1;

    temp_v0 = _badrone_entrypoint_3(self);
    var_a1 = 0;
    while (D_80800180_bsdrone[var_a1].unk0 != 0)
    {
        if (D_80800180_bsdrone[var_a1].unk0 == temp_v0)
            return var_a1;
        var_a1++;
    }
    return 0;
}

void bsdrone_entrypoint_0(PlayerState* self)
{
    _badrone_entrypoint_4(self);
    D_80800180_bsdrone[func_80800000_bsdrone(self)].unk4(self);
}

void bsdrone_entrypoint_1(PlayerState* self)
{
    D_80800180_bsdrone[func_80800000_bsdrone(self)].unk8(self);
}

void bsdrone_entrypoint_2(PlayerState* self)
{
    D_80800180_bsdrone[func_80800000_bsdrone(self)].unkC(self);
}

void bsdrone_entrypoint_3(PlayerState* self)
{
    void* (*temp_v1)(PlayerState*);

    temp_v1 = D_80800180_bsdrone[func_80800000_bsdrone(self)].unk10;
    if (temp_v1 != NULL) {
        temp_v1(self);
    }
}