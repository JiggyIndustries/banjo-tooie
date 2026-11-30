#ifndef __CORE2_VTX_GCLIGHTS_H__
#define __CORE2_VTX_GCLIGHTS_H__

#include "common.h"
#include "memory.h"
#include "gc/transitionDll.h"
#include "core2/ml.h"
#include "core2/mlmtxf.h"
#include "core2/sfx/source.h"
#include "core2/anctrl.h"
#include "core2/1E7EAB0.h"
#include "ba/activeplayer.h"
#include "ba/playerstate.h"
#include "su/baddiedialog.h"

#include "vector.h"
#include "gc/lightsDll.h"
#include "core2/1E7EDB0.h"

struct file_s;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} unkStruct800C84B0;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 padD[3];
    f32 unk10;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    u8 unk18;
    u8 unk19;
    u8 pad1A[2];
} unkStruct800C85A0;

typedef struct {
    /* 0x00 */ u8 id;
    /* 0x01 */ u8 kind;
    /* 0x02 */ u8 next_kind;
    /* 0x03 */ u8 pad3;
    /* 0x04 */ f32 duration;
    /* 0x08 */ s32 asset_id;
    /* 0x0C */ s32 anim_id;
    /* 0x10 */ f32 scale;
} TransitionInfo;

typedef struct {
    /* 0x00 */ Vector* unk0;
    /* 0x04 */ s32 unk4[3];
    /* 0x10 */ s32 unk10[3];
    /* 0x1C */ s32 unk1C[3];
    /* 0x28 */ f32 unk28[3];
} UnkD_8012AB00;

typedef struct Transition {
    /* 0x00 */ s32 unk0; // viewport
    /* 0x04 */ s32 frames;
    /* 0x08 */ TransitionInfo info;
    /* 0x1C */ u8 kind;
    /* 0x1D */ u8 use_intro_clock;
    /* 0x1E */ u8 pad1E[2];
    /* 0x20 */ s32 asset_id;
    /* 0x24 */ f32 rotation;
    /* 0x28 */ f32 time;
    /* 0x2C */ AnimCtrl *anctrl;
    /* 0x30 */ u32 ticks;
} Transition;

typedef struct {
    f32 time;
    u8 argc;
    u8 pad5[3];
    void (*func)();
    s32 arg[5];
    u8 data[0x50];
} TimedFunction;

typedef struct {
    s32 sfx_id;
    f32 unk4;
    u32 unk8;
    f32 unkC[3];
    f32 unk18;
    f32 unk1C;
} unkStruct800C99F0;

typedef struct {
    Unk80132ED0* unk0;
    u32 unk4;
    u32 unk8;
    f32 unkC[3];
    s16 unk18;
} unkStruct800C9A38;

typedef struct {
    u8 pad0[0x12];
    u16 unk12;
} unkStruct800C9B30;

typedef struct {
    u32 unk0;
    f32 unk4;
    u32 unk8;
    f32 unkC[3];
    f32 unk18;
    f32 unk1C;
} unkStruct800C9C70;

typedef struct {
    Vector* unk0;
    f32 unk4;
} unkStruct8012AB60;

typedef struct {
    Transition* unk0[5];
    u8 unk14;
} unkStruct8012AB40;

s32 func_800C84B0(s32);
s32 func_800C8760(s32, s32);
s32 func_800C878C(s32, s32, s32);
void func_800C87B8(s32*);
void func_800C87DC(s32*);
void func_800C8800(s32, f32*);
void func_800C883C(s32, f32*);
void func_800C8898(s32, f32*);
void func_800C8900(s32, s32*);
void func_800C8960(s32*, f32*);
u8 func_800C89A8(s32);
u8 func_800C89D8(s32);
void func_800C8A08(void);
s32 light_createNew(void);
void func_800C8B84(s32);
s32 func_800C8C18(void);
void func_800C8C90(s32*);
void light_setPosition(s32, f32[3]);
void func_800C8D4C(s32, f32*);
void func_800C8E54(s32, f32, f32);
void light_setColors(s32, s32[3]);
void func_800C8F08(s32*, f32*);
void func_800C8F64(s32, s32);
void func_800C8FB0(s32, u32, u32, u32);
void func_800C8FE0(s32, s32);
s32 func_800C9044(s32);
void func_800C90AC(void);
void func_800C90D0(void);
void func_800C90F4(struct file_s *);
Vector** func_800C911C(void);
s32 func_800C9128(f32 *);
Transition* func_800C91C8(s32);
void func_800C9214(Transition *);
void func_800C929C(void);
void func_800C92A8(void);
void func_800C9358(GraphicsBuffers *, s32);
void func_800C940C(GraphicsBuffers *, s32);
void func_800C9484(void);
s32 func_800C9510(void);
s32 func_800C954C(void);
void func_800C9598(void);
s32 func_800C95D4(void);
void func_800C9610(void);
void func_800C964C(s32);
void func_800C968C(s32, s32);
s32 func_800C96CC(s32);
s32 func_800C9714(s32);
TimedFunction* __timedFuncQueue_insert(f32, s32, void (*)(), s32, s32, s32, s32, s32);
void __timedFunc_execute(TimedFunction*);
void func_800C9974(u32, u32);
void func_800C9994(u32, u32, u32);
void func_800C99B4(s32, s32, s32);
void __timed_playSfxAtPosition(unkStruct800C99F0*);
void func_800C9A38(unkStruct800C9A38*);
void func_800C9AB0(s32);
void func_800C9B30(Unk80132ED0*, s32, s32);
void func_800C9B84(void);
void timed_playSfx(f32, s32, f32, s32);
void func_800C9C04(f32, u32, u32);
void timed_playSfxAtPosition(f32, u32, f32, u32, f32*, f32, f32);
void func_800C9CD0(f32, Unk80132ED0*, u32, u32, f32*, s16);
void timedFunc_set_0(f32, void (*)(void));
void timedFunc_set_1(f32, void (*)(s32), s32);
//Set a timer to execute the callback
void timedFunc_set_2(f32 timerLength, void (*callback)(), s32 callbackArg0, s32 callbackArg1);
void timedFunc_set_3(f32, void (*)(), s32, s32, s32);
void timedFunc_set_4(f32, void (*)(s32, s32, s32, s32), s32, s32, s32, s32);
void timedFunc_set_6(f32, void (*)(), void*);
void timedFuncQueue_free(void);
void timedFuncQueue_init(void);
void timedFuncQueue_update(void);
void timedFuncQueue_defrag(void);
extern u8 D_8012AB54;

#endif // __CORE2_VTX_GCLIGHTS_H__
