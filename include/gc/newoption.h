#ifndef __GC_NEWOPTION_H__
#define __GC_NEWOPTION_H__

#include "common.h"

struct ZoomBox;

typedef struct NewOptionMenu {
    /* 0x000 */ s16 state;
    /* 0x002 */ s16 count;
    /* 0x004 */ s16 item_count;
    /* 0x006 */ s16 selected;
    /* 0x008 */ s16 first;
    /* 0x00A */ s16 first_box;
    /* 0x00C */ s16 language;
    /* 0x00E */ s16 unkE;
    /* 0x010 */ f32 unk10;
    /* 0x014 */ f32 spacing;
    /* 0x018 */ f32 unk18;
    /* 0x01C */ u32 unk1C_31 : 1;
    /* 0x01C */ u32 unk1C_30 : 1;
    /* 0x01C */ u32 unk1C_29 : 1;
    /* 0x01C */ u32 unk1C_28 : 1;
    /* 0x01C */ u32 unk1C_27 : 1;
    /* 0x01C */ u32 unk1C_24 : 3;
    /* 0x01D */ u32 unk1C_23 : 1;
    /* 0x01D */ u32 unk1C_22 : 1;
    /* 0x01D */ u32 unk1C_21 : 1;
    /* 0x01D */ u32 unk1C_20 : 1;
    /* 0x01D */ u32 unk1C_19 : 1;
    /* 0x01D */ u32 unk1C_18 : 1;
    /* 0x01D */ u32 unk1C_17 : 1;
    /* 0x01D */ u32 unk1C_0 : 17;
    /* 0x020 */ struct ZoomBox *title;
    /* 0x024 */ u8 title_state;
    /* 0x025 */ u8 pad25[1];
    /* 0x026 */ s16 title_text;
    /* 0x028 */ s16 unk28;
    /* 0x02A */ s16 unk2A;
    /* 0x02C */ f32 unk2C;
    /* 0x030 */ f32 unk30;
    /* 0x034 */ s16 unk34;
    /* 0x036 */ u8 pad36[2];
    /* 0x038 */ f32 title_timer;
    /* 0x03C */ struct ZoomBox *boxes[5];
    /* 0x050 */ s16 box_text[5];
    /* 0x05A */ s16 box_color[5][3];
    /* 0x078 */ u8 box_portraits[5];
    /* 0x07D */ u8 pad7D[3];
    /* 0x080 */ f32 box_y[5];
    /* 0x094 */ s8 box_state[5];
    /* 0x099 */ u8 pad99[3];
    /* 0x09C */ f32 box_timer[5];
    /* 0x0B0 */ s16 values[30];
    /* 0x0EC */ s16 texts[30];
    /* 0x128 */ s16 colors[30][3];
    /* 0x1DC */ s16 portraits[30];
    /* 0x218 */ u8 unk218[30];
    /* 0x236 */ s16 title_portrait;
    /* 0x238 */ s16 silent;
    /* 0x23A */ u8 pad23A[2];
    /* 0x23C */ u8 *strings;
    /* 0x240 */ s16 strings_id;
    /* 0x242 */ u8 pad242[2];
    /* 0x244 */ void (*callback)(Unk80132ED0 *, struct NewOptionMenu *, s32, s32);
    /* 0x248 */ void (*callback2)(Unk80132ED0 *, struct NewOptionMenu *, s32, s32);
    /* 0x24C */ Unk80132ED0 *marker;
    /* 0x250 */ s8 controller;
    /* 0x251 */ u8 pad251[3];
    /* 0x254 */ s16 x;
    /* 0x256 */ s16 y;
    /* 0x258 */ f32 scale;
    /* 0x25C */ f32 width;
} NewOptionMenu;

#include "core1/joy.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/float_asm.h"
#include "core2/musicplayer.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "gl/dbstring.h"
#include "gl/dialog.h"

void _gcnewoption_entrypoint_0(NewOptionMenu*);
void _gcnewoption_entrypoint_1(NewOptionMenu*, GraphicsBuffers*);

//Get Memory Size of option menu
int gcnewoption_entrypoint_2(void);
int _gcnewoption_entrypoint_2(void);
int _gcnewoption_entrypoint_3(NewOptionMenu *);

void _gcnewoption_entrypoint_4(Actor*, s16, void (*)(Unk80132ED0 *, NewOptionMenu *, s32, s32), void (*)(Unk80132ED0 *, NewOptionMenu *, s32, s32), s32);
void _gcnewoption_entrypoint_5(NewOptionMenu*, void (*)(Unk80132ED0 *, NewOptionMenu *, s32, s32), void (*)(Unk80132ED0 *, NewOptionMenu *, s32, s32), s32, Unk80132ED0 *);
void _gcnewoption_entrypoint_6(Actor *, s16);
void gcnewoption_entrypoint_7(NewOptionMenu* a0);
void _gcnewoption_entrypoint_7(NewOptionMenu* a0);
//Setup number of visible options
void _gcnewoption_entrypoint_8(NewOptionMenu*, s32);

//Setup number of usable options
void _gcnewoption_entrypoint_9(NewOptionMenu*, s32);


void _gcnewoption_entrypoint_10(NewOptionMenu*, s32);
void _gcnewoption_entrypoint_11(NewOptionMenu*);


//Setup Option Text
void gcnewoption_entrypoint_12(NewOptionMenu* a0, u32 optionIndex, s16 textIndex);
void _gcnewoption_entrypoint_12(NewOptionMenu* a0, u32 optionIndex, s16 textIndex);
void _gcnewoption_entrypoint_13(NewOptionMenu*, s32, s16 *);
void _gcnewoption_entrypoint_14(NewOptionMenu*, s16, s16, s16, f32);

void _gcnewoption_entrypoint_15(Unk80132ED0 *, NewOptionMenu*, s32, s32);
s32 _gcnewoption_entrypoint_17(NewOptionMenu *, unsigned int);
s32 _gcnewoption_entrypoint_18(NewOptionMenu*, s32);

s32 _gcnewoption_entrypoint_19(NewOptionMenu*, s32);
void _gcnewoption_entrypoint_21(NewOptionMenu*, s32);
void _gcnewoption_entrypoint_22(NewOptionMenu*, s32);
void _gcnewoption_entrypoint_23(NewOptionMenu*, s32);
void _gcnewoption_entrypoint_24(NewOptionMenu *, s32, s32);
void _gcnewoption_entrypoint_27(NewOptionMenu*, s32, s32);
void _gcnewoption_entrypoint_28(NewOptionMenu*);
void _gcnewoption_entrypoint_29(NewOptionMenu*, s32);
void _gcnewoption_entrypoint_30(NewOptionMenu*, s16 *);
void _gcnewoption_entrypoint_31(NewOptionMenu*, s32, s16);
void _gcnewoption_entrypoint_32(NewOptionMenu*, s16);
void _gcnewoption_entrypoint_33(NewOptionMenu*);
void _gcnewoption_entrypoint_34(NewOptionMenu*, u32); 
void _gcnewoption_entrypoint_35(Unk80132ED0 *, NewOptionMenu *, s32, s32);
void _gcnewoption_entrypoint_36(NewOptionMenu*);

//Hide Options
u32 gcnewoption_entrypoint_37(NewOptionMenu* a0, u32 a1);
u32 _gcnewoption_entrypoint_37(NewOptionMenu* a0, u32 a1);

s32 _gcnewoption_entrypoint_38(NewOptionMenu*, s32);
s32 _gcnewoption_entrypoint_39(NewOptionMenu*);

void _gcnewoption_entrypoint_40(NewOptionMenu*, s32, s32, s32, f32, f32);

void gcnewoption_entrypoint_41(NewOptionMenu*, s32);
void _gcnewoption_entrypoint_41(NewOptionMenu*, s32);

void _gcnewoption_entrypoint_42(NewOptionMenu*, f32);
s32 _gcnewoption_entrypoint_45(NewOptionMenu *);
void _gcnewoption_entrypoint_46(NewOptionMenu*, s32);
s32 _gcnewoption_entrypoint_47(NewOptionMenu *);
int _gcnewoption_entrypoint_48(NewOptionMenu *);
void _gcnewoption_entrypoint_49(NewOptionMenu*, s32);

#endif
