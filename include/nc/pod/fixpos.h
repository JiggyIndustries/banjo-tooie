#ifndef __NC_POD_FIXPOS_H__
#define __NC_POD_FIXPOS_H__

#include "common.h"
#include "core1/trig.h"
#include "core1/handle.h"
#include "core2/nc/cameranodelist.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/character.h"
#include "core2/actormodel.h"
#include "core2/actorlist.h"
#include "core2/nc/camera_nodemanager.h"
#include "ca/dbfunc.h"
#include "nc/pod.h"

typedef struct nc_pod_fixpos_s {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 rotation[3];
    /* 0x18 */ Unk80132ED0* unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ f32 target[3];
    /* 0x2C */ s16 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ s16 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ u8 unk40;
    /* 0x41 */ u8 unk41;
    /* 0x42 */ u8 unk42;
} NcPodFixpos;

s16 _ncpodfixpos_entrypoint_0(void);
void _ncpodfixpos_entrypoint_1(s16);
NcPodFixpos *_ncpodfixpos_entrypoint_2(s16);
void _ncpodfixpos_entrypoint_3(NcPodFixpos *, Unk8010FB34 *, s32);
void _ncpodfixpos_entrypoint_4(NcPodFixpos *, Unk80132ED0 *);
void _ncpodfixpos_entrypoint_5(NcPodFixpos *, s32);
s32 _ncpodfixpos_entrypoint_6(s16, Unk8010FB34 *);
NcPodFixpos* ncpodfixpos_entrypoint_2(s16);

#endif
