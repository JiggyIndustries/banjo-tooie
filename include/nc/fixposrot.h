#ifndef __NC_FIXPOSROT_H__
#define __NC_FIXPOSROT_H__

#include "common.h"
#include "core1/trig.h"
#include "core1/heap.h"
#include "core2/nc/cameranodelist.h"
#include "core2/viewsettings.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/nc/camera_nodemanager.h"
#include "ca/dbfunc.h"

struct Unk8010FB34;

typedef struct nc_fixposrot_s {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 rotation[3];
    /* 0x18 */ s16 unk18;
} NcFixPosRot;

NcFixPosRot* _ncfixposrot_entrypoint_0(void);
void _ncfixposrot_entrypoint_1(NcFixPosRot*);
void _ncfixposrot_entrypoint_2(NcFixPosRot*, f32*);
void _ncfixposrot_entrypoint_6(NcFixPosRot*, struct Unk8010FB34 *);
void _ncfixposrot_entrypoint_8(struct Unk8010FB34 *, s32);
void _ncfixposrot_entrypoint_9(struct Unk8010FB34 *);

#endif
