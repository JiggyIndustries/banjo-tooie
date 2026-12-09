#include "common.h"

#include "core2/anctrl.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/anim/animtexturecache.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/musicplayer.h"
#include "core2/theme.h"
#include "core2/actoranctrl.h"
#include "core2/actorlist.h"
#include "core2/rand.h"
#include "ca/dbfunc.h"
#include "ca/pod.h"
#include "core1/joy.h"
#include "core2/anim/animcache.h"
#include "ba/activeplayer.h"
#include "ba/model.h"
#include "core2/nc/cameranodelist.h"
#include "core2/anim/anim_defrag.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/collectable.h"
#include "core2/minigamerecords.h"
#include "core2/huditem.h"
#include "core2/asset.h"
#include "core2/timescore.h"
#include "core2/model/modelRender.h"
#include "core2/viewport.h"
#include "core2/map/gsworld.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorlayer.h"
#include "core2/actorplayer.h"
#include "core2/nc/camera_nodemanager.h"
#include "gc/dialogcamera.h"
#include "gc/frontend.h"
#include "gc/goto.h"
#include "su/baddieDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "ch/scorepoints.h"
#include "su/spline.h"

// Actor 674.
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10[3];
} FlysaucerData;

#define FLYSAUCER_DATA(a) ((FlysaucerData *) (a)->actorData)

// Actor 676.
typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
} FlysaucerData2;

#define FLYSAUCER2_DATA(a) ((FlysaucerData2 *) (a)->actorData)

extern void _suspline_entrypoint_20(Actor *, s32, s32, s32, s32, s32);
extern f32 *_suspline_entrypoint_10(SplineMem *, s32);
extern f32 *_suspline_entrypoint_11(SplineMem *, s32);
extern void func_800BF4A4(s32, s32);
extern f32 _suspline_entrypoint_6(SplineMem *);
extern void _suspline_entrypoint_8(SplineMem *, f32);
extern int _suspline_entrypoint_2(SplineMem *, f32);
typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ f32 unk4[2];
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ u8 unk24;
    /* 0x25 */ u8 unk25;
    /* 0x26 */ u8 unk26;
    /* 0x27 */ u8 unk27;
    /* 0x28 */ u8 unk28;
    /* 0x29 */ u8 pad29[1];
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ u8 unk2C;
    /* 0x2D */ u8 unk2D;
    /* 0x2E */ u8 unk2E;
    /* 0x2F */ u8 pad2F[1];
} FlysaucerMem;
extern void func_800F81D4(s32, f32 *);
extern s16 D_801275C8;
typedef struct {
    u16 time;
    u8 id;
    u8 flags;
    f32 arg;
} FlyEvent;
typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
} FlySound;
typedef struct {
    s16 local_0;
    s16 local_1;
} FlySaucerDialogMessage;
typedef union {
    s32 local_0;
    FlySaucerDialogMessage local_1;
} FlySaucerMessage;
extern void _suspline_entrypoint_9(SplineMem *, f32);
void func_808017D0_chflysaucer(Actor *param_0);
void func_80802CF0_chflysaucer(Actor *this);
void func_808012A4_chflysaucer(Actor *param_0, s32 param_1);
void func_808009DC_chflysaucer(Actor *param_0, s32 param_1);
void func_80801428_chflysaucer(Actor *param_0);
void func_8080149C_chflysaucer(Actor *param_0);
void func_80803AF0_chflysaucer(Actor *param_0, s32 param_1, s32 param_2, f32 param_3);

void func_808024E0_chflysaucer(Actor *actor);
void func_808035C4_chflysaucer(Actor *actor, GraphicsBuffers *gfx);
void func_80803150_chflysaucer(Actor *actor);
void func_80802ED8_chflysaucer(Actor *actor);
s32 func_8080185C_chflysaucer(Actor *param_0, s32 param_1, FlySaucerMessage param_2);
void func_80803C3C_chflysaucer(Actor *actor);
void func_80803BE8_chflysaucer(Actor *arg0);
void func_80803B60_chflysaucer(Actor *actor);
s32 func_80803D30_chflysaucer(Actor *actor, s32 msg, s32 data);

s16 D_80804260_chflysaucer[10] = {19, SFX_5E7_UNKNOWN, 10, 179, 22, 17000, 1, 1250, 2500, 0};
f32 D_80804274_chflysaucer[8] = {-1.0f, 0.89f, 0.91f, 0.97f, 0.93f, 0.95f, -1.0f, -1.0f};
FlySound D_80804294_chflysaucer[8] = {
        SFX_446_BANJO_UWAAAAOOH, 0x7FBC, 1.0f, SFX_439_BANJO_YAH_OH, 0x7FBC, 1.0f, SFX_436_BANJO_WAHOO, 0x7FBC, 1.0f, SFX_43A_BANJO_HUIII, 0x7FBC, 1.0f,
        SFX_43B_BANJO_HOO_1, 0x7FBC, 1.0f, SFX_43C_BANJO_HOO_2, 0x7FBC, 1.0f, SFX_43D_BANJO_HUI, 0x7FBC, 1.0f, SFX_420_BANJO_OHHWAAOOO, 0x7FBC, 1.0f};
FlyEvent D_808042D4_chflysaucer[10] = {
    {0x0, 2, 1, 0.0f}, {0x3333, 1, 0, 2.0f}, {0x51EB, 1, 0, 2.0f}, {0x6147, 1, 0, 2.0f},
    {0x7332, 1, 0, 2.0f}, {0x851E, 1, 0, 2.0f}, {0x9E34, 1, 0, 2.0f}, {0xAB84, 1, 0, 2.0f},
    {0xB5C1, 1, 0, 2.2f}, {0xC51D, 1, 0, 2.5f},
};
FlyEvent D_80804324_chflysaucer[19] = {
    {0xCCC, 1, 0, 3.9f}, {0x1999, 1, 0, 3.0f}, {0x3333, 1, 0, 2.2f}, {0x3FFF, 1, 0, 2.2f},
    {0x4666, 1, 0, 2.4f}, {0x4CCC, 1, 0, 2.0f}, {0x5332, 1, 0, 2.0f}, {0x5999, 1, 0, 2.0f},
    {0x5FFF, 1, 0, 2.0f}, {0x6666, 1, 0, 2.0f}, {0x7332, 1, 0, 4.25f}, {0x7FFF, 1, 0, 4.0f},
    {0x9709, 1, 0, 1.0f}, {0x9999, 3, 1, 0.0f}, {0x9EB7, 1, 0, 1.0f}, {0xB332, 1, 0, 2.0f},
    {0xBFFF, 1, 0, 3.3f}, {0xCCCC, 1, 0, 2.9f}, {0xD47A, 1, 0, 2.4f},
};
FlyEvent D_808043BC_chflysaucer[23] = {
    {0x666, 1, 0, 2.0f}, {0x1126, 1, 0, 2.0f}, {0x1FFF, 1, 0, 2.0f}, {0x2666, 1, 0, 2.0f},
    {0x2A3D, 1, 0, 2.5f}, {0x2E14, 1, 0, 2.6f}, {0x31EB, 1, 0, 2.2f}, {0x347A, 1, 0, 2.2f},
    {0x3999, 1, 0, 2.6f}, {0x3FFF, 1, 0, 2.0f}, {0x5709, 7, 1, 0.0f}, {0x5999, 4, 0, 1.5f},
    {0x7332, 1, 0, 1.4f}, {0x7851, 1, 0, 1.7f}, {0x7D70, 1, 0, 2.0f}, {0x828E, 1, 0, 2.4f},
    {0x851E, 1, 0, 2.5f}, {0x8A3C, 1, 0, 2.5f}, {0xAF5B, 1, 0, 1.2f}, {0xBD6F, 1, 0, 1.2f},
    {0xC8F4, 1, 0, 1.2f}, {0xD851, 1, 1, 0.0f}, {0xD998, 1, 0, 2.0f},
};
FlyEvent D_80804474_chflysaucer[20] = {
    {0xCCC, 1, 0, 3.4f}, {0x1333, 1, 0, 3.4f}, {0x1999, 1, 0, 3.3f}, {0x1FFF, 1, 0, 3.2f},
    {0x2666, 1, 0, 3.2f}, {0x2CCC, 1, 0, 2.8f}, {0x3333, 1, 0, 2.8f}, {0x3FFF, 1, 0, 1.7f},
    {0x4CCC, 1, 0, 1.7f}, {0x5999, 1, 0, 1.5f}, {0x6666, 1, 0, 1.5f}, {0x7332, 1, 0, 1.5f},
    {0x7FFF, 1, 0, 1.5f}, {0x8CCC, 1, 0, 1.5f}, {0x9999, 1, 0, 1.5f}, {0xA665, 1, 0, 1.5f},
    {0xB332, 1, 0, 1.5f}, {0xBFFF, 1, 0, 1.5f}, {0xCCCC, 1, 0, 2.2f}, {0xD47A, 1, 0, 2.2f},
};
FlyEvent D_80804514_chflysaucer[18] = {
    {0xF5C, 1, 0, 2.0f}, {0x1EB8, 1, 0, 1.8f}, {0x28F5, 1, 0, 1.8f}, {0x3333, 1, 0, 1.5f},
    {0x3FFF, 1, 0, 1.8f}, {0x4CCC, 1, 0, 2.0f}, {0x5999, 1, 0, 1.6f}, {0x70A3, 0, 1, 0.0f},
    {0x7332, 4, 0, 1.5f}, {0x8CCC, 1, 0, 1.5f}, {0x9999, 1, 0, 1.8f}, {0xA665, 1, 0, 1.8f},
    {0xB332, 1, 0, 1.8f}, {0xBFFF, 1, 0, 1.8f}, {0xCCCC, 1, 0, 1.8f}, {0xD644, 1, 0, 1.9f},
    {0xDFFF, 1, 0, 2.2f}, {0xF332, 4, 1, 0.0f},
};
ActorAnimation D_808045A4_chflysaucer[7] = {
    {0.0f, 0, 0}, {2.1f, ASSET_91_ANIM_SAUCER_OF_PERIL_IDLE, 0x41}, {4.08f, ASSET_92_ANIM_SAUCER_OF_PERIL_START, 0x42}, {0.83f, ASSET_93_ANIM_SAUCER_OF_PERIL_ACTIVE, 0x41},
    {0.83f, ASSET_93_ANIM_SAUCER_OF_PERIL_ACTIVE, 1}, {0.83f, ASSET_93_ANIM_SAUCER_OF_PERIL_ACTIVE, 1}, {2.1f, ASSET_91_ANIM_SAUCER_OF_PERIL_IDLE, 0x41},
};
s16 D_808045DC_chflysaucer[6] = {0x5B, 0xF, 0x8, 0x14, 0x4E, 0x0};
s16 D_808045E8_chflysaucer[8] = {-0x1, 0x64, 0x19, 0x6E, 0x1B, 0x6A, -0x1, -0x1};
f32 D_808045F8_chflysaucer[4] = {125.0f, 175.0f, 175.0f, 50.0f};
f32 D_80804608_chflysaucer[4] = {200.0f, 250.0f, 250.0f, 0.0f};
f32 D_80804618_chflysaucer[3] = {-7351.0f, 1650.0f, -2596.0f};
s16 D_80804624_chflysaucer[8] = {-0x1, 0x66, 0x1B, 0x6C, 0x1D, 0x68, -0x1, -0x1};
s16 D_80804634_chflysaucer[10] = {0x206, 0x13, SFX_4E0_UNKNOWN, 0x16, 0x2710, 0x1, 0xC8, 0x7D0, 0x0, 0x0};
s16 D_80804648_chflysaucer[10] = {0x206, 0x13, SFX_672_UNKNOWN, 0x16,  0x7530,
                                      0x1D,  0x1,  0xC8,  0x7D0, 0x0};
f32 D_8080465C_chflysaucer[3] = {0.8f, 0.75f, 0.85f};
ActorData D_80804668_chflysaucer = {MARKER_202_SAUCER_OF_PERIL, PROP_2A2_SAUCER_OF_PERIL, ASSET_690_MODEL_SAUCER_OF_PERIL, 1, D_808045A4_chflysaucer, func_808024E0_chflysaucer, func_80105834,
    func_808035C4_chflysaucer, 0x9C4, 0, 2.4f, 0, 0, {{8, 36}}, func_80803150_chflysaucer,
    NULL, 0x30, 0, func_80802ED8_chflysaucer, actor_new, {{-31744, 2}}, (s32 (*)(Actor *, s32, s32)) func_8080185C_chflysaucer,
    NULL};
s32 D_808046B0_chflysaucer[5] = {0x2, 0x1, 0x0, 0x1, 0x2};
s32 D_808046C4_chflysaucer[6] = {0x50, 0x28, 0x0, -0x28, -0x50, -0x1};
s16 D_808046DC_chflysaucer[20] = {22, 4608, 21, 0, 204, 43, 115, 140, 34, 76, 89, 38, 51, 45, 400, 600, 14, 10, 20, 0};
s16 D_80804704_chflysaucer[4] = {ASSET_9E4_SPRITE_RED_SPARKLE, ASSET_9E8_SPRITE_DARK_GREEN_SPARKLE, ASSET_9E0_SPRITE_BLUE_SPARKLE, 0x0};
ActorData D_8080470C_chflysaucer = {MARKER_204_SAUCER_OF_PERIL_TARGET, PROP_2A4_SAUCER_OF_PERIL_TARGET, ASSET_825_MODEL_WW_SAUCER_OF_PERIL_TARGET_1, 1, NULL, func_80803C3C_chflysaucer, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 4}}, func_80803BE8_chflysaucer, func_80108ED0, 0, 0, func_80803B60_chflysaucer,
    actor_new, {{0, 0}}, func_80803D30_chflysaucer, NULL};

// Saucer actor: course building and following, ride states, view modes, scoring and rewards.
u8 func_80800000_chflysaucer(Actor *actor)
{
    FlysaucerMem *data;

    data = actor_getAdditionalMem(actor, 0);
    data->unk26 = flag_getMultipleValue(FLAG3_A34_WW_SAUCER_OF_PERIL_STAGE, 3);
    return data->unk26;
}

void func_8080003C_chflysaucer(Actor *actor, s32 stage)
{
    FlysaucerMem *data = actor_getAdditionalMem(actor, 0);
    flag_setMultipleValue(FLAG3_A34_WW_SAUCER_OF_PERIL_STAGE, stage, 3);
    data->unk26 = stage;
}

// Returns the event count for the current course and stores its event table in *table.
s32 func_80800080_chflysaucer(Actor *param_0, FlyEvent **param_1)
{
    FlysaucerMem *course;
    course = actor_getAdditionalMem(param_0, 0);
    switch (course->unk26) {
        case 1:
            *param_1 = D_808042D4_chflysaucer;
            return 10;
        case 2:
            *param_1 = D_80804324_chflysaucer;
            return 19;
        case 3:
            *param_1 = D_808043BC_chflysaucer;
            return 23;
        case 4:
            *param_1 = D_80804474_chflysaucer;
            return 20;
        case 5:
            *param_1 = D_80804514_chflysaucer;
            return 18;
    }
    return 0;
}

void func_8080013C_chflysaucer(Actor *param_0, s32 param_1)
{
    FlysaucerMem *local_0;
    FlyEvent *local_1;
    s32 local_2;
    local_0 = actor_getAdditionalMem(param_0, 0);
    local_1 = NULL;
    local_2 = func_80800080_chflysaucer(param_0, &local_1);
    if (local_2 && local_0->unk2A < local_2) {
        if (local_1[local_0->unk2A].time < param_1) {
            actor_queueSpawnCall(param_0, param_1);
        }
    }
}

void func_808001B4_chflysaucer(Actor *param_0, s32 param_1)
{
    FlysaucerMem *local_0;
    FlyEvent *local_1;
    s32 local_2;
    s32 local_3;

    local_0 = actor_getAdditionalMem(param_0, 0);
    local_1 = NULL;
    local_2 = func_80800080_chflysaucer(param_0, &local_1);
    while (local_0->unk2A < local_2 &&
           local_1[local_0->unk2A].time < param_1) {
        if (local_1[local_0->unk2A].flags & 1) {
            local_3 = local_1[local_0->unk2A].id;
            sfx_playFadeShorthand(
                ((D_80804294_chflysaucer[local_3].unk0 & 0x7FF) +
                 (((D_80804294_chflysaucer[local_3].unk2 >> 5) & 0x3FF) << 11)) +
                    (u32) ((u16) (u32) (D_80804294_chflysaucer[local_3].unk4 * 1023.0f) << 21),
                param_0->position, 0x09C404E2);
        } else {
            func_80803AF0_chflysaucer(param_0, local_1[local_0->unk2A].id,
                                      local_1[local_0->unk2A].flags,
                                      local_1[local_0->unk2A].arg);
        }
        local_0->unk2A++;
    }
}

void func_80800388_chflysaucer(Actor *param_0, s32 param_1, s32 param_2)
{
    FlysaucerMem *local_0;
    u8 local_1;
    FlysaucerMem *local_2;

    local_2 = actor_getAdditionalMem(param_0, 0);
    local_0 = local_2;
    local_1 = local_2->unk28;
    switch (local_1) {
        case 0:
            _capod_entrypoint_2(param_0->unk0, 5, 0);
        case 2:
            _capod_entrypoint_8(1);
            local_0->unk28 = 1;
            _gcdialogcamera_entrypoint_6(param_0->unk0);
            _gcdialogcamera_entrypoint_8();
        case 1:
            _capod_entrypoint_7(param_1, param_2);
    }
}

void func_80800424_chflysaucer(Actor *param_0, s32 param_1, s32 param_2, Unk80132ED0 *param_3)
{
    FlysaucerMem *local_0;

    local_0 = actor_getAdditionalMem(param_0, 0);
    switch (local_0->unk28) {
        case 0:
            _capod_entrypoint_2(param_0->unk0, 5, param_2);
        case 1:
            local_0->unk28 = 2;
        case 2:
            _capod_entrypoint_6(param_3, param_1, param_2);
    }
}

void func_808004B0_chflysaucer(Actor *param_0)
{
    FlysaucerMem *sp1C;

    sp1C = actor_getAdditionalMem(param_0, 0);
    if (sp1C->unk28 != 0) {
        _capod_entrypoint_3(0);
        sp1C->unk28 = 0;
    }
}

void func_808004F0_chflysaucer(Actor *param_0)
{
    D_801275C8 = 0;
    func_808017D0_chflysaucer(param_0);
}

// Warps to the map for the current ride stage.
void func_80800514_chflysaucer(Actor *param_0)
{
    FlysaucerMem *stage_data;

    stage_data = actor_getAdditionalMem(param_0, 0);
    param_0->unk64_19 = 1;
    func_800FE850();
    switch (stage_data->unk26) {
        case 1:
            _gcgoto_entrypoint_1(0x124, 8);
            break;
        case 2:
            _gcgoto_entrypoint_1(0x13C, 1);
            break;
        case 3:
            _gcgoto_entrypoint_1(0x124, 8);
            break;
        case 4:
            _gcgoto_entrypoint_1(0x13B, 1);
            break;
        case 5:
            _gcgoto_entrypoint_1(0x124, 1);
            break;
        case 6:
            _gcgoto_entrypoint_1(0xD6, 8);
            param_0->unk64_19 = 0;
    }
}

void func_808005FC_chflysaucer(Actor *param_0)
{
    switch (((FlysaucerMem *) actor_getAdditionalMem(param_0, 0))->unk26) {
        case 0:
            func_808012A4_chflysaucer(param_0, 1);
            func_808009DC_chflysaucer(param_0, 3);
            func_8080003C_chflysaucer(param_0, 1);
            if (!game_isReplayMinigame()) {
                func_80800514_chflysaucer(param_0);
            }
            break;
        case 1:
            func_8080003C_chflysaucer(param_0, 2);
            func_80800514_chflysaucer(param_0);
            break;
        case 2:
            func_8080003C_chflysaucer(param_0, 3);
            func_80800514_chflysaucer(param_0);
            break;
        case 3:
            func_8080003C_chflysaucer(param_0, 4);
            func_80800514_chflysaucer(param_0);
            break;
        case 4:
            func_8080003C_chflysaucer(param_0, 5);
            func_80800514_chflysaucer(param_0);
            break;
        case 5:
            func_8080003C_chflysaucer(param_0, 6);
            func_80800514_chflysaucer(param_0);
            break;
        case 6:
            func_8080003C_chflysaucer(param_0, 0);
    }
}

int func_80800728_chflysaucer(Actor *param_0)
{
    return D_808045DC_chflysaucer[((FlysaucerMem *) actor_getAdditionalMem(param_0, 0))->unk26 - 1];
}

int func_80800758_chflysaucer(s16 param_0)
{
    s32 local_0;
    local_0 = 0;
    while (param_0 != -1) {
        func_800A5800(param_0);
        _cadbfunc_entrypoint_16(&param_0);
        local_0++;
    }

    return local_0;
}

void func_808007C4_chflysaucer(Actor *this, s16 id)
{
    FlysaucerMem *local;
    f32 *pos[2];
    f32 *arr[3];
    s32 count;
    SplineMem *spl;
    s32 first;
    s16 i;
    s32 tmp;

    local = actor_getAdditionalMem(this, 0);
    count = func_80800758_chflysaucer(id);
    if (local->unk26 == 1) {
        first = 1;
    } else {
        first = 0;
    }
    _suspline_entrypoint_20(this, count, 2, 3, 0, 0);
    spl = actor_getAdditionalMem(this, 1);
    for (i = 0; i < 2; i++) {
        pos[i] = _suspline_entrypoint_10(spl, i);
    }
    for (i = 0; i < 3; i++) {
        arr[i] = _suspline_entrypoint_11(spl, i);
    }
    i = 0;
    while (id != -1) {
        func_800A5800(id);
        if (i == 0 && first) {
            ml_vec3f_copy(pos[0], this->position);
            pos[0][1] += 175.0f;
        } else {
            _cadbfunc_entrypoint_0(pos[0]);
        }
        _cadbfunc_entrypoint_2(pos[1]);
        _cadbfunc_entrypoint_10(arr[0]);
        _cadbfunc_entrypoint_12(arr[1]);
        _cadbfunc_entrypoint_14(arr[2]);
        _cadbfunc_entrypoint_29(8, &tmp);
        _suspline_entrypoint_0(spl, i, tmp);
        pos[0] += 3;
        pos[1] += 3;
        arr[0]++;
        arr[1]++;
        arr[2]++;
        i++;
        _cadbfunc_entrypoint_16(&id);
    }
    func_800F0EF0(count, _suspline_entrypoint_10(spl, 1));
}

void func_808009DC_chflysaucer(Actor *param_0, s32 param_1)
{
    FlysaucerMem *local_0;
    s32 local_9;
    AnimCtrl *local_1;
    AnimCtrl *local_2;
    AnimCtrl *local_3;

    local_0 = actor_getAdditionalMem(param_0, 0);
    if (param_1 != local_0->unk24) {
        switch (local_0->unk24) {
            case 0:
                if ((u32) param_1 == 1 || param_1 == 3) {
                    func_800904F4(0x27, param_0->unk0);
                    func_80104268(&local_0->unk0);
                    func_80801428_chflysaucer(param_0);
                    func_800F4CEC(character_getActiveIndex(), 0x71);
                    func_80802CF0_chflysaucer(param_0);
                }
                break;
            case 2:
                if (param_1 == 1 || param_1 == 3) {
                    func_800904C8(0x4B);
                    func_800F4CC0(character_getActiveIndex());
                    func_800BF4A4(0, 1);
                    func_800BF4A4(1, 1);
                    param_0->unk74_20 = 1;
                    func_8010FD38(func_8008FFE8(), 0.0f);
                    local_1 = func_80104200(local_0->unk0);
                    anctrl_setIndex(local_1, ASSET_486_ANIM_SAUCER_OF_PERIL_RIDE);
                    anctrl_setDuration(local_1, 1.0f);
                    anctrl_setPlaybackType(local_1, 3);
                    anctrl_start(local_1);
                }
                break;
            case 1:
            case 3:
                if (param_1 != 0) {
                    if (param_1 == 2) {
                        func_800F4CEC(character_getActiveIndex(), 0x60);
                        func_800BF4A4(0, 0);
                        func_800BF4A4(1, 0);
                        param_0->unk74_20 = 0;
                        func_800904C8(0x4B);
                        func_80802CF0_chflysaucer(param_0);
                        func_8010FD38(func_8008FFE8(), 75.0f);
                        local_2 = func_80104200(local_0->unk2);
                        local_3 = func_80104200(local_0->unk0);
                        anctrl_setIndex(local_2, ASSET_484_ANIM_SAUCER_OF_PERIL_RIDER_LEFT);
                        anctrl_setIndex(local_3, ASSET_489_ANIM_SAUCER_OF_PERIL_LEFT);
                        anctrl_setPlaybackType(local_2, 3);
                        anctrl_start(local_2);
                        anctrl_setPlaybackType(local_3, 3);
                        anctrl_start(local_3);
                    }
                } else {
                    func_800904C8(0x28);
                    func_800F4CC0(character_getActiveIndex());
                    func_8080149C_chflysaucer(param_0);
                }
        }
        local_0->unk24 = param_1;
    }
}

int func_80800C3C_chflysaucer(Actor *param_0)
{
    FlysaucerMem *local_0;
    SplineMem *local_1;
    s32 local_2;
    f32 local_3[3];
    local_0 = actor_getAdditionalMem(param_0, 0);
    local_1 = actor_getAdditionalMem(param_0, 1);
    local_2 = 0;
    _suspline_entrypoint_14(local_1);
    _suspline_entrypoint_17(local_1);
    _suspline_entrypoint_3(local_1, 0, FLYSAUCER_DATA(param_0)->unk10);
    _suspline_entrypoint_3(local_1, 1, param_0->rotation);
    param_0->rotation[1] += 180.0f;
    param_0->rotation[0] = -param_0->rotation[0];
    _suspline_entrypoint_5(local_1, FLYSAUCER_DATA(param_0)->unk10);
    if (_suspline_entrypoint_1(local_1)) {
        if (local_0->unk26 == 5) {
            func_808012A4_chflysaucer(param_0, 3);
            func_808009DC_chflysaucer(param_0, 1);
        } else {
            func_808009DC_chflysaucer(param_0, 1);
            func_808012A4_chflysaucer(param_0, 4);
            func_808005FC_chflysaucer(param_0);
        }
        local_2 = 1;
    }
    _suspline_entrypoint_16(local_1);
    if (param_0->unk74_29) {
        ml_getdiff_vec3f(local_3, FLYSAUCER_DATA(param_0)->unk10, param_0->position);
        ml_vec3f_apply_scale(local_3, 0.3f);
        ml_vec3f_add(param_0->position, local_3);
    } else {
        ml_vec3f_copy(param_0->position, FLYSAUCER_DATA(param_0)->unk10);
        param_0->unk74_29 = 1;
    }
    return local_2;
}

s32 func_80800DAC_chflysaucer(Actor *param_0, f32 *param_1, f32 *param_2, f32 param_3)
{
    SplineMem *local_0;
    f32 local_1;
    local_0 = actor_getAdditionalMem(param_0, 1);
    local_1 = _suspline_entrypoint_6(local_0);
    _suspline_entrypoint_15(local_0, param_3);
    _suspline_entrypoint_17(local_0);
    _suspline_entrypoint_3(local_0, 0, param_1);
    _suspline_entrypoint_3(local_0, 1, param_2);
    param_2[1] += 180.0f;
    _suspline_entrypoint_8(local_0, local_1);
    return 1;
}

s32 func_80800E48_chflysaucer(Actor *param_0)
{
    if (game_isReplayMinigame() != 0) {
        if (minigameRecords_get(RECORD_8D_SAUCER_OF_PERIL_RIDE_SCORE) < D_801275C8) {
            return 4;
        }
        return 5;
    }

    if ((collectable_isSpawned(JIGGY_18_WW_SAUCER_OF_PERIL, TYPE_1_JIGGY) == 0) && (collectable_isSpawned(CHEATO_PAGE_9_WW_SAUCER_OF_PERIL, TYPE_4_CHEATO) == 0)) {
        if ((D_801275C8 >= 0x1F4) &&
            (D_801275C8 >= 0x190)) {
            return 3;
        }
        if (D_801275C8 >= 0x1F4) {
            return 1;
        }
        if (D_801275C8 >= 0x190) {
            return 2;
        }
        return 0;
    }

    if (collectable_isSpawned(JIGGY_18_WW_SAUCER_OF_PERIL, TYPE_1_JIGGY) == 0) {
        if (D_801275C8 >= 0x1F4) {
            return 1;
        }
        return 0;
    }

    if (collectable_isSpawned(CHEATO_PAGE_9_WW_SAUCER_OF_PERIL, TYPE_4_CHEATO) == 0) {
        if (D_801275C8 >= 0x190) {
            return 2;
        }
        return 0;
    }

    if (minigameRecords_get(RECORD_8D_SAUCER_OF_PERIL_RIDE_SCORE) < D_801275C8) {
        return 4;
    }

    return 5;
}

void func_80800F98_chflysaucer(Actor *param_0)
{
    switch (func_80800E48_chflysaucer(param_0)) {
        case 0:
        case 5:
            comusic_playTrack(0x17);
            break;

        case 1:
        case 2:
        case 3:
        case 4:
            comusic_playTrack(0x16);
    }

}

int func_80800FF0_chflysaucer(Actor *param_0)
{
    u8 local_0;
    FlysaucerMem *local_1 = actor_getAdditionalMem(param_0, 0);
    local_0 = local_1->unk24;

    if (local_0 == 1 || local_0 == 2 || local_0 == 3) {
        return 1;
    }

    return 0;
}

void func_80801034_chflysaucer(Actor *param_0)
{
    f32 local_0 = -7800;
    f32 local_2 = -2900;
    param_0->position[0] = local_0;
    param_0->position[1] = 1700;
    param_0->position[2] = local_2;
}

void func_8080105C_chflysaucer(Actor *param_0, s32 param_1, u32 param_2)
{
    param_2 |= 6;

    if (func_80800FF0_chflysaucer(param_0) == 0) {
        param_2 |= 8;
    }

    switch (param_1) {
        case ASSET_10C6_DIALOG_SAUCER_OF_PERIL_SCORE_TOO_LOW:;
        case ASSET_10C7_DIALOG_SAUCER_OF_PERIL_SCORE_TOO_LOW_REPEAT:
        case ASSET_10C8_DIALOG_SAUCER_OF_PERIL_WIN_JIGGY:;
        case ASSET_10C9_DIALOG_SAUCER_OF_PERIL_WIN_CHEATO_PAGE:
        case ASSET_10E2_DIALOG_SAUCER_OF_PERIL_BEST_SCORE_NOT_BEATEN:;
        case ASSET_10E3_DIALOG_SAUCER_OF_PERIL_BEST_SCORE_NOT_BEATEN_REPEAT:
        case ASSET_10E4_DIALOG_SAUCER_OF_PERIL_NEW_BEST_SCORE:;
        case ASSET_10E5_DIALOG_SAUCER_OF_PERIL_WIN_BOTH_PRIZES_1:
        case ASSET_10E6_DIALOG_SAUCER_OF_PERIL_WIN_BOTH_PRIZES_2:;
        case ASSET_10E7_DIALOG_SAUCER_OF_PERIL_MORE_PRIZES_LEFT:
        case ASSET_10E8_DIALOG_SAUCER_OF_PERIL_ALL_PRIZES_WON:
            func_80800388_chflysaucer(param_0, 2, 1);
            break;
        case ASSET_10DB_DIALOG_SAUCER_OF_PERIL_OPEN:;
        case ASSET_10DD_DIALOG_SAUCER_OF_PERIL_CLOSED:
            func_80800388_chflysaucer(param_0, 4, 0);
            break;
        case ASSET_10DC_DIALOG_SAUCER_OF_PERIL_OPEN_REPEAT:;
        case ASSET_10DE_DIALOG_SAUCER_OF_PERIL_CLOSED_REPEAT:
            func_80800388_chflysaucer(param_0, 2, 1);
    }

    _subaddiedialog_entrypoint_11(param_0->unk0, param_1, param_2, param_0->position, ZOOMBOX_SPRITE_41_SAUCER);
    param_0->unk74_30 = 1;
}

void func_80801130_chflysaucer(Actor *param_0)
{
    switch (func_80800E48_chflysaucer(param_0)) {
        case 0:
            if (!flag_getAndSetValue(FLAG_415_DIALOG_WW_SAUCER_OF_PERIL_SCORE_TOO_LOW, 1)) {
                func_8080105C_chflysaucer(param_0, ASSET_10C6_DIALOG_SAUCER_OF_PERIL_SCORE_TOO_LOW, 1);
            } else {
                func_8080105C_chflysaucer(param_0, ASSET_10C7_DIALOG_SAUCER_OF_PERIL_SCORE_TOO_LOW_REPEAT, 1);
            }
            break;

        case 1:
            func_808012A4_chflysaucer(param_0, 7);
            minigameRecords_submit(0, RECORD_8D_SAUCER_OF_PERIL_RIDE_SCORE, D_801275C8);
            break;

        case 2:
            func_808012A4_chflysaucer(param_0, 8);
            minigameRecords_submit(0, RECORD_8D_SAUCER_OF_PERIL_RIDE_SCORE, D_801275C8);
            break;

        case 3:
            func_808012A4_chflysaucer(param_0, 9);
            minigameRecords_submit(0, RECORD_8D_SAUCER_OF_PERIL_RIDE_SCORE, D_801275C8);
            break;

        case 4:
            minigameRecords_submit(0, RECORD_8D_SAUCER_OF_PERIL_RIDE_SCORE, D_801275C8);
            func_8080105C_chflysaucer(param_0, ASSET_10E4_DIALOG_SAUCER_OF_PERIL_NEW_BEST_SCORE, 1);
            break;

        case 5:
            if (!flag_getAndSetValue(FLAG_416_DIALOG_WW_SAUCER_OF_PERIL_BEST_SCORE_NOT_BEATEN, 1)) {
                func_8080105C_chflysaucer(param_0, ASSET_10E2_DIALOG_SAUCER_OF_PERIL_BEST_SCORE_NOT_BEATEN, 1);
            } else {
                func_8080105C_chflysaucer(param_0, ASSET_10E3_DIALOG_SAUCER_OF_PERIL_BEST_SCORE_NOT_BEATEN_REPEAT, 1);
            }
    }
}

void func_808012A4_chflysaucer(Actor *param_0, s32 param_1)
{
    FlysaucerMem *local_0;
    local_0 = actor_getAdditionalMem(param_0, 0);

    switch (local_0->unk25) {
        case 2:
            break;
        case 5:
        case 6:
            func_80090658(0);
            break;
    }

    local_0->unk25 = param_1;

    switch (local_0->unk25) {
        case 2:
            break;
        case 5:
        case 6:
            func_80090658(1);
            break;
        case 3:
            param_0->unk58 = 2.0f;
            func_800FDC28(0);
            func_80800F98_chflysaucer(param_0);
            break;
        case 7:
            func_8080105C_chflysaucer(param_0, ASSET_10C8_DIALOG_SAUCER_OF_PERIL_WIN_JIGGY, 1);
            break;
        case 8:
            func_8080105C_chflysaucer(param_0, ASSET_10C9_DIALOG_SAUCER_OF_PERIL_WIN_CHEATO_PAGE, 1);
            break;
        case 9:
            func_8080105C_chflysaucer(param_0, ASSET_10E5_DIALOG_SAUCER_OF_PERIL_WIN_BOTH_PRIZES_1, 1);
            break;
    }
}

void func_808013B4_chflysaucer(Actor *param_0)
{
    AnimCtrl *temp_v0;

    temp_v0 = func_80104200(((FlysaucerMem *) actor_getAdditionalMem(param_0, 0))->unk2);
    anctrl_reset(temp_v0);
    anctrl_setPlaybackType(temp_v0, 3);
    anctrl_setIndex(temp_v0, ASSET_481_ANIM_BSRIDE_SAUCER_OF_PERIL);
    anctrl_setDuration(temp_v0, 1.0f);
    func_8008B188(temp_v0, 1);
    anctrl_start(temp_v0);
}

void func_80801428_chflysaucer(Actor *param_0)
{
    AnimCtrl *temp_v0;

    temp_v0 = func_80104200(((FlysaucerMem *) actor_getAdditionalMem(param_0, 0))->unk0);
    anctrl_reset(temp_v0);
    anctrl_setPlaybackType(temp_v0, 3);
    anctrl_setIndex(temp_v0, ASSET_486_ANIM_SAUCER_OF_PERIL_RIDE);
    anctrl_setDuration(temp_v0, 1.0f);
    func_8008B188(temp_v0, 1);
    anctrl_start(temp_v0);
}

void func_8080149C_chflysaucer(Actor *param_0)
{
    FlysaucerMem *temp_v0;

    temp_v0 = actor_getAdditionalMem(param_0, 0);

    if (temp_v0->unk0 != 0) {
        func_801042D8(&temp_v0->unk0);
    }
}

void chflysaucer_entrypoint_0(Unk80132ED0 *param_0, f32 param_1)
{
    s32 pad0;
    FlysaucerMem *local_0;
    AnimCtrl *local_1;

    local_0 = actor_getAdditionalMem(actorList_getFromMarker(param_0), 0);

    if (local_0->unk0 != 0) {
        local_1 = func_80104200(local_0->unk0);
        if (anctrl_getIndex(local_1) == ASSET_486_ANIM_SAUCER_OF_PERIL_RIDE) {
            func_8008B10C(local_1, param_1);
        }
    }
}

void func_80801534_chflysaucer(Actor *param_0)
{
    FlysaucerMem *temp_v0;

    temp_v0 = actor_getAdditionalMem(param_0, 0);

    if (temp_v0->unk2 != 0) {
        func_801042D8(&temp_v0->unk2);
    }
}

// Matching: the line breaks in this function are needed for the match.
void func_80801568_chflysaucer(Actor *param_0, s32 param_1)
{ FlysaucerMem *local_0; for (;;) {
        local_0 = actor_getAdditionalMem(param_0, 0);

        switch ((s32) param_0->unk70_10) {
            case 5:
                func_800F7C0C(character_getActiveIndex(), 0x5F, 0.0f);
                func_80801534_chflysaucer(param_0);
                break;
            case 4:
                func_808004B0_chflysaucer(param_0);
        }

        func_80102424(param_0, param_1);

        switch ((s32) param_0->unk70_10) {
            case 6:
                param_0->unk64_20 = 1;
                break;
            case 2:
                func_80800424_chflysaucer(param_0, 0x9C, 0x4020, 0);
                local_0->unk18 = 0.3f;
                func_808012A4_chflysaucer(param_0, 1);
                func_808009DC_chflysaucer(param_0, 3);
                return;
            case 4:
                if (!game_isReplayMinigame() && (!collectable_isSpawned(JIGGY_18_WW_SAUCER_OF_PERIL, TYPE_1_JIGGY) || !collectable_isSpawned(CHEATO_PAGE_9_WW_SAUCER_OF_PERIL, TYPE_4_CHEATO))) {
                    if (!flag_getAndSetValue(FLAG_417_DIALOG_WW_SAUCER_OF_PERIL_INSTRUCTIONS, 1)) {
                        func_8080105C_chflysaucer(param_0, ASSET_10C5_DIALOG_SAUCER_OF_PERIL_INSTRUCTIONS, 1);
                        _gcfrontend_entrypoint_9(0x69);
                    } else {
                        func_8080105C_chflysaucer(param_0, ASSET_1102_DIALOG_SAUCER_OF_PERIL_WW_INSTRUCTIONS_REFRESHER, 1);
                    }
                    return;
                }
                if (!flag_getAndSetValue(FLAG_418_DIALOG_WW_SAUCER_OF_PERIL_INSTRUCTIONS_PRIZES_WON, 1)) {
                    func_8080105C_chflysaucer(param_0, ASSET_10E1_DIALOG_SAUCER_OF_PERIL_INSTRUCTIONS_PRIZES_WON, 1);
                    return;
                }
                func_808004F0_chflysaucer(param_0);
                param_1 = 5;
                continue;
            case 5:
                local_0->unk2A = 0;
                local_0->unk18 = 0.8f;
                _subaddieDll_entrypoint_4(param_0, 1);
                _subaddieDll_entrypoint_0(param_0);
                func_800FDC28(0x11);
                func_808007C4_chflysaucer(param_0, (s16) func_80800728_chflysaucer(param_0));
                func_808012A4_chflysaucer(param_0, 1);
                func_808009DC_chflysaucer(param_0, 1);
                func_80800C3C_chflysaucer(param_0);
                func_800F7C0C(character_getActiveIndex(), 0x5F, -1.0f);
                func_80104268(&local_0->unk2);
                func_808013B4_chflysaucer(param_0);
        }

        return;
    }
}

void func_808017D0_chflysaucer(Actor *param_0)
{
    s32 local_1;
    s32 local_0;
    local_0 = ((FlysaucerMem *) actor_getAdditionalMem(param_0, 0))->unk26;
    func_80801568_chflysaucer(param_0, 5);
    local_1 = D_808045E8_chflysaucer[local_0];
    if (local_1 != -1)
        _capod_entrypoint_13(param_0->unk0, 0, local_1, 0x2C21);
    else {
        func_808012A4_chflysaucer(param_0, 2);
        func_808009DC_chflysaucer(param_0, 2);
    }
}

s32 func_8080185C_chflysaucer(Actor *param_0, s32 param_1, FlySaucerMessage param_2)
{
    FlysaucerMem *local_0;
    FlySaucerMessage *local_1;
    s32 local_2;

    local_0 = actor_getAdditionalMem(param_0, 0);
    local_2 = param_2.local_0;
    switch (param_1) {
        default:
            return 0;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            if (local_0->unk24 == 0) {
                _gcdialogcamera_entrypoint_3(D_808045F8_chflysaucer, param_0->scale);
            } else {
                _gcdialogcamera_entrypoint_3(D_80804608_chflysaucer, param_0->scale);
            }
            return 1;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            switch (param_2.local_1.local_0) {
                case 0x10E2:
                case 0x10E3:
                case 0x10E4:
                    if (game_isReplayMinigame()) {
                        break;
                    }

                default:
                    func_808004B0_chflysaucer(param_0);
                case 0xCEB:
                case 0x10C5:
                case 0x10C8:
                case 0x10C9:
                case 0x10E5:
                case 0x10E6:
                case 0x1102:
                    break;
            }
            if (local_0->unk26 == 6) {
                switch (param_2.local_1.local_0) {
                    case 0xCEB:
                        if (param_2.local_1.local_1 == 1) {
                            func_8080003C_chflysaucer(param_0, 0);
                            _gcgoto_entrypoint_1(0x124, 8);
                        } else {
                            _gcfrontend_entrypoint_10();
                        }
                        break;
                    case 0x10E2:
                    case 0x10E3:
                    case 0x10E4:
                        if (game_isReplayMinigame()) {
                            func_8080105C_chflysaucer(param_0, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x40);
                            break;
                        }
                    default:
                        func_808005FC_chflysaucer(param_0);
                        func_808012A4_chflysaucer(param_0, 0);
                    case 0x10C8:
                    case 0x10C9:
                    case 0x10E5:
                    case 0x10E6:
                        break;
                }
            } else {
                switch (param_0->unk70_10) {
                    case 4:
                        switch (param_2.local_1.local_0) {
                            case 0x10C5:
                            case 0x1102:
                                if (!collectable_isSpawned(CHEATO_PAGE_9_WW_SAUCER_OF_PERIL, TYPE_4_CHEATO)) {
                                    func_8080105C_chflysaucer(param_0, ASSET_1103_DIALOG_SAUCER_OF_PERIL_WW_PRIZE_SCORES, 1);
                                } else {
                                    func_8080105C_chflysaucer(param_0, ASSET_1104_DIALOG_SAUCER_OF_PERIL_WW_FIRST_PRIZE_SCORE, 1);
                                }
                                break;
                            case 0x1103:
                            case 0x1104:
                                func_808004F0_chflysaucer(param_0);
                                break;
                            case 0x10E1:
                                func_808004F0_chflysaucer(param_0);
                        }
                        break;
                }
            }
            param_0->unk74_30 = 0;
            break;

        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            local_1 = &param_2;
            switch (local_1->local_1.local_0) {
                case 0x10C5:
                case 0x1103:
                    switch (local_1->local_1.local_1) {
                        case 0:
                            return 500;
                        case 1:
                            return 400;
                    }

                    break;
                case 0x1104:
                    return 500;
                case 0x10E4:
                    return minigameRecords_get(RECORD_8D_SAUCER_OF_PERIL_RIDE_SCORE);
                case 0x10E2:
                case 0x10E3:
                    return minigameRecords_get(RECORD_8D_SAUCER_OF_PERIL_RIDE_SCORE);
            }
            break;

        case EVENT_2F_ACTOR_DIALOG_EVENT:
            switch (param_2.local_1.local_0) {
                case 0x10C8:
                case 0x10E6:
                    collectable_spawnItem(JIGGY_18_WW_SAUCER_OF_PERIL, TYPE_1_JIGGY, 0, 1, param_0->unk0);
                    break;
                case 0x10C9:
                case 0x10E5:
                    collectable_spawnItem(CHEATO_PAGE_9_WW_SAUCER_OF_PERIL, TYPE_4_CHEATO, D_80804618_chflysaucer, 1, param_0->unk0);
            }
            break;

        case EVENT_56_UNKNOWN:
            switch (param_2.local_0) {
                case 0x1B:
                case 0x1D:
                case 0x66:
                case 0x68:
                case 0x6A:
                case 0x6C:
                    func_808009DC_chflysaucer(param_0, 1);
                    func_808012A4_chflysaucer(param_0, 1);
            }
            break;

        case EVENT_0B_CAMERA_PATH_ENDED:
            switch (local_2) {
                case 0x19:
                case 0x1B:
                case 0x64:
                case 0x6A:
                case 0x6E:
                    actor_queueSpawnCall2(param_0, param_2.local_0);
                    return 3;

                case 0x70:
                    switch (local_0->unk25) {
                        case 9:
                            func_8080105C_chflysaucer(param_0, ASSET_10E6_DIALOG_SAUCER_OF_PERIL_WIN_BOTH_PRIZES_2, 1);
                            return 4;
                        case 8:
                            if (collectable_isSpawned(JIGGY_18_WW_SAUCER_OF_PERIL, TYPE_1_JIGGY)) {
                                func_8080105C_chflysaucer(param_0, ASSET_10E8_DIALOG_SAUCER_OF_PERIL_ALL_PRIZES_WON, 1);
                            } else {
                                func_8080105C_chflysaucer(param_0, ASSET_10E7_DIALOG_SAUCER_OF_PERIL_MORE_PRIZES_LEFT, 1);
                            }
                            return 4;
                    }

                    break;

                case 0x72:
                    switch (local_0->unk25) {
                        case 7:
                            if (collectable_isSpawned(CHEATO_PAGE_9_WW_SAUCER_OF_PERIL, TYPE_4_CHEATO)) {
                                func_8080105C_chflysaucer(param_0, ASSET_10E8_DIALOG_SAUCER_OF_PERIL_ALL_PRIZES_WON, 1);
                            } else {
                                func_8080105C_chflysaucer(param_0, ASSET_10E7_DIALOG_SAUCER_OF_PERIL_MORE_PRIZES_LEFT, 1);
                            }
                            return 4;
                        case 9:
                            func_8080105C_chflysaucer(param_0, ASSET_10E8_DIALOG_SAUCER_OF_PERIL_ALL_PRIZES_WON, 1);
                            return 4;
                    }
            }
            return 3;

        case EVENT_59_SPAWN_QUEUE_CALL_2:
            switch (param_2.local_0) {
                case 0x19:
                case 0x1B:
                case 0x64:
                case 0x6A:
                case 0x6E:
                    _capod_entrypoint_14();
                    func_808012A4_chflysaucer(param_0, 2);
                    func_808009DC_chflysaucer(param_0, 2);
                    return 4;
            }
            return 3;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_808001B4_chflysaucer(param_0, param_2.local_0);
            return 1;

        case EVENT_0D_COLLECTABLE_SPAWNED:
            switch ((param_2.local_0 >> 16) & 0xFFFF) {
                case 0x18:
                    func_80800424_chflysaucer(param_0, 0x72, 0x418, event_getPointer());
                    break;
                case 9:
                    func_80800424_chflysaucer(param_0, 0x70, 0x418, event_getPointer());
            }
    }
    return 1;
}

void func_80801E98_chflysaucer(Actor *actor)
{
    f32 check_pos[3];
    if (!actor->unk74_30 && func_8010CAC0(actor->position, 250) && !func_800DB9B0()) {
        if (actor->unk64_20) {
            if (!flag_getValue(FLAG_414_DIALOG_WW_SAUCER_OF_PERIL_OPEN)) {
                if (func_8008FA2C(1, 0)) {
                    flag_setValueTrue(FLAG_414_DIALOG_WW_SAUCER_OF_PERIL_OPEN);
                    func_8080105C_chflysaucer(actor, ASSET_10DB_DIALOG_SAUCER_OF_PERIL_OPEN, 1);
                }
                return;
            }

            if (!activePlayer_includedInTransformMask(1))
                return;
            ml_vec3f_copy(check_pos, actor->position);
            check_pos[1] += 150.0f;
            if (func_8010CAC0(check_pos, 120))
                func_808012A4_chflysaucer(actor, 5);
            else if (func_8008FA60(1, 0) && controller_getHeldFrames(0, 1) == 1)
                func_8080105C_chflysaucer(actor, ASSET_10DC_DIALOG_SAUCER_OF_PERIL_OPEN_REPEAT, 1);
        } else {
            if (!flag_getAndSetValue(FLAG_413_DIALOG_WW_SAUCER_OF_PERIL_CLOSED, 1))
                func_8080105C_chflysaucer(actor, ASSET_10DD_DIALOG_SAUCER_OF_PERIL_CLOSED, 1);
            else if (controller_getHeldFrames(0, 1) == 1)
                func_8080105C_chflysaucer(actor, ASSET_10DE_DIALOG_SAUCER_OF_PERIL_CLOSED_REPEAT, 1);
        }
    }
}

void func_80802014_chflysaucer(Actor *actor)
{
    func_8008FB10(actor->position, 65.0f, 0.0f, 90.0f);
}

void func_80802044_chflysaucer(Actor *actor)
{
    FlysaucerMem *course;
    SplineMem *spline;
    s16 *dialog;

    u8 course_id;

    course = actor_getAdditionalMem(actor, 0);
    spline = actor_getAdditionalMem(actor, 1);
    course_id = course->unk26;
    dialog = &D_80804624_chflysaucer[course_id];
    if (D_80804274_chflysaucer[course_id] == -1.0f || *dialog == -1)
        return;
    if (_suspline_entrypoint_2(spline, D_80804274_chflysaucer[course_id])) {
        _capod_entrypoint_13(actor->unk0, 0, *dialog, 0x4C21);
        func_808012A4_chflysaucer(actor, 1);
        func_808009DC_chflysaucer(actor, 1);
    }
}

void func_80802114_chflysaucer(Actor *actor, f32 speed)
{
    u8 handle;

    handle = actor->unk5F;
    if (!handle) {
        actor->unk5F = sfxsource_runCommandList(0, actor->position, D_80804634_chflysaucer);
        return;
    }
    if (speed < 0.5f) {
        speed = 0.5f;
    }
    if (speed > 1.5f) {
        speed = 1.5f;
    }
    sfxsource_setPitch(handle, speed);
    sfxsource_runCommandList(actor->unk5F, actor->position, NULL);
}

void func_808021C0_chflysaucer(Actor *actor, FlysaucerMem *sound, s32 mode)
{
    if (mode == sound->unk2D) {
        if (mode != 3)
            sfxsource_runCommandList(sound->unk2C, actor->position, NULL);
    } else {
        switch (mode) {
            case 3:
                sfxsource_freeSfxsourceByIndex(sound->unk2C);
                sound->unk2C = 0;
                break;
            case 0:
            case 1:
            case 2:
                func_800C4B64(D_8080465C_chflysaucer[mode]);
                sound->unk2C =
                    sfxsource_runCommandList(sound->unk2C, actor->position, D_80804648_chflysaucer);
        }
        sound->unk2D = mode;
    }
}

// Maps stick movement to the flying animations.
void func_80802290_chflysaucer(Actor *actor)
{
    FlysaucerMem *controls;
    AnimCtrl *anim_a;
    AnimCtrl *anim_b;
    f32 stick[2];
    f32 dx;
    f32 dy;
    f32 abs_dx;
    f32 abs_dy;
    s32 dir;

    controls = actor_getAdditionalMem(actor, 0);
    if (controls->unk24 == 2) {
        anim_a = func_80104200(controls->unk2);
        anim_b = func_80104200(controls->unk0);
        dir = 0;
        controller_copyJoystick(0, stick);
        dx = stick[0] - controls->unk4[0];
        dy = stick[1] - controls->unk4[1];
        abs_dx = dx > 0.0f ? dx : -dx;
        abs_dy = dy > 0.0f ? dy : -dy;
        if (abs_dx > abs_dy) {
            if (dx > 0.25f) {
                dir = 4;
            } else if (dx < -0.25f) {
                dir = 3;
            }
        } else if (dy > 0.25f) {
            dir = 2;
        } else if (dy < -0.25f) {
            dir = 1;
        }
        if (dir != controls->unk27) {
            switch (dir) {
                case 0:
                    break;
                case 3:
                    anctrl_setIndex(anim_a, ASSET_484_ANIM_SAUCER_OF_PERIL_RIDER_LEFT);
                    anctrl_setIndex(anim_b, ASSET_489_ANIM_SAUCER_OF_PERIL_LEFT);
                    break;
                case 4:
                    anctrl_setIndex(anim_a, ASSET_485_ANIM_SAUCER_OF_PERIL_RIDER_RIGHT);
                    anctrl_setIndex(anim_b, ASSET_48A_ANIM_SAUCER_OF_PERIL_RIGHT);
                    break;
                case 1:
                    anctrl_setIndex(anim_a, ASSET_482_ANIM_SAUCER_OF_PERIL_RIDER_DOWN);
                    anctrl_setIndex(anim_b, ASSET_487_ANIM_SAUCER_OF_PERIL_DOWN);
                    break;
                case 2:
                    anctrl_setIndex(anim_a, ASSET_483_ANIM_SAUCER_OF_PERIL_RIDER_UP);
                    anctrl_setIndex(anim_b, ASSET_488_ANIM_SAUCER_OF_PERIL_UP);
            }
            if (dir != 0) {
                anctrl_setPlaybackType(anim_a, 1);
                anctrl_start(anim_a);
                anctrl_setPlaybackType(anim_b, 1);
                anctrl_start(anim_b);
            }
            controls->unk27 = dir;
        }
        func_8008ADE4(anim_a);
        func_8008ADE4(anim_b);
    }
}

void func_808024E0_chflysaucer(Actor *actor)
{
    FlysaucerMem *data;
    f32 player_pos[3];
    f32 player_rot[3];
    f32 yaw_diff;
    f32 delta[3];
    f32 target_pos[3];
    f32 progress;
    f32 spline_pos;
    SplineMem *spline;
    s32 course;
    s32 phase;

    data = actor_getAdditionalMem(actor, 0);

    if (!actor->unk64_20 && flag_getValue(FLAG_0EB_MUMBO_MAGIC_POWER_SAUCER_OF_PERIL)) {
        actor->unk64_20 = 1;
    }

    switch (actor->unk70_10) {
        case 1:
            course = data->unk26;
            switch (course) {
                case 0:
                    phase = data->unk25;
                    switch (phase) {
                        case 0:
                            func_80801E98_chflysaucer(actor);
                            func_80802014_chflysaucer(actor);
                            break;
                        case 5:
                            func_808012A4_chflysaucer(actor, 6);
                            func_800904F4(0x27, actor->unk0);
                            break;
                        case 6:
                            activePlayer_getRotation(player_rot);

                            yaw_diff = mlDiffDegF(actor->rotation[1], player_rot[1]);

                            player_rot[1] += yaw_diff * 0.45f;

                            activePlayer_setRotation(player_rot);
                            func_8010D254(player_pos);

                            ml_vec3f_copy(target_pos, actor->position);

                            target_pos[1] += 90.0f;

                            ml_getdiff_vec3f(delta, target_pos, player_pos);

                            ml_vec3f_apply_scale(delta, 0.45f);
                            ml_vec3f_add(player_pos, delta);
                            func_800906B0(player_pos);

                            if (ml_vec3f_distance_sq(player_pos, target_pos) < 2500.0f && yaw_diff > -5.0f && yaw_diff < 5.0f) {
                                func_800904C8(0x28);
                                func_808005FC_chflysaucer(actor);
                            }
                    }
                    break;
                case 6:
                    func_80802014_chflysaucer(actor);
            }
            break;

        case 2:
            progress = func_80101F24(actor);

            if (func_80101DDC(actor)) {
                func_80801568_chflysaucer(actor, 3);
            }

            if (progress > 0.05f && progress < 0.14f) {
                if (data->unk18 < 0.4f) {
                    data->unk18 += 0.02f;
                }
            }

            if (progress > 0.14f && progress < 0.31f) {
                if (data->unk18 > 0.2f) {
                    data->unk18 -= 0.03f;
                }
            }

            if (progress > 0.31f && progress < 0.46f) {
                if (data->unk18 < 0.55f) {
                    data->unk18 += 0.02f;
                }
            }

            if (progress > 0.46f && progress < 0.55f) {
                if (data->unk18 > 0.45f) {
                    data->unk18 -= 0.03f;
                }
            }

            if (progress > 0.55f && progress < 0.58f) {
                if (data->unk18 < 0.7f) {
                    data->unk18 += 0.02f;
                }
            }

            if (progress > 0.58f && progress < 0.65f) {
                if (data->unk18 > 0.6f) {
                    data->unk18 -= 0.03f;
                }
            }

            if (progress > 0.65f && progress < 0.71f) {
                if (data->unk18 < 0.85f) {
                    data->unk18 += 0.02f;
                }
            }

            if (progress > 0.71f && progress < 0.85f) {
                if (data->unk18 > 0.8f) {
                    data->unk18 -= 0.03f;
                }
            }

            func_80802CF0_chflysaucer(actor);

            func_80802114_chflysaucer(actor, data->unk18);

            if (func_80101E14(actor, 0.62f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80804260_chflysaucer);

                func_808021C0_chflysaucer(actor, data, 3);
            } else if (progress < 0.21f) {
                func_808021C0_chflysaucer(actor, data, 0);
            } else if (progress > 0.3f && progress < 0.44f) {
                func_808021C0_chflysaucer(actor, data, 1);
            } else if (progress > 0.5f && progress < 0.62f) {
                func_808021C0_chflysaucer(actor, data, 2);
            }
            break;

        case 3:
            if (data->unk18 <= 0.99f) {
                data->unk18 += 0.01f;
            } else {
                func_80801568_chflysaucer(actor, 4);
            }

            func_80802CF0_chflysaucer(actor);

            func_80802114_chflysaucer(actor, data->unk18);
            break;

        case 4:
            func_80802CF0_chflysaucer(actor);

            func_80802114_chflysaucer(actor, data->unk18);
            break;

        case 5:
            phase = data->unk25;
            switch (phase) {
                case 3:
                    actor->unk58 -= time_getDelta();

                    if (actor->unk58 <= 0.0f) {
                        func_808005FC_chflysaucer(actor);
                    }
                    break;
                default:
                    spline = actor_getAdditionalMem(actor, 1);

                    _suspline_entrypoint_13(spline);

                    spline_pos = _suspline_entrypoint_6(spline);

                    _suspline_entrypoint_9(spline, spline_pos);

                    if (!func_80800C3C_chflysaucer(actor)) {
                        spline_pos = _suspline_entrypoint_6(spline);

                        func_8080013C_chflysaucer(actor, (s32) (65535.0f * spline_pos));
                    }
                case 4:
                    break;
            }

            func_80802CF0_chflysaucer(actor);

            func_80802114_chflysaucer(actor, data->unk18);

            if (data->unk2E == 0 && func_80800000_chflysaucer(actor) == 1) {
                func_800D2770(0xC0, 0);
                data->unk2E = 1;
            } else {
                func_800D24E8(0xC0, D_801275C8, 0);
            }

            func_80802044_chflysaucer(actor);
    }

    func_80802290_chflysaucer(actor);
}

void func_80802CF0_chflysaucer(Actor *this)
{
        FlysaucerMem *local;
        f32 pos[3];
        f32 rot[3];
        f32 tmp[3];
        f32 h;

        local = actor_getAdditionalMem(this, 0);
        rot[0] = this->rotation[0];
        rot[1] = this->rotation[1];
        rot[2] = this->rotation[2] - local->unk1C;
        switch (local->unk24) {
            case 2:
                pos[0] = this->position[0];
                pos[1] = this->position[1] - 100.0f;
                pos[2] = this->position[2];
                rot[1] += 180.0f;
                rot[0] = -rot[0];
                rot[2] = this->rotation[2];
                func_800F81D4(character_getActiveIndex(), rot);
                rot[1] -= 180.0f;
                rot[0] = -rot[0];
                break;
            case 1:
                ml_vec3f_copy(tmp, this->rotation);
                tmp[2] = -tmp[2];
                func_800EF6A8(pos, tmp, 0.0f, -70.0f, 0.0f);
                ml_vec3f_add(pos, this->position);
                rot[2] = -rot[2];
                break;
            case 0:
                func_800EF4E4(pos, this->rotation[0], this->rotation[1], 0.0f, 90.0f, 0.0f);
                ml_vec3f_add(pos, this->position);
                rot[2] = -rot[2];
                break;
            case 3:
                h = local->unkC[1];
                h += 40.0f;
                func_800EF4E4(pos, this->rotation[0], this->rotation[1], 0.0f, h, 0.0f);
                ml_vec3f_add(pos, this->position);
                rot[2] = -rot[2];
        }
        func_800906B0(pos);
        activePlayer_setRotation(rot);
    }

// Init: decides what to do from the ride course and the current map.
void func_80802ED8_chflysaucer(Actor *actor)
{
    FlysaucerMem *data;
    s32 map_id;
    data = actor_getAdditionalMem(actor, 0);
    map_id = map_getCurrent();
    data->unk2D = 3;
    if (minigameRecords_get(RECORD_8D_SAUCER_OF_PERIL_RIDE_SCORE) < 0x226) {
        minigameRecords_submit(0, RECORD_8D_SAUCER_OF_PERIL_RIDE_SCORE, 0x226);
    }
    ml_vec3f_assign_value(data->unkC, 0.0f, 110.0f, 0.0f);
    switch (func_80800000_chflysaucer(actor)) {
        case 0:
            if (_glcutDll_entrypoint_20()) {
                func_80801568_chflysaucer(actor, 6);
            } else if (game_isReplayMinigame() && map_id == 0x124) {
                func_80801034_chflysaucer(actor);
                func_808005FC_chflysaucer(actor);
                func_80801568_chflysaucer(actor, 2);
            } else if (map_id == 0xD6 && flag_getValue(FLAG_094_WW_SAUCER_OF_PERIL_CRATE_OPEN)) {
                func_80801034_chflysaucer(actor);
            } else {
                actor_mark_delete(actor);
            }
            break;
        case 6:
            if (map_id == 0xD6) {
                func_80801034_chflysaucer(actor);
                func_80801130_chflysaucer(actor);
            } else {
                actor_mark_delete(actor);
            }
            break;
        case 2:
            if (map_id == 0x13C) {
                func_808017D0_chflysaucer(actor);
            } else {
                actor_mark_delete(actor);
            }
            break;
        case 3:
            if (map_id == 0x124) {
                func_808017D0_chflysaucer(actor);
            } else {
                actor_mark_delete(actor);
            }
            break;
        case 4:
            if (map_id == 0x13B) {
                func_808017D0_chflysaucer(actor);
            } else {
                actor_mark_delete(actor);
            }
            break;
        case 5:
            if (map_id == 0x124) {
                func_808017D0_chflysaucer(actor);
            } else {
                actor_mark_delete(actor);
            }
            break;
        case 1:
            if (map_id == 0x124) {
                flag_setValue(FLAG2_6E9_EASTER_EGG_WW_SAUCER_OF_PERIL_ALL_BLUE, rand_percentChance(0.001f) ? 1 : 0);
                func_80801568_chflysaucer(actor, 2);
            }
    }
}

void func_80803150_chflysaucer(Actor *actor)
{
        FlysaucerMem *sound;
        sound = actor_getAdditionalMem(actor, 0);
        func_8080149C_chflysaucer(actor);
        func_80801534_chflysaucer(actor);
        if (!actor->unk64_19)
            func_808009DC_chflysaucer(actor, 0);
        func_808012A4_chflysaucer(actor, 0);
        func_808021C0_chflysaucer(actor, sound, 3);
    }

void func_808031C8_chflysaucer(Actor *actor)
    {
        u8 slot = func_800D731C(actor->unk0->unk14);
        if (slot) {
            func_800DBE60(slot, 0, 0);
            func_800DBE60(slot, 1, 4);
            func_800DBE60(slot, 2, 8);
        }
    }

f32 func_80803224_chflysaucer(Actor *actor)
    {
        DbSkeleton *model;
        f32 left[3];
        f32 right[3];
        f32 dist;
        AnimMtxList *skeleton;
        model = modelbin_getSkeleton(actor_getModel(actor->unk0));
        skeleton = func_800AE080(actor->unk0->unk10);
        func_800AE630(skeleton, model, 0x2A, left);
        func_800AE630(skeleton, model, 0x2B, right);
        return func_800F1828(left, right);
    }

void func_8080329C_chflysaucer(Actor *actor, f32 *pos, f32 *rot, GraphicsBuffers *unk_3)
    {
        FlysaucerMem *data;
        ModelBin *shadow_a;
        ModelBin *shadow_b;
        Vec3f offset;
        f32 height;
        f32 pos_a[3];
        AnimCtrl *anim_a;
        f32 pos_b[3];
        AnimCtrl *anim_b;
        f32 pos_c[3];
        AnimCtrl *anim_c;

        data = actor_getAdditionalMem(actor, 0);
        shadow_a = asset_load(ASSET_829_MODEL_WW_SAUCER_OF_PERIL_UNKNOWN);
        shadow_b = asset_load(ASSET_82A_MODEL_WW_SAUCER_OF_PERIL_UNKNOWN);
        func_800D70F8(ASSET_829_MODEL_WW_SAUCER_OF_PERIL_UNKNOWN, 1);
        func_800D70F8(ASSET_82A_MODEL_WW_SAUCER_OF_PERIL_UNKNOWN, 1);
        height = func_80803224_chflysaucer(actor);
        data->unk1C = height;
        ml_vec3f_copy(offset.f, rot);
        offset.pos.z += height;
        switch (data->unk24) {
            case 2:
                if (shadow_b) {
                    anim_a = func_80104200(data->unk0);
                    func_800EF6A8(pos_a, rot, 0.0f, 105.0f, 8.0f);
                    ml_vec3f_add(pos_a, pos);
                    func_8008B304(anim_a);
                    modelRender_setBoneTransformList(func_8008C27C(func_8008AEDC(anim_a)));
                    func_800DF440(0);
                    modelRender_setDepthMode(actor->unk7A_14);
                    func_800DE448(pos_a, offset.f, actor->scale * 0.95f, NULL,
                                  shadow_b);
                }
                break;
            case 1:
            case 3:
                if (shadow_b) {
                    anim_b = func_80104200(data->unk0);
                    func_800EF6A8(pos_b, rot, 0.0f, data->unkC[1] + 35.0f,
                                  15.0f);
                    ml_vec3f_add(pos_b, pos);
                    func_8008B304(anim_b);
                    modelRender_setBoneTransformList(func_8008C27C(func_8008AEDC(anim_b)));
                    func_800DF440(0);
                    modelRender_setDepthMode(actor->unk7A_14);
                    func_800DE448(pos_b, offset.f, actor->scale * 0.95f, NULL,
                                  shadow_b);
                }
        }
        if (data->unk24 == 2 && shadow_a) {
            anim_c = func_80104200(data->unk2);
            func_800EF6A8(pos_c, rot, 0.0f, 105.0f, 11.0f);
            ml_vec3f_add(pos_c, pos);
            func_8008B304(anim_c);
            modelRender_setBoneTransformList(func_8008C27C(func_8008AEDC(anim_c)));
            func_800DF440(0);
            modelRender_setDepthMode(actor->unk7A_14);
            func_800DE448(pos_c, offset.f, actor->scale * 0.95f, NULL, shadow_a);
        }
        func_800D70F8(ASSET_829_MODEL_WW_SAUCER_OF_PERIL_UNKNOWN, 0);
        func_800D70F8(ASSET_82A_MODEL_WW_SAUCER_OF_PERIL_UNKNOWN, 0);
    }

void func_808035C4_chflysaucer(Actor *actor, GraphicsBuffers *gfx)
{
        f32 pos[3];
        f32 rot[3];
        f32 focus[3];
        f32 up[3];
        FlysaucerMem *data;
        f32 mirror[3];
        DbSkeleton *model;
        data = actor_getAdditionalMem(actor, 0);
        modelRender_setAppendageVisibility(1, 0);
        switch (data->unk24) {
            case 2:
                viewport_backupState();
                ml_vec3f_assign_value(focus, 0.0f, 0.0f, 300.0f);
                ml_vec3f_clear(up);
                viewport_setPosition_vec3f(focus);
                viewport_setRotation_vec3f(up);
                viewport_update();
                viewport_setRenderPerspectiveMatrix(gfx);
                ml_vec3f_assign_value(rot, -10.0f, -180.0f, 0.0f);
                ml_vec3f_assign_value(pos, 0, -180.0f, 163.0f);
                break;
            case 1:
                ml_vec3f_copy(rot, actor->rotation);
                ml_vec3f_copy(mirror, actor->rotation);
                mirror[2] = -mirror[2];
                func_800EF6A8(pos, mirror, 0, -180.0f, 0);
                ml_vec3f_add(pos, actor->position);
                rot[2] = -rot[2];
                break;
            case 0:
                modelRender_setAppendageVisibility(1, 1);
            case 3:
                ml_vec3f_copy(pos, actor->position);
                ml_vec3f_copy(rot, actor->rotation);
                rot[2] = -rot[2];
        }
        if (!actor->unk64_20) {
            func_808031C8_chflysaucer(actor);
        }
        func_80101970(actor);
        modelRender_setPreDrawCallback((void (*)(void *)) actor_predrawMethod, actor);
        func_800DE448(pos, rot, actor->scale, func_801018D8(actor),
                      func_8010347C(actor->unk0));
        rot[0] -= 5.0f;
        if (actor->unk7C_12) {
            model = modelbin_getSkeleton(actor_getModel(actor->unk0));
            func_8080329C_chflysaucer(actor, pos, rot, gfx);
            func_800AE630(func_800AE080(actor->unk0->unk10), model, 3, data->unkC);
        }
        if (data->unk24 == 2) {
            viewport_restoreState();
            viewport_setRenderPerspectiveMatrix(gfx);
        }
    }

ActorData* chflysaucer_entrypoint_1(void)
{
    return &D_80804668_chflysaucer;
}
// Target actor: scoring tier, batch spawning along the course, timeout fade, hit handler.
s32 func_80803844_chflysaucer(void)
{
    f32 roll;

    roll = rand_f();
    if (flag_getValue(FLAG2_6E9_EASTER_EGG_WW_SAUCER_OF_PERIL_ALL_BLUE))
        return 2;
    if (roll < 0.5f)
        return 0;
    if (roll < 0.8333333f)
        return 1;
    return 2;
}

    // Spawns a single target (actor 0x2A4) in front of the saucer.
    void func_808038C4_chflysaucer(Unk80132ED0 *owner, f32 *origin, f32 *rot, s32 offset,
                                   s32 tier, f32 timer)
    {
        f32 dir[3];
        Actor *target;

        target = actor_spawnWithYaw_f32(PROP_2A4_SAUCER_OF_PERIL_TARGET, origin, (s32) (rot[1] + 180.0f));
        dir[0] = rot[0];
        dir[1] = rot[1];
        dir[2] = (f32) offset - rot[2];
        target->unk3C = owner;
        target->rotation[0] = -dir[0];
        target->unk79_4 = tier;
        func_800EF6A8(target->position, dir, 0.0f, 150.0f, 1000.0f);
        ml_vec3f_add(target->position, origin);
        ml_vec3f_copy(FLYSAUCER2_DATA(target)->unk10, origin);
        target->unk58 = timer;
    }

    // Spawns one target per offset along the course.
    void func_808039B8_chflysaucer(Unk80132ED0 *owner, f32 *origin, f32 *rot, s32 *offsets,
                                   s32 mode, f32 timer)
    {
        s32 *unk_0;
        s32 tier;
        s32 i;

        for (i = 0; offsets[i] != -1; i++) {
            switch (mode) {
                case 1:
                    tier = func_80803844_chflysaucer();
                    break;
                case 2:
                    tier = 0;
                    break;
                case 3:
                    tier = 1;
                    break;
                case 4:
                    tier = 2;
                    break;
                case 5:
                    tier = D_808046B0_chflysaucer[i];
                    break;
                default:
                    break;
            }
            func_808038C4_chflysaucer(owner, origin, rot, offsets[i], tier, timer);
        }
    }

void func_80803AF0_chflysaucer(Actor *actor, s32 mode, s32 flags, f32 timer)
    {
        f32 pos[3];
        f32 rot[3];
        f32 dist;
        Unk80132ED0 *owner;

        owner = actor->unk0;
        dist = 1000.0f;
        func_80800DAC_chflysaucer(actor, pos, rot, dist);
        rot[0] = -rot[0];
        func_808039B8_chflysaucer(owner, pos, rot, D_808046C4_chflysaucer, mode, timer);
    }

void func_80803B60_chflysaucer(Actor *actor)
    {
        switch (actor->unk79_4) {
            case 1:
                func_80103140(actor, ASSET_826_MODEL_WW_SAUCER_OF_PERIL_TARGET_2, actor->unk0->unk16);
                break;
            case 2:
                func_80103140(actor, ASSET_827_MODEL_WW_SAUCER_OF_PERIL_TARGET_3, actor->unk0->unk16);
        }
        actor->scale = 0.3f;
        FLYSAUCER2_DATA(actor)->unkC = 100000000.0f;
    }

void func_80803BE8_chflysaucer(Actor *arg0) 
{
}
void func_80803BF0_chflysaucer(Actor *actor, s32 state)
    {
        func_80102424(actor, state);
        if (actor->unk70_10 == 2) {
            _subaddiefade_entrypoint_3(actor);
            func_8010A800(actor, 2);
        }
    }

void func_80803C3C_chflysaucer(Actor *actor)
    {
        switch (actor->unk70_10) {
            case 1:
                if (actor->unk58 > 0.0f)
                    actor->unk58 -= time_getDelta();
                else
                    func_80803BF0_chflysaucer(actor, 2);
                break;
            case 2:
                _subaddiefade_entrypoint_6(actor, -60);
        }
    }

void func_80803CC4_chflysaucer(Actor *actor, s32 effect_id)
    {
        Emitter *emitter;
        emitter = func_800B53A4(6);
        func_800BABB8(emitter, actor->position, actor->position, 1.4f, D_808046DC_chflysaucer);
        func_800BA3FC(emitter, effect_id);
        func_800BA22C(emitter, 6);
    }

// Handles a hit on a target: awards points and fades it out.
s32 func_80803D30_chflysaucer(Actor *actor, s32 msg, s32 data)
{
    Unk80132ED0 *sender;

    switch (msg) {
        case EVENT_40_ACTOR_KILLED: {
            s16 *score;
            sender = *(Unk80132ED0 **) &data;
            if (_subaddiefade_entrypoint_0(actor) >= 0x61) {
                func_80803CC4_chflysaucer(actor, D_80804704_chflysaucer[actor->unk79_4]);
                _chscorepoints_entrypoint_2(actor->unk79_4 + 1, 0, actor->position, 1);
                score = &D_801275C8;
                *score = *score + actor->unk79_4 + 1;
                func_80803BF0_chflysaucer(actor, 2);
                actor_disableCollision(actor);
            }
            if (sender->unk18_16) {
                event_sendToActorByMarker(sender, EVENT_98_SHOT_SCORED, 0);
            }
            break;
        }
        default:
            return 0;
    }
    return 1;
}

ActorData* chflysaucer_entrypoint_2(void)
{
    return &D_8080470C_chflysaucer;
}
