#ifndef __CORE2_GC_TIMEDFUNCQUEUE_H__
#define __CORE2_GC_TIMEDFUNCQUEUE_H__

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

typedef struct {
    f32 time;
    u8 argc;
    u8 pad5[3];
    void (*func)();
    s32 arg[5];
    u8 data[0x50];
} TimedFunction;

typedef struct {
    SfxId sfx_id;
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

TimedFunction* __timedFuncQueue_insert(f32, s32, void (*)(), s32, s32, s32, s32, s32);
void __timedFunc_execute(TimedFunction*);
void func_800C9974(u32, u32);
void func_800C9994(u32, u32, u32);
void func_800C99B4(SfxId, s32, s32);
void __timed_playSfxAtPosition(unkStruct800C99F0*);
void func_800C9A38(unkStruct800C9A38*);
void func_800C9AB0(s32);
void func_800C9B30(Unk80132ED0*, s32, s32);
void func_800C9B84(void);
void timed_playSfx(f32, SfxId, f32, s32);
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

#endif // __CORE2_GC_TIMEDFUNCQUEUE_H__
