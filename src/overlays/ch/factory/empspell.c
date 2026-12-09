#include "common.h"
#include "core2/hudtimer.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/float_asm.h"
#include "core2/mlmtxf.h"
#include "core2/rand.h"
#include "su/mumbofx.h"
#include "ca/pod.h"
#include "ch/mumbo/pad.h"
#include "core2/particle/particle.h"
#include "core2/gc/dialog.h"
#include "core2/sfx/source.h"
#include "core2/vtx/gclights.h"
#include "core2/asset.h"
#include "core2/model/modelRender.h"
#include "core2/viewport.h"
#include "core2/map/gsworld.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/vtxcache.h"
#include "core2/actorevent.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddiedialog.h"
#include "su/baddiefind.h"
#include "ch/glowbo.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 pad11[3];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
} FactoryEmpspellData;

#define FACTORYEMPSPELL_DATA(a) ((FactoryEmpspellData *) (a)->actorData)

// Actor 0x3BA.
typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ f32 unk1C;
} FactoryCrusherData;

#define FACTORYCRUSHER_DATA(a) ((FactoryCrusherData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 pos[2];
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 pad9[3];
    /* 0x0C */ s32 light;
    /* 0x10 */ u32 countdown : 7;
    /* 0x10 */ u32 period : 7;
    /* 0x11 */ u32 flipped : 1;
    /* 0x11 */ u32 pad10 : 17;
} FactoryEmpspellBolt;

typedef struct {
    /* 0x00 */ FactoryEmpspellBolt bolts[3];
    /* 0x3C */ s32 lights[4];
    /* 0x4C */ s32 segment;
    /* 0x50 */ s16 handles[15];
} FactoryEmpspellMem;

void _chfactoryempspell_entrypoint_0(s32, Unk80132ED0 *);
extern void _sumumbofx_entrypoint_28(MumboFx *, f32 *, f32, f32);
void func_80801F30_chfactoryempspell(Actor *actor);
void func_80801E48_chfactoryempspell(Actor *actor);
void func_80801AB4_chfactoryempspell(Actor *actor);
void func_80801844_chfactoryempspell(Actor *actor);
void func_808016AC_chfactoryempspell(Actor *actor);
void func_808012C0_chfactoryempspell(f32 param_0, f32 param_1);
void func_80801130_chfactoryempspell(Actor *param_0, MumboFx *param_1, f32 param_2);
void func_80800A08_chfactoryempspell(Actor *actor);
void func_80801C00_chfactoryempspell(Actor *param_0, f32 param_1);
void func_80801E9C_chfactoryempspell(Actor *param_0, f32 param_1);
void func_80801038_chfactoryempspell(Actor *actor);

void chfactoryempspell_update(Actor *actor);
void func_80800C7C_chfactoryempspell(Actor *actor, GraphicsBuffers *gfx);
void func_80801FE0_chfactoryempspell(Actor *actor);
s32 chfactoryempspell_eventHandler(Actor *actor, s32 msg, s32 arg);

s16 D_80802170_chfactoryempspell[8] = {19, SFX_527_UNKNOWN, 22, 14000, 1, 200, 6000, 0};
Vec3f D_80802180_chfactoryempspell = {-5.2e+03f, -6.5e+02f, 7e+02f};
Vec3f D_8080218C_chfactoryempspell = {5.2e+03f, 2.2e+03f, 4.8e+03f};
Vec3f D_80802198_chfactoryempspell = {-5.95e+03f, -2e+01f, 4e+03f};
Vec3f D_808021A4_chfactoryempspell = {0.0f, 9e+01f, 0.0f};

// Wall-crusher EMP controller: update state machine (Mumbo EMP spell powers the crushers down).
// func_80800000_chfactoryempspell
void chfactoryempspell_update(Actor *actor)
{
    func_80800A08_chfactoryempspell(actor);
    switch (actor->unk70_10) {
        case 1:
            break;
        case 2: {
            MumboFx *fx;
            if (flag_getValue(FLAG3_9DE_MUMBO_SPELL_CAST)) {
                func_80801F30_chfactoryempspell(actor);
                fx = actor_getAdditionalMem(actor, 0);
                _sumumbofx_entrypoint_15(fx, 3.0f);
                _capod_entrypoint_13(actor->unk0, 0, 0xA, 0x810);
                actor->unk64_20 = 0;
                flag_setValueTrue(FLAG3_A05_MUMBO_MAGIC_EMP_WALL_CRUSHERS_ACTIVE);
                event_sendToActorsOfType(PROP_2B0_MUMBO_PAD, EVENT_BB_MUMBO_MAGIC_DONE, 0xB);
                func_80101FDC(actor, 3);
                flag_setValueTrue(FLAG_57F_MUMBO_MAGIC_EMP_WALL_CRUSHERS);
            }
            break;
        }
        case 3: {
            MumboFx *fx;
            fx = actor_getAdditionalMem(actor, 0);
            func_80801130_chfactoryempspell(actor, fx, 1.0f);
            func_80801C00_chfactoryempspell(actor, 1.0f);
            if (_sumumbofx_entrypoint_27(fx)) {
                _sumumbofx_entrypoint_18(fx, 3.0f);
                func_80101FDC(actor, 4);
            }
            break;
        }
        case 4: {
            MumboFx *fx;
            fx = actor_getAdditionalMem(actor, 0);
            func_80801130_chfactoryempspell(actor, fx, 0.75f);
            _sumumbofx_entrypoint_5(fx, 1.5f);
            func_80801C00_chfactoryempspell(actor, _sumumbofx_entrypoint_26(fx));
            if (_sumumbofx_entrypoint_27(fx)) {
                _sumumbofx_entrypoint_17(fx, 5.0f);
                func_80101FDC(actor, 5);
            }
            break;
        }
        case 5: {
            s32 count;
            Actor *crusher_a;
            Actor *crusher_b;
            MumboFx *fx;
            crusher_a = _subaddiefind_entrypoint_2(PROP_3BA_GI_WALL_CRUSHER, &count);
            crusher_b = _subaddiefind_entrypoint_3(PROP_3BA_GI_WALL_CRUSHER, &count);
            fx = actor_getAdditionalMem(actor, 0);
            func_80801130_chfactoryempspell(actor, fx, FACTORYCRUSHER_DATA(crusher_a)->unk1C);
            func_80801C00_chfactoryempspell(actor, FACTORYCRUSHER_DATA(crusher_a)->unk1C);
            if (crusher_a->unk70_10 == 3) {
                func_80101FDC(crusher_a, 5);
                FACTORYCRUSHER_DATA(crusher_a)->unk1C = 1.0f;
                func_80101FDC(crusher_b, 5);
                FACTORYCRUSHER_DATA(crusher_b)->unk1C = 1.0f;
                func_80101FDC(actor, 6);
                _sumumbofx_entrypoint_20(fx, 5.0f);
            }
            break;
        }
        case 6: {
            MumboFx *fx;
            fx = actor_getAdditionalMem(actor, 0);
            func_80801130_chfactoryempspell(actor, fx, 1.0f);
            func_808012C0_chfactoryempspell(0.1f, 0.1f);
            func_80801E9C_chfactoryempspell(actor, 1.0f);
            func_80801C00_chfactoryempspell(actor, 1.0f);
            if (_sumumbofx_entrypoint_27(fx)) {
                actor->unk64_19 = 1;
                func_80101FDC(actor, 7);
                _sumumbofx_entrypoint_20(fx, 5.0f);
            }
            break;
        }
        case 7: {
            s32 count;
            Actor *crusher_a;
            Actor *crusher_b;
            MumboFx *fx;
            f32 level;
            crusher_a = _subaddiefind_entrypoint_2(PROP_3BA_GI_WALL_CRUSHER, &count);
            crusher_b = _subaddiefind_entrypoint_3(PROP_3BA_GI_WALL_CRUSHER, &count);
            fx = actor_getAdditionalMem(actor, 0);
            level = 1.0f - _sumumbofx_entrypoint_26(fx);
            FACTORYCRUSHER_DATA(crusher_a)->unk1C = level;
            FACTORYCRUSHER_DATA(crusher_b)->unk1C = level;
            func_80801130_chfactoryempspell(actor, fx, level);
            func_808012C0_chfactoryempspell(0.2f, 0.2f);
            func_80801E9C_chfactoryempspell(actor, level);
            func_80801C00_chfactoryempspell(actor, 1.0f);
            if (_sumumbofx_entrypoint_27(fx)) {
                _chmrtannoy_entrypoint_0();
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1339_DIALOG_MR_TANNOY_BELT_CRUSHER_MALFUNCTION, 4, actor->position, 0);
                flag_setValueTrue(FLAG3_9DF_MUMBO_SPELL_DONE);
                _chglowbo_entrypoint_6();
                func_808016AC_chfactoryempspell(actor);
                func_80101FDC(actor, 8);
            }
            break;
        }
        case 8: {
            s32 count;
            Actor *crusher_a;
            MumboFx *fx;
            crusher_a = _subaddiefind_entrypoint_2(PROP_3BA_GI_WALL_CRUSHER, &count);
            fx = actor_getAdditionalMem(actor, 0);
            func_80801130_chfactoryempspell(actor, fx, FACTORYCRUSHER_DATA(crusher_a)->unk1C);
            func_808012C0_chfactoryempspell(0.07f, 0.05f);
            func_80801844_chfactoryempspell(actor);
            func_80801E9C_chfactoryempspell(actor, FACTORYCRUSHER_DATA(crusher_a)->unk1C);
            if (func_800CEAA8(0)) {
                func_80101FDC(actor, 9);
            }
            break;
        }
        case 9: {
            s32 count;
            Actor *crusher_a;
            MumboFx *fx;
            crusher_a = _subaddiefind_entrypoint_2(PROP_3BA_GI_WALL_CRUSHER, &count);
            fx = actor_getAdditionalMem(actor, 0);
            func_80801130_chfactoryempspell(actor, fx, FACTORYCRUSHER_DATA(crusher_a)->unk1C);
            func_808012C0_chfactoryempspell(0.07f, 0.05f);
            func_80801844_chfactoryempspell(actor);
            func_80801E9C_chfactoryempspell(actor, FACTORYCRUSHER_DATA(crusher_a)->unk1C);
            if (!flag_getValue(FLAG3_A05_MUMBO_MAGIC_EMP_WALL_CRUSHERS_ACTIVE) || (f32) func_800CEA84(0) < 2.0f) {
                FACTORYEMPSPELL_DATA(actor)->unk10 =
                    _subaddieaudioloop_entrypoint_3(FACTORYEMPSPELL_DATA(actor)->unk10);
                _sumumbofx_entrypoint_16(fx, 2.0f);
                func_80101FDC(actor, 0xA);
            }
            break;
        }
        case 10: {
            s32 count;
            Actor *crusher_a;
            MumboFx *fx;
            crusher_a = _subaddiefind_entrypoint_2(PROP_3BA_GI_WALL_CRUSHER, &count);
            fx = actor_getAdditionalMem(actor, 0);
            func_80801130_chfactoryempspell(actor, fx, FACTORYCRUSHER_DATA(crusher_a)->unk1C);
            func_80801C00_chfactoryempspell(actor, FACTORYCRUSHER_DATA(crusher_a)->unk1C);
            func_80801844_chfactoryempspell(actor);
            if (_sumumbofx_entrypoint_27(fx)) {
                if (!flag_getValue(FLAG_329_GI_WALL_CRUSHER_TURNED_OFF)) {
                    func_808012C0_chfactoryempspell(1.0f, 1.0f);
                }
                func_80801AB4_chfactoryempspell(actor);
                func_80801E48_chfactoryempspell(actor);
                actor->unk64_19 = 0;
                func_80101FDC(actor, 0xB);
            }
            break;
        }
        case 11: {
            s32 count;
            Actor *crusher_a;
            Actor *crusher_b;
            crusher_a = _subaddiefind_entrypoint_2(PROP_3BA_GI_WALL_CRUSHER, &count);
            crusher_b = _subaddiefind_entrypoint_3(PROP_3BA_GI_WALL_CRUSHER, &count);
            _sumumbofx_entrypoint_1(actor, 0);
            func_80101FDC(crusher_a, 1);
            func_80101FDC(crusher_b, 1);
            crusher_a->unk58 = 1.2f;
            crusher_b->unk58 = 1.2f;
            _subaddieDll_entrypoint_4(actor, 0);
            flag_setValueFalse(FLAG3_9DE_MUMBO_SPELL_CAST);
            func_80101FDC(actor, 1);
        }
    }
}

// func_80800630_chfactoryempspell
s32 chfactoryempspell_eventHandler(Actor *actor, s32 msg, s32 arg)
{
    FactoryEmpspellMem *data;

    data = actor_getAdditionalMem(actor, 1);
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            if (((s16 *) &arg)[0] == ASSET_1339_DIALOG_MR_TANNOY_BELT_CRUSHER_MALFUNCTION) {
                func_80801038_chfactoryempspell(actor);
            }
            return 1;
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            if (((s16 *) &arg)[0] == ASSET_1339_DIALOG_MR_TANNOY_BELT_CRUSHER_MALFUNCTION) {
                return 0x2D;
            }
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg == 0xA) {
                func_80801038_chfactoryempspell(actor);
            }
            return 3;
        case EVENT_4B_MUMBO_MAGIC:
            _subaddieDll_entrypoint_4(actor, 1);
            func_80101FDC(actor, 2);
            return 1;
        case EVENT_95_ACTOR_SPAWNED: {
            s32 i;
            Actor *crusher_a;
            Actor *crusher_b;
            MumboFx *fx;
            s32 j;

            flag_setValue(FLAG3_9DE_MUMBO_SPELL_CAST, flag_getValue(FLAG3_A06_MUMBO_MAGIC_EMP_ELECTROMAGNET_ACTIVE) || flag_getValue(FLAG3_A05_MUMBO_MAGIC_EMP_WALL_CRUSHERS_ACTIVE));
            if (flag_getValue(FLAG3_A05_MUMBO_MAGIC_EMP_WALL_CRUSHERS_ACTIVE)) {
                crusher_a = _subaddiefind_entrypoint_2(PROP_3BA_GI_WALL_CRUSHER, &i);
                crusher_b = _subaddiefind_entrypoint_3(PROP_3BA_GI_WALL_CRUSHER, &i);
                func_80801F30_chfactoryempspell(actor);
                func_80101FDC(actor, 9);
                func_80101FDC(crusher_a, 5);
                func_80101FDC(crusher_b, 5);
                fx = actor_getAdditionalMem(actor, 0);
                _sumumbofx_entrypoint_17(fx, 5.0f);
                _sumumbofx_entrypoint_4(fx);
                _sumumbofx_entrypoint_3(fx, 10.0f);
                FACTORYCRUSHER_DATA(crusher_a)->unk1C = 0.0f;
                FACTORYCRUSHER_DATA(crusher_b)->unk1C = 0.0f;
                FACTORYEMPSPELL_DATA(actor)->unk10 = 0;
                for (j = 0; j < 3; j++) {
                    data->bolts[j].unk8 = 0;
                }
                actor->unk5F = 0;
                actor->unk64_19 = 1;
                FACTORYEMPSPELL_DATA(actor)->unk14 = 2.0f;
            } else {
                actor->unk64_19 = 0;
                FACTORYEMPSPELL_DATA(actor)->unk14 = -2.0f;
                func_80101FDC(actor, 1);
            }
            FACTORYEMPSPELL_DATA(actor)->unkC = 0.0f;
            for (i = 0; i < 15; i++) {
                data->handles[i] = 0;
            }
            return 1;
        }
        case EVENT_29_MODEL_LOADED: {
            ModelBin *src;
            s32 i;
            s16 handle;
            src = (ModelBin *) arg;
            for (i = 0; i < 15; i++) {
                handle =
                    func_80100D24(src, actor->unk0->unk14, 1, 1, actor->unk0->unk16, 0);
                data->handles[i] = handle;
            }
            return 1;
        }
        case EVENT_2A_MODEL_UNLOADED: {
            s32 i;
            for (i = 0; i < 15; i++) {
                if (data->handles[i]) {
                    func_80100E18(data->handles[i]);
                    data->handles[i] = 0;
                }
            }
            return 1;
        }
        case EVENT_1F_ACTOR_PRE_DRAW: {
            s16 handle;
            handle = data->handles[data->segment];
            modelRender_setVertexList(func_80100A74(handle, 0));
            func_800DF660(2, -1, NULL, actor->alpha);
            func_800DF720(func_80100AC4(handle));
            return 1;
        }
        case EVENT_B9_WALL_CRUSHER_CRUSH_STARTED:
            FACTORYEMPSPELL_DATA(actor)->unk14 = 0.0f;
            FACTORYEMPSPELL_DATA(actor)->unk18 = 1.0f;
            return 1;
        case EVENT_BA_WALL_CRUSHER_CRUSH_ENDED:
            FACTORYEMPSPELL_DATA(actor)->unk18 = 0;
            return 1;
        default:
            return 0;
    }
}

// Scrolls the conveyor belt and pushes the player along it (z 3700..4300).
void func_80800A08_chfactoryempspell(Actor *actor)
{
    f32 player_pos[3];
    f32 push_speed;
    if (FACTORYEMPSPELL_DATA(actor)->unk18 == 0.0f) {
        character_getCoords(character_getActiveIndex(), player_pos);
        if (actor->unk64_19) {
            timer_reachedValueInc(&FACTORYEMPSPELL_DATA(actor)->unk14, 2.0f);
        } else {
            timer_reachedValueDec(&FACTORYEMPSPELL_DATA(actor)->unk14, -2.0f);
        }
        FACTORYEMPSPELL_DATA(actor)->unkC += time_getDelta() * FACTORYEMPSPELL_DATA(actor)->unk14;
        if (FACTORYEMPSPELL_DATA(actor)->unkC >= 2.6666667f) {
            FACTORYEMPSPELL_DATA(actor)->unkC -= 2.6666667f;
        } else if (FACTORYEMPSPELL_DATA(actor)->unkC < 0.0f) {
            FACTORYEMPSPELL_DATA(actor)->unkC += 2.6666667f;
        }
        if (player_pos[2] >= 3700.0f && player_pos[2] <= 4300.0f && player_pos[1] < 0.0f &&
            character_isStable(character_getActiveIndex())) {
            push_speed = FACTORYEMPSPELL_DATA(actor)->unk14 * 297.49997f;
            ml_vec3f_assign_value(player_pos, push_speed,
                          ml_cos_deg(ml_map_f(player_pos[0], -5950.0f, 5950.0f, 0.0f, 1.5f) *
                                        360.0f * 15.0f) *
                              1.5f * 5.0f,
                          0.0f);
            func_800F48BC(character_getActiveIndex(), player_pos);
        }
        player_pos[0] = ml_clamp_f(player_pos[0], -5950.0f, 5950.0f);
        player_pos[1] = -20.0f;
        player_pos[2] = 4000.0f;
        _subaddieaudioloop_entrypoint_4(actor, player_pos, 1, D_80802170_chfactoryempspell);
        _subaddieaudioloop_entrypoint_0(
            actor,
            ml_map_f(mlAbsF(FACTORYEMPSPELL_DATA(actor)->unk14), 2.0f, 0.0f, 0.55f, 0.4f));
    }
}

void func_80800C7C_chfactoryempspell(Actor *actor, GraphicsBuffers *gfx)
{
    f32 player_pos[3];
    Vec3f bounds_min = D_80802180_chfactoryempspell;
    Vec3f bounds_max = D_8080218C_chfactoryempspell;

    character_getCoords(character_getActiveIndex(), player_pos);
    if (ml_vec3f_inside_box_vec3f(bounds_min.f, bounds_max.f, player_pos)) {
        FactoryEmpspellMem *data;
        MumboFx *fx;
        Vec3f belt_pos;
        ModelBin *model;
        s32 i;

        data = actor_getAdditionalMem(actor, 1);
        fx = actor_getAdditionalMem(actor, 0);
        belt_pos = D_80802198_chfactoryempspell;
        model = actor_getModel(actor->unk0);
        belt_pos.f[0] +=
            ml_map_f(FACTORYEMPSPELL_DATA(actor)->unkC, 0.0f, 2.6666667f, 0.0f, 793.3333f);
        for (i = 0; i < 15; i++) {
            f32 phase;
            Vec3f belt_rot;
            phase = ml_map_f(belt_pos.f[0], -5950.0f, 5950.0f, 0.0f, 1.5f);
            belt_rot = D_808021A4_chfactoryempspell;
            belt_pos.f[1] = ml_cos_deg(phase * 360.0f * 15.0f) * 1.5f + -20.0f;
            belt_rot.f[0] = ml_cos_deg(phase * 360.0f * 15.0f);
            data->segment = i;
            modelRender_setDepthMode(1);
            modelRender_setPreDrawCallback((void (*)(void *)) actor_sendPreDrawEvent, actor);
            modelRender_draw(gfx, belt_pos.f, belt_rot.f, 1.0f, 0, model);
            belt_pos.f[0] += 793.3333f;
        }
        if (fx) {
            _sumumbofx_entrypoint_9(fx, gfx);
            _sumumbofx_entrypoint_8(fx, gfx);
        }
        if (actor->unk70_10 == 9) {
            f32 bolt_rot[3] = {0.0f, 2.7e+02f, 0.0f};
            f32 bolt_pos[3];

            model = asset_load(ASSET_8D3_MODEL_GI_EMP_BOLT);
            for (i = 0; i < 3; i++) {
                ml_vec3f_assign_value(bolt_pos, data->bolts[i].pos[0],
                              ml_map_f(data->bolts[i].countdown,
                                            data->bolts[i].period, 0.0f,
                                            data->bolts[i].pos[1], 1600.0f),
                              4000.0f);
                if (data->bolts[i].flipped) {
                    bolt_rot[2] = 180.0f;
                } else {
                    bolt_rot[2] = 0.0f;
                }
                modelRender_setAppendageVisibility(1, rand_iBounded(1, 4));
                modelRender_setDepthMode(2);
                modelRender_draw(gfx, bolt_pos, bolt_rot, 1.5f, 0, model);
            }
        }
    }
}

f32 D_808021BC_chfactoryempspell[2][3] = {-2140.0f, 1350.0f, 3250.0f, 3460.0f, 1350.0f, 3250.0f};
f32 D_808021D4_chfactoryempspell[2][3] = {-2140.0f, 230.0f, 3250.0f, 3460.0f, 230.0f, 3250.0f};
f32 D_808021EC_chfactoryempspell[2][3] = {-2140.0f, 1350.0f, 4750.0f, 3460.0f, 1350.0f, 4750.0f};
f32 D_80802204_chfactoryempspell[2][3] = {-2140.0f, 230.0f, 4750.0f, 3460.0f, 230.0f, 4750.0f};
f32 D_8080221C_chfactoryempspell[3] = {0.0f, 0.0f, 0.0f};
f32 D_80802228_chfactoryempspell[3] = {90.0f, 0.0f, 0.0f};
f32 D_80802234_chfactoryempspell[3] = {270.0f, 0.0f, 0.0f};
s16 D_80802240_chfactoryempspell[30] = {
    29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 43, 512, 768, 34, 512, 640, 1536, 2048, 22, 4096, 21, 0, 51, 25, 0, 7, 44, -20, 20,
    20, 20, 40, 20, 32, 24672, 24704, 0, 0
};
s16 D_8080227C_chfactoryempspell[38] = {
    29, ASSET_9CD_SPRITE_ELECTRICITY, 27, -1000, -800, 45, 350, 750, 22, 4096, 39, 0, 200, 0, 400, 34, 25, 30, 0, 0, 21, 0,
    153, 14, 0, 50, 43, 256, 384, 47, 128, 128, 0, 51, 76, 0, 102, 0
};
f32 D_808022C8_chfactoryempspell[2][3] = {-2.4e+03f, 1.35e+03f, 3.3e+03f,
                                          3.6e+03f,  1.35e+03f, 3.3e+03f};
f32 D_808022E0_chfactoryempspell[2][3] = {-2.4e+03f, 2.3e+02f, 3.3e+03f,
                                          3.6e+03f,  2.3e+02f, 3.3e+03f};
f32 D_808022F8_chfactoryempspell[2][3] = {-2.4e+03f, 1.35e+03f, 4.7e+03f,
                                          3.6e+03f,  1.35e+03f, 4.7e+03f};
f32 D_80802310_chfactoryempspell[2][3] = {-2.4e+03f, 2.3e+02f, 4.7e+03f,
                                          3.6e+03f,  2.3e+02f, 4.7e+03f};
s16 D_80802328_chfactoryempspell[38] = {
    29, ASSET_9CD_SPRITE_ELECTRICITY, 27, -1000, -800, 45, 350, 750, 22, 4096, 39, 0, 200, 0, 400, 34, 25, 30, 0, 0, 21, 0,
    153, 14, 0, 50, 43, 128, 179, 47, 128, 128, 0, 51, 76, 0, 102, 0
};
s16 D_80802374_chfactoryempspell[8] = {19, SFX_52E_SPARK_LOOP, 10, 204, 22, 32767, 0, 0};
f32 D_80802384_chfactoryempspell[3] = {0.0f, 0.0f, 4500.0f};
f32 D_80802390_chfactoryempspell[3] = {0.0f, 0.0f, 4600.0f};
f32 D_8080239C_chfactoryempspell[3] = {0.0f, 0.0f, 3500.0f};
f32 D_808023A8_chfactoryempspell[3] = {0.0f, 0.0f, 3400.0f};
f32 D_808023B4_chfactoryempspell[3] = {0.0f, 850.0f, 4000.0f};
f32 D_808023C0_chfactoryempspell[3] = {-2.5e+03f, 1.35e+03f, 3.3e+03f};
f32 D_808023CC_chfactoryempspell[3] = {-2.5e+03f, 2.3e+02f, 3.3e+03f};
f32 D_808023D8_chfactoryempspell[3] = {-2.5e+03f, 1.35e+03f, 4.7e+03f};
f32 D_808023E4_chfactoryempspell[3] = {-2.5e+03f, 2.3e+02f, 4.7e+03f};
s32 D_808023F0_chfactoryempspell[3] = {0xC8, 0xC8, 0xFF};
s32 D_808023FC_chfactoryempspell[3] = {0x3C, 0x3C, 0x3C};
s16 D_80802408_chfactoryempspell[6] = {19, SFX_4C0_MECHANICAL_CLOSING, 2, 22, 23000, 0};
ActorData D_80802414_chfactoryempspell = {MARKER_158_GENERIC, PROP_3EE_GI_EMP_SPELL, ASSET_88A_MODEL_GI_WALL_CRUSHER_BELT, 1, NULL, chfactoryempspell_update, func_80105834, func_80800C7C_chfactoryempspell,
    0x1F40, 0, 0.0f, 0, 0, {{2050, 1024}}, func_80801FE0_chfactoryempspell, NULL,
    0, 0x70, NULL, actor_new, {{-32768, 1026}}, chfactoryempspell_eventHandler,
    NULL};

// Starts the 45 s power-down timer (expiry: chfactoryempspell_entrypoint_0).
void func_80801038_chfactoryempspell(Actor *actor)
{

    if (actor->unk64_20) {
        func_800CE8D8(0, 45.0f, 45);
        func_800CE928(0, _chfactoryempspell_entrypoint_0, actor->unk0);
        func_800CE88C(0, 1);
    } else {
        actor->unk64_20 = 1;
    }
}

void chfactoryempspell_entrypoint_0(s32 param_0, Unk80132ED0 *param_1)
{
    if (!flag_getValue(FLAG_329_GI_WALL_CRUSHER_TURNED_OFF)) {
        _chmrtannoy_entrypoint_0();
        gcdialog_showDialogConditional(ASSET_133A_DIALOG_MR_TANNOY_CRUSHER_REACTIVATED, 4, 0, 0, 0, 0, 0, ZOOMBOX_SPRITE_A3_MR_TANNOY);
    }
    if (map_getCurrent() != MAP_10B_GI_FLOOR_4) {
        flag_setValueFalse(FLAG3_9DE_MUMBO_SPELL_CAST);
    }
    flag_setValueFalse(FLAG3_A05_MUMBO_MAGIC_EMP_WALL_CRUSHERS_ACTIVE);
}

void func_80801130_chfactoryempspell(Actor *actor, MumboFx *fx, f32 scale)
{
    f32 player_pos[3];
    s32 side;
    viewport_getPosition_vec3f(player_pos);
    side = player_pos[0] < 0.0f ? 0 : 1;
    _sumumbofx_entrypoint_6(fx, 500.0f * scale, 300.0f, 0, 10, D_8080221C_chfactoryempspell,
                            D_808021BC_chfactoryempspell[side], D_80802228_chfactoryempspell);
    _sumumbofx_entrypoint_6(fx, 500.0f * scale, 300.0f, 10, 20, D_8080221C_chfactoryempspell,
                            D_808021D4_chfactoryempspell[side], D_80802228_chfactoryempspell);
    _sumumbofx_entrypoint_6(fx, 500.0f * scale, 300.0f, 20, 30, D_8080221C_chfactoryempspell,
                            D_808021EC_chfactoryempspell[side], D_80802234_chfactoryempspell);
    _sumumbofx_entrypoint_6(fx, 500.0f * scale, 300.0f, 30, 40, D_8080221C_chfactoryempspell,
                            D_80802204_chfactoryempspell[side], D_80802234_chfactoryempspell);
    _sumumbofx_entrypoint_14(fx);
}

void func_808012C0_chfactoryempspell(f32 chance_a, f32 chance_b)
{
    f32 offset[3];
    f32 roll;
    s32 side;

    viewport_getPosition_vec3f(offset);
    if (offset[0] < 0.0f) {
        side = 0;
    } else {
        side = 1;
    }

    roll = rand_f();
    if (roll < chance_a) {
        func_800BBCB8(D_808022C8_chfactoryempspell[side], 0, 1.0f, 1,
                      D_80802240_chfactoryempspell);
    }
    if (roll < chance_b) {
        ml_vec3f_assign_value(offset, D_808022C8_chfactoryempspell[side][0] + 100.0f,
                      D_808022C8_chfactoryempspell[side][1] - 30.0f,
                      D_808022C8_chfactoryempspell[side][2] - 50.0f);
        func_800BBCB8(D_808022C8_chfactoryempspell[side], offset, 1.0f, 2,
                      D_8080227C_chfactoryempspell);
    }

    roll = rand_f();
    if (roll < chance_a) {
        func_800BBCB8(D_808022E0_chfactoryempspell[side], 0, 1.0f, 1,
                      D_80802240_chfactoryempspell);
    }
    if (roll < chance_b) {
        ml_vec3f_assign_value(offset, D_808022E0_chfactoryempspell[side][0] + 100.0f,
                      D_808022E0_chfactoryempspell[side][1] - 30.0f,
                      D_808022E0_chfactoryempspell[side][2] - 50.0f);
        func_800BBCB8(D_808022E0_chfactoryempspell[side], offset, 1.0f, 2,
                      D_8080227C_chfactoryempspell);
    }

    roll = rand_f();
    if (roll < chance_a) {
        func_800BBCB8(D_808022F8_chfactoryempspell[side], 0, 1.0f, 1,
                      D_80802240_chfactoryempspell);
    }
    if (roll < chance_b) {
        ml_vec3f_assign_value(offset, D_808022F8_chfactoryempspell[side][0] + 100.0f,
                      D_808022F8_chfactoryempspell[side][1] - 30.0f,
                      D_808022F8_chfactoryempspell[side][2] + 50.0f);
        func_800BBCB8(D_808022F8_chfactoryempspell[side], offset, 1.0f, 2,
                      D_8080227C_chfactoryempspell);
    }

    roll = rand_f();
    if (roll < chance_a) {
        func_800BBCB8(D_80802310_chfactoryempspell[side], 0, 1.0f, 1,
                      D_80802240_chfactoryempspell);
    }
    if (roll < chance_b) {
        ml_vec3f_assign_value(offset, D_80802310_chfactoryempspell[side][0] + 100.0f,
                      D_80802310_chfactoryempspell[side][1] - 30.0f,
                      D_80802310_chfactoryempspell[side][2] + 50.0f);
        func_800BBCB8(D_80802310_chfactoryempspell[side], offset, 1.0f, 2,
                      D_8080227C_chfactoryempspell);
    }
}

void func_808016AC_chfactoryempspell(Actor *actor)
{
    FactoryEmpspellMem *mem;
    s32 i;
    f32 pos[3];
    mem = actor_getAdditionalMem(actor, 1);
    for (i = 0; i < 3; i++) {
        mem->bolts[i].countdown = mem->bolts[i].period = rand_iBounded(0, 9);
        mem->bolts[i].unk8 = _subaddieaudioloop_entrypoint_3(mem->bolts[i].unk8);
        mem->bolts[i].pos[0] = pos[0] = rand_fBounded(-2400.0f, 3600.0f);
        mem->bolts[i].pos[1] = pos[1] = rand_fBounded(200.0f, 1400.0f);
        mem->bolts[i].flipped = rand_iBounded(0, 2);
        mem->bolts[i].light = light_createNew();
        func_800C8E54(mem->bolts[i].light, 400.0f, 500.0f);
        func_800C8FB0(mem->bolts[i].light, 200, 200, 255);
        func_800C8F64(mem->bolts[i].light, 1);
        pos[2] = 4000.0f;
        light_setPosition(mem->bolts[i].light, pos);
    }
}

void func_80801844_chfactoryempspell(Actor *actor)
{
    FactoryEmpspellMem *mem;
    s32 i;
    s32 period;

    mem = actor_getAdditionalMem(actor, 1);
    for (i = 0; i < 3; i++) {
        if (mem->bolts[i].countdown-- == 0) {
            period = rand_iBounded(0, 9);
            mem->bolts[i].countdown = mem->bolts[i].period = period;
            mem->bolts[i].unk8 = _subaddieaudioloop_entrypoint_3(mem->bolts[i].unk8);
            mem->bolts[i].pos[0] = D_80802384_chfactoryempspell[0] =
                D_80802390_chfactoryempspell[0] = D_8080239C_chfactoryempspell[0] =
                    D_808023A8_chfactoryempspell[0] = rand_fBounded(-2400.0f, 3600.0f);
            mem->bolts[i].pos[1] = D_80802384_chfactoryempspell[1] =
                D_80802390_chfactoryempspell[1] = D_8080239C_chfactoryempspell[1] =
                    D_808023A8_chfactoryempspell[1] = rand_fBounded(200.0f, 1400.0f);
            mem->bolts[i].flipped = rand_iBounded(0, 2);
            func_800BBCB8(D_80802384_chfactoryempspell, D_80802390_chfactoryempspell, 1.0f, 2,
                          D_80802328_chfactoryempspell);
            func_800BBCB8(D_8080239C_chfactoryempspell, D_808023A8_chfactoryempspell, 1.0f, 2,
                          D_80802328_chfactoryempspell);
            D_80802384_chfactoryempspell[2] = 4000.0f;
            light_setPosition(mem->bolts[i].light, D_80802384_chfactoryempspell);
        } else {
            ml_vec3f_assign_value(D_808023B4_chfactoryempspell, mem->bolts[i].pos[0],
                                  mem->bolts[i].pos[1], 4000.0f);
            light_setPosition(mem->bolts[i].light, D_808023B4_chfactoryempspell);
            mem->bolts[i].unk8 = _subaddieaudioloop_entrypoint_7(
                mem->bolts[i].unk8, D_808023B4_chfactoryempspell, 1, D_80802374_chfactoryempspell,
                actor->unk70_0);
        }
    }
}

void func_80801AB4_chfactoryempspell(Actor *actor)
{
    FactoryEmpspellMem *mem;
    s32 i;

    mem = actor_getAdditionalMem(actor, 1);
    for (i = 0; i < 3; i++) {
        if (mem->bolts[i].light != 0) {
            func_800C8B84(mem->bolts[i].light);
        }
        mem->bolts[i].unk8 = _subaddieaudioloop_entrypoint_3(mem->bolts[i].unk8);
        mem->bolts[i].countdown = 0;
    }
}

void func_80801B2C_chfactoryempspell(Actor *actor)
{
    FactoryEmpspellMem *data;
    s32 i;
    f32 player_pos[3];

    data = actor_getAdditionalMem(actor, 1);
    for (i = 0; i < 4; i++) {
        character_getCoords(character_getActiveIndex(), player_pos);
        data->lights[i] = light_createNew();
        func_800C8E54(data->lights[i], 300.0f, 400.0f);
        func_800C8FB0(data->lights[i], 0x50, 0xFF, 0xFF);
        func_800C8F64(data->lights[i], 1);
        light_setPosition(data->lights[i], player_pos);
    }
}

void func_80801C00_chfactoryempspell(Actor *actor, f32 t)
{
    FactoryEmpspellMem *mem;
    f32 pos[3];
    s32 j;
    f32 player_pos[3];
    f32 target[3];
    s32 color[3];
    s32 i;
    f32 radii[2];
    mem = actor_getAdditionalMem(actor, 1);
    switch (actor->unk70_10) {
        case 3:
            character_getCoords(character_getActiveIndex(), pos);
            pos[1] += 200.0f;
            for (i = 0; i != 4; i++)
                light_setPosition(mem->lights[i], pos);
            break;
        case 4:
            character_getCoords(character_getActiveIndex(), player_pos);
            ml_vec3f_interpolate(target, player_pos, D_808023C0_chfactoryempspell, t);
            light_setPosition(mem->lights[0], target);
            ml_vec3f_interpolate(target, player_pos, D_808023CC_chfactoryempspell, t);
            light_setPosition(mem->lights[1], target);
            ml_vec3f_interpolate(target, player_pos, D_808023D8_chfactoryempspell, t);
            light_setPosition(mem->lights[2], target);
            ml_vec3f_interpolate(target, player_pos, D_808023E4_chfactoryempspell, t);
            light_setPosition(mem->lights[3], target);
            break;
        case 5:
            light_setPosition(mem->lights[0], D_808023C0_chfactoryempspell);
            light_setPosition(mem->lights[1], D_808023CC_chfactoryempspell);
            light_setPosition(mem->lights[2], D_808023D8_chfactoryempspell);
            light_setPosition(mem->lights[3], D_808023E4_chfactoryempspell);
            break;
        case 10:
            func_800F3214(color, D_808023F0_chfactoryempspell, D_808023FC_chfactoryempspell,
                          t);
            radii[0] = ml_mapNormal_f(t, 300.0f, 0.0f);
            radii[1] = ml_mapNormal_f(t, 400.0f, 0.0f);
            for (j = 0; j != 4; j++) {
                func_800C8D4C(mem->lights[j], radii);
                light_setColors(mem->lights[j], color);
            }
        case 11:
            break;
    }
}

void func_80801E48_chfactoryempspell(Actor *actor)
{
    FactoryEmpspellMem *mem = actor_getAdditionalMem(actor, 1);
    s32 i;
    for (i = 0; i < 4; i++) {
        func_800C8B84(mem->lights[i]);
    }
}

void func_80801E9C_chfactoryempspell(Actor *actor, f32 level)
{
    FACTORYEMPSPELL_DATA(actor)->unk10 = _subaddieaudioloop_entrypoint_7(
        FACTORYEMPSPELL_DATA(actor)->unk10, actor->position, 1, D_80802408_chfactoryempspell,
        actor->unk70_0);
    sfxsource_setPitch(FACTORYEMPSPELL_DATA(actor)->unk10,
                  ml_mapNormal_f(level, 1.0f, 0.8f) + rand_f() * 0.1f);
}

void func_80801F30_chfactoryempspell(Actor *actor)
{
    s32 unk_0[3];
    s32 pad0;
    MumboFx *fx;

    unk_0[0] = 0;
    unk_0[1] = 0;
    unk_0[2] = 0;
    _sumumbofx_entrypoint_0(actor, 0, 0x28, _chmumbopad_entrypoint_0(0xB));
    fx = actor_getAdditionalMem(actor, 0);
    _sumumbofx_entrypoint_2(fx);
    _sumumbofx_entrypoint_24(fx, 0.5f);
    _sumumbofx_entrypoint_25(fx, 0x8C, unk_0);
    func_80801B2C_chfactoryempspell(actor);
    func_808016AC_chfactoryempspell(actor);
    _sumumbofx_entrypoint_28(fx, actor->position, 4000.0f, 5000.0f);
}

void func_80801FE0_chfactoryempspell(Actor *actor)
{
    _subaddieaudioloop_entrypoint_2(actor);
    FACTORYEMPSPELL_DATA(actor)->unk10 =
        _subaddieaudioloop_entrypoint_3(FACTORYEMPSPELL_DATA(actor)->unk10);
    func_80801AB4_chfactoryempspell(actor);
    if (actor->unk82[0] != 0) {
        _sumumbofx_entrypoint_1(actor, 0);
    }
}

ActorData* chfactoryempspell_entrypoint_1(void)
{
    return &D_80802414_chfactoryempspell;
}
