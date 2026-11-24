#ifndef __CH_TNT_DETONATOR_H__
#define __CH_TNT_DETONATOR_H__

#include "common.h"
#include "core1/1E2F380.h"
#include "core2/1E691A0.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EAF950.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB57A0.h"
#include "core2/1EBAA10.h"
#include "core2/1EBB4F0.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDD9C0.h"
#include "core2/1EDFED0.h"
#include "core2/1EE27C0.h"
#include "core2/1EE5DF0.h"
#include "ca/pod.h"
#include "fx/genlist.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddiefade.h"
#include "su/baddiefind.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
} TntDetonatorData;

s32 _chtntdetonator_entrypoint_1(Actor*, s32);

#endif
