#ifndef __CORE2_MESHEFFECT_H__
#define __CORE2_MESHEFFECT_H__

#include "common.h"
#include "freelist.h"
#include "memory.h"
#include "vector.h"
#include "core2/asset.h"
#include "core2/inflate.h"
#include "core2/actor_array.h"
#include "core2/actormodel.h"
#include "core2/actorcollision.h"
#include "core2/actormove.h"
#include "gl/id.h"

struct IdFlasha;

struct GlIdMake;

typedef struct {
    /* 0x00 */ struct GlIdMake* unk0;
    /* 0x04 */ Vector* unk4;
} Unk80136ED0Entry;

typedef struct MeshEffect MeshEffect;

void func_80105C20(void);
void func_80105C48(void);
void func_80105CD0(void);
void func_80105DFC(Actor*);
void func_801060E4(s16);
void func_80106138(Actor*);
void func_801061D8(Actor*);
Unk80132ED0 *func_80106314(void);
MeshEffect* meshEffect_add(Actor*, s32, s32, s32, s32);
Unk80136ED0Entry* func_801063C0(Actor*);
void func_801063EC(s16, struct GlIdMake*);
void func_8010647C(Actor*, struct GlIdMake *);
void *func_8010649C(Actor *, s32);
struct IdFlasha *func_80106520(s32);
struct GlIdMake *func_801065A4(Actor *);

#endif
