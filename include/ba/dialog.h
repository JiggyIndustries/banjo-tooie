#ifndef __BA_DIALOG__
#define __BA_DIALOG__

#include "common.h"
#include "ba/marker.h"
#include "ba/interrupt.h"
#include "ba/playerposition.h"
#include "core2/bs/statemachine.h"
#include "core2/gc/dialog.h"
#include "core2/flags_bitfield.h"
#include "core2/character.h"

typedef struct {
    u8 unk0[0x1A];
    u16 unk1A_5 : 11;
    u16 unk1A_0 : 5;
} UNKBADIALOGARG0;

void _badialog_entrypoint_0(Unk80132ED0 *, s32, s32);
void _badialog_entrypoint_1(Unk80132ED0 *, s32, s32);
s32 _badialog_entrypoint_2(Unk80132ED0 *, s32, s32);
s32 _badialog_entrypoint_3(PlayerState*, u32, u32);
s32 _badialog_entrypoint_4(PlayerState*, u32, u32, GameFlag);

#endif // __BA_DIALOG__
