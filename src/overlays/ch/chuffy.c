#include "common.h"
#include "core1/1E35920.h"
#include "core2/flags_bitfield.h"
#include "core2/theme.h"
#include "core2/rand.h"
#include "gs/propctrl.h"
#include "su/mumbofx.h"
#include "ca/pod.h"
#include "ch/baddiesetup.h"
#include "ch/introtext.h"
#include "ch/mumbo/pad.h"
#include "ba/activeplayer.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/timescore.h"
#include "core2/vec3farray.h"
#include "core2/model/modelRender.h"
#include "core2/nc/camera_motor2.h"
#include "core2/sprite/render.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlangle.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorplayer.h"
#include "gc/cubesearch.h"
#include "gc/sectionskip.h"
#include "gl/cutDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "ch/glowbo.h"

typedef struct {
    f32 local_0[2];
} ChuffyEffectPair;
typedef struct {
    s32 local_0[3];
} ChuffyEffectColor;
typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[0x14];
} ChuffyData;

#define CHUFFY_DATA(a) ((ChuffyData *) (a)->actorData)

// Additional memory 0 of actor 677 (1 is a MumboFx).
typedef struct {
    /* 0x000 */ u8 unk0;
    /* 0x001 */ u8 unk1;
    /* 0x002 */ u8 pad2[2];
    /* 0x004 */ f32 unk4;
    /* 0x008 */ f32 unk8[3];
    /* 0x014 */ f32 unk14[3];
    /* 0x020 */ f32 unk20[3];
    /* 0x02C */ f32 unk2C[3];
    /* 0x038 */ f32 unk38;
    /* 0x03C */ f32 unk3C;
    /* 0x040 */ u8 pad40[8];
    /* 0x048 */ f32 unk48;
    /* 0x04C */ f32 unk4C[3];
    /* 0x058 */ f32 unk58[3];
    /* 0x064 */ f32 pos[10][3];
    /* 0x0DC */ f32 out[10][3];
    /* 0x154 */ f32 vel[10][3];
    /* 0x1CC */ f32 rise[10][3];
    /* 0x244 */ f32 scale[10];
    /* 0x26C */ u8 frame[10];
    /* 0x276 */ u8 pad276[2];
    /* 0x278 */ f32 unk278;
    /* 0x27C */ s32 timer[10];
    /* 0x2A4 */ u8 pad2A4[4];
    /* 0x2A8 */ s32 unk2A8;
} ChuffyMem;
extern void _chchuffyglow_entrypoint_0(s32);
void func_808013E8_chchuffy(Actor *actor, f32 *pos, f32 *angles);
void func_80802060_chchuffy(Actor *actor, Unk80132ED0 *info);
void func_80800FBC_chchuffy(Actor *actor);
void func_8080115C_chchuffy(Actor *actor);
void func_808017D4_chchuffy(Actor *actor, s32 state);
s32 func_808016D0_chchuffy(Actor *actor);
void func_8080130C_chchuffy(Actor *actor);
void func_80801EAC_chchuffy(Actor *actor);
void func_80801DDC_chchuffy(Actor *actor);
void func_80801D94_chchuffy(Actor *actor, s32 count);
void func_80801D3C_chchuffy(Actor *actor, s32 count);
void func_80801CF8_chchuffy(Actor *actor, s32 count);

s32 func_8080000C_chchuffy(s32 station_idx);
int func_80800110_chchuffy(s32 mode);
void func_808001DC_chchuffy(void);
int func_80800264_chchuffy(void);
s32 chchuffy_entrypoint_1(Unk80132ED0 *actor_id, f32 *pos, f32 *angles);
void func_80800398_chchuffy(Actor *actor);
void func_80800410_chchuffy(Actor *actor, s32 idx);
void func_80800524_chchuffy(Actor *actor);
void func_8080059C_chchuffy(Actor *actor);
void func_80800818_chchuffy(Actor *state, s32 text_id, s32 flags);
s32 func_80800864_chchuffy(Actor *actor, s32 event, s32 info);
void func_808009CC_chchuffy(Actor *actor);
void func_80800EF4_chchuffy(Actor *actor);
void func_80800F54_chchuffy(Actor *actor);
void func_8080167C_chchuffy(s32 *out);
void func_808018F8_chchuffy(Actor *actor);
void func_808019A4_chchuffy(Actor *actor, GraphicsBuffers *gfx);
void func_80801B8C_chchuffy(Actor *actor);
void func_80801C78_chchuffy(Actor *actor);
void func_80801F04_chchuffy(Actor *actor);
void func_80801F84_chchuffy(Actor *actor);
s32 func_80801FA4_chchuffy(Actor *actor, s32 event, s32 info);
void func_80802164_chchuffy(Actor *actor);

s16 D_80802320_chchuffy[10] = {19, SFX_4C1_UNKNOWN, 10, 153, 22, 32000, 1, 500, 5000, 0};
s16 D_80802334_chchuffy[10] = {19, SFX_4C1_UNKNOWN, 10, 102, 22, 32000, 1, 500, 5000, 0};
s16 D_80802348_chchuffy[10] = {19, SFX_4C1_UNKNOWN, 10, 102, 22, 28000, 1, 500, 5000, 0};
s16 D_8080235C_chchuffy[12] = {19, SFX_4A1_GRIMLET_SQUEAK, 13, 128, 179, 25, 18000, 22000, 1, 5000, 10000, 0};
s16 D_80802374_chchuffy[12] = {19, SFX_4A1_GRIMLET_SQUEAK, 13, 128, 179, 25, 18000, 22000, 1, 5000, 10000, 0};
s16 D_8080238C_chchuffy[10] = {19, SFX_4E8_CHUFFY_CHIMNEY, 10, 204, 24, 1, 500, 5000, 0, 0};
s16 D_808023A0_chchuffy[20] = {19, SFX_4E7_CHUFFY_SMOKE, 10, 243, 22, 32000, 1, 500, 5000, 0, 19, SFX_4E7_CHUFFY_SMOKE, 10, 256, 22, 32000, 1, 500, 5000, 0};
s16 D_808023C8_chchuffy[10] = {19, SFX_4C1_UNKNOWN, 10, 102, 22, 32000, 1, 500, 5000, 0};
s16 D_808023DC_chchuffy[8] = {518, 19, SFX_4E9_CHUFFY_LOOP, 7, 1, 500, 8000, 0};
ActorAnimation D_808023EC_chchuffy[9] = {
    {0.0f, 0, 0},
    {14.0f, ASSET_97_ANIM_CHUFFY_LEVITATE, 68},
    {14.0f, ASSET_97_ANIM_CHUFFY_LEVITATE, 68},
    {14.0f, ASSET_97_ANIM_CHUFFY_LEVITATE, 74},
    {14.0f, ASSET_99_ANIM_CHUFFY_DEPART, 68},
    {14.0f, ASSET_99_ANIM_CHUFFY_DEPART, 580},
    {14.0f, ASSET_99_ANIM_CHUFFY_DEPART, 68},
    {14.0f, ASSET_99_ANIM_CHUFFY_DEPART, 74},
    {14.0f, ASSET_9A_ANIM_CHUFFY_ARRIVE, 74},
};
ActorData D_80802434_chchuffy = {MARKER_205_CHUFFY, PROP_2A5_CHUFFY, ASSET_6A9_MODEL_CHUFFY, 1, D_808023EC_chchuffy, func_808009CC_chchuffy, func_80105834,
    func_808019A4_chchuffy, 0, 0, 0.0f, 0, 0, {{136, 1124}}, func_80801C78_chchuffy,
    func_80108EE8, 0x2AC, 0, func_80801B8C_chchuffy, actor_new, {{-32640, 2}},
    func_80800864_chchuffy, NULL};
s16 D_8080247C_chchuffy[7][4] = {
    FLAG_4ED_TRAIN_PARKED_IN_GGM, FLAG2_669_TRAIN_DESTINATION_GGM, 0x2,   0x4, FLAG_4EE_TRAIN_PARKED_IN_WW, FLAG2_66A_TRAIN_DESTINATION_WW, 0x0,   0x2, FLAG_4F3_TRAIN_PARKED_IN_IOH, FLAG2_6CC_TRAIN_DESTINATION_IOH, 0xE,   0xC, FLAG_4F0_TRAIN_PARKED_IN_TDL, FLAG2_6AA_TRAIN_DESTINATION_TDL, 0x2,
    0x0,   FLAG_4EF_TRAIN_PARKED_IN_GI, FLAG2_6A9_TRAIN_DESTINATION_GI, 0x2, 0x0,   FLAG_4F2_TRAIN_PARKED_IN_HFP_LAVA, FLAG2_6BC_TRAIN_DESTINATION_HFP_LAVA, 0xF, 0xD,   FLAG_4F1_TRAIN_PARKED_IN_HFP_ICY, FLAG2_6BB_TRAIN_DESTINATION_HFP_ICY, 0x6, 0x1};
u32 D_808024B4_chchuffy[7] = {
    ROM_HIDDEN(0x9500CB8, MAP_D7_GGM_TRAIN_STATION),
    ROM_HIDDEN(0x964, MAP_EC_WW_TRAIN_STATION),
    ROM_HIDDEN(0x5400C68, MAP_155_IOH_CLIFF_TOP),
    ROM_HIDDEN(0xDAE0CC8, MAP_114_TDL_TRAIN_STATION),
    ROM_HIDDEN(0x68A, MAP_102_GI_TRAIN_STATION),
    ROM_HIDDEN(0xAF60CC0, MAP_129_HFP_LAVA_TRAIN_STATION),
    ROM_HIDDEN(0xAF60B74, MAP_12A_HFP_ICE_TRAIN_STATION),
};
f32 D_808024D0_chchuffy[6] = {0.01f, 0.08f, 0.15f, 0.28f, 0.55f, -1.0f};
f32 D_808024E8_chchuffy[5] = {0.045f, 0.115f, 0.215f, 0.415f, -1.0f};
f32 D_808024FC_chchuffy[14] = {
    0.01f, 0.16f, 0.21f, 0.24f, 0.26f, 0.28f, 0.31f, 0.39f, 0.51f, 0.63f, 0.75f, 0.87f, 0.97f, -1.0f
};
f32 D_80802534_chchuffy[13] = {0.085f, 0.185f, 0.225f, 0.25f, 0.27f, 0.295f, 0.35f, 0.45f, 0.57f, 0.69f, 0.81f, 0.92f, -1.0f};
ChuffyEffectPair D_80802568_chchuffy = {{1500.0f, 2500.0f}};
Vec3f D_80802570_chchuffy = {{-700.0f, 1000.0f, -150.0f}};
ChuffyEffectColor D_8080257C_chchuffy = {{0x0, 0xFF, 0x0}};
Vec3f D_80802588_chchuffy = {{0.0f, 0.0f, 0.0f}};
Vec3f D_80802594_chchuffy = {{0.0f, 0.0f, 0.0f}};
s16 D_808025A0_chchuffy[34] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 25, 0, 7, 10, -25, -50, -5, -5, 25, 5, 44, -55, 300, -25, -15, 600, 25, 27, 10, 20,
    34, 128, 384, 1024, 1280, 42, 12, 192, 384, 640, 25602, 0
};
s16 D_808025E4_chchuffy[38] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 25, 0, 7, 10, -5, -5, 80, 5, 5, 0, 44, -60, 200, -60, 60, 400, 60, 27, 5, 10, 34, 128,
    512, 1024, 1280, 42, 12, 192, 384, 640, 21, 0, 217, 25602, 0, 0
};
s16 D_80802630_chchuffy[38] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 25, 0, 7, 10, -5, -5, 80, 5, 5, 0, 44, -60, 200, -60, 60, 400, 60, 27, 5, 10, 34, 128,
    768, 1536, 2048, 42, 12, 192, 384, 640, 21, 0, 217, 25602, 0, 0
};
s16 D_8080267C_chchuffy[10] = {0x206, 0x13, SFX_4DC_SIZZLING_NOISE, 0x7, 0x16, 0x0, 0x1, 0x1F4, 0x1388, 0x0};
s16 D_80802690_chchuffy[10] = {19, SFX_4C0_MECHANICAL_CLOSING, 22, 32000, 10, 230, 1, 500, 5000, 0};
s32 D_808026A4_chchuffy[2] = {PROP_4FB_CHUFFY_CAB_DOOR_LANDING, -1};
f32 D_808026AC_chchuffy[3] = {-7.5e+02f, 1e+02f, -858.0f};
f32 D_808026B8_chchuffy[3] = {-7.5e+02f, 2.2e+02f, -858.0f};
f32 D_808026C4_chchuffy[3] = {-8.7e+02f, 324.0f, -1035.0f};
f32 D_808026D0_chchuffy[3] = {-6.5e+02f, 7.7e+02f, -835.0f};
f32 D_808026DC_chchuffy[3] = {115.0f, 303.0f, -1292.0f};
f32 D_808026E8_chchuffy[3] = {465.0f, 7.6e+02f, -851.0f};
ActorData D_808026F4_chchuffy = {MARKER_2DB_CHUFFY_CAB_DOOR, PROP_316_CHUFFY_CAB_DOOR, 0, 1, NULL, func_80802164_chchuffy, func_80105834, func_8010A73C, 0, 0,
    0.0f, 0, 0, {{0, 3076}}, NULL, func_80108ED0, 0, 0, func_80801F84_chchuffy, actor_new,
    {{-32768, 2}}, func_80801FA4_chchuffy, NULL};

ActorData* chchuffy_entrypoint_0(void)
{
    return &D_80802434_chchuffy;
}

// Station table: decodes station map ids, finds the current/target station, sets "here" flags.
// Station index to map id: sum of two ROM halfwords from the table, plus 0xA0.
s32 func_8080000C_chchuffy(s32 station_idx)
{
#if ANTI_TAMPER
    u32 acc;
    u32 rom_word;
    u32 rom_addr;
    u32 rom_addr2;
    u32 half;

    acc = D_808024B4_chchuffy[station_idx];
    rom_addr = (acc & 0xFFFF) + 0xB0000000;
    rom_addr2 = (acc & 0xFFFF0000) >> 16;
    acc = 0;
    if (rom_addr & 2) {
        rom_read_word((rom_addr >> 2) << 2, &rom_word);
        half = (rom_word & 0xFFFF0000) >> 16;
        acc += half;
    } else {
        rom_read_word(rom_addr, &rom_word);
        half = rom_word & 0xFFFF;
        acc += half;
    }
    if (rom_addr2) {
        rom_addr2 += 0xB0000000;
        if (rom_addr2 & 2) {
            rom_addr2 = (rom_addr2 >> 2) << 2;
            rom_read_word(rom_addr2, &rom_word);
            acc += (rom_word & 0xFFFF0000) >> 16;
        } else {
            rom_read_word(rom_addr2, &rom_word);
            acc += rom_word & 0xFFFF;
        }
    }
    return acc + 0xA0;
#else
    return D_808024B4_chchuffy[station_idx];
#endif
}

// Returns a station table index, or -1.
int func_80800110_chchuffy(s32 mode)
{
    u32 i;
    s16 *entry;
    s32 map_id;
    switch (mode) {
        case 4:
            map_id = map_getCurrent();
            for (i = 0; i < 7; i++) {
                if (func_8080000C_chchuffy(i) == map_id) {
                    break;
                }
            }

            break;

        case 0:

        case 1:
            entry = &D_8080247C_chchuffy[0][mode];
            for (i = 0; i < 7; i++, entry += 4) {
                if (flag_getValue(*entry)) {
                    break;
                }
            }
    }

    if (i >= 7) {
        return -1;
    }
    return i;
}

void func_808001DC_chchuffy(void)
{
    s32 map_id;
    s32 i;

    map_id = map_getCurrent();
    for (i = 0; i < 7; i++) {
        if (func_8080000C_chchuffy(i) == map_id) {
            flag_setValueTrue(D_8080247C_chchuffy[i][0]);
            flag_setValueFalse(D_8080247C_chchuffy[i][1]);
        } else {
            flag_setValueFalse(D_8080247C_chchuffy[i][0]);
        }
    }
}

int func_80800264_chchuffy(void)
{
    s32 i;
    s32 map_id;

    map_id = map_getCurrent();
    for (i = 0; i < 7; i++) {
        if (func_8080000C_chchuffy(i) != map_id) {
            if (flag_getValue(D_8080247C_chchuffy[i][1])) {
                return 1;
            }
        }
    }
    return 0;
}

s32 chchuffy_entrypoint_1(Unk80132ED0 *actor_id, f32 *pos, f32 *angles)
{
    Actor *actor;
    ChuffyMem *data;

    actor = actorList_getFromMarker(actor_id);
    data = actor_getAdditionalMem(actor, 0);
    ml_vec3f_copy(pos, data->unk4C);
    angles[0] = 90.0f - func_800F1828(data->unk4C, data->unk58);
    angles[1] = func_800F1DF4(data->unk4C, data->unk58);
    angles[2] = 0.0f;
    if ((s32) actor->unk70_10 < 4) {
        return 1;
    }
    return 0;
}

void func_80800398_chchuffy(Actor *actor)
{
    ChuffyMem *data;
    f32 angles[3];
    data = actor_getAdditionalMem(actor, 0);
    angles[0] = 90.0f - func_800F1828(data->unk4C, data->unk58);
    angles[1] = func_800F1DF4(data->unk4C, data->unk58);
    angles[2] = 0.0f;
    func_808013E8_chchuffy(actor, data->unk4C, angles);
}

// Respawns one smoke puff.
void func_80800410_chchuffy(Actor *actor, s32 idx)
{
    ChuffyMem *smoke;
    smoke = actor_getAdditionalMem(actor, 0);
    smoke->vel[idx][0] = rand_fBounded(-13.0f, 13.0f);
    smoke->vel[idx][1] = rand_fBounded(10.0f, 20.0f);
    smoke->vel[idx][2] = rand_fBounded(-13.0f, 13.0f);
    smoke->rise[idx][1] = rand_fBounded(250.0f, 450.0f);
    ml_vec3f_copy(smoke->pos[idx], smoke->unk14);
    smoke->pos[idx][2] += 25.0f;
    smoke->scale[idx] = rand_fBounded(0.2f, 0.4f);
    smoke->timer[idx] = rand_iBounded(185, 250);
    smoke->frame[idx] = rand_iBounded(0, 6);
}

void func_80800524_chchuffy(Actor *actor)
{
    ChuffyMem *init;
    s32 i;
    init = actor_getAdditionalMem(actor, 0);
    init->unk2A8 = ASSET_9DD_SPRITE_SMOKE_1;
    for (i = 0; i < 10; i++) {
        func_80800410_chchuffy(actor, i);
    }
    actor->unk0->unk0->unkA_11 = 3;
}

// Updates the smoke puffs.
void func_8080059C_chchuffy(Actor *actor)
{
    f32 dt;
    ChuffyMem *smoke;
    s32 i;

    dt = time_getDelta();
    smoke = actor_getAdditionalMem(actor, 0);
    for (i = 0; i != 10; i++) {
        if (smoke->timer[i] < 10) {
            if (0.0f < smoke->unk278) {
                func_80800410_chchuffy(actor, i);
            } else {
                smoke->rise[i][1] = 0.0f;
                ml_vec3f_clear(smoke->vel[i]);
                ml_vec3f_copy(smoke->pos[i], smoke->unk14);
                smoke->scale[i] = 0.0f;
            }
        }
        if (smoke->timer[i] >= 0x3D) {
            smoke->scale[i] += 0.12f;
        } else {
            smoke->rise[i][1] -= 10.0f;
            smoke->scale[i] *= 0.9f;
        }
        smoke->timer[i] -= rand_iBounded(6, 12);
        smoke->vel[i][0] += smoke->rise[i][1] * dt;
        smoke->vel[i][1] *= 1.1f;
        smoke->vel[i][2] *= 1.1f;
        ml_vec3f_sum(smoke->out[i], smoke->pos[i], smoke->vel[i]);
    }
    if (0.0f < smoke->unk38) {
        func_80800410_chchuffy(actor, actor->unk6C_0);
        actor->unk6C_0++;
        if (actor->unk6C_0 == 10) {
            smoke->unk278 = 0.2f;
            actor->unk6C_0 = 0;
        }
        smoke->unk3C = rand_fBounded(27000.0f, 30000.0f);
    } else {
        smoke->unk278 -= time_getDelta();
    }
}

void func_80800818_chchuffy(Actor *state, s32 text_id, s32 flags)
{
    flags |= 4;
    _subaddiedialog_entrypoint_11(state->unk0, text_id, flags, state->position, ZOOMBOX_SPRITE_6F_JAMJARS);
    state->unk74_30 = 1;
}

// Cab door actor: event 0x3D spawns the door (actor 0x316), 0x3E section-skips the player.
s32 func_80800864_chchuffy(Actor *actor, s32 event, s32 info)
{
    Actor *door;

    switch (event) {
        case EVENT_3D_SPAWN_QUEUE_CALL:
            door = spawn_child_actor(PROP_316_CHUFFY_CAB_DOOR, &actor);
            actor->unk3C = door->unk0;
            door->unk3C = actor->unk0;
            break;
        case EVENT_3E_ACTOR_TOUCHED:
            if (actor->unk3C) {
                door = actorList_getFromMarker(actor->unk3C);
                if (((Unk80132ED0 *) info)->unk24_22 == 0) {
                    switch (actor->unk0->unk18_17) {
                        case 1:
                            door->unk64_20 = 1;
                            if (activePlayer_includedInTransformMask(1))
                                _gcsectionskip_entrypoint_1(0, 0, 0, 1, 0);
                            else if (!actor->unk74_30)
                                func_80800818_chchuffy(actor, ASSET_121E_DIALOG_CHUFFY_REFUSE_SPLIT_UP, 0);
                            break;
                        case 2:
                            door->unk64_19 = 1;
                            if (activePlayer_includedInTransformMask(-1))
                                _gcsectionskip_entrypoint_1(0, 0, 0, 2, 0);
                    }
                }
            }
            break;
        default:
            return 0;
    }
    return 1;
}

// Per-frame state machine.
void func_808009CC_chchuffy(Actor *actor)
{
    ChuffyMem *data;
    Actor *linked;

    data = actor_getAdditionalMem(actor, 0);
    switch (actor->unk70_10) {
        case 1:
            if (flag_getValue(FLAG3_9DE_MUMBO_SPELL_CAST)) {
                flag_setValue(FLAG3_9DE_MUMBO_SPELL_CAST, 0);
                _capod_entrypoint_13(actor->unk0, 0, 0, 0);
                func_80090734(2, data->unk2C);
                func_8080130C_chchuffy(actor);
                func_808017D4_chchuffy(actor, 2);
                data->unk4 = 0.0f;
                _chbaddiesetup_entrypoint_1((void (*)()) _chchuffyglow_entrypoint_0, (s32) actor->unk0);
            }
            break;
        case 2:
            func_80800398_chchuffy(actor);
            break;
        case 3:
            func_80800398_chchuffy(actor);
            flag_setValueTrue(FLAG_095_MUMBO_MAGIC_LEVITATE_CHUFFY_RAISED);
            flag_setValueTrue(FLAG_4ED_TRAIN_PARKED_IN_GGM);
            linked = actorList_getFromMarker(actor->unk3C);
            func_80103140(linked, ASSET_87A_MODEL_CHUFFY_CAB_DOOR_RAISED, linked->unk0->unk16);
            actor_enableCollision(linked);
            if (func_80101E14(actor, 0.73f) || func_80101E14(actor, 0.75f)) {
                func_800E1610(2, 100.0f, 0.65f, data->unk20);
                _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80802320_chchuffy);
            }
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80802334_chchuffy,
                                             0.9f);
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80802348_chchuffy,
                                             0.95f);
            if (func_80101F24(actor) < 0.1f) {
                if (rand_f() < 0.04f) {
                    _subaddieaudioquick_entrypoint_2(actor, data->unk4C,
                                                     D_8080235C_chchuffy);
                }
            } else if (func_80101F24(actor) < 0.95f && rand_f() < 0.04f) {
                _subaddieaudioquick_entrypoint_2(actor, data->unk4C,
                                                 D_80802374_chchuffy);
            }
            if (func_80101E14(actor, 0.95f)) {
                flag_setValue(FLAG3_9DF_MUMBO_SPELL_DONE, 1);
            }
            break;
        case 4:
            func_80800398_chchuffy(actor);
            if (_sumumbofx_entrypoint_22(actor_getAdditionalMem(actor, 1)) < 0.05f) {
                _sumumbofx_entrypoint_1(actor, 1);
                func_808017D4_chchuffy(actor, 5);
            }
        case 5:
            if (data->unk4 < 20000.0f) {
                data->unk4 = data->unk4 + 250.0f;
            }
            break;
        case 6:
            if (data->unk38 <= 0.0f) {
                func_808017D4_chchuffy(actor, 7);
            }
            break;
        case 7:
            if (data->unk4 > 10000.0f) {
                data->unk4 = data->unk4 - 250.0f;
            }
            if (func_80101DDC(actor)) {
                flag_setValue(FLAG2_66B_TRAIN_DEPARTED, 1);
                if (flag_getValue(FLAG2_6B7_TRAIN_CALLED_FROM_TIMETABLE)) {
                    _glcutDll_entrypoint_17();
                    _capod_entrypoint_14();
                } else {
                    _glcutDll_entrypoint_24(func_8080000C_chchuffy(func_80800110_chchuffy(1)), -1,
                                            0x70);
                    func_800FE844(0);
                    func_800FE734(0);
                }
            }
            break;
        case 8:
            if (func_80101F24(actor) > 0.75f) {
                if (data->unk4 < 20000.0f) {
                    data->unk4 = data->unk4 + 250.0f;
                }
            }
            if (actor->unk74_30) {
                if (actor->unk58 > 0.0f) {
                    actor->unk58 -= time_getDelta();
                } else {
                    if (!func_808016D0_chchuffy(actor)) {
                        _glcutDll_entrypoint_17();
                        _capod_entrypoint_14();
                    }
                    func_808017D4_chchuffy(actor, 5);
                }
            } else if (func_80101DDC(actor)) {
                actor->unk74_30 = 1;
                actor->unk58 = 2.0f;
            }
    }
    switch (func_801022E4(actor)) {
        case 0x99:
            func_8080115C_chchuffy(actor);
            break;
        case 0x9A:
            func_80800FBC_chchuffy(actor);
    }
    data->unk38 -= time_getDelta();
}

void func_80800EF4_chchuffy(Actor *actor)
{
    s32 station;

    station = func_80800110_chchuffy(4);
    if (D_8080247C_chchuffy[station][2] != -1) {
        _capod_entrypoint_13(actor->unk0, 0,
                             D_8080247C_chchuffy[station][2], 0x2830);
    }
}

void func_80800F54_chchuffy(Actor *actor)
{
    s32 station;
    station = func_80800110_chchuffy(4);
    if (D_8080247C_chchuffy[station][3] != -1) {
        _capod_entrypoint_13(actor->unk0, 0, D_8080247C_chchuffy[station][3], 0x2830);
        _chintrotext_entrypoint_2(1);
    }
}

void func_80800FBC_chchuffy(Actor *actor)
{
    ChuffyMem *data;
    data = actor_getAdditionalMem(actor, 0);
    if (rand_f() < 0.25f) {
        func_80801D3C_chchuffy(actor, 1);
    }
    func_8080059C_chchuffy(actor);
    if (func_80102320(actor, 0.65f, 0.72f)) {
        func_80801EAC_chchuffy(actor);
    }
    func_80801F04_chchuffy(actor);
    func_80801DDC_chchuffy(actor);
    if (func_80101E4C(actor, D_808024D0_chchuffy)) {
        _subaddieaudioquick_entrypoint_2(actor, data->unk8, D_8080238C_chchuffy);
        func_80801D94_chchuffy(actor, 5);
        data->unk38 = 0.3f;
    }
    if (func_80101E4C(actor, D_808024E8_chchuffy)) {
        _subaddieaudioquick_entrypoint_2(actor, data->unk8, D_8080238C_chchuffy);
    }
    if (func_80101E14(actor, 0.925f) || func_80101E14(actor, 0.965f)) {
        _subaddieaudioquick_entrypoint_2(actor, data->unk2C, D_808023A0_chchuffy);
        func_80801CF8_chchuffy(actor, 5);
    }
    if (func_80101E14(actor, 0.7f)) {
        data->unk38 = 3.0f;
    }
    _subaddieaudioquick_entrypoint_3(actor, data->unk4C, D_808023C8_chchuffy, 0.88f);
}

void func_8080115C_chchuffy(Actor *actor)
{
    ChuffyMem *data;

    data = actor_getAdditionalMem(actor, 0);

    if (rand_f() < 0.25f) {
        func_80801D3C_chchuffy(actor, 1);
    }

    func_80801F04_chchuffy(actor);
    func_8080059C_chchuffy(actor);

    if (actor->unk70_10 != 5) {
        if (func_80102320(actor, 0.21f, 0.31f) != 0) {
            func_80801EAC_chchuffy(actor);
        }
        func_80801DDC_chchuffy(actor);
        if (func_80101E4C(actor, D_808024FC_chchuffy) != 0) {
            _subaddieaudioquick_entrypoint_2(actor, data->unk8, D_8080238C_chchuffy);
            func_80801D94_chchuffy(actor, 5);
            data->unk38 = 0.3f;
        }
        if (func_80101E4C(actor, D_80802534_chchuffy) != 0) {
            _subaddieaudioquick_entrypoint_2(actor, data->unk8, D_8080238C_chchuffy);
        }
        if ((func_80101E14(actor, 0.02f) != 0) || (func_80101E14(actor, 0.035f) != 0)) {
            _subaddieaudioquick_entrypoint_2(actor, data->unk2C, D_808023A0_chchuffy);
            func_80801CF8_chchuffy(actor, 5);
        }
        if ((func_80101E14(actor, 0.59f) != 0) || (func_80101E14(actor, 0.49f) != 0)) {
            _subaddieaudioquick_entrypoint_2(actor, data->unk20, D_808023C8_chchuffy);
        }
    }
}

void func_8080130C_chchuffy(Actor *actor)
{
    MumboFx *effect;
    ChuffyEffectPair unk_0;
    Vec3f unk_1;
    ChuffyEffectColor unk_2;
    _sumumbofx_entrypoint_0(actor, 1, 0x41, _chmumbopad_entrypoint_0(0));
    effect = actor_getAdditionalMem(actor, 1);
    _sumumbofx_entrypoint_2(effect);
    _sumumbofx_entrypoint_24(effect, 2.25f);
    _sumumbofx_entrypoint_15(effect, 3.0f);
    unk_0 = *&D_80802568_chchuffy;
    unk_1 = *&D_80802570_chchuffy;
    unk_2 = *&D_8080257C_chchuffy;
    _sumumbofx_entrypoint_12(effect, unk_1.f, unk_0.local_0, unk_2.local_0);
}

void func_808013E8_chchuffy(Actor *actor, f32 *pos, f32 *angles)
{
    MumboFx *effect;
    Vec3f vec;
    Vec3f unk_0;
    f32 player_pos[3];
    f32 target[3];
    effect = actor_getAdditionalMem(actor, 1);
    vec = *&D_80802588_chchuffy;
    unk_0 = *&D_80802594_chchuffy;
    func_8010D254(player_pos);
    ml_vec3f_assign_value(vec.f, 0.0f, -675.0f, -155.0f);
    _sumumbofx_entrypoint_6(effect, 700.0f, 300.0f, 0, 20, vec.f, pos, angles);
    ml_vec3f_clear(vec.f);
    _sumumbofx_entrypoint_6(effect, 900.0f, 150.0f, 20, 45, vec.f, pos, angles);
    ml_vec3f_assign_value(vec.f, 160.0f, -150.0f, 260.0f);
    _sumumbofx_entrypoint_6(effect, 750.0f, 45.0f, 45, 55, vec.f, pos, angles);
    ml_vec3f_assign_value(vec.f, 160.0f, 650.0f, 235.0f);
    _sumumbofx_entrypoint_6(effect, 275.0f, 90.0f, 55, 65, vec.f, pos, angles);

    switch (actor->unk70_10) {
        case 2:
            if (_sumumbofx_entrypoint_27(effect) && _sumumbofx_entrypoint_5(effect, 4.6f)) {
                _sumumbofx_entrypoint_18(effect, 4.0f);
                func_808017D4_chchuffy(actor, 3);
            }
            break;
        case 3:
            if (func_80101E14(actor, 0.8f)) {
                _chglowbo_entrypoint_6();
            }
            if (func_80101DDC(actor)) {
                _sumumbofx_entrypoint_16(effect, 2.0f);
                func_808017D4_chchuffy(actor, 4);
                func_80090708(0);
            }
            break;
    }

    ml_vec3f_copy(target, CHUFFY_DATA(actor)->unk0);
    target[1] += 500.0f;
    _sumumbofx_entrypoint_11(effect, target);
    _sumumbofx_entrypoint_14(effect);
}

void func_8080167C_chchuffy(s32 *out)
{
    if (_glcutDll_entrypoint_19(0x72)) {
        _capod_entrypoint_14();
        func_800D9290();
        _glcutDll_entrypoint_21();
    }

    else {
        *out = 0xD0;
    }
}

// Starts a station-specific cutscene; returns 1 if one was started.
s32 func_808016D0_chchuffy(Actor *actor)
{
    s32 map_id;

    map_id = map_getCurrent();

    switch (map_id) {
        case 0xEC:
            if (flag_getValue(FLAG_098_WW_SCRUT_FREED) && !flag_getValue(FLAG_588_WW_SCRUT_ON_CHUFFY) && !flag_getValue(FLAG_08A_TDL_SCRUT_RETURNED)) {
                func_8080167C_chchuffy(&map_id);
                _glcutDll_entrypoint_24(0xEA, map_id, 0x1F);
                return 1;
            }
            break;
        case 0x114:
            if (flag_getValue(FLAG_588_WW_SCRUT_ON_CHUFFY)) {
                func_8080167C_chchuffy(&map_id);
                _glcutDll_entrypoint_24(0x114, -1, 0x35);
                return 1;
            } else if (flag_getValue(FLAG_189_TDL_SCRAT_ON_CHUFFY) && flag_getValue(FLAG_15E_MUMBO_MAGIC_HEAL_SCRAT)) {
                func_8080167C_chchuffy(&map_id);
                _glcutDll_entrypoint_24(0x114, -1, 0x38);
                return 1;
            }
    }

    return 0;
}

void func_808017D4_chchuffy(Actor *actor, s32 state)
{
    ChuffyMem *data;
    u32 cur_state;

    data = actor_getAdditionalMem(actor, 0);

    if (actor->unk70_10 == 5) {
        actor_disableCollision(actor);
    }

    func_80102424(actor, state);
    cur_state = actor->unk70_10;

    switch (cur_state) {
        case 6:
            func_80800EF4_chchuffy(actor);
            data->unk38 = 1.2f;
            break;
        case 8:
            flag_setValue(FLAG2_6E4_TRAIN_ARRIVAL_CALLED_FROM_TIMETABLE, flag_getValue(FLAG2_6B7_TRAIN_CALLED_FROM_TIMETABLE));
            if (flag_getAndSetValue(FLAG2_6B7_TRAIN_CALLED_FROM_TIMETABLE, 0)) {
                _glcutDll_entrypoint_6(map_getCurrent(), 0x72);
            }
            actor->unk74_30 = 0;
            func_80800F54_chchuffy(actor);
            func_808001DC_chchuffy();
            break;
        case 5:
            actor_enableCollision(actor);
            break;
        case 1:
            actor_enableCollision(actor);
    }
}

void func_808018F8_chchuffy(Actor *actor)
{
    s32 station;

    station = func_80800110_chchuffy(4);

    if (flag_getValue(D_8080247C_chchuffy[station][0])) {
        if (func_80800264_chchuffy()) {
            func_808017D4_chchuffy(actor, 6);
        } else {
            func_808017D4_chchuffy(actor, 5);
        }
    } else if (flag_getValue(D_8080247C_chchuffy[station][1])) {
        func_808017D4_chchuffy(actor, 8);
    } else {
        actor_mark_delete(actor);
    }
}

void func_808019A4_chchuffy(Actor *actor, GraphicsBuffers *gfx)
{
    f32 *sub_ptr;
    ChuffyMem *data;
    s32 i;
    f32 vec[3];
    s32 unk_0;
    data = actor_getAdditionalMem(actor, 0);
    ml_vec3f_clear(actor->position);
    if (actor_getAdditionalMem(actor, 1) != 0) {
        unk_0 = _sumumbofx_entrypoint_10(actor_getAdditionalMem(actor, 1));
        modelRender_setEnvColor(unk_0, 255, unk_0, 255);
    }
    actor_draw(actor, gfx);
    sub_ptr = data->unk8;
    func_800DBEFC(actor->unk0->unk4, 7, data->unk14);
    func_800DBEFC(actor->unk0->unk4, 5, sub_ptr);
    func_800DBEFC(actor->unk0->unk4, 8, data->unk20);
    func_800DBEFC(actor->unk0->unk4, 4, data->unk2C);
    func_800DBEFC(actor->unk0->unk4, 10, data->unk4C);
    func_800DBEFC(actor->unk0->unk4, 9, data->unk58);
    if (actor_getAdditionalMem(actor, 1) != 0) {
        _sumumbofx_entrypoint_8(actor_getAdditionalMem(actor, 1), gfx);
    }
    if (((s32) actor->unk70_10) >= 6) {
        func_800E2588(1);
        func_800E2594(gfx, asset_load(data->unk2A8));
        for (i = 0; i < 10; i++) {
            vec[0] = data->scale[i];
            vec[1] = data->scale[i];
            vec[2] = data->scale[i];
            func_800E2720(gfx, data->frame[i], 0, data->out[i], vec, data->timer[i]);
        }

        func_800E2A14(gfx);
    }
}

void func_80801B8C_chchuffy(Actor *actor)
{
    ChuffyMem *data;

    data = actor_getAdditionalMem(actor, 0);
    data->unk1 = 0;
    data->unk3C = 0.0f;
    data->unk4 = 20000.0f;
    data->unk0 = 0;
    data->unk48 = 1.0f;
    func_80800524_chchuffy(actor);
    if (map_getCurrent() == MAP_D7_GGM_TRAIN_STATION) {
        if (func_80800110_chchuffy(0) == -1) {
            if (!flag_getValue(FLAG_095_MUMBO_MAGIC_LEVITATE_CHUFFY_RAISED)) {
                func_808017D4_chchuffy(actor, 1);
            } else {
                func_808017D4_chchuffy(actor, 5);
            }
        } else {
            func_808018F8_chchuffy(actor);
        }
    } else {
        func_808018F8_chchuffy(actor);
    }
    if (!actor->unk64_17) {
        actor_queueSpawnCall(actor, 0);
    }
}

void func_80801C78_chchuffy(Actor *actor)
{
    ChuffyMem *data;
    data = actor_getAdditionalMem(actor, 0);
    if (data->unk0 != 0) {
        sfxsource_freeSfxsourceByIndex(data->unk0);
        data->unk0 = 0;
    }
    if (data->unk1 != 0) {
        sfxsource_freeSfxsourceByIndex(data->unk1);
        data->unk1 = 0;
    }
    if (actor_getAdditionalMem(actor, 1) != 0) {
        _sumumbofx_entrypoint_1(actor, 1);
    }
}

void func_80801CF8_chchuffy(Actor *actor, s32 count)
{
    func_800BBCB8(((ChuffyMem *) actor_getAdditionalMem(actor, 0))->unk2C, 0, 1.0f, count,
                  D_808025A0_chchuffy);
}

void func_80801D3C_chchuffy(Actor *actor, s32 count)
{
    f32 *pos = ((ChuffyMem *) actor_getAdditionalMem(actor, 0))->unk8;
    if (actor->unk7C_12) {
        func_800BBCB8(pos, NULL, 1.0f, count, D_808025E4_chchuffy);
    }
}

void func_80801D94_chchuffy(Actor *actor, s32 count)
{
    // Matching: taking the address of the parameter is needed for the match.
    func_800BBCB8(((ChuffyMem *) actor_getAdditionalMem((*(Actor **) &actor), 0))->unk8, 0, 1.0f, count,
                  D_80802630_chchuffy);
}

void func_80801DDC_chchuffy(Actor *actor)
{
    ChuffyMem *data;

    data = actor_getAdditionalMem(actor, 0);
    if (actor->unk5F == 0)
        actor->unk5F = sfxsource_runCommandList(0, data->unk14, D_8080267C_chchuffy);
    else {
        if (data->unk3C > 2000.0f && actor->unk7C_12) {
            sfxsource_setVolume(actor->unk5F, (s32) data->unk3C);
            sfxsource_runCommandList(actor->unk5F, data->unk14, NULL);
        }
        data->unk3C -= 1000.0f;
    }
}

void func_80801EAC_chchuffy(Actor *actor)
{
    ChuffyMem *data;

    data = actor_getAdditionalMem(actor, 0);
    data->unk0 = _subaddieaudioloop_entrypoint_7(data->unk0, data->unk20, 1, D_80802690_chchuffy,
                                               actor->unk70_0);
}

void func_80801F04_chchuffy(Actor *actor)
{
    ChuffyMem *data;
    data = actor_getAdditionalMem(actor, 0);
    if (data->unk1 == 0) {
        data->unk1 = sfxsource_runCommandList(0, data->unk20, D_808023DC_chchuffy);
    } else {
        sfxsource_setVolume(data->unk1, (s32) data->unk4);
        sfxsource_runCommandList(data->unk1, data->unk20, 0);
    }
}

void func_80801F84_chchuffy(Actor *actor)
{
    ml_vec3f_clear(actor->position);
}

s32 func_80801FA4_chchuffy(Actor *actor, s32 event, s32 info)
{
    s32 model_id;

    switch (event) {
        case EVENT_95_ACTOR_SPAWNED:
            model_id = flag_getValue(FLAG_095_MUMBO_MAGIC_LEVITATE_CHUFFY_RAISED) ? ASSET_87A_MODEL_CHUFFY_CAB_DOOR_RAISED : ASSET_879_MODEL_CHUFFY_CAB_DOOR;
            func_80103140(actor, (u16) model_id, actor->unk0->unk16);
            actor_setCollision(actor, flag_getValue(FLAG_095_MUMBO_MAGIC_LEVITATE_CHUFFY_RAISED));
            break;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            actor->unk74_30 = 0;
            break;
        case EVENT_3E_ACTOR_TOUCHED:
            // Matching: taking the address of the parameter is needed for the match.
            func_80802060_chchuffy(actor, (*(Unk80132ED0 **) &info));
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80802060_chchuffy(Actor *actor, Unk80132ED0 *info)
{
    Prop *prop;
    f32 pos[3];
    f32 dest[3];
    u32 unk_0;
    f32 angles[3];

    unk_0 = info->unk18_5;
    if ((character_isStable(unk_0) != 0) &&
        (character_getFloorMarker(unk_0) == actor->unk0)) {
        character_getCoords(unk_0, pos);
        prop = _gccubesearch_entrypoint_6(D_808026A4_chchuffy, pos);
        if (prop != NULL) {
            _gspropctrl_entrypoint_11(prop, dest);
        } else {
            chchuffy_entrypoint_1(actor->unk3C, dest, angles);
            if (pos[2] < dest[2]) {
                ml_translateAngleDist(dest, actor->rotation[1] - 180.0f,
                              500.0f);
            } else {
                ml_translateAngleDist(dest, actor->rotation[1], 500.0f);
            }
            dest[0] = pos[0];
        }
        func_800F77E8(unk_0, dest);
    }
}

void func_80802164_chchuffy(Actor *actor)
{
    f32 player_pos[3];

    func_8010A654(actor, func_800DB9B0() == 0);
    if (flag_getValue(FLAG_095_MUMBO_MAGIC_LEVITATE_CHUFFY_RAISED)) {
        func_8010D254(player_pos);
        if (ml_vec3f_within_horizontal_distance(player_pos, 130.0f, D_808026AC_chchuffy) &&
            D_808026AC_chchuffy[1] < player_pos[1] && player_pos[1] <= D_808026B8_chchuffy[1]) {
            character_startLadderClimb(character_getActiveIndex(), D_808026AC_chchuffy, D_808026B8_chchuffy, 80.0f, 2, 2,
                          0.0f);
        }
        if (actor->unk64_20 && !activePlayer_includedInTransformMask(1)) {
            func_8008FA94(D_808026C4_chchuffy, D_808026D0_chchuffy);
        }
        if (actor->unk64_19 && !activePlayer_includedInTransformMask(-1)) {
            func_8008FA94(D_808026DC_chchuffy, D_808026E8_chchuffy);
        }
    }
}

ActorData* chchuffy_entrypoint_2(void)
{
    return &D_808026F4_chchuffy;
}
