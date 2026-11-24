#ifndef __CH_NICECAVEMENGUARD_H__
#define __CH_NICECAVEMENGUARD_H__

#include "common.h"
#include "core2/1E9A960.h"
#include "core2/1EB3750.h"
#include "core2/rand.h"
#include "core2/1EB5E70.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDED00.h"
#include "ca/pod.h"
#include "gl/cutDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/deflect.h"
#include "su/expression.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
} NiceCavemenGuardData;

typedef struct {
    f32 unk0[3];
} NiceCavemenGuardF32x3;

void func_8080080C_chnicecavemenguard(Actor* arg0);

#endif
