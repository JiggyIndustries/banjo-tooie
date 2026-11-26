#ifndef __NC_POD_UCAM_H__
#define __NC_POD_UCAM_H__

#include "common.h"

struct Unk8010FB34;

typedef struct {
    /* 0x00 */ s16 spline_handle;
    /* 0x02 */ s16 splinet_handle;
    /* 0x04 */ f32 cam_pos[3];
    /* 0x10 */ f32 cam_rot[3];
    /* 0x1C */ Unk80132ED0 *unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ f32 unk24[3];
    /* 0x30 */ f32 unk30[3];
    /* 0x3C */ f32 target_pos[3];
    /* 0x48 */ s16 unk48;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ f32 fov;
    /* 0x54 */ f32 unk54;
    /* 0x58 */ s16 node_id;
    /* 0x5C */ s32 state;
    /* 0x60 */ u8 kind;
    /* 0x61 */ u8 pad61[1];
    /* 0x62 */ s8 unk62;
    /* 0x63 */ u8 unk63;
    /* 0x64 */ u8 unk64;
    /* 0x65 */ u8 use_intro_sync;
} PodUCam;

s16 _ncpoducam_entrypoint_0(void);
PodUCam *_ncpoducam_entrypoint_1(s16);
void _ncpoducam_entrypoint_3(PodUCam *, Unk80132ED0 *);
void _ncpoducam_entrypoint_4(PodUCam *, int);
int _ncpoducam_entrypoint_5(PodUCam *);
void _ncpoducam_entrypoint_6(s16);
s32 _ncpoducam_entrypoint_7(s16, struct Unk8010FB34 *);
s32 _ncpoducam_entrypoint_9(PodUCam *, f32);
f32 _ncpoducam_entrypoint_10(PodUCam *);
void _ncpoducam_entrypoint_11(PodUCam *, f32 *);

#endif
