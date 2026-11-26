#ifndef __CORE2_1EE0310_H__
#define __CORE2_1EE0310_H__

#include "common.h"
#include "core2/1E8BFE0.h"
#include "core2/1E8CC00.h"
#include "core2/1EA1DA0.h"
#include "core2/1EAF950.h"
#include "core2/1EB5E70.h"
#include "core2/1ED9D70.h"
#include "core2/1EDCA30.h"
#include "su/baddiefade.h"

struct ModelBin;
struct Unk800B3310;

void func_80106A20(void);
void func_80106A28(void);
void func_80106A60(void);
void func_80106A98(Actor*, struct ModelBin *);
struct Unk800B3310 *func_80106C08(void);
struct Unk800B3310 *func_80106C4C(Actor*);
void func_80106D60(Actor*, struct Unk800B3310 *, s32*);
void func_80106DA4(s32*, s32*);

#endif
