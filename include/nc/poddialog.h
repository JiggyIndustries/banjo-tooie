#ifndef __NC_PODDIALOG_H__
#define __NC_PODDIALOG_H__

#include "common.h"

struct Unk8010FB34;

typedef struct PodDialog {
    /* 0x000 */ f32 range[2][4];    // bounding box of each participant: top, two widths, bottom
    /* 0x020 */ f32 radius[2];
    /* 0x028 */ f32 position[2][3]; // of each participant
    /* 0x040 */ f32 rotation[2][3];
    /* 0x058 */ f32 path[10][3];
    /* 0x0D0 */ f32 path_rot[10][3];
    /* 0x148 */ f32 center[3];
    /* 0x154 */ f32 speed;
    /* 0x158 */ f32 start_pos[3];
    /* 0x164 */ f32 start_rot[3];
    /* 0x170 */ f32 cam_pos[3];
    /* 0x17C */ f32 cam_rot[3];
    /* 0x188 */ f32 look_at[10][3];
    /* 0x200 */ f32 unk200[3];
    /* 0x20C */ f32 progress;
    /* 0x210 */ u8 state;
    /* 0x211 */ s8 shot;
    /* 0x212 */ u8 unk212;
    /* 0x213 */ u8 mode;
    /* 0x214 */ u8 side;
    /* 0x215 */ u8 side_forced;
    /* 0x216 */ u8 moved;
    /* 0x217 */ u8 unk217;
    /* 0x218 */ u8 node;
    /* 0x219 */ u8 pad219[3];
} PodDialog;

PodDialog *_ncpoddialog_entrypoint_0(s16);
int _ncpoddialog_entrypoint_1(s16, struct Unk8010FB34 *);
int _ncpoddialog_entrypoint_2(void);
void _ncpoddialog_entrypoint_3(s16);
void _ncpoddialog_entrypoint_5(PodDialog *, s32, f32 *);
void _ncpoddialog_entrypoint_6(PodDialog *, s32, f32 *);
void _ncpoddialog_entrypoint_7(PodDialog *, s32);
s32 _ncpoddialog_entrypoint_8(PodDialog *, s32);
s32 _ncpoddialog_entrypoint_11(s32, s32, s32);

#endif
