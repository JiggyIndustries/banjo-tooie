#ifndef __GC_DIALOG_DLL_H__
#define __GC_DIALOG_DLL_H__

#include "common.h"
#include "core2/1EC8070.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ f32 unk4[3];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u8 pad16[0x2];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ u8 pad28[0x4];
} DialogDllUnk184;

typedef struct {
    /* 0x00 */ u8 unk0_7 : 2;
    /* 0x00 */ u8 unk0_5 : 2;
    /* 0x00 */ u8 pad0_3 : 4;
} DialogDllUnk11C;

typedef struct {
    /* 0x000 */ u8 pad0[0x100];
    /* 0x100 */ s32 unk100;
    /* 0x104 */ void* unk104[2];
    /* 0x10C */ s32 unk10C[2];
    /* 0x114 */ u8 unk114[2];
    /* 0x116 */ u8 unk116[2];
    /* 0x118 */ s16 unk118[2];
    /* 0x11C */ DialogDllUnk11C unk11C[2];
    /* 0x11E */ u8 pad11E[0x2];
    /* 0x120 */ void* unk120[2];
    /* 0x128 */ s16 unk128[2];
    /* 0x12C */ void* unk12C;
    /* 0x130 */ u8 pad130[0x28];
    /* 0x158 */ s8 unk158;
    /* 0x159 */ u8 unk159;
    /* 0x15A */ s16 unk15A;
    /* 0x15C */ u8 unk15C;
    /* 0x15D */ u8 unk15D;
    /* 0x15E */ u16 unk15E_7 : 1;
    /* 0x15E */ u16 unk15E_6 : 1;
    /* 0x15E */ u32 unk15E_5 : 1;
    /* 0x15E */ u32 unk15E_4 : 1;
    /* 0x15E */ u16 unk15E_3 : 1;
    /* 0x15E */ u32 unk15E_2 : 1;
    /* 0x15E */ u16 pad15E_0 : 2;
    /* 0x15F */ u16 unk15F_6 : 2;
    /* 0x15F */ u16 unk15F_4 : 2;
    /* 0x15F */ u16 unk15F_2 : 2;
    /* 0x15F */ u32 unk15F_0 : 2;
    union {
        struct {
            /* 0x160 */ s8 unk160;
            /* 0x161 */ u16 unk161_4 : 4;
            /* 0x161 */ u16 unk161_0 : 4;
        };
        struct {
            /* 0x160 */ u8 pad160;
            /* 0x161 */ u8 unk161_4 : 4;
        } byte;
    };
    /* 0x162 */ s16 unk162;
    /* 0x164 */ s16 unk164;
    /* 0x166 */ s8 unk166;
    /* 0x167 */ u8 unk167;
    /* 0x168 */ Unk80132ED0* unk168;
    /* 0x16C */ s32 unk16C;
    /* 0x170 */ s32 unk170;
    /* 0x174 */ s32 unk174;
    /* 0x178 */ s32 unk178;
    /* 0x17C */ u8 pad17C[0x4];
    /* 0x180 */ u8 unk180;
    /* 0x181 */ u8 pad181[0x3];
    /* 0x184 */ DialogDllUnk184 unk184[4];
} DialogDll;

void _gcdialogDll_entrypoint_0(DialogDll*);

#endif
