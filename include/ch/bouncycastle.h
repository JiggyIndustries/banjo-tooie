#ifndef __CH_BOUNCYCASTLE_H__
#define __CH_BOUNCYCASTLE_H__

#include "common.h"
#include "AssetStructs.h"
#include "jiggies.h"
#include "core2/1E97EF0.h"
#include "core2/1E9A960.h"
#include "core2/1EA5180.h"
#include "core2/1EA9160.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5E70.h"
#include "core2/1EC3810.h"
#include "core2/1ECA640.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDDA60.h"
#include "core2/1EDED00.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE5DF0.h"
#include "core2/anctrl.h"
#include "ca/pod.h"
#include "ch/appearfx.h"
#include "gl/cutDll.h"
#include "gl/idmake.h"
#include "su/baddieaudioquick.h"
#include "su/baddiemarker.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 position[3];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ f32 rotation;
} BouncyCastleData;

void _chbouncycastle_entrypoint_4(Actor*);
void chbouncycastle_entrypoint_4(Actor*);

#endif
