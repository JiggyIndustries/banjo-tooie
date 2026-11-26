#ifndef __GS_WORLDDLL_H__
#define __GS_WORLDDLL_H__

#include "common.h"
#include "core1/1E31B40.h"
#include "core2/1E7E9A0.h"
#include "core2/1E7EC10.h"
#include "core2/1E7EE40.h"
#include "core2/1E7F3A0.h"
#include "core2/1E7F4D0.h"
#include "core2/1E837B0.h"
#include "core2/1E83B90.h"
#include "core2/1E8DFA0.h"
#include "core2/1E8EFC0.h"
#include "core2/1E8F430.h"
#include "core2/1E95F80.h"
#include "core2/1E96E60.h"
#include "core2/1E97EF0.h"
#include "core2/1E993C0.h"
#include "core2/1E995C0.h"
#include "core2/1E99980.h"
#include "core2/1E9A960.h"
#include "core2/1E9F060.h"
#include "core2/1EA0210.h"
#include "core2/1EA0AA0.h"
#include "core2/1EA1270.h"
#include "core2/1EA1DA0.h"
#include "core2/1EA5180.h"
#include "core2/1EAC200.h"
#include "core2/1EAEB40.h"
#include "core2/1EAF950.h"
#include "core2/1EB2130.h"
#include "core2/1EB3750.h"
#include "core2/1EB52C0.h"
#include "core2/1EBAA10.h"
#include "core2/1EBE020.h"
#include "core2/1EC1AD0.h"
#include "core2/1EC2350.h"
#include "core2/1EC2FD0.h"
#include "core2/1EC3810.h"
#include "core2/1EC4CC0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED3900.h"
#include "core2/1ED68A0.h"
#include "core2/1ED8C80.h"
#include "core2/1ED9D70.h"
#include "core2/1EE7080.h"
#include "ca/dbio.h"
#include "ch/bounce.h"
#include "gc/collectDLL.h"
#include "gc/goto.h"
#include "gc/sectionDll.h"
#include "gc/statusDll.h"
#include "gc/water.h"
#include "gl/cutDll.h"
#include "gl/dialog.h"
#include "gl/hittabledll.h"
#include "gl/introsyncDll.h"
#include "gs/maker.h"
#include "id/worldmake.h"
#include "su/baddierouteDll.h"
#include "su/fade.h"
#include "su/lights.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u16 map;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ u16 unkE;
} GsWorldState;

void _gsworldDll_entrypoint_1(GsWorldState*);
void _gsworldDll_entrypoint_2(GsWorldState*, s32, s32, s32);
void _gsworldDll_entrypoint_3(GsWorldState*, s32);
void _gsworldDll_entrypoint_4(GsWorldState*);

#endif
