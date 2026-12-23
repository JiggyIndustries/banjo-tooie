#include "common.h"
#include "core2/hudtimer.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/anim/bonetransformlist.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/musicplayer.h"
#include "core2/actorlist.h"
#include "core2/anctrl.h"
#include "core2/rand.h"
#include "db/skeleton.h"
#include "gs/propctrl.h"
#include "ca/pod.h"
#include "core2/anim/animcache.h"
#include "ba/activeplayer.h"
#include "ba/model.h"
#include "core2/font/print.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/collectable.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "core2/actoranctrl.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actormove.h"
#include "fx/airbub.h"
#include "gc/cubesearch.h"
#include "gc/dialogcamera.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/subgame.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
} FishshootgameData;

#define FISHSHOOTGAME_DATA(a) ((FishshootgameData *) (a)->actorData)

extern f32 mapModel_getWaterSurfaceY(f32 *);
// The additional memory of actor 446.
typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ u8 unk30;
    /* 0x31 */ u8 pad31[1];
    /* 0x32 */ s16 unk32;
    /* 0x34 */ s16 unk34;
    /* 0x36 */ s16 unk36[20][3];
    /* 0xAE */ u8 padAE[2];
    /* 0xB0 */ SubGame unkB0;
} FishshootgameMem;
extern f32 func_800CEA60(s32);
extern void func_8010C788(f32 *, f32, f32, f32);
void func_80800A90_chfishshootgame(Actor *actor, f32 *out_pos);
void func_80800D48_chfishshootgame(Actor *actor);
s32 func_80801110_chfishshootgame(Actor *actor, s32 msg, s32 arg);

void func_8080000C_chfishshootgame(Actor *actor);
void func_80800178_chfishshootgame(Actor *actor);
void func_808001F0_chfishshootgame(Actor *actor);
void func_808002E8_chfishshootgame(Actor *param_0, f32 param_1);
void func_80800320_chfishshootgame(Actor *actor);
void func_808003B0_chfishshootgame(Actor *actor, s32 new_state);
void func_8080076C_chfishshootgame(Actor *param_0, s32 param_1, s32 param_2);
void func_808009C0_chfishshootgame(Actor *param_0);
void func_80800A28_chfishshootgame(Actor *actor);
void func_80800AF0_chfishshootgame(Actor *param_0);
void func_80800B30_chfishshootgame(Actor *actor);
void func_80800C24_chfishshootgame(Actor *param_0);
void func_80800C78_chfishshootgame(Actor *param_0, s32 param_1, f32 param_2);
void func_80801358_chfishshootgame(Actor *param_0);
void func_808013B8_chfishshootgame(Actor *param_0);
void func_80801424_chfishshootgame(Actor *param_0, s32 param_1);
void func_80801568_chfishshootgame(Actor *param_0);
void func_808015DC_chfishshootgame(Actor *param_0);
s32 func_80801768_chfishshootgame(Actor *this, s32 param_1, s32 param_2);

ActorAnimation D_80801840_chfishshootgame[14] = {
    {0.0f, 0, 0},
    {12.0f, ASSET_170_ANIM_CHRIS_P_BACON_IDLE, 0},
    {12.0f, ASSET_170_ANIM_CHRIS_P_BACON_IDLE, 0},
    {4.667f, ASSET_16F_ANIM_CHRIS_P_BACON_DIVE, 2},
    {5.46f, ASSET_16E_ANIM_CHRIS_P_BACON_SWIM, 0},
    {1.2f, ASSET_16D_ANIM_CHRIS_P_BACON_HIT_SHARED, 2},
    {5.46f, ASSET_16E_ANIM_CHRIS_P_BACON_SWIM, 0},
    {1.3f, ASSET_16B_ANIM_CHRIS_P_BACON_DIVE_EXIT, 2},
    {4.0f, ASSET_16C_ANIM_CHRIS_P_BACON_UNKNOWN, 0},
    {4.0f, ASSET_16C_ANIM_CHRIS_P_BACON_UNKNOWN, 0},
    {5.46f, ASSET_16E_ANIM_CHRIS_P_BACON_SWIM, 0},
    {5.46f, ASSET_16E_ANIM_CHRIS_P_BACON_SWIM, 0},
    {5.46f, ASSET_16E_ANIM_CHRIS_P_BACON_SWIM, 0},
    {0.0f, 0, 0},
};
f32 D_808018B0_chfishshootgame[4] = {190.0f, 160.0f, 160.0f, 100.0f};
ActorData D_808018C0_chfishshootgame = {MARKER_158_GENERIC, PROP_1BE_CHRIS_P_BACON, ASSET_6D1_MODEL_CHRIS_P_BACON, 1, D_80801840_chfishshootgame, func_80800D48_chfishshootgame, func_80102EC0,
    actor_draw, 0x1388, 0, 2.0f, 0, 0, {{0, 256}}, func_80800178_chfishshootgame,
    NULL, 0xC8, 0, NULL, actor_new, {{-32768, 1026}}, func_80801110_chfishshootgame,
    NULL};
s16 D_80801908_chfishshootgame[4] = {19, SFX_55B_CHRIS_P_BACON_SPLASH, 27, 0};
s16 D_80801910_chfishshootgame[18] = {29, ASSET_9DB_SPRITE_RIPPLE, 22, 4097, 42, 0, 0, 512, 640, 21, 0, 128, 34, 512, 512, 1536, 1536, 0};
s16 D_80801934_chfishshootgame[34] = {
    29, ASSET_9DA_SPRITE_WATER_DROP, 32, -1, -332, 27, -1300, -1300, 7, 1, 21, 0, 204, 34, 5, 10, 2, 2, 43, 512, 512, 22,
    4096, 45, 400, 700, 11, 100, 120, 0, 0, 7706, 0, 0
};
s16 D_80801978_chfishshootgame[6] = {19, SFX_55A_CHRIS_P_BACON_DIVE, 29, 27, 0, 0};
s16 D_80801984_chfishshootgame[4] = {19, SFX_55E_UNKNOWN, 27, 0};

ActorData* chfishshootgame_entrypoint_0(void)
{
    return &D_808018C0_chfishshootgame;
}
void func_8080000C_chfishshootgame(Actor *actor)
{
    FishshootgameMem *data;
    s32 i;
    Prop *cube_ids[20];

    data = actor_getAdditionalMem(actor, 0);
    _susubgame_entrypoint_11(0);
    if (collectable_isSpawned(JIGGY_21_JRL_CHRIS_P_BACON, TYPE_1_JIGGY) && !_glcutDll_entrypoint_20()) {
        actor_mark_delete(actor);
        return;
    }
    ml_vec3f_copy(data->unk0, actor->position);
    data->unk34 = _gccubesearch_entrypoint_9(PROP_1C0_SPAWN_POINT, cube_ids, 20);
    data->unk32 = -1;
    for (i = 0; i < data->unk34; i++) {
        _gspropctrl_entrypoint_10(cube_ids[i], data->unk36[i]);
    }
    cube_ids[0] = _gccubesearch_entrypoint_0(PROP_1C1_SUBGAME_POINT_UNKNOWN, actor);
    _gspropctrl_entrypoint_11(cube_ids[0], data->unkC);
    data->unk20 = mapModel_getWaterSurfaceY(actor->position);
    data->unk28 =
        _dbskeleton_entrypoint_1(modelbin_getSkeleton(actor_getModel(actor->unk0)));
    data->unk2C = 32000.0f;
    actor_queueSpawnCall(actor, 1);
    _susubgame_entrypoint_0(actor, &data->unkB0, 0);
    _susubgame_entrypoint_12(&data->unkB0, D_808018B0_chfishshootgame);
}

void func_80800178_chfishshootgame(Actor *actor)
{
    FishshootgameMem *data;
    data = actor_getAdditionalMem(actor, 0);
    _susubgame_entrypoint_11(0);
    if (comusic_isTrackQueued(0x53)) {
        func_800FCAE0(0x53, 0, 0xFA0);
        func_800FCA90(0x53);
    }
    if (_susubgame_entrypoint_2(actor, &data->unkB0)) {
        _susubgame_entrypoint_4(actor, &data->unkB0);
    }
}

void func_808001F0_chfishshootgame(Actor *actor)
{
    FishshootgameMem *data;
    f32 splash_pos[3];
    f32 bubble_end[3];
    Emitter *effect;

    data = actor_getAdditionalMem(actor, 0);
    ml_vec3f_copy(splash_pos, actor->position);
    splash_pos[1] = data->unk20;
    func_800BBCB8(splash_pos, 0, 1.0f, 1, D_80801910_chfishshootgame);
    effect = func_800B5BE4(1);
    func_800BA4D0(effect, (s16) splash_pos[1]);
    func_800BA544(effect, _fxsplash_entrypoint_0);
    ml_vec3f_copy(bubble_end, splash_pos);
    bubble_end[1] -= 200.0f;
    func_800BABB8(effect, splash_pos, bubble_end, 1.0f, D_80801934_chfishshootgame);
    _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80801908_chfishshootgame);
}

void func_808002E8_chfishshootgame(Actor *param_0, f32 param_1)
{
    func_800C4B64(param_1);
    _subaddieaudioquick_entrypoint_2(param_0, param_0->position, D_80801978_chfishshootgame);
}

void func_80800320_chfishshootgame(Actor *actor)
{
    FishshootgameMem *data;
    f32 pos[3];
    data = actor_getAdditionalMem(actor, 0);
    ml_vec3f_copy(pos, actor->position);
    pos[1] -= 100.0f;
    collectable_spawnItem(JIGGY_21_JRL_CHRIS_P_BACON, TYPE_1_JIGGY, actor->position, 4, actor->unk0);
    _susubgame_entrypoint_6(actor, &data->unkB0, 0, 0x2090, 0);
}

void func_808003B0_chfishshootgame(Actor *actor, s32 new_state)
{
    extern s16 D_80801984_chfishshootgame[4];

    FishshootgameMem *data;
    s32 dialog_id;
    s32 local_2;
    f32 cam_pos[4];
    s32 current_state;
    Actor *temp;

    data = actor_getAdditionalMem(actor, 0);
    dialog_id = 0;
    local_2 = 0;
    current_state = actor->unk70_10;

    if (new_state == current_state) {
        return;
    }

    switch (new_state) {
        case 13:
            _susubgame_entrypoint_4(actor, &data->unkB0);

            func_808002E8_chfishshootgame(actor, 0.8f);

            actor_mark_delete(actor);

            actorMarker_mark_delete(actor->unk3C);
            return;

        case 2:
            if (current_state != 1) {
                _susubgame_entrypoint_5(actor, &data->unkB0, 3, 1, 0);
                dialog_id = ASSET_FEF_DIALOG_CHRIS_P_BACON_LOSE;
            }
            break;

        case 10:
            data->unk18 = 0.0f;
            data->unk1C = 0.05f;
            data->unk30 = 0;

            flag_setValue(JRL_TEMPLE_OF_FISHES_SPECIFIC_FLAG_0_FISH_ATTACK_ENDED, 0);
            break;

        case 12:
            if (current_state == 4) {
                comusic_playTrack(0x16);
                func_800FCAE0(0x53, 0, 0xFA0);
                func_800FCA90(0x53);
                flag_setValue(JRL_TEMPLE_OF_FISHES_SPECIFIC_FLAG_0_FISH_ATTACK_ENDED, 1);

                dialog_id = ASSET_1024_DIALOG_CHRIS_P_BACON_FILMING_COMPLETE;

                _susubgame_entrypoint_5(actor, &data->unkB0, 3, 1, 0);

                func_80800A90_chfishshootgame(actor, cam_pos);

                cam_pos[1] -= 60.0f;
                _gcdialogcamera_entrypoint_4(cam_pos);
            } else {
                dialog_id = ASSET_1023_DIALOG_CHRIS_P_BACON_FISH_ATTACK_START;

                func_808002E8_chfishshootgame(actor, 1.2f);

                _susubgame_entrypoint_5(actor, &data->unkB0, 5, 1, 0);
            }
            break;

        case 11:
            _susubgame_entrypoint_6(actor, &data->unkB0, 0xB, 0x2090, 0);

            flag_setValue(JRL_TEMPLE_OF_FISHES_SPECIFIC_FLAG_0_FISH_ATTACK_ENDED, 1);
            break;

        case 4:
            _susubgame_entrypoint_4(actor, &data->unkB0);

            actor->unk58 = 0.0f;

            func_800CE8D8(0, 60.0f, 0x3C);

            func_800CE88C(0, 1);
            comusic_playTrack(0x53);
            break;

        case 5:
            func_800CE88C(0, 0);

            _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                             D_80801984_chfishshootgame);

            data->unk30 = 1;
            local_2 = 1;
            break;

        case 7:
            local_2 = 1;
            func_808001F0_chfishshootgame(actor);
            break;

        case 3:
            func_808002E8_chfishshootgame(actor, 1.0f);
            break;

        case 6:
            data->unk1C = 0.1f;

            if (data->unk18 < 0.5f) {
                data->unk18 = 1.0f - data->unk18;
            }
            break;

        case 8:
            dialog_id = ASSET_FEE_DIALOG_CHRIS_P_BACON_COMPLETE;

            _susubgame_entrypoint_5(actor, &data->unkB0, 3, 1, 0);
            break;

        case 9:
            data->unk18 = 0.5f;
            data->unkC[1] = data->unk0[1];
            data->unk0[1] += 900.0f;
            data->unk1C = 0.1f;

            _susubgame_entrypoint_6(actor, &data->unkB0, 4, 0x2090, 0);
    }

    func_80102424(actor, new_state);

    temp = actorList_getFromMarker(actor->unk3C);

    func_80102424(temp, new_state);

    if (dialog_id != 0) {
        if (func_80090270() == 0) {
            _subaddiedialog_entrypoint_11(actor->unk0, dialog_id, 0xA,
                                          actor->position, ZOOMBOX_SPRITE_63_CHRIS_P_BACON);
        }
    }

    if (local_2 != 0) {
        flag_setValueTrue(JRL_TEMPLE_OF_FISHES_SPECIFIC_FLAG_0_FISH_ATTACK_ENDED);
    }
}

void func_8080076C_chfishshootgame(Actor *param_0, s32 param_1, s32 param_2)
{
    s32 local_c[1];
    struct {
        s32 b;
    } s;
    s32 local_a[1];
    FishshootgameMem *rec;
    intptr_t x;
    SubGame *q[1];

    local_a[0] = 0xE;
    local_c[0] = 0;
    s.b = 0;
    rec = actor_getAdditionalMem(param_0, 0);
    // Dialog callback: maps dialog ids to follow-up dialogs and state changes.
    switch (param_1) {
        case ASSET_FEC_DIALOG_CHRIS_P_BACON_FIRST_MEET:
            s.b = ASSET_105E_DIALOG_CHRIS_P_BACON_PROTECT_QUESTION;
            local_a[0] = 0x4E;
            x = local_c[0];
            break;
        case ASSET_105E_DIALOG_CHRIS_P_BACON_PROTECT_QUESTION:
            flag_setValueTrue(FLAG_449_DIALOG_JRL_CHRIS_P_BACON);
        case ASSET_FED_DIALOG_CHRIS_P_BACON_REMINDER:
            s.b = (param_2 == 1) ? ASSET_1025_DIALOG_CHRIS_P_BACON_ACCEPTED : ASSET_1026_DIALOG_CHRIS_P_BACON_DECLINED;
            x = local_c[0];
            break;
        case ASSET_FEE_DIALOG_CHRIS_P_BACON_COMPLETE:
            func_80800320_chfishshootgame(param_0);
            x = local_c[0];
            break;
        case ASSET_FEF_DIALOG_CHRIS_P_BACON_LOSE:
            _susubgame_entrypoint_5(param_0, &rec->unkB0, 5, 1, 0);
            s.b = ASSET_105F_DIALOG_CHRIS_P_BACON_RETRY;
            local_a[0] = 0x4E;
            x = local_c[0];
            break;
        case ASSET_105F_DIALOG_CHRIS_P_BACON_RETRY:
            if (param_2 == 1) {
                s.b = ASSET_1025_DIALOG_CHRIS_P_BACON_ACCEPTED;
            } else {
                s.b = ASSET_1026_DIALOG_CHRIS_P_BACON_DECLINED;
            }
            local_a[0] = 0xE;
            x = local_c[0];
            break;
        case ASSET_FF0_DIALOG_CHRIS_P_BACON_LEAVE:
            local_c[0] = 9;
            x = 9;
            break;
        case ASSET_1023_DIALOG_CHRIS_P_BACON_FISH_ATTACK_START:
            local_c[0] = 4;
            x = 4;
            break;
        case ASSET_1024_DIALOG_CHRIS_P_BACON_FILMING_COMPLETE:
            local_c[0] = 0xB;
            x = 0xB;
            break;
        case ASSET_1025_DIALOG_CHRIS_P_BACON_ACCEPTED:
            if (_susubgame_entrypoint_2(param_0, q[0] = &rec->unkB0) != 0) {
                x = (intptr_t) q[0];
                _susubgame_entrypoint_4(param_0, (SubGame *) x);
            }
            local_c[0] = 3;
            x = 3;
            break;
        case ASSET_1026_DIALOG_CHRIS_P_BACON_DECLINED:
            if (_susubgame_entrypoint_2(param_0, q[0] = &rec->unkB0) != 0) {
                x = (intptr_t) q[0];
                _susubgame_entrypoint_4(param_0, (SubGame *) x);
            }
        case ASSET_1060_DIALOG_CHRIS_P_BACON_REFUSE:
            x = 1;
            break;
        default:
            x = local_c[0];
    }
    if (x != 0) {
        func_808003B0_chfishshootgame(param_0, x);
    }
    if (s.b != 0) {
        _subaddiedialog_entrypoint_11(param_0->unk0, s.b, local_a[0], param_0->position, ZOOMBOX_SPRITE_63_CHRIS_P_BACON);
    }
}

void func_808009C0_chfishshootgame(Actor *param_0)
{
    static subaddiedialog_UnkStruct0 D_8080198C_chfishshootgame = {
        0x449, 0x258, 0xFEC, 0xFED, 0x1, 0x1060, 0x0, ZOOMBOX_SPRITE_63_CHRIS_P_BACON, 0x2, 0xA, 0xE, 0x28, 0x2};
    if (flag_getValue(FLAG_449_DIALOG_JRL_CHRIS_P_BACON) != 0) {
        D_8080198C_chfishshootgame.unk14 = D_8080198C_chfishshootgame.unk14 | 0x42;
    } else {
        D_8080198C_chfishshootgame.unk14 = D_8080198C_chfishshootgame.unk14 & 0xFFBF;
    }
    _subaddiedialog_entrypoint_7(param_0, param_0->position, &D_8080198C_chfishshootgame);
}

s16 D_808019A8_chfishshootgame[8] = {518, 19, SFX_516_UNKNOWN, 22, 20000, 27, 0, 0};
f32 D_808019B8_chfishshootgame[4] = {0.16f, 0.28f, 0.4f, -1.0f};
s16 D_808019C8_chfishshootgame[4] = {19, SFX_55F_CHRIS_P_BACON_TALK, 0, 0};
ActorAnimation D_808019D0_chfishshootgame[6] = {
    {0.0f, 0, 0},
    {1.0f, ASSET_1C2_ANIM_TEMPLE_OF_FISHES_FISH_SWIM, 0},
    {0.61f, ASSET_1C2_ANIM_TEMPLE_OF_FISHES_FISH_SWIM, 0},
    {0.61f, ASSET_1C3_ANIM_TEMPLE_OF_FISHES_FISH_ATTACK, 2},
    {2.16f, ASSET_1C4_ANIM_TEMPLE_OF_FISHES_FISH_DIE, 2},
    {1.0f, ASSET_1C2_ANIM_TEMPLE_OF_FISHES_FISH_SWIM, 0},
};
ActorData D_80801A00_chfishshootgame = {MARKER_1C8_JRL_TEMPLE_OF_FISHES_FISH, PROP_1BF_JRL_TEMPLE_OF_FISHES_FISH, ASSET_6DE_MODEL_JRL_TEMPLE_OF_FISHES_FISH, 1, D_808019D0_chfishshootgame, func_808015DC_chfishshootgame, func_80102EC0,
    actor_draw, 0x1388, 0, 3.0f, 0, 0, {{0, 268}}, NULL, func_80108ED0, 0, 0,
    func_80801568_chfishshootgame, actor_new, {{-32736, 0}}, func_80801768_chfishshootgame,
    NULL};
s16 D_80801A48_chfishshootgame[14] = {44, -40, -40, -40, 40, 40, 40, 34, 12, 23, 12, 23, 5146, 0};
s16 D_80801A64_chfishshootgame[4] = {19, SFX_55D_TEMPLE_OF_FISHES_FISH_APPEAR, 27, 0};
s16 D_80801A6C_chfishshootgame[4] = {19, SFX_55C_TEMPLE_OF_FISHES_FISH_DIE, 27, 0};
s16 D_80801A74_chfishshootgame[4] = {19, SFX_49C_CROC_BITE, 27, 0};
ActorData D_80801A7C_chfishshootgame = {MARKER_158_GENERIC, PROP_1D0_CHRIS_P_BACON_AIR_HOSE, ASSET_6F3_MODEL_CHRIS_P_BACON_AIR_HOSE, 1, D_80801840_chfishshootgame, func_80102EC0, func_80102EC0, actor_draw,
    0x1388, 0, 0.0f, 0, 0, {{0, 1028}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768,
    2}}, NULL, NULL};

void func_80800A28_chfishshootgame(Actor *actor)
{
    s32 pad0;
    BoneTransformList *local_0;
    FishshootgameMem *data;
    f32 local_2[3];

    local_0 = func_8008C27C(func_8008AEDC(func_80104248(actor)));
    data = actor_getAdditionalMem(actor, 0);
    boneTransformList_getBoneTranslation(local_0, 0x5D, local_2);
    data->unk24 = data->unk28 * local_2[1];
}

void func_80800A90_chfishshootgame(Actor *actor, f32 *out_pos)
{
    FishshootgameMem *data;
    data = actor_getAdditionalMem(actor, 0);
    ml_vec3f_copy(out_pos, actor->position);
    out_pos[1] += data->unk24 + 60.0f;
}

void func_80800AF0_chfishshootgame(Actor *param_0)
{
    Actor *temp;
    temp = func_80108528(PROP_1D0_CHRIS_P_BACON_AIR_HOSE, param_0->position, 0, &param_0);
    param_0->unk3C = temp->unk0;
}

// Spawns a fish target (actor 0x1BF) at a spawn point with randomized height.
void func_80800B30_chfishshootgame(Actor *actor)
{
    f32 spawn_pos[3];
    Actor *fish;
    FishshootgameMem *data;

    data = actor_getAdditionalMem(actor, 0);
    ml_vec3s_to_vec3f(spawn_pos, data->unk36[data->unk32]);
    spawn_pos[1] = actor->position[1] + rand_fBounded(-200.0f, 0.0f);
    if (spawn_pos[1] < data->unkC[1]) {
        spawn_pos[1] = data->unkC[1];
    } else if (data->unk0[1] < spawn_pos[1]) {
        spawn_pos[1] = data->unk0[1];
    }
    fish = func_80108528(PROP_1BF_JRL_TEMPLE_OF_FISHES_FISH, spawn_pos, 0, &actor);
    fish->unk3C = actor->unk0;
    fish->unk58 = data->unk18 * 100.0f + 100.0f;
    fish->unk50 = data->unk20;
}

void func_80800C24_chfishshootgame(Actor *param_0)
{
    if (param_0->unk5F == 0) {
        param_0->unk5F = sfxsource_runCommandList(0, NULL, D_808019A8_chfishshootgame);
    }
    sfxsource_runCommandList(param_0->unk5F, NULL, NULL);
}

void func_80800C78_chfishshootgame(Actor *param_0, s32 param_1, f32 param_2)
{
    FishshootgameMem *local_0;
    f32 local_1;
    f32 local_2;
    f32 local_3;

    local_0 = actor_getAdditionalMem(param_0, 0);
    local_0->unk18 += local_0->unk1C * time_getDelta();
    local_1 = local_0->unk18;
    if (param_2 < local_1) {
        local_0->unk18 = param_2;
        func_808003B0_chfishshootgame(param_0, param_1);
        local_1 = local_0->unk18;
    }
    if (local_1 > 0.5f)
        local_2 = 1.0f - local_1;
    else
        local_2 = local_1;
    local_3 = local_0->unk0[1];
    param_0->position[1] = (local_0->unkC[1] - local_3) * (2.0f * local_2) + local_3;
    func_80800C24_chfishshootgame(param_0);
}

void func_80800D48_chfishshootgame(Actor *actor)
{
    f32 time_left;
    f32 dt;
    f32 target_pos[3];
    f32 cam_pos[3];
    FishshootgameMem *rec;
    s32 spawn_idx;

    rec = actor_getAdditionalMem(actor, 0);
    dt = time_getDelta();
    func_80800A28_chfishshootgame(actor);
    func_80800A90_chfishshootgame(actor, target_pos);
    target_pos[1] -= 60.0f;
    ml_vec3f_assign_value(cam_pos, target_pos[0] - 1.0f, target_pos[1], target_pos[2] - 17.0f);
    func_8010C788(cam_pos, 340.0f, 0.0f, 160.0f);
    target_pos[1] += 340.0f;
    func_8008FB10(target_pos, 2500.0f, 0.0f, 10.0f);
    // Per-state update of Chris P. Bacon.
    switch (actor->unk70_10) {
        case 1:
            func_808009C0_chfishshootgame(actor);
            break;
        case 4:
            if (func_800CEAD0(0)) {
                func_808003B0_chfishshootgame(actor, 0xC);
                break;
            }
            actor->unk58 = actor->unk58 - dt;
            if (actor->unk58 < 0.0f) {
                do {
                    spawn_idx = rand_iBounded(0, rec->unk34);
                } while (spawn_idx == rec->unk32);
                rec->unk32 = spawn_idx;
                actor_queueSpawnCall(actor, 0);
                time_left = func_800CEA60(0);
                actor->unk58 = (1.0f - time_left / 60.0f) * -1.5f + 4.0f;
            }
            break;
        case 5:
            if (func_80101E14(actor, 0.999f)) {
                comusic_playTrack(0x17);
                func_800FCAE0(0x53, 0, 0xFA0);
                func_800FCA90(0x53);
                func_808003B0_chfishshootgame(actor, 6);
            }
            break;
        case 6:
        case 11:
            func_80800C78_chfishshootgame(actor, 7, 1.0f);
            break;
        case 9:
            func_80800C78_chfishshootgame(actor, 0xD, 1.0f);
        case 8:
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_808019C8_chfishshootgame,
                                             D_808019B8_chfishshootgame);
            break;
        case 3:
            if (func_80101E14(actor, 0.02f)) {
                func_808001F0_chfishshootgame(actor);
            }
            if (func_80101E14(actor, 0.8f)) {
                func_808002E8_chfishshootgame(actor, 1.1f);
            }
            if (func_80101F24(actor) > 0.2f && func_80101F24(actor) < 0.8f) {
                func_80800C24_chfishshootgame(actor);
            }
            if (func_80101E14(actor, 0.999f)) {
                func_808003B0_chfishshootgame(actor, 0xA);
            }
            break;
        case 10:
            func_80800C78_chfishshootgame(actor, 0xC, 0.5f);
            break;
        case 7:
            if (func_80101F24(actor) < 0.8f) {
                func_80800C24_chfishshootgame(actor);
            }
            if (func_80101E14(actor, 0.9f)) {
                func_808002E8_chfishshootgame(actor, 1.0f);
            }
            if (func_80101E14(actor, 0.999f)) {
                func_808003B0_chfishshootgame(actor, rec->unk30 ? 2 : 8);
            }
    }
    if (actor->unk3C) {
        ml_vec3f_copy(actorList_getFromMarker(actor->unk3C)->position, actor->position);
    }
}

s32 func_80801110_chfishshootgame(Actor *actor, s32 msg, s32 arg)
{
    FishshootgameMem *data;
    f32 local_1[3];
    FishshootgameMem *local_2;
    ActorMarker *local_3;
    data = actor_getAdditionalMem(actor, 0);
    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            func_8080000C_chfishshootgame(actor);
            if (_glcutDll_entrypoint_20())
                func_80102424(actor, 8);
            break;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            if (arg) {
                if (arg == 1)
                    func_80800AF0_chfishshootgame(actor);
            } else
                func_80800B30_chfishshootgame(actor);
            break;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_8080076C_chfishshootgame(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            break;
        case EVENT_0E_CAMERA_UPDATE:
            if (arg == 0) {
                local_2 = actor_getAdditionalMem(actor, 0);
                local_3 = collectable_getMarkerForJiggy(JIGGY_21_JRL_CHRIS_P_BACON, TYPE_1_JIGGY);
                if (local_3) {
                    ml_vec3f_copy(local_1, actorList_getFromMarker(local_3)->position);
                    if (local_1[1] < local_2->unk2C)
                        local_2->unk2C = local_1[1];
                    local_1[1] = local_2->unk2C;
                } else
                    ml_vec3f_copy(local_1, actor->position);
                _capod_entrypoint_19(local_1);
                return 3;
            }
            func_80800A90_chfishshootgame(actor, local_1);
            _capod_entrypoint_19(local_1);
            return 3;
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (!arg) {
                _susubgame_entrypoint_5(actor, &data->unkB0, 3, 1, 0);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_FF0_DIALOG_CHRIS_P_BACON_LEAVE, 0xE, actor->position, ZOOMBOX_SPRITE_63_CHRIS_P_BACON);
                return 4;
            }
            return 3;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_808018B0_chfishshootgame, actor->scale);
            break;
        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return _susubgame_entrypoint_3(actor, &data->unkB0, arg & 0xFFFF,
                                           (arg & 0xFFFF0000) >> 16);
        default:
            return 0;
    }
    return 1;
}

ActorData* chfishshootgame_entrypoint_1(void)
{
    return &D_80801A00_chfishshootgame;
}
void func_80801358_chfishshootgame(Actor *param_0)
{
    f32 local_0[2];
    func_80800A90_chfishshootgame(actorList_getFromMarker(param_0->unk3C),
                                  FISHSHOOTGAME_DATA(param_0)->unk0);
    func_800F18FC(param_0->position, FISHSHOOTGAME_DATA(param_0)->unk0, local_0);
    param_0->rotation[1] = local_0[1];
    param_0->rotation[0] = -local_0[0];
}

void func_808013B8_chfishshootgame(Actor *param_0)
{
    FISHSHOOTGAME_DATA(param_0)->unkC = param_0->unk58 * time_getDelta();
    func_8010B990(param_0, 0x100008);
    if (param_0->unk50 < param_0->position[1] + 40.0f) {
        param_0->position[1] = param_0->unk50 - 40.0f;
    }
}

void func_80801424_chfishshootgame(Actor *param_0, s32 param_1)
{
    s32 flag;
    f32 *s0;
    // Matching: empty block steers IDO's register allocation.
    if (1) {
    }

    flag = 0;
    if (param_1 == (param_0)->unk70_10) {
        return;
    }
    switch (param_1) {
        case 1:
            s0 = param_0->position;
            func_800BABB8(_fxairbub_entrypoint_1(s0, 40.0f, param_0->unk50, 4.0f), s0, NULL,
                          1.0f, D_80801A48_chfishshootgame);
            _subaddieaudioquick_entrypoint_2(param_0, s0, D_80801A64_chfishshootgame);
        case 3:
            break;
        case 4:
            s0 = param_0->position;
            func_800BABB8(_fxairbub_entrypoint_1(s0, 30.0f, param_0->unk50, 4.0f), s0, NULL,
                          1.0f, D_80801A48_chfishshootgame);
            _subaddieaudioquick_entrypoint_2(param_0, s0, D_80801A6C_chfishshootgame);
            flag = 1;
            break;
        case 5:
            flag = 1;
            _subaddiefade_entrypoint_3(param_0);
    }
    func_80102424(param_0, param_1);
    if (flag != 0) {
        actor_disableCollision(param_0);
    }
}

void func_80801568_chfishshootgame(Actor *param_0)
{
    param_0->scale = 0.3f;
    if (param_0->unk58 < 100.0f) {
        param_0->unk58 = rand_fBounded(100.0f, 200.0f);
    }
    func_80801358_chfishshootgame(param_0);
    param_0->unk70_10 = 0;
    func_80801424_chfishshootgame(param_0, 1);
}

void func_808015DC_chfishshootgame(Actor *param_0)
{
    f32 local_0;
    switch (param_0->unk70_10) {
        case 1:
            func_80101FDC(param_0, 2);
            return;
        case 2:
            func_80801358_chfishshootgame(param_0);
            func_808013B8_chfishshootgame(param_0);
            if (flag_getValue(JRL_TEMPLE_OF_FISHES_SPECIFIC_FLAG_0_FISH_ATTACK_ENDED)) {
                func_80801424_chfishshootgame(param_0, 5);
                return;
            }
            if (ml_vec3f_distance(param_0->position, FISHSHOOTGAME_DATA(param_0)->unk0) < 100.0f) {
                func_80801424_chfishshootgame(param_0, 3);
            }
            return;
        case 4:
            local_0 = param_0->rotation[0];
            if (param_0->rotation[0] != 0.0f) {
                param_0->rotation[0] = local_0 * 0.75f;
            }
            if (func_80101E14(param_0, 0.999f)) {
                _subaddiefade_entrypoint_3(param_0);
            }
            break;
        case 3:
            if (func_80101E14(param_0, 0.54f)) {
                func_808003B0_chfishshootgame(actorList_getFromMarker(param_0->unk3C), 5);
                _subaddieaudioquick_entrypoint_2(param_0, param_0->position,
                                                 D_80801A74_chfishshootgame);
                actor_disableCollision(param_0);
            }
            if (func_80101E14(param_0, 0.999f)) {
                _subaddiefade_entrypoint_3(param_0);
            }
    }
}

s32 func_80801768_chfishshootgame(Actor *this, s32 param_1, s32 param_2)
{
    if (param_1 == EVENT_40_ACTOR_KILLED) {
        func_80801424_chfishshootgame(this, 4);
        return 1;
    } else {
        return 0;
    }
}

ActorData* chfishshootgame_entrypoint_2(void)
{
    return &D_80801A7C_chfishshootgame;
}
