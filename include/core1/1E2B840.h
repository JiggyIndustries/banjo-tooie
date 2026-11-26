#ifndef __CORE1_1E2B840_H__
#define __CORE1_1E2B840_H__

#include "common.h"

typedef enum task_type_e {
    TASK_TYPE_AUDIO,
    TASK_TYPE_GFX_3D,
    TASK_TYPE_GFX_LINE,
    TASK_TYPE_DISABLE_GFX = 7
} TaskType;

typedef struct {
    TaskType type;
} TaskHeader;

typedef struct {
    TaskHeader header;
    s32 unk4;
    Gfx* unk8;
    Gfx* unkC;
} GraphicsTask;

typedef struct {
    TaskHeader header;
    s32 unk4;
    Acmd* unk8;
    Acmd* unkC;
    OSMesgQueue* unk10;
    OSMesg unk14;
} AudioTask;

typedef union {
    TaskHeader header;
    GraphicsTask gfx;
    AudioTask audio;
} SchedulerTask;

void func_80013D10(OSMesg);
void func_80014A54(void);
void func_80014C40(void);
void func_80014DC4(void);
void func_80014DD4(Gfx **);

#endif
