#ifndef __GC_ZOOMBOX_H__
#define __GC_ZOOMBOX_H__
#include "common.h"
#include "core1/init.h"
#include "core1/heap.h"
#include "core2/gameloop.h"
#include "core2/sfx/source.h"
#include "core2/font.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/rand.h"
#include "core2/actor_cubepropsystem.h"
#include "ba/playerapi.h"
#include "core2/musicplayer.h"
#include "core2/actorevent.h"
#include "core2/map/warp_dispatch.h"
#include "fx/dialog.h"
#include "fx/fontstring.h"
#include "gc/audiolist.h"
#include "gl/dialog.h"

typedef struct ZoomBox {
    /* 0x000 */ char line1[0x30];
    /* 0x030 */ char line2[0x30];
    /* 0x060 */ char buf60[0x30];
    /* 0x090 */ char buf90[0x30];
    /* 0x0C0 */ char unkC0[0x30];
    /* 0x0F0 */ u8 mouth[0x40];
    /* 0x130 */ Unk80132ED0 *marker;
    /* 0x134 */ s16 unk134[3];
    /* 0x13A */ s16 unk13A;
    /* 0x13C */ s32 unk13C;
    /* 0x140 */ u16 asset;
    /* 0x142 */ u16 prev_asset;
    /* 0x144 */ u8 sfx[5];
    /* 0x149 */ u8 pad149[3];
    /* 0x14C */ f32 pitch[5];
    /* 0x160 */ s16 vol[5];
    /* 0x16A */ s16 unk16A;
    /* 0x16C */ void (*unk16C)(s32, s32);
    /* 0x170 */ u8 unk170;
    /* 0x171 */ u8 state;
    /* 0x172 */ s16 portrait_id;
    /* 0x174 */ u8 str_cnt;
    /* 0x175 */ u8 current_str_index;
    /* 0x176 */ u8 unk176;
    /* 0x177 */ u8 unk177;
    /* 0x178 */ u8 voice_count;
    /* 0x179 */ u8 unk179;
    /* 0x17A */ u8 pad17A[2];
    /* 0x17C */ char *raw_str[8];
    /* 0x19C */ u8 unk19C;
    /* 0x19D */ u8 unk19D;
    /* 0x19E */ u8 unk19E;
    /* 0x19F */ u8 pad19F;
    /* 0x1A0 */ char *unk1A0;
    /* 0x1A4 */ f32 unk1A4;
    /* 0x1A8 */ f32 unk1A8;
    /* 0x1AC */ s16 unk1AC;
    /* 0x1AE */ s16 unk1AE;
    /* 0x1B0 */ s16 unk1B0;
    /* 0x1B2 */ s16 unk1B2;
    /* 0x1B4 */ u8 r;
    /* 0x1B5 */ u8 g;
    /* 0x1B6 */ u8 b;
    /* 0x1B7 */ s8 unk1B7;
    /* 0x1B8 */ s8 unk1B8;
    /* 0x1B9 */ s8 unk1B9;
    /* 0x1BA */ s8 unk1BA;
    /* 0x1BB */ u8 pad1BB;
    /* 0x1BC */ s16 unk1BC;
    /* 0x1BE */ u8 pad1BE[2];
    /* 0x1C0 */ f32 unk1C0;
    /* 0x1C4 */ f32 unk1C4;
    /* 0x1C8 */ f32 unk1C8;
    /* 0x1CC */ u8 unk1CC;
    /* 0x1CD */ u8 unk1CD;
    /* 0x1CE */ s8 unk1CE;
    /* 0x1CF */ s8 frame;
    /* 0x1D0 */ u8 mouth_index;
    /* 0x1D1 */ u8 frame_count;
    /* 0x1D2 */ u8 mouth_count;
    /* 0x1D3 */ u8 last_voice;
    /* 0x1D4 */ f32 unk1D4;
    /* 0x1D8 */ f32 unk1D8;
    /* 0x1DC */ f32 unk1DC;
    /* 0x1E0 */ f32 unk1E0;
    /* 0x1E4 */ u32 unk1E4_31 : 1;
    /* 0x1E4 */ u32 unk1E4_30 : 1;
    /* 0x1E4 */ u32 unk1E4_29 : 1;
    /* 0x1E4 */ u32 unk1E4_28 : 1;
    /* 0x1E4 */ u32 unk1E4_27 : 1;
    /* 0x1E4 */ u32 unk1E4_26 : 1;
    /* 0x1E4 */ u32 unk1E4_25 : 1;
    /* 0x1E4 */ u32 unk1E4_24 : 1;
    /* 0x1E5 */ u32 unk1E4_23 : 1;
    /* 0x1E5 */ u32 unk1E4_22 : 1;
    /* 0x1E5 */ u32 unk1E4_21 : 1;
    /* 0x1E5 */ u32 unk1E4_20 : 1;
    /* 0x1E5 */ u32 unk1E4_19 : 1;
    /* 0x1E5 */ u32 unk1E4_18 : 1;
    /* 0x1E5 */ u32 unk1E4_17 : 1;
    /* 0x1E5 */ u32 unk1E4_16 : 1;
    /* 0x1E6 */ u32 unk1E4_15 : 1;
    /* 0x1E6 */ u32 unk1E4_14 : 1;
    /* 0x1E6 */ u32 unk1E4_13 : 1;
    /* 0x1E6 */ u32 unk1E4_12 : 1;
    /* 0x1E6 */ u32 unk1E4_11 : 1;
    /* 0x1E6 */ u32 unk1E4_10 : 1;
    /* 0x1E6 */ u32 unk1E4_9 : 1;
    /* 0x1E6 */ u32 unk1E4_8 : 1;
    /* 0x1E7 */ u32 unk1E4_7 : 1;
    /* 0x1E7 */ u32 unk1E4_6 : 1;
    /* 0x1E7 */ u32 unk1E4_5 : 1;
    /* 0x1E7 */ u32 unk1E4_4 : 1;
    /* 0x1E7 */ u32 unk1E4_3 : 1;
    /* 0x1E7 */ u32 unk1E4_2 : 1;
    /* 0x1E7 */ u32 unk1E4_1 : 1;
    /* 0x1E7 */ u32 unk1E4_0 : 1;
    /* 0x1E8 */ f32 unk1E8;
    /* 0x1EC */ f32 unk1EC;
    /* 0x1F0 */ f32 unk1F0;
    /* 0x1F4 */ f32 unk1F4;
} ZoomBox;


void _gczoombox_entrypoint_0(ZoomBox *);
s32 _gczoombox_entrypoint_1(char *);
void _gczoombox_entrypoint_2(ZoomBox*, GraphicsBuffers*);
s32 _gczoombox_entrypoint_3(ZoomBox *);
void _gczoombox_entrypoint_4(ZoomBox*);
ZoomBox *_gczoombox_entrypoint_5(s32, s32, s32, s32, void (*)(s32, s32));
int _gczoombox_entrypoint_7(ZoomBox *, s32, char **);
int _gczoombox_entrypoint_8(ZoomBox *, char *);
void _gczoombox_entrypoint_9(ZoomBox *);
void _gczoombox_entrypoint_10(ZoomBox *);
void _gczoombox_entrypoint_11(ZoomBox *);
void _gczoombox_entrypoint_12(ZoomBox *);
void _gczoombox_entrypoint_15(ZoomBox *);
void _gczoombox_entrypoint_17(ZoomBox *);
void _gczoombox_entrypoint_18(ZoomBox *);
void _gczoombox_entrypoint_19(ZoomBox *);
void _gczoombox_entrypoint_21(ZoomBox *, s32);
u32 _gczoombox_entrypoint_22(ZoomBox *);
void _gczoombox_entrypoint_23(ZoomBox *, s32);
void _gczoombox_entrypoint_27(ZoomBox *, s16 *);
s32 _gczoombox_entrypoint_32(ZoomBox *);
s32 _gczoombox_entrypoint_33(ZoomBox *);
int _gczoombox_entrypoint_34(ZoomBox *);
void _gczoombox_entrypoint_38(ZoomBox*, s32);
void _gczoombox_entrypoint_40(ZoomBox *, s32);
void _gczoombox_entrypoint_44(ZoomBox *, s32);

#endif
