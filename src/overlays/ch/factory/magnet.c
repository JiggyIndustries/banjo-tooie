#include "common.h"
#include "ca/pod.h"
#include "ch/glowbo.h"
#include "ch/mrtannoy.h"
#include "ch/mumbo/pad.h"
#include "core1/init.h"
#include "core1/trig.h"
#include "core1/bamotor.h"
#include "ba/activeplayer.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/gc/dialog.h"
#include "core2/sfx/source.h"
#include "core2/vtx/gclights.h"
#include "core2/hudtimer.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/model/modelRender.h"
#include "core2/sprite/render.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorlayer.h"
#include "core2/rand.h"
#include "gc/cubesearch.h"
#include "gs/propctrl.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefind.h"
#include "su/mumbofx.h"

void _chfactorymagnet_entrypoint_0(s32, Unk80132ED0 *);
extern void _sumumbofx_entrypoint_28(MumboFx *, f32 *, f32, f32);
extern void func_800BAA9C(Emitter *, f32);
// Actor 1013.
typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 padD[3];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
} FactoryMagnetData;

// Actor 1327.
typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} FactoryMagnetSparkData;

#define FACTORYMAGNET_SPARK_DATA(a) ((FactoryMagnetSparkData *) (a)->actorData)

// Actor 1295.
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 pad11[3];
    /* 0x14 */ u8 unk14;
} FactoryMagnetData2;

#define FACTORYMAGNET2_DATA(a) ((FactoryMagnetData2 *) (a)->actorData)

#define FACTORYMAGNET_DATA(a) ((FactoryMagnetData *) (a)->actorData)
// size: 0x1C
typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 unk19;
    /* 0x1A */ u8 pad1A[2];
} MagnetParticle;
// Additional memory 1 of actor 1013 (0 is a MumboFx).
typedef struct {
    /* 0x000 */ MagnetParticle particles[30];
    /* 0x348 */ s32 lights[2];
} FactoryMagnetMem;
MumboFx *func_80800E40_chfactorymagnet(Actor *actor);
void func_80801A9C_chfactorymagnet(Actor *actor, f32 *anchor_a, f32 *anchor_b);
void func_80801AE8_chfactorymagnet(Actor *actor);
void func_80800898_chfactorymagnet(Actor *actor, s32 state);
void func_80801460_chfactorymagnet(Actor *actor, MumboFx *spell_fx);
void func_80801508_chfactorymagnet(Actor *actor, s32 index);
void func_808016A4_chfactorymagnet(Actor *actor, GraphicsBuffers *gfx);
void func_80801B74_chfactorymagnet(Actor *actor);
void func_80801368_chfactorymagnet(Actor *actor);
s32 func_808012E4_chfactorymagnet(Actor *param_0, f32 param_1);
void func_80800FE8_chfactorymagnet(Actor *actor);
void func_8080083C_chfactorymagnet(Actor *actor);
void func_80801CD8_chfactorymagnet(Actor *actor);
void func_808019F4_chfactorymagnet(Actor *actor, f32 *anchor_a, f32 *anchor_b);

void func_80800224_chfactorymagnet(Actor *actor);
void func_80800EF0_chfactorymagnet(Actor *actor, GraphicsBuffers *gfx);
void func_80801E84_chfactorymagnet(Actor *actor);
void func_80800000_chfactorymagnet(Actor *actor);
s32 func_80800B20_chfactorymagnet(Actor *actor, s32 msg, s32 msg_data);
void func_80801EBC_chfactorymagnet(Actor *actor);
void func_80801FB8_chfactorymagnet(Actor *actor);
s32 func_808022D8_chfactorymagnet(Actor *actor, s32 msg, s32 msg_data);
void func_80802390_chfactorymagnet(Actor *actor);
void func_8080281C_chfactorymagnet(Actor *actor);
s32 func_808025B4_chfactorymagnet(Actor *this, s32 msg, s32 arg2);

Vec3f D_80802910_chfactorymagnet = {-2.5e+02f, 0.0f, -1.1e+03f};
Vec3f D_8080291C_chfactorymagnet = {0.0f, 0.0f, 0.0f};
static s16 D_8080291C_chfactorymagnet_rest[6] = {19, SFX_528_UNKNOWN, 10, 192, 0, 0};
s16 D_80802934_chfactorymagnet[6] = {19, SFX_4A0_METAL_BREAK, 10, 153, 0, 0};
s16 D_80802940_chfactorymagnet[6] = {19, SFX_4BF_COGS_ROTATING, 10, 307, 0, 0};
s16 D_8080294C_chfactorymagnet[4] = {19, SFX_4C7_HEAVYDOOR_SLAM, 0, 0};
s16 D_80802954_chfactorymagnet[28] = {
    29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 43, 512, 768, 34, 512, 640, 1536, 2048, 21, 0, 51, 25, 0, 7, 44, -20, 20, 20, 20, 40,
    20, 32, 24672, 24704, 0, 0
};
f32 D_8080298C_chfactorymagnet[3] = {-250.0f, 150.0f, -1700.0f};
f32 D_80802998_chfactorymagnet[3] = {-250.0f, 150.0f, -1100.0f};

void func_80800000_chfactorymagnet(Actor *actor)
{
    Prop *coil_props[3];
    s32 j;
    Prop *target_prop;
    f32 target_pos[3];
    f32 pos_a[3];
    f32 pos_b[3];
    f32 pos_c[3];
    f32 dists[3];
    f32 tmp;
    s32 i;
    if (_gccubesearch_entrypoint_9(PROP_299_POINT_D_UNKNOWN, coil_props, 3) != 3) {
        actorMarker_mark_delete(actor->unk0);
        return;
    }
    if (!_gccubesearch_entrypoint_9(PROP_3FC_GI_ELECTROMAGNET_CHAMBER_BIG_SWITCH, &target_prop, 1)) {
        actorMarker_mark_delete(actor->unk0);
        return;
    }
    _gspropctrl_entrypoint_11(coil_props[0], pos_a);
    _gspropctrl_entrypoint_11(coil_props[1], pos_b);
    _gspropctrl_entrypoint_11(coil_props[2], pos_c);
    _gspropctrl_entrypoint_11(target_prop, target_pos);
    dists[0] = ml_vec3f_horizontal_distance_squared_zero_likely(target_pos, pos_a);
    dists[1] = ml_vec3f_horizontal_distance_squared_zero_likely(target_pos, pos_b);
    dists[2] = ml_vec3f_horizontal_distance_squared_zero_likely(target_pos, pos_c);
    for (i = 0; i < 2; i++) {
        for (j = i; j < 3; j++) {
            if (dists[j] < dists[i]) {
                tmp = dists[j];
                dists[j] = dists[i];
                dists[i] = tmp;
            }
        }
    }
    FACTORYMAGNET_DATA(actor)->unk10 = dists[0];
    FACTORYMAGNET_DATA(actor)->unk14 = dists[1];
    FACTORYMAGNET_DATA(actor)->unk18 = dists[2];
    for (i = 0; i < 30; i++) {
        func_80801508_chfactorymagnet(actor, i);
    }
}

// Electromagnet state machine.
void func_80800224_chfactorymagnet(Actor *actor)
{
    f32 player_pos[3];
    f32 pull[3];
    MumboFx *spell_fx_8;
    MumboFx *spell_fx_9;
    MumboFx *spell_fx_11;
    MumboFx *spell_fx_12;
    MumboFx *spell_fx_13;

    switch (actor->unk70_10) {
        case 1:
            if (func_808012E4_chfactorymagnet(
                    actor, FACTORYMAGNET_DATA(actor)->unk14)) {
                func_80800898_chfactorymagnet(actor, 2);
            }
            break;
        case 2:
            if (timer_reachedValueInc(&actor->unk58, 1.0f)) {
                func_80800898_chfactorymagnet(actor, flag_getValue(FLAG_19E_GI_ELECTROMAGNET_PULL_CUTSCENE) ? 3 : 4);
            }
            break;
        case 3:
            func_8080083C_chfactorymagnet(actor);
            if (func_808012E4_chfactorymagnet(
                    actor, FACTORYMAGNET_DATA(actor)->unk10)) {
                func_80800898_chfactorymagnet(actor, 4);
            } else if (!func_808012E4_chfactorymagnet(
                           actor, FACTORYMAGNET_DATA(actor)->unk14)) {
                func_80800898_chfactorymagnet(actor, 5);
            }
            break;
        case 4:
            if (func_808012E4_chfactorymagnet(
                    actor, FACTORYMAGNET_DATA(actor)->unk18)) {
                character_getCoords(character_getActiveIndex(), player_pos);
                ml_getdiff_vec3f(pull, player_pos, actor->position);
                timer_reachedZero_dupe(&FACTORYMAGNET_DATA(actor)->unk0);
                ml_vec3f_apply_scale(pull,
                              ml_map_f(FACTORYMAGNET_DATA(actor)->unk0,
                                            20.0f, 0.0f, 1.0f, 0.5f));
                ml_vec3f_add(pull, actor->position);
                func_800F8418(character_getActiveIndex(), pull);
            } else {
                func_80800898_chfactorymagnet(actor, 5);
            }
            func_8080083C_chfactorymagnet(actor);
            break;
        case 5:
            if (func_808012E4_chfactorymagnet(
                    actor, FACTORYMAGNET_DATA(actor)->unk14)) {
                func_80800898_chfactorymagnet(actor, 2);
            } else if (--actor->unk6C_0 == 0) {
                func_80800898_chfactorymagnet(actor, 6);
            }
            break;
        case 6:
            if (func_808012E4_chfactorymagnet(
                    actor, FACTORYMAGNET_DATA(actor)->unk14)) {
                func_80800898_chfactorymagnet(actor, 2);
            } else if (timer_reachedZero_dupe(&actor->unk58)) {
                func_80800898_chfactorymagnet(actor, 1);
            }
            break;
        case 7:
            if (flag_getValue(FLAG3_9DE_MUMBO_SPELL_CAST)) {
                func_80800898_chfactorymagnet(actor, 8);
            }
            break;
        case 8:
            spell_fx_8 = actor_getAdditionalMem(actor, 0);
            func_80801460_chfactorymagnet(actor, spell_fx_8);
            _sumumbofx_entrypoint_14(spell_fx_8);
            if (_sumumbofx_entrypoint_27(spell_fx_8)) {
                func_80800898_chfactorymagnet(actor, 9);
            }
            break;
        case 9:
            spell_fx_9 = actor_getAdditionalMem(actor, 0);
            func_80801460_chfactorymagnet(actor, spell_fx_9);
            _sumumbofx_entrypoint_14(spell_fx_9);
            _sumumbofx_entrypoint_5(spell_fx_9, 3.0f);
            if (_sumumbofx_entrypoint_27(spell_fx_9)) {
                func_80800898_chfactorymagnet(actor, 11);
            }
            break;
        case 11:
            spell_fx_11 = actor_getAdditionalMem(actor, 0);
            func_80801460_chfactorymagnet(actor, spell_fx_11);
            _sumumbofx_entrypoint_14(spell_fx_11);
            timer_reachedValueInc(&actor->unk58, 1.0f);
            if (_sumumbofx_entrypoint_27(spell_fx_11)) {
                flag_setValueTrue(FLAG3_9DF_MUMBO_SPELL_DONE);
                _chmrtannoy_entrypoint_0();
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1337_DIALOG_MR_TANNOY_MAGNET_MALFUNCTION, 4, actor->position, ZOOMBOX_SPRITE_A3_MR_TANNOY);
                func_80800898_chfactorymagnet(actor, 12);
            }
            break;
        case 12:
            spell_fx_12 = actor_getAdditionalMem(actor, 0);
            func_80801460_chfactorymagnet(actor, spell_fx_12);
            _sumumbofx_entrypoint_14(spell_fx_12);
            func_80801368_chfactorymagnet(actor);
            if (flag_getValue(FLAG_1B8_GI_ELECTROMAGNET_CHAMBER_BIG_SWITCH_PRESSED) || !flag_getValue(FLAG3_A06_MUMBO_MAGIC_EMP_ELECTROMAGNET_ACTIVE) ||
                (func_800CEAA8(0) && (f32) func_800CEA84(0) < 5.0f)) {
                func_80800898_chfactorymagnet(actor, 13);
            }
            break;
        case 13:
            spell_fx_13 = actor_getAdditionalMem(actor, 0);
            func_80801460_chfactorymagnet(actor, spell_fx_13);
            _sumumbofx_entrypoint_14(spell_fx_13);
            func_80801368_chfactorymagnet(actor);
            if (_sumumbofx_entrypoint_27(spell_fx_13)) {
                func_80800898_chfactorymagnet(actor, 14);
            }
            break;
        case 14:
            if (func_808012E4_chfactorymagnet(
                    actor, FACTORYMAGNET_DATA(actor)->unk14) &&
                !flag_getValue(FLAG_1B8_GI_ELECTROMAGNET_CHAMBER_BIG_SWITCH_PRESSED)) {
                flag_setValueFalse(FLAG3_A06_MUMBO_MAGIC_EMP_ELECTROMAGNET_ACTIVE);
                flag_setValueFalse(FLAG3_9DE_MUMBO_SPELL_CAST);
                func_80800898_chfactorymagnet(actor, 2);
            } else {
                actor->unk58 -= time_getDelta() * 0.5f;
                if (actor->unk58 <= 0.0f) {
                    func_80800898_chfactorymagnet(actor, 15);
                }
            }
            break;
        case 15:
            if (timer_reachedZero_dupe(&FACTORYMAGNET_DATA(actor)->unk4)) {
                func_80800898_chfactorymagnet(actor, 16);
            }
            break;
        case 16:
            if (func_800CEAA8(0)) {
                func_800CE88C(0, 0);
            }
            if (flag_getValue(FLAG_1B8_GI_ELECTROMAGNET_CHAMBER_BIG_SWITCH_PRESSED)) {
                if (timer_reachedValueInc(&actor->unk58, 1.0f)) {
                    func_80800898_chfactorymagnet(actor, 17);
                }
            } else if (timer_reachedValueInc(&actor->unk58, 0.4f)) {
                func_80800898_chfactorymagnet(actor, 6);
            }
            flag_setValueFalse(FLAG3_A06_MUMBO_MAGIC_EMP_ELECTROMAGNET_ACTIVE);
            flag_setValueFalse(FLAG3_9DE_MUMBO_SPELL_CAST);
            break;
        case 17:
            func_80103110(actor, 0);
            if (timer_reachedZero_dupe(&FACTORYMAGNET_DATA(actor)->unk0)) {
                FACTORYMAGNET_DATA(actor)->unk0 = rand_fBounded(2.0f, 20.0f);
                actor_queueSpawnCall(actor, 1);
            }
    }
    if (actor->unk58 != FACTORYMAGNET_DATA(actor)->unk1C &&
        actor->unk3C != NULL) {
        func_80800FE8_chfactorymagnet(actor);
    }
    func_80801B74_chfactorymagnet(actor);
    FACTORYMAGNET_DATA(actor)->unk1C = actor->unk58;
}

void func_8080083C_chfactorymagnet(Actor *actor)
{
    f32 target_pos[3];
    ml_vec3f_copy(target_pos, _subaddiefind_entrypoint_2(PROP_3FC_GI_ELECTROMAGNET_CHAMBER_BIG_SWITCH, 0)->position);
    func_800F4EC8(character_getActiveIndex(), target_pos, 500.0f, 0.0f, 200.0f);
}

void func_80800898_chfactorymagnet(Actor *actor, s32 state)
{
    MumboFx *spell_fx;
    switch (state) {
        case 1:
            actor->unk58 = 0.0f;
            func_8010A624(actor);
            break;
        case 2:
            func_8010A63C(actor);
            break;
        case 4:
            event_sendToActorsOfType(PROP_50F_GI_ELECTROMAGNET_PULL_EFFECT, EVENT_0A_TRIGGER, 0);
            actor->unk58 = 1.0f;
            FACTORYMAGNET_DATA(actor)->unk0 = 20.0f;
            if (!flag_getValue(FLAG_19E_GI_ELECTROMAGNET_PULL_CUTSCENE)) {
                _capod_entrypoint_13(actor->unk0, 0, 0, 0x850);
            }
            break;
        case 5:
            event_sendToActorsOfType(PROP_50F_GI_ELECTROMAGNET_PULL_EFFECT, EVENT_4F_FINISHED, 0);
            actor->unk6C_0 = 0x3C;
            if (actor->unk70_10 == 4) {
                func_80801CD8_chfactorymagnet(actor);
            }
            break;
        case 6:
            if (!flag_getValue(FLAG_19E_GI_ELECTROMAGNET_PULL_CUTSCENE)) {
                flag_setValueTrue(FLAG_19E_GI_ELECTROMAGNET_PULL_CUTSCENE);
            }
            break;
        case 8:
            spell_fx = func_80800E40_chfactorymagnet(actor);
            _capod_entrypoint_13(actor->unk0, 0, 2, 0x10);
            flag_setValueTrue(FLAG3_A06_MUMBO_MAGIC_EMP_ELECTROMAGNET_ACTIVE);
            event_sendToActorsOfType(PROP_2B0_MUMBO_PAD, EVENT_BB_MUMBO_MAGIC_DONE, 10);
            _sumumbofx_entrypoint_15(spell_fx, 3.0f);
            flag_setValueTrue(FLAG_57E_MUMBO_MAGIC_EMP_ELECTROMAGNET);
            func_8010A63C(actor);
            break;
        case 9:
            _sumumbofx_entrypoint_18(actor_getAdditionalMem(actor, 0), 3.0f);
            _chglowbo_entrypoint_6();
            break;
        case 11:
            _sumumbofx_entrypoint_17(actor_getAdditionalMem(actor, 0), 2.0f);
            func_8010A63C(actor);
            break;
        case 12:
            _sumumbofx_entrypoint_17(actor_getAdditionalMem(actor, 0), 2.0f);
            break;
        case 13:
            _sumumbofx_entrypoint_16(actor_getAdditionalMem(actor, 0), 4.0f);
            break;
        case 14:
            actor_getAdditionalMem(actor, 0);
            _sumumbofx_entrypoint_1(actor, 0);
            func_8010A800(actor, 0);
            break;
        case 15:
            FACTORYMAGNET_DATA(actor)->unk4 = 1.5f;
            break;
        case 17:
            func_8010A63C(actor);
            actor->unk58 = 1.0f;
            FACTORYMAGNET_DATA(actor)->unk1C = 1.0f;
            FACTORYMAGNET_DATA(actor)->unk0 = rand_fBounded(2.0f, 20.0f);
    }
    func_80101FDC(actor, state);
}

s32 func_80800B20_chfactorymagnet(Actor *actor, s32 msg, s32 msg_data)
{
    Actor *spawned;
    f32 spark_pos[3];
    f32 field_pos[3];
    f32 yaw;
    Actor *plate;
    MumboFx *spell_fx;

    switch (msg) {
        case EVENT_4B_MUMBO_MAGIC:
            func_80800898_chfactorymagnet(actor, 7);
            return 1;
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            if (((s16 *) &msg_data)[0] == ASSET_1337_DIALOG_MR_TANNOY_MAGNET_MALFUNCTION) {
                return 0x5A;
            }
            return 0;
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (msg_data == 2) {
                func_800CE8D8(0, 90.0f, 90);
                func_800CE928(0, _chfactorymagnet_entrypoint_0, actor->unk0);
                func_800CE88C(0, 1);
            }
            return 3;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            switch (msg_data) {
                case 0:
                    spawned = func_80108528(PROP_3F6_HIGH_VOLTAGE_SIGN, D_80802910_chfactorymagnet.f, 0, &actor);
                    spawned->unk3C = actor->unk0;
                    actor->unk3C = spawned->unk0;
                    func_80801A9C_chfactorymagnet(actor, NULL, spark_pos);
                    func_80108528(PROP_50F_GI_ELECTROMAGNET_PULL_EFFECT, spark_pos, 0, &actor)->scale = actor->scale;
                    break;
                case 1:
                    yaw = rand_fBounded(0.0f, 360.0f);
                    func_80801A9C_chfactorymagnet(actor, NULL, field_pos);
                    ml_translateAngleDist_3D(field_pos, rand_fBounded(0.0f, 360.0f), yaw,
                                  func_80103EAC(actor));
                    spawned = func_80108528(PROP_52F_ELECTROMAGNET_SPARK, field_pos, 0, &actor);
                    spawned->scale = actor->scale;
                    spawned->rotation[1] = rand_fBounded(160.0f, 200.0f) + yaw;
                    spawned->rotation[0] = rand_fBounded(-20.0f, 20.0f);
                    spawned->unk58 = FACTORYMAGNET_SPARK_DATA(spawned)->unk1C = rand_fBounded(0.5f, 1.25f);
            }
            return 1;
        case EVENT_95_ACTOR_SPAWNED:
            plate = _subaddiefind_entrypoint_2(PROP_3F6_HIGH_VOLTAGE_SIGN, 0);
            FACTORYMAGNET_DATA(actor)->unkC = 0;
            actor->unk54b = 0;
            func_80801AE8_chfactorymagnet(actor);
            if (plate == NULL) {
                actor_queueSpawnCall(actor, 0);
                actor->unk3C = NULL;
            } else {
                actor->unk3C = plate->unk0;
            }
            if (flag_getValue(FLAG3_A06_MUMBO_MAGIC_EMP_ELECTROMAGNET_ACTIVE)) {
                spell_fx = func_80800E40_chfactorymagnet(actor);
                _sumumbofx_entrypoint_4(spell_fx);
                _sumumbofx_entrypoint_3(spell_fx, 10.0f);
                func_80800898_chfactorymagnet(actor, 12);
                if (flag_getValue(FLAG_1B8_GI_ELECTROMAGNET_CHAMBER_BIG_SWITCH_PRESSED)) {
                    flag_setValueFalse(FLAG3_A06_MUMBO_MAGIC_EMP_ELECTROMAGNET_ACTIVE);
                }
            } else if (flag_getValue(FLAG_1B8_GI_ELECTROMAGNET_CHAMBER_BIG_SWITCH_PRESSED)) {
                func_80800898_chfactorymagnet(actor, 17);
            } else {
                func_80800898_chfactorymagnet(actor, 1);
            }
            return 1;
        default:
            return 0;
    }
}

MumboFx *func_80800E40_chfactorymagnet(Actor *actor)
{
    MumboFx *spell_fx;
    s32 offset[3];

    offset[0] = 0;
    offset[1] = 0;
    offset[2] = 0;
    _sumumbofx_entrypoint_0(actor, 0, 0x28, _chmumbopad_entrypoint_0(0xA));
    spell_fx = actor_getAdditionalMem(actor, 0);
    _sumumbofx_entrypoint_2(spell_fx);
    _sumumbofx_entrypoint_25(spell_fx, 0x8C, offset);
    _sumumbofx_entrypoint_24(spell_fx, 0.65f);
    func_8010A800(actor, 2);
    _sumumbofx_entrypoint_28(spell_fx, actor->position, 2000.0f, 4000.0f);
    return spell_fx;
}

void func_80800EF0_chfactorymagnet(Actor *actor, GraphicsBuffers *gfx)
{
    f32 anchor_a[3];
    f32 anchor_b[3];
    f32 charge;
    Vec3f origin;
    MumboFx *spell_fx;

    charge = func_800F12D4(actor->unk58, 0.25f, 1.0f, 0.0f, 1.0f);
    origin = D_8080291C_chfactorymagnet;
    spell_fx = actor_getAdditionalMem(actor, 0);
    func_80801A9C_chfactorymagnet(actor, anchor_a, anchor_b);
    ml_vec3f_interpolate(actor->position, anchor_a, anchor_b, charge);
    if (spell_fx != NULL) {
        _sumumbofx_entrypoint_9(spell_fx, gfx);
    }
    if (actor->unk70_10 == 4) {
        func_808016A4_chfactorymagnet(actor, gfx);
    }
    actor_draw(actor, gfx);
    if (spell_fx != NULL) {
        _sumumbofx_entrypoint_8(spell_fx, gfx);
    }
}

void func_80800FE8_chfactorymagnet(Actor *actor)
{
    Emitter *effect;
    Actor *plate;
    Vec3f left_top;
    Vec3f right_top;
    Vec3f left;
    Vec3f right;
    f32 half_width;

    FACTORYMAGNET_DATA(actor)->unkC = _subaddieaudioloop_entrypoint_7(
        FACTORYMAGNET_DATA(actor)->unkC, actor->position,
        actor->unk58 > 0.25f && actor->unk58 < 1.0f, D_80802940_chfactorymagnet,
        actor->unk70_0);
    actor->unk54b = _subaddieaudioloop_entrypoint_7(
        actor->unk54b, actor->position, actor->unk58 > 0.0f && actor->unk58 < 0.75f,
        D_80802940_chfactorymagnet, actor->unk70_0);
    if ((actor->unk58 <= 0.0f && FACTORYMAGNET_DATA(actor)->unk1C > 0.0f) ||
        (actor->unk58 >= 0.75f && FACTORYMAGNET_DATA(actor)->unk1C < 0.75f)) {
        effect = func_800B53A4(4);
        plate = actorList_getFromMarker(actor->unk3C);
        half_width = func_80103EF4(plate);
        ml_vec3f_copy(left.f, plate->position);
        ml_vec3f_copy(right.f, left.f);
        left.pos.x -= half_width;
        right.pos.x += half_width;
        ml_vec3f_copy(left_top.f, left.f);
        ml_vec3f_copy(right_top.f, right.f);
        left_top.pos.y += half_width * ml_cos_deg(plate->rotation[0]);
        right_top.pos.y += half_width * ml_cos_deg(plate->rotation[0]);
        left_top.pos.z += half_width * ml_sin_deg(plate->rotation[0]);
        right_top.pos.z += half_width * ml_sin_deg(plate->rotation[0]);
        func_800BABB8(effect, plate->position, NULL, plate->scale, D_80802954_chfactorymagnet);
        func_800BA1D0(effect, left.f, left_top.f, 1);
        func_800BA1D0(effect, left_top.f, right_top.f, 2);
        func_800BA1D0(effect, right_top.f, right.f, 1);
        _subaddieaudioquick_entrypoint_2(actor, plate->position, D_80802934_chfactorymagnet);
    }
    if (actor->unk58 >= 1.0f && FACTORYMAGNET_DATA(actor)->unk1C < 1.0f) {
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_8080294C_chfactorymagnet);
    }
}

s32 func_808012E4_chfactorymagnet(Actor *actor, f32 max_dist)
{
    f32 player_pos[3];
    Actor *target;

    if (activePlayer_includedInTransformMask(0x40)) {
        target = _subaddiefind_entrypoint_2(PROP_3FC_GI_ELECTROMAGNET_CHAMBER_BIG_SWITCH, 0);
        character_getCoords(character_getActiveIndex(), player_pos);
        return ml_vec3f_horizontal_distance_squared_zero_likely(player_pos, target->position) < max_dist;
    }
    return 0;
}

void func_80801368_chfactorymagnet(Actor *actor)
{
    s32 reached;
    if (FACTORYMAGNET_DATA(actor)->unk4 < actor->unk58) {
        reached = timer_reachedValueDec(&actor->unk58, FACTORYMAGNET_DATA(actor)->unk4);
    } else {
        reached = timer_reachedValueInc(&actor->unk58, FACTORYMAGNET_DATA(actor)->unk4);
    }
    if (reached) {
        FACTORYMAGNET_DATA(actor)->unk4 = rand_fBounded(0.0f, 1.0f);
    }
}

// Timer-expiry callback of the Mumbo EMP spell.
void chfactorymagnet_entrypoint_0(s32 param_0, Unk80132ED0 *param_1)
{
    flag_setValueFalse(FLAG3_A06_MUMBO_MAGIC_EMP_ELECTROMAGNET_ACTIVE);
    if (map_getCurrent() != MAP_107_GI_FLOOR_2_ELECTROMAGNET_CHAMBER) {
        flag_setValueFalse(FLAG3_9DE_MUMBO_SPELL_CAST);
    }
    if (!flag_getValue(FLAG_1B8_GI_ELECTROMAGNET_CHAMBER_BIG_SWITCH_PRESSED)) {
        _chmrtannoy_entrypoint_0();
        gcdialog_showDialog(ASSET_1338_DIALOG_MR_TANNOY_ELECTROMAGNET_REACTIVATED, 4, 0, 0, 0, 0, ZOOMBOX_SPRITE_A3_MR_TANNOY);
    }
}

void func_80801460_chfactorymagnet(Actor *actor, MumboFx *spell_fx)
{
    f32 emit_pos[3];
    f32 anchor_a[3];
    f32 anchor_b[3];
    f32 charge;
    charge = func_800F12D4(actor->unk58, 0.25f, 1.0f, 0.0f, 1.0f);
    func_80801A9C_chfactorymagnet(actor, anchor_a, anchor_b);
    ml_vec3f_interpolate(emit_pos, anchor_a, anchor_b, charge);
    _sumumbofx_entrypoint_7(spell_fx, func_80103EAC(actor) * 0.6f, 0, 40, emit_pos, 0, 0);
}

void func_80801508_chfactorymagnet(Actor *actor, s32 index)
{
    MagnetParticle *particles;
    MagnetParticle *particle;
    particles = actor_getAdditionalMem(actor, 1);
    if (rand_f() < 0.2f) {
        particle = (MagnetParticle *) ((u8 *) particles + index * sizeof(MagnetParticle));
        particle->unk19 = rand_iBounded(0, 3);
        particle->unk14 = rand_f() * 0.15f + 0.35f;
        particle->unkC = particle->unk10 = rand_fBounded(1.0f, 3.0f);
        particle->unk18 = rand_f() < 0.5f ? 1 : 2;
        if (rand_f() < 0.2f) {
            character_getCoords(character_getActiveIndex(), particle->unk0);
            particle->unk0[0] += rand_fBounded(-100.0f, 100.0f);
            particle->unk0[1] += rand_fBounded(0.0f, 200.0f);
        } else {
            particle->unk0[0] = rand_fBounded(-2000.0f, 1500.0f);
            particle->unk0[1] = rand_fBounded(0.0f, 1600.0f);
            particle->unk0[2] = rand_fBounded(1200.0f, 1800.0f);
        }
    }
}

void func_808016A4_chfactorymagnet(Actor *actor, GraphicsBuffers *gfx)
{
    f32 anchor_a[3];
    f32 anchor_b[3];
    f32 *anchor;
    s32 alpha;
    f32 t;
    f32 spark_pos[3];
    f32 spark_size[3];
    s32 i;
    MagnetParticle *particles;
    f32 glow_pos[3];
    f32 glow_size[3];
    MagnetParticle *particle;

    particles = actor_getAdditionalMem(actor, 1);
    func_808019F4_chfactorymagnet(actor, anchor_a, anchor_b);
    func_800E2594(gfx, asset_load(ASSET_9D8_SPRITE_GI_ELECTROMAGNET_SCRAP));
    for (i = 0, particle = particles; i != 20; i++, particle++) {
        if (particle->unk18) {
            if (timer_reachedZero_dupe(&particle->unkC)) {
                particle->unk18 = 0;
            } else {
                t = func_800F12D4(particle->unkC, particle->unk10, 0.0f, 0.0f, 1.0f);
                if (t > 0.5f) {
                    alpha = 255;
                    t -= 0.5f;
                    t += t;
                    anchor = particle->unk18 == 1U ? anchor_a : anchor_b;
                    ml_vec3f_interpolate(spark_pos, particle->unk0, anchor, t);
                    spark_size[2] =
                        ml_map_f(particle->unkC, particle->unk10, 0.0f, 0.0f, 1.0f);
                    t = ml_cos_deg(spark_size[2] * 720.0f);
                    spark_size[0] = particle->unk14 * t;
                    t = ml_sin_deg(spark_size[2] * 360.0f);
                    spark_size[1] = particle->unk14 * t;
                } else {
                    anchor = particle->unk18 == 1U ? anchor_a : anchor_b;
                    ml_vec3f_copy(spark_pos, anchor);
                    spark_size[0] = spark_size[1] = spark_size[2] = particle->unk14;
                    alpha = (s32) (511.0f * t);
                }
                func_800E2588(1);
                func_800E2720(gfx,particle->unk19, 0, spark_pos, spark_size, alpha);
            }
        } else {
            func_80801508_chfactorymagnet(actor, i);
        }
    }
    func_800E2A14(gfx);
    func_800E2594(gfx, asset_load(ASSET_9DF_SPRITE_PURPLE_SPARKLE));
    for (; i < 30; i++, particle++) {
        if (particle->unk18) {
            if (timer_reachedZero_dupe(&particle->unkC)) {
                particle->unk18 = 0;
            } else {
                t = func_800F12D4(particle->unkC, particle->unk10, 0.0f, 0.0f, 1.0f);
                anchor = particle->unk18 == 1U ? anchor_a : anchor_b;
                ml_vec3f_interpolate(glow_pos, particle->unk0, anchor, t);
                glow_size[2] = particle->unk14;
                glow_size[0] = particle->unk14;
                glow_size[1] = particle->unk14;
                func_800E2588(1);
                func_800E2720(gfx,0, 0, glow_pos, glow_size, 255);
            }
        } else {
            func_80801508_chfactorymagnet(actor, i);
        }
    }
    func_800E2A14(gfx);
}

void func_808019F4_chfactorymagnet(Actor *actor, f32 *anchor_a, f32 *anchor_b)
{
    f32 offset[3];

    ml_vec3f_assign_value(offset, actor->scale * -195.0f, actor->scale * 60.0f,
                  actor->scale * 390.0f);
    ml_vec3f_sum(anchor_a, actor->position, offset);
    offset[0] = actor->scale * 205.0f;
    ml_vec3f_sum(anchor_b, actor->position, offset);
}

void func_80801A9C_chfactorymagnet(Actor *actor, f32 *anchor_a, f32 *anchor_b)
{
    if (anchor_a != 0) {
        ml_vec3f_copy(anchor_a, D_8080298C_chfactorymagnet);
    }
    if (anchor_b != 0) {
        ml_vec3f_copy(anchor_b, D_80802998_chfactorymagnet);
    }
}

void func_80801AE8_chfactorymagnet(Actor *actor)
{
    FactoryMagnetMem *fx_data;

    fx_data = actor_getAdditionalMem(actor, 1);
    fx_data->lights[0] = light_createNew();
    fx_data->lights[1] = light_createNew();
    func_800C8E54(fx_data->lights[0], 300.0f, 450.0f);
    func_800C8E54(fx_data->lights[1], 300.0f, 450.0f);
    func_800C8FE0(fx_data->lights[0], 0);
    func_800C8FE0(fx_data->lights[1], 0);
    func_800C8F64(fx_data->lights[0], 3);
    func_800C8F64(fx_data->lights[1], 3);
}

// Sparks are only active while in state 4.
void func_80801B74_chfactorymagnet(Actor *actor)
{
    f32 pos_a[3] = {-4e+02f, 2e+02f, -7e+02f};
    f32 pos_b[3] = {-75.0f, 2e+02f, -7e+02f};
    FactoryMagnetMem *fx_data = actor_getAdditionalMem(actor, 1);

    if (actor->unk70_10 == 4) {
        func_800C8FE0(fx_data->lights[0], 1);
        func_800C8FE0(fx_data->lights[1], 1);
        light_setPosition(fx_data->lights[0], pos_a);
        light_setPosition(fx_data->lights[1], pos_b);
        func_800C8FB0(fx_data->lights[0], rand_iBounded(230, 256), rand_iBounded(0, 41),
                      rand_iBounded(230, 256));
        func_800C8FB0(fx_data->lights[1], rand_iBounded(230, 256), rand_iBounded(0, 41),
                      rand_iBounded(230, 256));
    } else {
        func_800C8FE0(fx_data->lights[0], 0);
        func_800C8FE0(fx_data->lights[1], 0);
    }
}

s16 D_808029BC_chfactorymagnet[36] = {
    29, ASSET_9D8_SPRITE_GI_ELECTROMAGNET_SCRAP, 27, -2000, -1500, 22, 2, 39, -500, -500, 500, 500, 36, 102, 102, 21, 0, 192, 43, 512,
    640, 4, 128, 7, 4, 3, SFX_629_GOLD_BULLION_TALKING, 24000, 8, 332, 358, 5, 30, 282, 0, 0
};
ActorData D_80802A04_chfactorymagnet = {MARKER_158_GENERIC, PROP_3F5_GI_ELECTROMAGNET, ASSET_70A_MODEL_GI_ELECTROMAGNET, 1, NULL, func_80800224_chfactorymagnet, func_80105834, func_80800EF0_chfactorymagnet,
    0, 0, 0.0f, 0, 0, {{8320, 3136}}, func_80801E84_chfactorymagnet, NULL, 0, 0x350,
    func_80800000_chfactorymagnet, actor_new, {{-32760, 1026}}, func_80800B20_chfactorymagnet,
    NULL};
ActorData D_80802A4C_chfactorymagnet = {MARKER_158_GENERIC, PROP_3F6_HIGH_VOLTAGE_SIGN, ASSET_70B_MODEL_HIGH_VOLTAGE_SIGN, 1, NULL, func_80801EBC_chfactorymagnet, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{8320, 10244}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32760,
    2}}, NULL, NULL};
s16 D_80802A94_chfactorymagnet[8] = {19, SFX_616_UNKNOWN, 22, 32000, 10, 256, 0, 0};
s16 D_80802AA4_chfactorymagnet[8] = {19, SFX_52E_SPARK_LOOP, 22, 25000, 10, 256, 0, 0};
ActorData D_80802AB4_chfactorymagnet = {MARKER_158_GENERIC, PROP_50F_GI_ELECTROMAGNET_PULL_EFFECT, ASSET_88E_MODEL_GI_ELECTROMAGNET_PULL_EFFECT, 1, NULL, func_80801FB8_chfactorymagnet, func_80105834, actor_drawWithPreDrawEvent,
    0xFA0, 0, 0.0f, 0, 0, {{2, 4100}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768,
    2}}, func_808022D8_chfactorymagnet, NULL};
s16 D_80802AFC_chfactorymagnet[42] = {
    29, ASSET_9CD_SPRITE_ELECTRICITY, 24, 0, 1, 3840, 7680, 27, -700, -600, 45, 353, 657, 14, 0, 25, 34, 25, 38, 12, 25, 21,
    0, 230, 43, 179, 307, 47, 0, 153, 0, 0, 0, 0, 87, 49, -30, -30, 22, 4096, 0, 0
};
f32 D_80802B50_chfactorymagnet[2] = {200.0f, 300.0f};
s16 D_80802B58_chfactorymagnet[8] = {19, SFX_52E_SPARK_LOOP, 13, 217, 294, 22, 22000, 0};
ActorData D_80802B68_chfactorymagnet = {MARKER_158_GENERIC, PROP_52F_ELECTROMAGNET_SPARK, ASSET_939_MODEL_ELECTROMAGNET_SPARK, 1, NULL, func_80802390_chfactorymagnet, func_80105834, actor_drawWithPreDrawEvent,
    0, 0, 0.0f, 0, 0, {{2, 0}}, func_8080281C_chfactorymagnet, NULL, 0, 0, NULL,
    actor_new, {{-32704, 1026}}, func_808025B4_chfactorymagnet, NULL};

void func_80801CD8_chfactorymagnet(Actor *actor)
{
    f32 anchor_a[3];
    f32 anchor_b[3];
    f32 t;
    Emitter *effect;
    s32 i;
    f32 pos[3];
    MagnetParticle *particles;
    particles = actor_getAdditionalMem(actor, 1);
    func_808019F4_chfactorymagnet(actor, anchor_a, anchor_b);
    for (i = 0; i < 20; i++) {
        if (particles[i].unk18) {
            t =
                func_800F12D4(particles[i].unkC, particles[i].unk10, 0.0f, 0.0f, 1.0f);
            effect = func_800B53A4(1);
            if (t > 0.5f) {
                t -= 0.5f;
                t += t;
                ml_vec3f_interpolate(pos, particles[i].unk0,
                              particles[i].unk18 == 1 ? anchor_a : anchor_b, t);
            } else {
                ml_vec3f_copy(pos, particles[i].unk18 == 1 ? anchor_a : anchor_b);
            }
            func_800BAA9C(effect, particles[i].unk14);
            func_800BA5B0(effect, particles[i].unk19, particles[i].unk19);
            func_800BABB8(effect, pos, NULL, 1.0f, D_808029BC_chfactorymagnet);
        }
    }
}

void func_80801E84_chfactorymagnet(Actor *actor)
{
    if (actor->unk82[0] != 0) {
        _sumumbofx_entrypoint_1(actor, 0);
    }
}

ActorData* chfactorymagnet_entrypoint_1(void)
{
    return &D_80802A04_chfactorymagnet;
}
void func_80801EBC_chfactorymagnet(Actor *actor)
{
    f32 pos[3];
    f32 size;

    if (flag_getValue(FLAG3_A06_MUMBO_MAGIC_EMP_ELECTROMAGNET_ACTIVE)) {
        size = func_80103EF4(actor) * 1.2f;
        ml_vec3f_assign_value(pos, actor->position[0], actor->position[1] + size * 0.5f,
                      actor->position[2] - size);
        func_800F4D74(character_getActiveIndex(), pos, size, size * 0.5f,
                      ml_sin_deg(actor->rotation[0]) * size + size);
    }
    actor->rotation[0] =
        func_800F12D4(actorList_getFromMarker(actor->unk3C)->unk58, 0.0f, 0.75f, 0.0f, 90.0f);
}

ActorData* chfactorymagnet_entrypoint_2(void)
{
    return &D_80802A4C_chfactorymagnet;
}
void func_80801FB8_chfactorymagnet(Actor *actor)
{
    switch (actor->unk70_10) {
        case 1:
            break;

        case 2:
            if (timer_reachedValueInc(&actor->unk58, 0.5f)) {
                actor->alpha = 255;
                func_80101FDC(actor, 3);
            }

            break;
        case 3:
            func_80018820(0, 2.0f, 0.5f);
            break;
        case 4:
            actor->alpha = ml_map_f(actor->unk58, 0.5f, 0.0f, 0.0, 255.0f);

            if (timer_reachedZero_dupe(&actor->unk58)) {
                actor->unk64_16 = 0;
                func_80101FDC(actor, 1);
            }
    }
    FACTORYMAGNET2_DATA(actor)->unk10 = _subaddieaudioloop_entrypoint_7(
        FACTORYMAGNET2_DATA(actor)->unk10, actor->position, actor->unk58 != 0.0f,
        D_80802A94_chfactorymagnet, actor->unk70_0);
    FACTORYMAGNET2_DATA(actor)->unk14 = _subaddieaudioloop_entrypoint_7(
        FACTORYMAGNET2_DATA(actor)->unk14, actor->position, actor->unk58 != 0.0f,
        D_80802AA4_chfactorymagnet, actor->unk70_0);
    if (actor->unk58 == 0.0f) {
        actor->unk64_16 = 0;
    } else {
        actor->unk64_16 = 1;
        actor->alpha = ml_map_f(actor->unk58, 0.5f, 0.0f, 255.0f, 0.0f);
        sfxsource_setPitch(FACTORYMAGNET2_DATA(actor)->unk10,
                      ml_map_f(actor->unk58, 0.5f, 0.0f, 1.1f, 0.9f));
        sfxsource_setPitch(FACTORYMAGNET2_DATA(actor)->unk14,
                      ml_map_f(actor->unk58, 0.5f, 0.0f, 1.1f, 0.9f));
    }
}

s32 func_808022D8_chfactorymagnet(Actor *actor, s32 msg, s32 msg_data)
{
    switch (msg) {
        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(actor);
            modelRender_setDepthMode(2);
            return 1;
        case EVENT_0A_TRIGGER:
            actor->unk64_16 = 1;
            func_80101FDC(actor, 2);
            func_800187B4(0, 1.0f, 2.0f, 0.5f);
            return 1;
        case EVENT_4F_FINISHED:
            func_80101FDC(actor, 4);
            func_800187B4(0, 2.0f, 1.0f, 0.5f);
            return 1;
    }
    return 0;
}

ActorData* chfactorymagnet_entrypoint_3(void)
{
    return &D_80802AB4_chfactorymagnet;
}
void func_80802390_chfactorymagnet(Actor *actor)
{
    s32 bright;
    s32 pad0;

    switch (actor->unk70_10) {
        case 1:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                if (_subaddiefind_entrypoint_2(PROP_3F5_GI_ELECTROMAGNET, 0)->unk70_10 == 0x11) {
                    func_800BBCB8(FACTORYMAGNET_SPARK_DATA(actor)->unk10, FACTORYMAGNET_SPARK_DATA(actor)->unk0, 1.0f,
                                  10, D_80802AFC_chfactorymagnet);
                    func_800BBCB8(FACTORYMAGNET_SPARK_DATA(actor)->unk0, FACTORYMAGNET_SPARK_DATA(actor)->unk10, 1.0f,
                                  10, D_80802AFC_chfactorymagnet);
                    FACTORYMAGNET_SPARK_DATA(actor)->unkC = light_createNew();
                    func_800C8D4C(FACTORYMAGNET_SPARK_DATA(actor)->unkC, D_80802B50_chfactorymagnet);
                    func_800C8FE0(FACTORYMAGNET_SPARK_DATA(actor)->unkC, 1);
                    func_800C8F64(FACTORYMAGNET_SPARK_DATA(actor)->unkC, 15);
                    light_setPosition(FACTORYMAGNET_SPARK_DATA(actor)->unkC, actor->position);
                    func_800C8FB0(FACTORYMAGNET_SPARK_DATA(actor)->unkC, 200, 200, 255);
                    actor->unk58 = FACTORYMAGNET_SPARK_DATA(actor)->unk1C = rand_fBounded(0.5f, 1.25f);
                    func_80101FDC(actor, 2);
                    actor->unk64_16 = 1;
                } else {
                    actor->unk58 = FACTORYMAGNET_SPARK_DATA(actor)->unk1C = rand_fBounded(2.0f, 20.0f);
                }
            }

            return;

        case 2:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                _subaddieaudioloop_entrypoint_2(actor);
                func_800C8B84(FACTORYMAGNET_SPARK_DATA(actor)->unkC);
                FACTORYMAGNET_SPARK_DATA(actor)->unkC = 0;
                func_80101FDC(actor, 1);
                actor->unk58 = FACTORYMAGNET_SPARK_DATA(actor)->unk1C = rand_fBounded(2.0f, 20.0f);
                actor->unk64_16 = 0;
                return;
            }

            bright = globalTimer_getTimeMasked(1);
            func_800C8FB0(FACTORYMAGNET_SPARK_DATA(actor)->unkC, bright ? 200 : 160, bright ? 200 : 160,
                          bright ? 255 : 200);
            _subaddieaudioloop_entrypoint_4(actor, actor->position, 1, D_80802B58_chfactorymagnet);
    }
}

s32 func_808025B4_chfactorymagnet(Actor *this, s32 msg, s32 arg2)
{
    Prop *buf[20];
    s32 n;
    s32 i;
    f32 v[4];
    f32 spd;

    switch (msg) {
        case EVENT_1F_ACTOR_PRE_DRAW:
            this->alpha =
                ml_map_f(this->unk58, FACTORYMAGNET_SPARK_DATA(this)->unk1C, 0.0f, 255.0f, 50.0f);
            actor_predrawMethod(this);
            modelRender_setAppendageVisibility(1, 1);
            modelRender_setAppendageVisibility(2, rand_iBounded(1, 5));
            return 1;
        case EVENT_95_ACTOR_SPAWNED:
            n = _gccubesearch_entrypoint_9(PROP_511_POINT_E_UNKNOWN, buf, 0x14);
            for (i = 0; i < n; i++) {
                if (_gspropctrl_entrypoint_8(buf[i]) == this->unk74_7) {
                    spd = func_80103EAC(this);
                    v[2] = rand_f() * 200.0f;
                    v[3] = v[2] + rand_f() * 200.0f;
                    _gspropctrl_entrypoint_11(buf[i], FACTORYMAGNET_SPARK_DATA(this)->unk0);
                    ml_vec3f_copy(FACTORYMAGNET_SPARK_DATA(this)->unk10, this->position);
                    func_800F18FC(this->position, FACTORYMAGNET_SPARK_DATA(this)->unk0, v);
                    this->rotation[0] = v[0];
                    this->rotation[1] = v[1];
                    spd = ml_vec3f_distance(FACTORYMAGNET_SPARK_DATA(this)->unk10, FACTORYMAGNET_SPARK_DATA(this)->unk0) / spd;
                    this->scale = spd;
                    ml_translateAngleDist_3D(this->position, v[0], v[1], -spd);
                    this->unk64_16 = 0;
                    this->unk58 = FACTORYMAGNET_SPARK_DATA(this)->unk1C = rand_fBounded(2.0f, 20.0f);
                    return 1;
                }
            }
            actor_mark_delete(this);
            return 0;
    }
    return 0;
}

void func_8080281C_chfactorymagnet(Actor *actor)
{
    if (FACTORYMAGNET_SPARK_DATA(actor)->unkC != 0) {
        func_800C8B84(FACTORYMAGNET_SPARK_DATA(actor)->unkC |
                      FACTORYMAGNET_SPARK_DATA(actor)->unkC);
    }
}

ActorData* chfactorymagnet_entrypoint_4(void)
{
    return &D_80802B68_chfactorymagnet;
}
