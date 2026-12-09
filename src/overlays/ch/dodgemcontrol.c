#include "common.h"
#include "core2/hudtimer.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"
#include "core2/musicplayer.h"
#include "core2/theme.h"
#include "core2/actorlist.h"
#include "core2/anctrl.h"
#include "core2/rand.h"
#include "gc/statusDll.h"
#include "ca/pod.h"
#include "ch/introtext.h"
#include "core1/bamotor.h"
#include "ba/activeplayer.h"
#include "core2/1E7EDB0.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/map/mapModel.h"
#include "core2/sfx/source.h"
#include "core2/vtx/gclights.h"
#include "core2/collectable.h"
#include "core2/minigamerecords.h"
#include "core2/huditem.h"
#include "core2/model/modelRender.h"
#include "core2/map/gsworld.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/actormodel.h"
#include "core2/actoranctrl.h"
#include "core2/actorspawn.h"
#include "core2/sfxchannel.h"
#include "gc/goto.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "ch/scorepoints.h"
#include "su/baddiemulti.h"
#include "su/multiscore.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} DodgemcontrolData;

#define DODGEMCONTROL_DATA(a) ((DodgemcontrolData *) (a)->actorData)

// The additional memory of actor 774.
typedef struct {
    /* 0x00 */ Unk80132ED0 *unk0[4];
    /* 0x10 */ s32 unk10[4];
    /* 0x20 */ s32 unk20[4];
    /* 0x30 */ u8 unk30[4];
    /* 0x34 */ f32 unk34[10][3];
    /* 0xAC */ u8 unkAC[10];
    /* 0xB6 */ u8 unkB6[10];
    /* 0xC0 */ u8 unkC0;
    /* 0xC1 */ u8 unkC1;
    /* 0xC2 */ u8 unkC2;
    /* 0xC3 */ u8 unkC3;
    /* 0xC4 */ u8 unkC4;
    /* 0xC5 */ u8 unkC5;
    /* 0xC6 */ u8 unkC6;
    /* 0xC7 */ u8 padC7[1];
} DodgemControlMem;

// The additional memory of actor 773.
typedef struct {
    /* 0x00 */ f32 vel[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
} DodgemCarMem;

typedef struct {
    s32 value[3];
} DodgemColor;
typedef struct {
    f32 local_0[4][3];
} DodgemPositions;
extern int func_800CEB54(s32, f32);
extern s32 _subaddiejoy_entrypoint_2(Actor *, s32, f32 *);
void func_80801928_chdodgemcontrol(Actor *actor, s32 index);
void func_808019C4_chdodgemcontrol(Actor *actor, s32 arg);
void func_80801A3C_chdodgemcontrol(Actor *actor, s32 index, s32 arg);
void func_808042A4_chdodgemcontrol(Unk80132ED0 *param_0, s32 param_1);
void func_80803200_chdodgemcontrol(Actor *param_0);
void func_8080349C_chdodgemcontrol(Actor *param_0);
void func_808037C8_chdodgemcontrol(Actor *param_0);
void func_808039B8_chdodgemcontrol(Actor *param_0);
void func_8080476C_chdodgemcontrol(Actor *param_0);
void func_80800CA0_chdodgemcontrol(Actor *param_0);
void func_80800FC4_chdodgemcontrol(Actor *param_0, s32 param_1, s32 param_2);
void func_8080160C_chdodgemcontrol(Actor *param_0);
void func_808017F0_chdodgemcontrol(Actor *actor);
Actor *func_80801844_chdodgemcontrol(Actor *param_0);
void func_80801A8C_chdodgemcontrol(Actor *param_0, s32 param_1);
void func_8080422C_chdodgemcontrol(Actor *param_0, s32 param_1);
f32 func_8080458C_chdodgemcontrol(Actor *param_0);
f32 func_8080460C_chdodgemcontrol(Actor *param_0);
f32 func_808046EC_chdodgemcontrol(Actor *param_0);

void func_8080010C_chdodgemcontrol(Actor *this);
void func_808015E8_chdodgemcontrol(Actor *actor);
void func_808013D0_chdodgemcontrol(Actor *actor);
s32 func_80800938_chdodgemcontrol(Actor *actor, s32 msg, s32 msg_data);
void func_80801C60_chdodgemcontrol(Actor *light);
void func_80801F00_chdodgemcontrol(Actor *light);
void func_80801F2C_chdodgemcontrol(Actor *light);
void func_80802D04_chdodgemcontrol(Actor *param_0);
void func_8080455C_chdodgemcontrol(Actor *param_0);
void func_8080440C_chdodgemcontrol(Actor *param_0);
s32 func_8080207C_chdodgemcontrol(Actor *car, s32 msg, s32 msg_data);

s32 D_80804D00_chdodgemcontrol[4] = {0x2, 0x3, 0x4, 0x4};
s16 D_80804D10_chdodgemcontrol[8] = {19, SFX_516_UNKNOWN, 22, 500, 1, 3500, 5000, 0};
s16 D_80804D20_chdodgemcontrol[10] = {19, SFX_54C_DODGEM_POINT_LOSE, 13, 243, 268, 24, 1, 3500, 5000, 0};
s16 D_80804D34_chdodgemcontrol[10] = {19, SFX_54B_DODGEM_POINT_GAIN, 13, 243, 268, 24, 1, 3500, 5000, 0};
s16 D_80804D48_chdodgemcontrol[10] = {19, SFX_661_UNKNOWN, 10, 184, 22, 18000, 1, 3500, 5000, 0};
s16 D_80804D5C_chdodgemcontrol[12] = {19, SFX_519_UNKNOWN, 13, 243, 268, 22, 18000, 1, 3500, 5000, 0, 0};
s16 D_80804D74_chdodgemcontrol[12] = {19, SFX_62B_UNKNOWN, 13, 204, 230, 22, 18000, 1, 3500, 5000, 0, 0};
s16 D_80804D8C_chdodgemcontrol[12] = {19, SFX_4B6_UNKNOWN, 13, 204, 230, 22, 18000, 1, 3500, 5000, 0, 0};
s16 D_80804DA4_chdodgemcontrol[8] = {19, SFX_515_DODGEM_CAR_UNKNOWN, 30, 1, 3500, 5000, 0, 0};
ActorData D_80804DB4_chdodgemcontrol = {MARKER_2CB_DODGEM_CONTROLLER, PROP_306_DODGEM_CONTROLLER, 0, 1, NULL, func_8080010C_chdodgemcontrol, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 4}}, func_808015E8_chdodgemcontrol, NULL, 0xC8, 0, func_808013D0_chdodgemcontrol,
    actor_new, {{-32768, 1538}}, func_80800938_chdodgemcontrol, NULL};

ActorData* chdodgemcontrol_entrypoint_0(void)
{
    return &D_80804DB4_chdodgemcontrol;
}
Actor *func_8080000C_chdodgemcontrol(Actor *actor, s32 index)
{
    return actorList_getFromMarker(((DodgemControlMem *) actor_getAdditionalMem(actor, 0))->unk0[index]);
}

// Dodgem car: drive physics, wall bounces, AI steering, animations, player riding.
// Sets the player's ride position/rotation relative to the actor.
void func_80800044_chdodgemcontrol(Actor *actor)
{
    f32 offset[3];
    f32 rot[3];

    ml_vec3f_assign_value(offset, 0.0f, 20.0f, 5.0f);
    ml_vec3f_yaw_rotate_copy(offset, offset, actor->rotation[1]);
    ml_vec3f_add(offset, actor->position);
    ml_vec3f_copy(rot, actor->rotation);
    func_800906B0(offset);
    activePlayer_setRotation(rot);
}

void func_808000B8_chdodgemcontrol(s32 index)
{
    s32 table[4] = {0x77, 0x78, 0x7A, 0x79};
    func_800904C8(table[index]);
}

Vec3f D_80804E0C_chdodgemcontrol = {{0.0f, 0.0f, 0.0f}};

void func_8080010C_chdodgemcontrol(Actor *this)
{
    DodgemControlMem *local;
    s32 i;
    s32 alive;
    s32 j;
    s32 cnt;

    local = actor_getAdditionalMem(this, 0);
    switch ((s32) this->unk70_10) {
        case 1:
            func_8080160C_chdodgemcontrol(this);
        case 2:
            break;
        case 3:
            func_80801A8C_chdodgemcontrol(this, 0);
            if (!func_800CEB54(0, 6.0f) && func_800CEAD0(0)) {
                func_80800CA0_chdodgemcontrol(this);
            }
            alive = 0;
            // Matching: empty block steers IDO's register allocation.
            if (0) {
            }
            for (i = 0; i < local->unkC5; i++) {
                switch (local->unkAC[i]) {
                    case 1:
                        cnt = local->unkC2;
                        for (j = 0; j < cnt; j++) {
                            if (ml_vec3f_distance_sq(func_8080000C_chdodgemcontrol(this, j)->position,
                                              local->unk34[i]) < 22500.0f) {
                                switch (this->unk79_4) {
                                    case 0:
                                    case 1:
                                    case 2:
                                        if (j != 0) {
                                            local->unkAC[i] = 3;
                                            break;
                                        }
                                    case 3:
                                        _chscorepoints_entrypoint_2(local->unkB6[i] + 1, 0,
                                                                    local->unk34[i], 1);
                                        func_80800FC4_chdodgemcontrol(this, j, local->unkB6[i] + 1);
                                        local->unkAC[i] = 2;
                                }
                            }
                        }
                        break;
                    case 0:
                        alive = 1;
                }
            }
            if (alive) {
                actor_queueSpawnCall(this, -1);
            }
            break;
        case 4:
            func_80801A8C_chdodgemcontrol(this, 1);
    }
}

s32 func_80800350_chdodgemcontrol(void)
{
    f32 roll = rand_f();

    if (roll < 0.5f) {
        return 0;
    }
    if (roll < 0.8333333135f) {
        return 1;
    }
    return 2;
}

void func_808003B0_chdodgemcontrol(f32 *pos)
{
    pos[0] = rand_fBounded(-645.0f, 645.0f);
    pos[1] = 0.0f;
    pos[2] = rand_fBounded(-645.0f, 645.0f);
}

s32 func_8080040C_chdodgemcontrol(Actor *actor, f32 *pos, s32 skip_index)
{
    DodgemControlMem *data;
    s32 i;

    data = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < data->unkC5; i++) {
        if (i != skip_index && data->unkAC[i] == 1 &&
            ml_vec3f_distance_sq(data->unk34[i], pos) < 40000.0f)
            return 0;
    }
    return 1;
}

void func_808004E4_chdodgemcontrol(Actor *actor, s32 index)
{
    DodgemControlMem *data;
    f32 pos[3];
    Actor *light;
    s32 flag;

    light = spawn_child_actor(PROP_37F_DODGEM_TWINKLY, &actor);
    data = actor_getAdditionalMem(actor, 0);
    light->unk3C = actor->unk0;
    data->unkAC[index] = 1;
    data->unkB6[index] = func_80800350_chdodgemcontrol();
    (light)->unk6C_0 = index;
    // Matching: extra temporary and if (1) shape the code.
    flag = 1;
    if (1) {
        if (flag) {
            do {
                func_808003B0_chdodgemcontrol(pos);
            } while (func_8080040C_chdodgemcontrol(actor, pos, index) == 0);
        }
    }
    ml_vec3f_copy(light->position, pos);
    ml_vec3f_copy(data->unk34[index], light->position);
}

int func_808005CC_chdodgemcontrol(s32 mode)
{
    switch (mode) {
        case 0:
            return 0x2D;
        case 1:
            return 0x2D;
        case 2:
            return 0x2D;
        case 3:
            return 0x3C;
        default:
            return 0;
    }
}

void func_8080061C_chdodgemcontrol(Actor *args, int dialog_id, int flags)
{
    flags |= 6;
    switch (dialog_id) {
        case ASSET_10D9_DIALOG_GRUNTY_WW_DODGEMS_MULTIPLAYER_WINNER:
        case ASSET_10DA_DIALOG_GRUNTY_WW_DODGEMS_MULTIPLAYER_DRAW:
            comusic_playTrack(0x10);
            func_800FDC28(0);
            break;
        case ASSET_10D4_DIALOG_GRUNTY_WW_DODGEMS_1V1_WIN:
        case ASSET_10D5_DIALOG_GRUNTY_WW_DODGEMS_2V1_WIN:
        case ASSET_10D6_DIALOG_GRUNTY_WW_DODGEMS_3V1_WIN:
        case ASSET_10EC_DIALOG_GRUNTY_WW_DODGEMS_1V1_NEW_BEST_SCORE:
        case ASSET_10EE_DIALOG_GRUNTY_WW_DODGEMS_2V1_NEW_BEST_SCORE:
        case ASSET_10F0_DIALOG_GRUNTY_WW_DODGEMS_3V1_NEW_BEST_SCORE:
            comusic_playTrack(0x16);
            func_800FDC28(0);
            break;
        case ASSET_10D7_DIALOG_GRUNTY_WW_DODGEMS_LOSE:
        case ASSET_10ED_DIALOG_GRUNTY_WW_DODGEMS_1V1_BEST_SCORE_NOT_BEATEN:
        case ASSET_10EF_DIALOG_GRUNTY_WW_DODGEMS_2V1_BEST_SCORE_NOT_BEATEN:
        case ASSET_10F1_DIALOG_GRUNTY_WW_DODGEMS_3V1_BEST_SCORE_NOT_BEATEN:
            comusic_playTrack(0x17);
            func_800FDC28(0);
    }
    _subaddiedialog_entrypoint_11(args->unk0, dialog_id, flags, args->position, ZOOMBOX_SPRITE_22_GRUNTY);
}

void func_808006CC_chdodgemcontrol(Actor *actor, s32 dialog_id, s32 choice)
{
    s32 pad[2];
    s32 time;
    DodgemControlMem *data;

    data = actor_getAdditionalMem(actor, 0);
    switch (dialog_id) {
        case ASSET_10D9_DIALOG_GRUNTY_WW_DODGEMS_MULTIPLAYER_WINNER:
        case ASSET_10DA_DIALOG_GRUNTY_WW_DODGEMS_MULTIPLAYER_DRAW:
            _gcfrontend_entrypoint_10();
            return;
        case ASSET_10FC_DIALOG_GRUNTY_WW_DODGEMS_INTRO:
            func_8080061C_chdodgemcontrol(actor, ASSET_10D3_DIALOG_GRUNTY_WW_DODGEMS_START, 0);
            return;
        case ASSET_10D3_DIALOG_GRUNTY_WW_DODGEMS_START:
        case ASSET_10EB_DIALOG_GRUNTY_WW_DODGEMS_MULTIPLAYER_START:
            time = func_808005CC_chdodgemcontrol(actor->unk79_4);
            func_800CE8D8(0, (f32) time, func_808005CC_chdodgemcontrol(actor->unk79_4));
            func_800CE88C(0, 1);
            func_808019C4_chdodgemcontrol(actor, 0);
            actor->unk70_10 = 3;
            func_800FDC28(12);
            return;
        case ASSET_10D4_DIALOG_GRUNTY_WW_DODGEMS_1V1_WIN:
            flag_setValue(FLAG_0A9_WW_DODGEMS_1V1_WON, 1);
            _gcgoto_entrypoint_1(0xDD, 5);
            return;
        case ASSET_10D5_DIALOG_GRUNTY_WW_DODGEMS_2V1_WIN:
            flag_setValue(FLAG_0AA_WW_DODGEMS_2V1_WON, 1);
            _gcgoto_entrypoint_1(0xDD, 5);
            return;
        case ASSET_10D6_DIALOG_GRUNTY_WW_DODGEMS_3V1_WIN:
            flag_setValue(FLAG_0B0_WW_DODGEMS_3V1_WON, 1);
            _gcgoto_entrypoint_1(0xDD, 5);
            return;

        case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
            if (game_isReplayMinigame()) {
                if (choice == 1) {
                    _gcfrontend_entrypoint_11();
                    return;
                }
                _gcfrontend_entrypoint_10();
                return;
            }

            if (choice == 1) {
                _gcgoto_entrypoint_1(map_getCurrent(), 1);
                return;
            }

            _gcgoto_entrypoint_1(0xDD, 5);
            return;
        case ASSET_10D7_DIALOG_GRUNTY_WW_DODGEMS_LOSE:
        case ASSET_10EC_DIALOG_GRUNTY_WW_DODGEMS_1V1_NEW_BEST_SCORE:
        case ASSET_10ED_DIALOG_GRUNTY_WW_DODGEMS_1V1_BEST_SCORE_NOT_BEATEN:
        case ASSET_10EE_DIALOG_GRUNTY_WW_DODGEMS_2V1_NEW_BEST_SCORE:
        case ASSET_10EF_DIALOG_GRUNTY_WW_DODGEMS_2V1_BEST_SCORE_NOT_BEATEN:
        case ASSET_10F0_DIALOG_GRUNTY_WW_DODGEMS_3V1_NEW_BEST_SCORE:
        case ASSET_10F1_DIALOG_GRUNTY_WW_DODGEMS_3V1_BEST_SCORE_NOT_BEATEN:
            func_8080061C_chdodgemcontrol(actor, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x40);
            return;
        case ASSET_10BB_DIALOG_DODGEM_CAR_TAUNT_1:
        case ASSET_10BC_DIALOG_DODGEM_CAR_TAUNT_3:
        case ASSET_10BD_DIALOG_DODGEM_CAR_TAUNT_2:
            data->unkC4 = 1;
    }
}

s32 func_808008EC_chdodgemcontrol(Actor *actor)
    {
        u32 mode;
        mode = actor->unk79_4;
        switch (mode) {
            case 0:
                return 0x3C;

            case 1:
                return 0x32;

            case 2:
                return 0x28;

            default:
                return 0;
        }
    }

s32 func_80800938_chdodgemcontrol(Actor *actor, s32 msg, s32 msg_data)
{
    DodgemControlMem *data;
    s32 map_id;
    s32 i;

    data = actor_getAdditionalMem(actor, 0);
    switch (msg) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            data->unkC3 = 1;
            return 3;

        case EVENT_0E_CAMERA_UPDATE:
            switch (actor->unk79_4) {
                case 0:
                    if (_capod_entrypoint_17(0.5f)) {
                        func_80801A3C_chdodgemcontrol(actor, 1, 2);
                    }
                    break;
                case 1:
                    if (_capod_entrypoint_17(0.5f)) {
                        func_80801A3C_chdodgemcontrol(actor, 2, 2);
                    }
                    break;
                case 2:
                    if (_capod_entrypoint_17(0.5f)) {
                        func_80801A3C_chdodgemcontrol(actor, 3, 2);
                    }
            }

            return 3;
        case EVENT_49_MAP_LOADED:
            actor = func_80801844_chdodgemcontrol(actor);
            map_id = map_getCurrent();

            if (map_id == 0xDE) {
            } else if (map_id == 0xDF) {
            } else if (map_id == 0xE0) {
            } else if (map_id == 0xE1) {
            } else if (map_id == 0xE2) {
            }
            switch (actor->unk79_4) {
                case 0:
                case 1:
                case 2:
                    if (!flag_getAndSetValue(actor->unk79_4 + FLAG_419_WW_DODGEMS_1V1_INTRO_CUTSCENE, 1) && !game_isReplayMinigame()) {
                        _capod_entrypoint_13(actor->unk0, 0, 1, 0x2020);
                        data->unkC6 = 1;
                    } else {
                        data->unkC4 = 1;
                        data->unkC3 = 1;
                        func_800A54F8(0);
                    }
                    break;
                case 3:
                    data->unkC4 = 1;
                    data->unkC3 = 1;
                    _subaddiemulti_entrypoint_4(0);
            }
            break;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_808006CC_chdodgemcontrol(actor, ((s16 *) &msg_data)[0], ((s16 *) &msg_data)[1]);
            break;
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            switch (((s16 *) &msg_data)[0]) {
                case ASSET_10FC_DIALOG_GRUNTY_WW_DODGEMS_INTRO:
                    if (((s16 *) &msg_data)[1] == 0) {
                        return func_808008EC_chdodgemcontrol(actor);
                    }
                    return func_808005CC_chdodgemcontrol(actor->unk79_4);
                case ASSET_10D9_DIALOG_GRUNTY_WW_DODGEMS_MULTIPLAYER_WINNER:
                    return data->unkC1;
                case ASSET_10D4_DIALOG_GRUNTY_WW_DODGEMS_1V1_WIN:
                case ASSET_10D5_DIALOG_GRUNTY_WW_DODGEMS_2V1_WIN:
                case ASSET_10D6_DIALOG_GRUNTY_WW_DODGEMS_3V1_WIN:
                case ASSET_10EC_DIALOG_GRUNTY_WW_DODGEMS_1V1_NEW_BEST_SCORE:
                case ASSET_10EE_DIALOG_GRUNTY_WW_DODGEMS_2V1_NEW_BEST_SCORE:
                case ASSET_10F0_DIALOG_GRUNTY_WW_DODGEMS_3V1_NEW_BEST_SCORE:
                    return data->unk10[0];
                case ASSET_10ED_DIALOG_GRUNTY_WW_DODGEMS_1V1_BEST_SCORE_NOT_BEATEN:
                    return minigameRecords_get(RECORD_8A_DODGEMS_CHALLENGE_1V1_SCORE);
                case ASSET_10EF_DIALOG_GRUNTY_WW_DODGEMS_2V1_BEST_SCORE_NOT_BEATEN:
                    return minigameRecords_get(RECORD_8B_DODGEMS_CHALLENGE_2V1_SCORE);
                case ASSET_10F1_DIALOG_GRUNTY_WW_DODGEMS_3V1_BEST_SCORE_NOT_BEATEN:
                    return minigameRecords_get(RECORD_8C_DODGEMS_CHALLENGE_3V1_SCORE);
                case ASSET_10D7_DIALOG_GRUNTY_WW_DODGEMS_LOSE:
                    return func_808008EC_chdodgemcontrol(actor);
            }
            break;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            if (msg_data == -1) {
                for (i = 0; i < data->unkC5; i++) {
                    if (!data->unkAC[i]) {
                        func_808004E4_chdodgemcontrol(actor, i);
                        break;
                    }
                }
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80800CA0_chdodgemcontrol(Actor *actor)
{
    DodgemControlMem *data;
    s16 dialog_id;
    s32 won[4];
    s32 unk_0[4];
    s32 winner;
    s32 i;

    data = actor_getAdditionalMem(actor, 0);
    actor->unk70_10 = 4;
    func_808019C4_chdodgemcontrol(actor, 1);
    if (actor->unk64_19) {
        switch (actor->unk79_4) {
            case 0:
                dialog_id =
                    minigameRecords_submit(0, RECORD_8A_DODGEMS_CHALLENGE_1V1_SCORE, data->unk10[0]) == 1 ? ASSET_10EC_DIALOG_GRUNTY_WW_DODGEMS_1V1_NEW_BEST_SCORE : ASSET_10ED_DIALOG_GRUNTY_WW_DODGEMS_1V1_BEST_SCORE_NOT_BEATEN;
                func_8080061C_chdodgemcontrol(actor, dialog_id, 0);
                break;
            case 1:
                dialog_id =
                    minigameRecords_submit(0, RECORD_8B_DODGEMS_CHALLENGE_2V1_SCORE, data->unk10[0]) == 1 ? ASSET_10EE_DIALOG_GRUNTY_WW_DODGEMS_2V1_NEW_BEST_SCORE : ASSET_10EF_DIALOG_GRUNTY_WW_DODGEMS_2V1_BEST_SCORE_NOT_BEATEN;
                func_8080061C_chdodgemcontrol(actor, dialog_id, 0);
                break;
            case 2:
                dialog_id =
                    minigameRecords_submit(0, RECORD_8C_DODGEMS_CHALLENGE_3V1_SCORE, data->unk10[0]) == 1 ? ASSET_10F0_DIALOG_GRUNTY_WW_DODGEMS_3V1_NEW_BEST_SCORE : ASSET_10F1_DIALOG_GRUNTY_WW_DODGEMS_3V1_BEST_SCORE_NOT_BEATEN;
                func_8080061C_chdodgemcontrol(actor, dialog_id, 0);
        }
    } else {
        switch (actor->unk79_4) {
            case 0:
                if (data->unk10[0] >= func_808008EC_chdodgemcontrol(actor)) {
                    dialog_id = ASSET_10D4_DIALOG_GRUNTY_WW_DODGEMS_1V1_WIN;
                    minigameRecords_submit(0, RECORD_8A_DODGEMS_CHALLENGE_1V1_SCORE, data->unk10[0]);
                } else {
                    dialog_id = ASSET_10D7_DIALOG_GRUNTY_WW_DODGEMS_LOSE;
                }
                func_8080061C_chdodgemcontrol(actor, dialog_id, 0);
                break;
            case 1:
                if (data->unk10[0] >= func_808008EC_chdodgemcontrol(actor)) {
                    dialog_id = ASSET_10D5_DIALOG_GRUNTY_WW_DODGEMS_2V1_WIN;
                    minigameRecords_submit(0, RECORD_8B_DODGEMS_CHALLENGE_2V1_SCORE, data->unk10[0]);
                } else {
                    dialog_id = ASSET_10D7_DIALOG_GRUNTY_WW_DODGEMS_LOSE;
                }
                func_8080061C_chdodgemcontrol(actor, dialog_id, 0);
                break;
            case 2:
                if (data->unk10[0] >= func_808008EC_chdodgemcontrol(actor)) {
                    dialog_id = ASSET_10D6_DIALOG_GRUNTY_WW_DODGEMS_3V1_WIN;
                    minigameRecords_submit(0, RECORD_8C_DODGEMS_CHALLENGE_3V1_SCORE, data->unk10[0]);
                } else {
                    dialog_id = ASSET_10D7_DIALOG_GRUNTY_WW_DODGEMS_LOSE;
                }
                func_8080061C_chdodgemcontrol(actor, dialog_id, 0);
                break;
            case 3:
                winner =
                    _sumultiscore_entrypoint_2(data->unk10, won, unk_0, 0, data->unkC2);
                for (i = 0; i < data->unkC2; i++) {
                    if (won[i] == 1) {
                        data->unk20[i] = 1;
                    } else {
                        data->unk20[i] = 0;
                    }
                }
                if (winner) {
                    dialog_id = ASSET_10D9_DIALOG_GRUNTY_WW_DODGEMS_MULTIPLAYER_WINNER;
                    data->unkC1 = winner;
                    comusic_playTrack(0x16);
                } else {
                    dialog_id = ASSET_10DA_DIALOG_GRUNTY_WW_DODGEMS_MULTIPLAYER_DRAW;
                    comusic_playTrack(0x17);
                }
                func_8080061C_chdodgemcontrol(actor, dialog_id, 0);
        }
    }
}

void func_80800FC4_chdodgemcontrol(Actor *actor, s32 car, s32 delta)
{
    DodgemControlMem *scores;

    scores = actor_getAdditionalMem(actor, 0);
    if (actor->unk70_10 == 3 && (delta >= 0 || scores->unk10[car] >= -delta)) {
        scores->unk10[car] += delta;
        if (delta > 0) {
            if (car == 0)
                func_8010D930(4, 0, actor->position, D_80804D34_chdodgemcontrol);
        } else {
            if (car == 0)
                func_8010D930(5, 0, actor->position, D_80804D20_chdodgemcontrol);
        }
    }
}

s32 func_80801084_chdodgemcontrol(f32 *pos_a, f32 *pos_b, f32 radius)
{
    Vec3f push;
    f32 orig_a[3];
    f32 orig_b[3];
    f32 y_b;
    f32 y_a;
    if (ml_vec3f_within_horizontal_distance(pos_a, radius, pos_b)) {
        push = *&D_80804E0C_chdodgemcontrol;
        y_b = pos_b[1];
        y_a = pos_a[1];
        ml_vec3f_copy(orig_a, pos_a);
        ml_vec3f_copy(orig_b, pos_b);
        if (pos_b[0] == pos_a[0] && pos_b[2] == pos_a[2]) {
            pos_b[0] += rand_fBounded(-5.0f, 5.0f);
            pos_b[2] += rand_fBounded(-5.0f, 5.0f);
        }
        push.f[0] = pos_a[0] - pos_b[0];
        push.f[1] = pos_a[1] - pos_b[1];
        push.f[2] = pos_a[2] - pos_b[2];
        ml_vec3f_set_length(push.f, ml_vec3f_magnitude(push.f) + 5.0f);
        ml_getdiff_vec3f(pos_b, orig_a, push.f);
        ml_vec3f_sum(pos_a, orig_b, push.f);
        pos_b[1] = y_b;
        pos_a[1] = y_a;
        return 1;
    }
    return 0;
}

f32 func_80801214_chdodgemcontrol(s32 index)
{
    f32 table[4] = {2.7e+02f, 9e+01f, 1.8e+02f, 0.0f};
    return table[index];
}

void func_80801258_chdodgemcontrol(s32 index, f32 *out_pos)
{
    DodgemPositions table = {615.0f, 0.0f, 0.0f,   -615.0f, 0.0f, 0.0f,
                                              0.0f,   0.0f, 615.0f, 0.0f,    0.0f, -615.0f};
    ml_vec3f_copy(out_pos, table.local_0[index]);
}

ActorAnimation D_80804E58_chdodgemcontrol[4] = {{0.0f, 0, 0}, {0.54f, ASSET_360_ANIM_TWINKLY_IDLE, 0}, {0.54f, ASSET_360_ANIM_TWINKLY_IDLE, 0}, {0.54f, ASSET_360_ANIM_TWINKLY_IDLE, 0}};
s16 D_80804E78_chdodgemcontrol[22] = {
    22, 4608, 21, 0, 204, 43, 192, 256, 34, 76, 89, 38, 51, 45, 400, 600, 13, 20, 27, -800, -600, 0
};
s16 D_80804EA4_chdodgemcontrol[8] = {19, SFX_4FC_UNKNOWN, 24, 13, 243, 268, 0, 0};
DodgemColor D_80804EB4_chdodgemcontrol = {{0, 0, 0}};
DodgemColor D_80804EC0_chdodgemcontrol = {{0, 0, 0}};
s16 D_80804ECC_chdodgemcontrol[4] = {0x9E4, 0x9E8, 0x9E0, 0x0};
u16 D_80804ED4_chdodgemcontrol[4] = {0x7C7, 0x7C6, 0x7C5, 0x0};
ActorData D_80804EDC_chdodgemcontrol = {MARKER_1FC_DODGEM_TWINKLY, PROP_37F_DODGEM_TWINKLY, ASSET_7C5_MODEL_TWINKLY_BLUE, 1, D_80804E58_chdodgemcontrol, func_80801C60_chdodgemcontrol, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{2, 4}}, func_80801F00_chdodgemcontrol, NULL,
    0, 0, func_80801F2C_chdodgemcontrol, actor_new, {{-32768, 2}}, NULL, NULL};
ActorAnimation D_80804F24_chdodgemcontrol[8] = {
    {0.0f, 0, 0},
    {10000000.0f, ASSET_105_ANIM_DODGEM_CAR_IDLE, 0},
    {10000000.0f, ASSET_105_ANIM_DODGEM_CAR_IDLE, 0},
    {10000000.0f, ASSET_105_ANIM_DODGEM_CAR_IDLE, 0},
    {10000000.0f, ASSET_105_ANIM_DODGEM_CAR_IDLE, 0},
    {3.33f, ASSET_10E_ANIM_DODGEM_CAR_1_IDLE, 1},
    {4.0f, ASSET_10F_ANIM_DODGEM_CAR_3_IDLE, 1},
    {4.0f, ASSET_110_ANIM_DODGEM_CAR_2_IDLE, 1},
};
s32 D_80804F64_chdodgemcontrol[4] = {0x4, 0x1, 0x3, 0x2};
f32 D_80804F74_chdodgemcontrol[4] = {0.1483f, 0.3f, 0.468f, -1.0f};
f32 D_80804F84_chdodgemcontrol[4] = {0.07f, 0.24f, 0.4f, -1.0f};
f32 D_80804F94_chdodgemcontrol[3] = {0.08f, 0.88f, -1.0f};
Vec3f D_80804FA0_chdodgemcontrol = {0.0f, 0.0f, 0.0f};
ActorData D_80804FAC_chdodgemcontrol = {MARKER_2CA_DODGEM_CAR, PROP_305_DODGEM_CAR, ASSET_6BA_MODEL_WW_DODGEM_CAR, 4, D_80804F24_chdodgemcontrol, func_80802D04_chdodgemcontrol, func_80105834,
    actor_drawWithPreDrawEvent, 0, 0, 1.0f, 0, 0, {{0, 4}}, func_8080455C_chdodgemcontrol, NULL,
    0x20, 0, func_8080440C_chdodgemcontrol, actor_new, {{-32768, 2}}, func_8080207C_chdodgemcontrol,
    NULL};

void func_808012C8_chdodgemcontrol(Actor *actor, s32 flag)
{
    if (flag || game_isReplayMinigame()) {
        actor->unk64_19 = 1;
        _chintrotext_entrypoint_1(ASSET_18B1_DIALOG_WW_MAP_NAMES, actor->unk79_4 + 0x12, 0, 0);
    } else {
        actor->unk64_19 = 0;
        _chintrotext_entrypoint_2(1);
    }
}

void func_80801344_chdodgemcontrol(Actor *actor)
{
    switch (actor->unk79_4) {
        case 0:

        case 1:

        case 2:
            func_800D2748(0xC3, 0x5B);
            break;

        case 3:
            func_800D2748(0xC3, 0x23);
    }

    func_800D2748(0xC4, 0x24);
    func_800D2748(0xC5, 0x25);
    func_800D2748(0xC6, 0x26);
}

void func_808013D0_chdodgemcontrol(Actor *actor)
{
    DodgemControlMem *data;
    s32 i;

    data = actor_getAdditionalMem(actor, 0);
    if (!minigameRecords_get(RECORD_8A_DODGEMS_CHALLENGE_1V1_SCORE)) {
        minigameRecords_submit(0, RECORD_8A_DODGEMS_CHALLENGE_1V1_SCORE, 3);
        minigameRecords_submit(0, RECORD_8B_DODGEMS_CHALLENGE_2V1_SCORE, 3);
        minigameRecords_submit(0, RECORD_8C_DODGEMS_CHALLENGE_3V1_SCORE, 3);
    }
    switch (map_getCurrent()) {
        case 0xDE:
            actor->unk79_4 = 0;
            data->unkC5 = 3;
            func_808012C8_chdodgemcontrol(actor, flag_getValue(FLAG_0AC_WW_DODGEMS_2V1_DOOR_OPEN));
            data->unkC2 = D_80804D00_chdodgemcontrol[actor->unk79_4];
            break;
        case 0xDF:
            actor->unk79_4 = 1;
            data->unkC5 = 3;
            func_808012C8_chdodgemcontrol(actor, flag_getValue(FLAG_0AD_WW_DODGEMS_3V1_DOOR_OPEN));
            data->unkC2 = D_80804D00_chdodgemcontrol[actor->unk79_4];
            break;
        case 0xE0:
            actor->unk79_4 = 2;
            data->unkC5 = 3;
            func_808012C8_chdodgemcontrol(actor, collectable_isSpawned(JIGGY_16_WW_DODGEMS, TYPE_1_JIGGY));
            data->unkC2 = D_80804D00_chdodgemcontrol[actor->unk79_4];
            break;
        case 0x186:
            for (i = 0; i < 8; i++) {
                if (func_800F6438(i)) {
                    func_800F4CEC(i, 0);
                }
            }
            actor->unk79_4 = 3;
            data->unkC2 = _gcstatusDll_entrypoint_11();
            data->unkC5 = 3;
    }
    if (data->unkC5 >= 11) {
        data->unkC5 = 10;
    }
    data->unkC3 = 0;
    func_808017F0_chdodgemcontrol(actor);
    func_800BF744(1, 1);
    func_80801344_chdodgemcontrol(actor);
}

void func_808015E8_chdodgemcontrol(Actor *actor)
{
    u32 t = actor->unk79_4;
    if (t != 0 && t != 1) {
        if (t && t) {
        }
    }
}

void func_8080160C_chdodgemcontrol(Actor *actor)
{
    DodgemControlMem *data;
    s32 i;
    s32 dialog_id;

    data = actor_getAdditionalMem(actor, 0);
    if (!flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTRO_TEXT)) {
        for (i = 0; i < data->unkC2; i++) {
            if (!data->unk30[i]) {
                return;
            }
        }
        if (data->unkC3 && data->unkC4) {
            if (data->unkC6) {
                _capod_entrypoint_14();
            }
            switch (actor->unk79_4) {
                case 0:
                case 1:
                case 2:
                    func_800A54F8(0);
                case 3:
                    break;
            }
            func_800BF744(1, 0);
            if (actor->unk79_4 == 3) {
                dialog_id = ASSET_10EB_DIALOG_GRUNTY_WW_DODGEMS_MULTIPLAYER_START;
            } else {
                dialog_id = !actor->unk64_19 ? ASSET_10FC_DIALOG_GRUNTY_WW_DODGEMS_INTRO : ASSET_10D3_DIALOG_GRUNTY_WW_DODGEMS_START;
            }
            func_8080061C_chdodgemcontrol(actor, dialog_id, 0);
            actor->unk70_10 = 2;
        }
    }
}

void func_80801744_chdodgemcontrol(Actor *controller, Actor *car)
{
    switch (controller->unk79_4) {
        case 0:
        case 1:
        case 2:
            switch (car->unk6C_0) {
                case 0:
                    car->unk64_29 = 1;
                    car->unk64_27 = 0;
                    break;
                case 1:
                    car->unk64_24 = 1;
            }
            break;
        case 3:
            car->unk64_29 = 0;
            car->unk64_27 = car->unk6C_0;
    }
}

void func_808017F0_chdodgemcontrol(Actor *actor)
{
    DodgemControlMem *data = actor_getAdditionalMem(actor, 0);
    s32 i;
    for (i = 0; i < data->unkC2; i++) {
        data->unk30[i] = 0;
        data->unk0[i] = NULL;
    }
}

Actor *func_80801844_chdodgemcontrol(Actor *actor)
{
    u32 mode;
    s32 i;
    Unk80132ED0 **car_ids;
    s32 car_count;
    Actor *car;
    DodgemControlMem *data;

    mode = actor->unk79_4;
    data = actor_getAdditionalMem(actor, 0);
    car_count = data->unkC2;
    i = 0;
    car_ids = data->unk0;
    for (; i < car_count; i++, car_ids++) {
        car = spawn_child_actor(PROP_305_DODGEM_CAR, &actor);
        car->unk3C = actor->unk0;
        *car_ids = car->unk0;
        car->unk79_4 = mode;
        func_80801928_chdodgemcontrol(actor, i);
        func_80108944(car, actor);
        func_80801744_chdodgemcontrol(actor, car);
    }
    return actor;
}

void func_80801928_chdodgemcontrol(Actor *actor, s32 index)
{
    DodgemControlMem *data;
    Actor *car;

    data = actor_getAdditionalMem(actor, 0);
    car = actorList_getFromMarker(data->unk0[index]);
    func_80801258_chdodgemcontrol(index, car->position);
    car->rotation[1] = func_80801214_chdodgemcontrol(index);
    car->unk54 = car->rotation[1];
    car->unk6C_0 = index;
    data->unk10[index] = 0;
    data->unk30[index] = 1;
}

void func_808019C4_chdodgemcontrol(Actor *actor, s32 arg)
{
    s32 i;
    DodgemControlMem *data;

    data = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < (s32) data->unkC2; i++) {
        func_80801A3C_chdodgemcontrol(actor, i, arg);
    }
}

void func_80801A3C_chdodgemcontrol(Actor *actor, s32 index, s32 arg)
{
    DodgemControlMem *cars;
    cars = actor_getAdditionalMem(actor, 0);
    if (cars->unk0[index] != NULL) {
        func_808042A4_chdodgemcontrol(cars->unk0[index], arg);
    }
}

void func_80801A8C_chdodgemcontrol(Actor *actor, s32 flag)
{
    DodgemControlMem *data;
    s32 hud_count;
    s32 i;
    s32 slot;

    data = actor_getAdditionalMem(actor, 0);
    switch (actor->unk79_4) {
        case 0:
        case 1:
        case 2:
            hud_count = 1;
            break;
        case 3:
            hud_count = data->unkC2;
    }
    for (i = 0; i < hud_count; i++) {
        slot = i + 0xC3;
        if (!data->unkC0) {
            func_800D2770(slot, 0);
        } else {
            func_800D24E8(slot, data->unk10[i], 0);
        }
        if (flag && data->unk20[i]) {
            func_800D28A0(slot);
        }
    }
    data->unkC0 = 1;
}

// Coloured target light: fades in and out, point light, timeout, collect burst.
void func_80801B94_chdodgemcontrol(Actor *param_0, s32 param_1)
{
    Emitter *handle;
    f32 pos[3];

    handle = func_800B53A4(0xC);
    func_80103DFC(param_0, pos);
    func_800BABB8(handle, pos, pos, 1.0f, D_80804E78_chdodgemcontrol);
    func_800BA3FC(handle, param_1);
    func_800BA22C(handle, 0xC);
    _subaddieaudioquick_entrypoint_2(param_0, pos, D_80804EA4_chdodgemcontrol);
}

void func_80801C18_chdodgemcontrol(Actor *light, Actor *param_1, s32 param_2)
{
    func_80102424(light, param_2);
    if (light->unk70_10 == 3) {
        _subaddiefade_entrypoint_5(light);
    }
}

void func_80801C60_chdodgemcontrol(Actor *light)
{
    Actor *controller;
    DodgemControlMem *data;
    DodgemColor colors_a;
    DodgemColor colors_b;

    controller = actorList_getFromMarker(light->unk3C);
    data = actor_getAdditionalMem(controller, 0);
    switch (light->unk70_10) {
        case 1:
            _subaddiefade_entrypoint_6(light, 7);
            if (_subaddiefade_entrypoint_0(light) == 255) {
                func_80801C18_chdodgemcontrol(light, controller, 2);
            }
            break;
        case 2:
            if (light->unk58 > 0.0f) {
                light->unk58 -= time_getDelta();
            } else {
                func_80801C18_chdodgemcontrol(light, controller, 3);
            }
            break;
        case 3:
            _subaddiefade_entrypoint_6(light, -7);
    }
    switch (light->unk70_10) {
        case 3:
            colors_a = *&D_80804EB4_chdodgemcontrol;
            colors_a.value[data->unkB6[light->unk6C_0]] = _subaddiefade_entrypoint_0(light);
            light_setColors(light->unk50s, colors_a.value);
            if (_subaddiefade_entrypoint_0(light) == 0) {
                data->unkAC[light->unk6C_0] = 0;
                actor_mark_delete(light);
            }
            break;
        case 1:
            colors_b = *&D_80804EC0_chdodgemcontrol;
            colors_b.value[data->unkB6[light->unk6C_0]] = _subaddiefade_entrypoint_0(light);
            light_setColors(light->unk50s, colors_b.value);
    }
    if ((s32) light->unk70_10 < 3) {
        switch (data->unkAC[light->unk6C_0]) {
            case 2:
                func_80801B94_chdodgemcontrol(light, D_80804ECC_chdodgemcontrol[data->unkB6[light->unk6C_0]]);
                data->unkAC[light->unk6C_0] = 0;
                actor_mark_delete(light);
                break;
            case 3:
                data->unkAC[light->unk6C_0] = 0;
                actor_mark_delete(light);
        }
    }
}

void func_80801F00_chdodgemcontrol(Actor *light)
{
    s32 handle;
    handle = light->unk50s;
    if (handle != 0) {
        func_800C8B84(light->unk50s);
    }
}

void func_80801F2C_chdodgemcontrol(Actor *light)
{
    s32 pad0;
    DodgemControlMem *data;
    data = actor_getAdditionalMem(actorList_getFromMarker(light->unk3C), 0);
    light->scale = 0.8f;
    func_801032B0(light, D_80804ED4_chdodgemcontrol[((0, data))->unkB6[light->unk6C_0]],
                  light->unk0->unk16);
    light->unk50s = light_createNew();
    func_800C8E54(light->unk50s, light->scale * 500.0f,
                  light->scale * 800.0f);
    func_800C8FB0(light->unk50s, 0, 0, 0);
    light_setPosition(light->unk50s, light->position);
    _subaddiefade_entrypoint_2(light);
    switch (light->unk6C_0) {
        case 0:
            light->unk58 = 6.0f;
            break;

        case 1:
            light->unk58 = 5.0f;
            break;

        case 2:
            light->unk58 = 4.0f;
    }

    data->unkC4 = 0;
    data->unkC6 = 0;
}

ActorData* chdodgemcontrol_entrypoint_1(void)
{
    return &D_80804EDC_chdodgemcontrol;
}
s32 func_8080207C_chdodgemcontrol(Actor *car, s32 msg, s32 msg_data)
{
    switch (msg) {
        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(car);
            modelRender_setAppendageVisibility(3, D_80804F64_chdodgemcontrol[car->unk6C_0]);
            modelRender_setAppendageVisibility(4, D_80804F64_chdodgemcontrol[car->unk6C_0]);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80802104_chdodgemcontrol(Actor *car)
{
    DodgemCarMem *state;

    state = actor_getAdditionalMem(car, 0);
    if (!(state->unk1C > 0.0f)) {
        state->unk1C = 1.5f;
        if (car->unk6C_0 == 0 || car->unk64_29) {
            func_80018820(car->unk6C_0, 0.5f, 1.0f);
        }
    }
}

void func_80802180_chdodgemcontrol(Actor *param_0)
{
    DodgemCarMem *local_0;
    f32 local_1;
    f32 local_2;
    f32 local_3;
    f32 local_4[3];
    f32 local_5[3];
    f32 local_6[3];
    f32 local_7[3];
    f32 local_8[3];
    f32 local_9[3];
    f32 local_10[3];

    local_0 = actor_getAdditionalMem(param_0, 0);
    local_1 = time_getDelta();
    local_2 = mlDiffDegF(param_0->rotation[1], param_0->unk54);
    DODGEMCONTROL_DATA(param_0)->unkC *= 0.95f;
    local_2 = mlAbsF(ml_cos_deg(local_2));
    local_3 = func_808046EC_chdodgemcontrol(param_0) * (1.1f - local_2) * local_1;
    local_0->unkC *= 0.8f;
    ml_vec3f_getVecFromYaw(local_4, param_0->rotation[1], -40.0f);
    ml_vec3f_add(param_0->position, local_4);
    if (!func_80102CF4(param_0, local_3)) {
        func_80102B2C(param_0, local_3);
    }
    param_0->rotation[1] += local_0->unkC;
    ml_vec3f_getVecFromYaw(local_4, param_0->rotation[1], 40.0f);
    ml_vec3f_add(param_0->position, local_4);
    ml_vec3f_getVecFromYaw(local_6, param_0->rotation[1], 48.75f);
    ml_vec3f_add(local_6, param_0->position);
    ml_vec3f_getVecFromYaw(local_5, param_0->rotation[1], DODGEMCONTROL_DATA(param_0)->unkC);
    ml_vec3f_add(local_5, local_0->vel);
    if (local_5[0] < 0.0f) {
        local_5[0] = -local_5[0];
    }
    if (local_5[2] < 0.0f) {
        local_5[2] = -local_5[2];
    }
    if (param_0->position[0] < -629.0f) {
        param_0->position[0] = -629.0f;
        ml_vec3f_getVecFromYaw(local_0->vel, 90.0f, local_5[0] * 1.25f);
        DODGEMCONTROL_DATA(param_0)->unkC = 0.0f;
        func_80802104_chdodgemcontrol(param_0);
    }
    if (local_6[0] < -655.0f) {
        local_6[0] = -655.0f;
        ml_vec3f_getVecFromYaw(local_7, param_0->rotation[1], 48.75f);
        param_0->position[0] = local_6[0] - local_7[0];
        ml_vec3f_getVecFromYaw(local_0->vel, 90.0f, local_5[0] * 1.25f);
        DODGEMCONTROL_DATA(param_0)->unkC = 0.0f;
        func_80802104_chdodgemcontrol(param_0);
    }
    if (param_0->position[0] > 629.0f) {
        param_0->position[0] = 629.0f;
        ml_vec3f_getVecFromYaw(local_0->vel, 270.0f, local_5[0] * 1.25f);
        DODGEMCONTROL_DATA(param_0)->unkC = 0.0f;
        func_80802104_chdodgemcontrol(param_0);
    }
    if (local_6[0] > 655.0f) {
        local_6[0] = 655.0f;
        ml_vec3f_getVecFromYaw(local_8, param_0->rotation[1], 48.75f);
        param_0->position[0] = local_6[0] - local_8[0];
        ml_vec3f_getVecFromYaw(local_0->vel, 270.0f, local_5[0] * 1.25f);
        DODGEMCONTROL_DATA(param_0)->unkC = 0.0f;
        func_80802104_chdodgemcontrol(param_0);
    }
    if (param_0->position[2] > 629.0f) {
        param_0->position[2] = 629.0f;
        ml_vec3f_getVecFromYaw(local_0->vel, 180.0f, local_5[2] * 1.25f);
        DODGEMCONTROL_DATA(param_0)->unkC = 0.0f;
        func_80802104_chdodgemcontrol(param_0);
    }
    if (local_6[2] > 655.0f) {
        local_6[2] = 655.0f;
        ml_vec3f_getVecFromYaw(local_9, param_0->rotation[1], 75.0f);
        param_0->position[2] = local_6[2] - local_9[2];
        ml_vec3f_getVecFromYaw(local_0->vel, 180.0f, local_5[2] * 1.25f);
        DODGEMCONTROL_DATA(param_0)->unkC = 0.0f;
        func_80802104_chdodgemcontrol(param_0);
    }
    if (param_0->position[2] < -629.0f) {
        param_0->position[2] = -629.0f;
        ml_vec3f_getVecFromYaw(local_0->vel, 0.0f, local_5[2] * 1.25f);
        DODGEMCONTROL_DATA(param_0)->unkC = 0.0f;
        func_80802104_chdodgemcontrol(param_0);
    }
    if (local_6[2] < -655.0f) {
        local_6[2] = -655.0f;
        ml_vec3f_getVecFromYaw(local_10, param_0->rotation[1], 48.75f);
        param_0->position[2] = local_6[2] - local_10[2];
        ml_vec3f_getVecFromYaw(local_0->vel, 0.0f, local_5[2] * 1.25f);
        DODGEMCONTROL_DATA(param_0)->unkC = 0.0f;
        func_80802104_chdodgemcontrol(param_0);
    }
    ml_vec3f_getVecFromYaw(DODGEMCONTROL_DATA(param_0)->unk10, param_0->rotation[1], DODGEMCONTROL_DATA(param_0)->unkC);
    ml_vec3f_add(DODGEMCONTROL_DATA(param_0)->unk10, local_0->vel);
    ml_vec3f_apply_scale(DODGEMCONTROL_DATA(param_0)->unk10, local_1);
    ml_vec3f_add(param_0->position, DODGEMCONTROL_DATA(param_0)->unk10);
    ml_vec3f_apply_scale(local_0->vel, 0.7f);
    if (local_0->unk18 != 0.0f) {
        local_0->unk18 -= local_1;
    }
    func_808039B8_chdodgemcontrol(param_0);
}

void func_808026D0_chdodgemcontrol(Actor *param_0)
{
    anctrl_setPlaybackType(func_80104248(param_0), 1);
    func_8008B188(func_80104248(param_0), 1);
    anctrl_start(func_80104248(param_0));
}

void func_80802720_chdodgemcontrol(Actor *param_0)
{
    AnimCtrl *local_0;
    local_0 = func_80104248(param_0);
    anctrl_setIndex(local_0, ASSET_105_ANIM_DODGEM_CAR_IDLE);
    func_80101CDC(param_0, 10000000.0f);
    func_808026D0_chdodgemcontrol(param_0);
}

void func_80802764_chdodgemcontrol(Actor *this)
{
    anctrl_setIndex(func_80104248(this), ASSET_10B_ANIM_DODGEM_CAR_HIT_FRONT);
    func_80101CDC(this, 0.9f);
    func_808026D0_chdodgemcontrol(this);
    if (this->unk64_20) {
        func_808000B8_chdodgemcontrol(0);
    }
}

void func_808027C4_chdodgemcontrol(Actor *param_0)
{
    anctrl_setIndex(func_80104248(param_0), ASSET_108_ANIM_DODGEM_CAR_HIT_BACK);
    func_80101CDC(param_0, 0.9f);
    func_808026D0_chdodgemcontrol(param_0);
    if (param_0->unk64_20) {
        func_808000B8_chdodgemcontrol(1);
    }
}

void func_80802824_chdodgemcontrol(Actor *param_0)
{
    anctrl_setIndex(func_80104248(param_0), ASSET_109_ANIM_DODGEM_CAR_HIT_LEFT);
    func_80101CDC(param_0, 0.9f);
    func_808026D0_chdodgemcontrol(param_0);
    if (param_0->unk64_20) {
        func_808000B8_chdodgemcontrol(2);
    }
}

void func_80802884_chdodgemcontrol(Actor *this)
{
    anctrl_setIndex(func_80104248(this), ASSET_10A_ANIM_DODGEM_CAR_HIT_RIGHT);
    func_80101CDC(this, 0.9f);
    func_808026D0_chdodgemcontrol(this);
    if (this->unk64_20) {
        func_808000B8_chdodgemcontrol(3);
    }
}

void func_808028E4_chdodgemcontrol(Actor *param_0)
{
    f32 local_0;

    local_0 = mlDiffDegF(param_0->rotation[1], param_0->unk54);
    if (param_0->unk64_20) {
        if (local_0 > 10.0f) {
            func_800904C8(0x75);
            return;
        }
        if (local_0 < -10.0f) {
            func_800904C8(0x76);
            return;
        }
        func_800904C8(0x74);
        return;
    }
    if (local_0 > 10.0f) {
        switch (func_801022E4(param_0)) {
            case 0x105:
                anctrl_setIndex(func_80104248(param_0), ASSET_106_ANIM_DODGEM_CAR_TURN_RIGHT);
                func_80101CDC(param_0, 0.5f);
                anctrl_setPlaybackType(func_80104248(param_0), 1);
                func_8008B188(func_80104248(param_0), 1);
                anctrl_start(func_80104248(param_0));
                return;
            case 0x107:
                if (func_8008B28C(func_80104248(param_0))) {
                    func_8008B188(func_80104248(param_0), 0);
                    func_80101CDC(param_0, 3.0f);
                    return;
                }
                if (anctrl_isStopped(func_80104248(param_0))) {
                    func_80802720_chdodgemcontrol(param_0);
                }
                break;
            case 0x108:
            case 0x109:
            case 0x10A:
            case 0x10B:
                if (anctrl_isStopped(func_80104248(param_0))) {
                    func_80802720_chdodgemcontrol(param_0);
                }
        }
    } else if (local_0 < -10.0f) {
        switch (func_801022E4(param_0)) {
            case 0x105:
                anctrl_setIndex(func_80104248(param_0), ASSET_107_ANIM_DODGEM_CAR_TURN_LEFT);
                func_80101CDC(param_0, 0.5f);
                anctrl_setPlaybackType(func_80104248(param_0), 1);
                func_8008B188(func_80104248(param_0), 1);
                anctrl_start(func_80104248(param_0));
                return;
            case 0x106:
                if (func_8008B28C(func_80104248(param_0))) {
                    func_80101CDC(param_0, 3.0f);
                    func_8008B188(func_80104248(param_0), 0);
                    return;
                }
                if (anctrl_isStopped(func_80104248(param_0))) {
                    func_80802720_chdodgemcontrol(param_0);
                }
                break;
            case 0x108:
            case 0x109:
            case 0x10A:
            case 0x10B:
                if (anctrl_isStopped(func_80104248(param_0))) {
                    func_80802720_chdodgemcontrol(param_0);
                }
        }
    } else {
        switch (func_801022E4(param_0)) {
            case 0x105:
                break;
            case 0x106:
                if (func_8008B28C(func_80104248(param_0))) {
                    func_80101CDC(param_0, 3.0f);
                    func_8008B188(func_80104248(param_0), 0);
                    return;
                }
                if (anctrl_isStopped(func_80104248(param_0))) {
                    func_80802720_chdodgemcontrol(param_0);
                }
                return;
            case 0x107:
                if (func_8008B28C(func_80104248(param_0))) {
                    func_80101CDC(param_0, 3.0f);
                    func_8008B188(func_80104248(param_0), 0);
                    return;
                }
                if (anctrl_isStopped(func_80104248(param_0))) {
                    func_80802720_chdodgemcontrol(param_0);
                }
                break;
            case 0x108:
            case 0x109:
            case 0x10A:
            case 0x10B:
                if (anctrl_isStopped(func_80104248(param_0))) {
                    func_80802720_chdodgemcontrol(param_0);
                }
        }
    }
}

void func_80802D04_chdodgemcontrol(Actor *param_0)
{
    DodgemCarMem *local_1;
    f32 dt;
    f32 sp44;
    f32 sp40;
    f32 f2;
    f32 sp38;
    f32 sp34;

    local_1 = actor_getAdditionalMem(param_0, 0);
    dt = time_getDelta();
    f2 = local_1->unk1C;
    if (0.0f <= f2) {
        local_1->unk1C = f2 - dt;
    }

    if (10.0f < DODGEMCONTROL_DATA(param_0)->unkC) {
        sp38 = func_8080460C_chdodgemcontrol(param_0);
        f2 = func_8080460C_chdodgemcontrol(param_0);
        sp44 = ml_mapRangeUnsafe_f(DODGEMCONTROL_DATA(param_0)->unkC, sp38 * 0.1f, f2, 2000.0f, 15000.0f);
        _subaddieaudioloop_entrypoint_4(param_0, param_0->position, 1, D_80804D10_chdodgemcontrol);
        sp34 = func_8080460C_chdodgemcontrol(param_0);
        f2 = func_8080460C_chdodgemcontrol(param_0);
        f2 = ml_mapRangeUnsafe_f(DODGEMCONTROL_DATA(param_0)->unkC, sp34 * 0.5f, f2, 0.85f, 1.1f);
        sfxsource_setPitch(param_0->unk5F, f2);
        sfxsource_setVolume(param_0->unk5F, (s32) sp44);
        if (rand_f() < 0.01f) {
            func_800C4B70((s32) sp44);
            func_8010D930(8, 0, param_0->position, D_80804DA4_chdodgemcontrol);
        }
    }
    if (param_0->unk64_20) {
        func_80800044_chdodgemcontrol(param_0);
    }

    switch (param_0->unk70_10) {
        case 4:
            DODGEMCONTROL_DATA(param_0)->unkC = DODGEMCONTROL_DATA(param_0)->unkC * 0.8f;
            break;

        case 3:
            param_0->unk54 =
                (f32) _subaddiejoy_entrypoint_2(param_0, (s32) param_0->rotation[1], &sp40);
            f2 = func_8080460C_chdodgemcontrol(param_0);
            if (DODGEMCONTROL_DATA(param_0)->unkC < f2) {
                f2 = func_8080458C_chdodgemcontrol(param_0);
                DODGEMCONTROL_DATA(param_0)->unkC = DODGEMCONTROL_DATA(param_0)->unkC + sp40 * f2;
            }
            func_80802180_chdodgemcontrol(param_0);
            if (!param_0->unk64_29) {
                param_0->unk70_10 = 2;
            }
            func_808028E4_chdodgemcontrol(param_0);
            return;

        case 2:
            if (param_0->unk64_29) {
                param_0->unk70_10 = 3;
            }
            f2 = local_1->unk10;
            if (f2 <= 0.0f) {
                func_8080476C_chdodgemcontrol(param_0);
                f2 = func_8080460C_chdodgemcontrol(param_0);
                if (DODGEMCONTROL_DATA(param_0)->unkC < f2) {
                    f2 = func_8080458C_chdodgemcontrol(param_0);
                    DODGEMCONTROL_DATA(param_0)->unkC = DODGEMCONTROL_DATA(param_0)->unkC + f2;
                }
                if (0.0f < local_1->unk14) {
                    local_1->unk14 = local_1->unk14 - dt;
                } else {
                    param_0->unk50 = param_0->unk50 - dt;
                }
            } else {
                local_1->unk10 = f2 - dt;
                if (0.0f < local_1->unk14) {
                    local_1->unk14 = local_1->unk14 - dt;
                    f2 = func_8080460C_chdodgemcontrol(param_0);
                    if (DODGEMCONTROL_DATA(param_0)->unkC < f2 * 0.5f) {
                        f2 = func_8080458C_chdodgemcontrol(param_0);
                        DODGEMCONTROL_DATA(param_0)->unkC = DODGEMCONTROL_DATA(param_0)->unkC + f2;
                    }
                } else {
                    func_8080349C_chdodgemcontrol(param_0);
                    func_808037C8_chdodgemcontrol(param_0);
                    func_80803200_chdodgemcontrol(param_0);
                }
            }
            func_80802180_chdodgemcontrol(param_0);
            func_808028E4_chdodgemcontrol(param_0);
            return;

        case 5:
            if (func_80101E14(param_0, 0.7283f) != 0) {
                _subaddieaudioquick_entrypoint_2(param_0, param_0->position, D_80804D48_chdodgemcontrol);
            }
            if (func_80101E4C(param_0, D_80804F74_chdodgemcontrol) != 0) {
                _subaddieaudioquick_entrypoint_2(param_0, param_0->position, D_80804D5C_chdodgemcontrol);
            }
            if (anctrl_isStopped(func_80104248(param_0))) {
                func_8080422C_chdodgemcontrol(param_0, 4);
            }
            return;

        case 6:
            if (func_80101E4C(param_0, D_80804F84_chdodgemcontrol) != 0) {
                _subaddieaudioquick_entrypoint_2(param_0, param_0->position, D_80804D74_chdodgemcontrol);
            }
            if (anctrl_isStopped(func_80104248(param_0))) {
                func_8080422C_chdodgemcontrol(param_0, 4);
            }
            return;

        case 7:
            if (func_80101E4C(param_0, D_80804F94_chdodgemcontrol) != 0) {
                _subaddieaudioquick_entrypoint_2(param_0, param_0->position, D_80804D8C_chdodgemcontrol);
            }
            if (func_80101E14(param_0, 0.39f) != 0) {
                _subaddieaudioquick_entrypoint_2(param_0, param_0->position, D_80804D48_chdodgemcontrol);
            }
            if (anctrl_isStopped(func_80104248(param_0))) {
                func_8080422C_chdodgemcontrol(param_0, 4);
            }
    }
}

void func_80803200_chdodgemcontrol(Actor *param_0)
{
    DodgemCarMem *local_0;
    Actor *local_1;
    DodgemControlMem *local_2;
    Actor *local_3;
    s32 local_5;
    f32 local_4[3];
    local_0 = actor_getAdditionalMem(param_0, 0);
    local_1 = actorList_getFromMarker(param_0->unk3C);
    local_2 = actor_getAdditionalMem(local_1, 0);
    for (local_5 = 0; local_5 < local_2->unkC2; local_5++) {
        if (local_5 != param_0->unk6C_0) {
            local_3 = func_8080000C_chdodgemcontrol(local_1, local_5);
            ml_vec3f_getVecFromYaw(local_4, param_0->rotation[1] - 145.0f, 325.0f);
            ml_vec3f_add(local_4, param_0->position);
            if (ml_vec3f_within_horizontal_distance(local_4, 110.0f, local_3->position)) {
                local_0->unk10 = 1.0f;
                if (rand_f() < 0.5f) {
                    param_0->unk54 = param_0->rotation[1] - 65.0f;
                } else {
                    param_0->unk54 = param_0->rotation[1] + 65.0f;
                }
                if (DODGEMCONTROL_DATA(param_0)->unkC < func_8080460C_chdodgemcontrol(param_0)) {
                    DODGEMCONTROL_DATA(param_0)->unkC += func_8080458C_chdodgemcontrol(param_0);
                }
                local_0->unk14 = 0.25f;
            }
            ml_vec3f_getVecFromYaw(local_4, param_0->rotation[1] + 145.0f, 325.0f);
            ml_vec3f_add(local_4, param_0->position);
            if (ml_vec3f_within_horizontal_distance(local_4, 110.0f, local_3->position)) {
                local_0->unk10 = 1.0f;
                if (rand_f() < 0.5f) {
                    param_0->unk54 = param_0->rotation[1] - 65.0f;
                } else {
                    param_0->unk54 = param_0->rotation[1] + 65.0f;
                }
                if (DODGEMCONTROL_DATA(param_0)->unkC < func_8080460C_chdodgemcontrol(param_0)) {
                    DODGEMCONTROL_DATA(param_0)->unkC += func_8080458C_chdodgemcontrol(param_0);
                }
                local_0->unk14 = 0.25f;
            }
        }
    }
}

void func_8080349C_chdodgemcontrol(Actor *param_0)
{
    DodgemCarMem *local_0;
    Actor *local_1;
    DodgemControlMem *local_2;
    Actor *local_3;
    s32 local_5;
    f32 local_4[3];
    f32 local_6;
    local_0 = actor_getAdditionalMem(param_0, 0);
    local_1 = actorList_getFromMarker(param_0->unk3C);
    local_2 = actor_getAdditionalMem(local_1, 0);
    for (local_5 = 0; local_5 < local_2->unkC2; local_5++) {
        if (local_5 != param_0->unk6C_0 &&
            (local_0->unk10 > 0.0f ||
             DODGEMCONTROL_DATA(param_0)->unk1C != (local_6 = local_5))) {
            local_3 = func_8080000C_chdodgemcontrol(local_1, local_5);
            ml_vec3f_getVecFromYaw(local_4, param_0->rotation[1] + 20.0f, 325.0f);
            ml_vec3f_add(local_4, param_0->position);
            if (ml_vec3f_within_horizontal_distance(local_4, 150.0f, local_3->position)) {
                local_0->unk10 = 1.0f;
                param_0->unk54 = param_0->rotation[1] - 65.0f;
                if (DODGEMCONTROL_DATA(param_0)->unkC >
                    func_8080460C_chdodgemcontrol(param_0) * 0.25f) {
                    DODGEMCONTROL_DATA(param_0)->unkC -= func_8080458C_chdodgemcontrol(param_0) * 2;
                }
                local_0->unk14 = 0.25f;
            }
            ml_vec3f_getVecFromYaw(local_4, param_0->rotation[1] - 20.0f, 325.0f);
            ml_vec3f_add(local_4, param_0->position);
            if (ml_vec3f_within_horizontal_distance(local_4, 150.0f, local_3->position)) {
                local_0->unk10 = 1.0f;
                param_0->unk54 = param_0->rotation[1] + 65.0f;
                if (DODGEMCONTROL_DATA(param_0)->unkC >
                    func_8080460C_chdodgemcontrol(param_0) * 0.25f) {
                    DODGEMCONTROL_DATA(param_0)->unkC -= func_8080458C_chdodgemcontrol(param_0) * 2;
                }
                local_0->unk14 = 0.25f;
            }
        }
    }
}

void func_8080372C_chdodgemcontrol(Actor *param_0, f32 param_1, f32 param_2)
{
    f32 local_0;
    f32 local_1;

    local_0 = mlDiffDegF(param_0->rotation[1], param_1);
    local_1 = mlDiffDegF(param_0->rotation[1], param_2);
    if (local_0 < 0.0f) {
        local_0 = -local_0;
    }
    if (local_1 < 0.0f) {
        local_1 = -local_1;
    }
    if (local_0 < local_1) {
        param_0->unk54 = param_1;
    } else {
        param_0->unk54 = param_2;
    }
}

void func_808037C8_chdodgemcontrol(Actor *param_0)
{
    DodgemCarMem *local_0;
    f32 local_4;
    Vec3f local_1;
    f32 local_2;

    local_0 = actor_getAdditionalMem(param_0, 0);
    local_4 = rand_fBounded(0.6f, 0.75f);
    if (720.0f * local_4 < param_0->position[0] || param_0->position[0] < -720.0f * local_4 ||
        720.0f * local_4 < param_0->position[2] || param_0->position[2] < -720.0f * local_4) {
        local_1 = D_80804FA0_chdodgemcontrol;
        local_2 = func_80102D78(param_0, local_1.f);
        func_8080372C_chdodgemcontrol(param_0, rand_fBounded(15.0f, 70.0f) + local_2,
                                      local_2 - rand_fBounded(15.0f, 70.0f));
        if (func_8080460C_chdodgemcontrol(param_0) * 0.5f < DODGEMCONTROL_DATA(param_0)->unkC) {
            DODGEMCONTROL_DATA(param_0)->unkC -= func_8080458C_chdodgemcontrol(param_0);
        }
        if (DODGEMCONTROL_DATA(param_0)->unkC < func_8080460C_chdodgemcontrol(param_0) * 0.5f) {
            DODGEMCONTROL_DATA(param_0)->unkC += func_8080458C_chdodgemcontrol(param_0);
        }
        local_0->unk14 = 0.25f;
    } else if (DODGEMCONTROL_DATA(param_0)->unkC < func_8080460C_chdodgemcontrol(param_0) * 0.75f) {
        DODGEMCONTROL_DATA(param_0)->unkC += func_8080458C_chdodgemcontrol(param_0);
    }
}

void func_808039B8_chdodgemcontrol(Actor *param_0)
{
    DodgemCarMem *local_0;
    Actor *local_1;
    DodgemControlMem *local_2;
    s32 local_18;
    Actor *local_3;
    DodgemCarMem *local_4;
    f32 local_8[3];
    f32 local_6[3];
    f32 local_7[3];
    f32 local_13;
    s32 local_19;
    f32 local_14;
    f32 local_15;
    f32 local_11[3];
    f32 local_12[3];
    f32 local_9[3];
    f32 local_10[3];

    local_0 = actor_getAdditionalMem(param_0, 0);
    local_1 = actorList_getFromMarker(param_0->unk3C);
    local_2 = actor_getAdditionalMem(local_1, 0);

    local_18 = 0;

    while (local_18 < local_2->unkC2) {
        if (local_18 != param_0->unk6C_0) {
            local_3 = func_8080000C_chdodgemcontrol(local_1, local_18);
            local_4 = actor_getAdditionalMem(local_3, 0);

            local_8[0] = local_3->position[0];
            local_8[1] = local_3->position[1];
            local_8[2] = local_3->position[2];

            ml_vec3f_getVecFromYaw(local_6, param_0->rotation[1], 75.0f);
            ml_vec3f_add(local_6, param_0->position);

            ml_vec3f_getVecFromYaw(local_7, local_3->rotation[1], 48.75f);
            ml_vec3f_add(local_7, local_3->position);

            if (position_isWithinRangeOf(param_0->position, 182.0f, local_8) ||
                position_isWithinRangeOf(local_6, 156.0f, local_8) ||
                position_isWithinRangeOf(param_0->position, 156.0f, local_7) ||
                position_isWithinRangeOf(local_6, 130.0f, local_7)) {
                local_13 = ml_vec3f_magnitude(DODGEMCONTROL_DATA(param_0)->unk10);

                if (local_18 == (s32) DODGEMCONTROL_DATA(param_0)->unk1C) {
                    param_0->unk50 = 0.0f;
                }

                if (ml_vec3f_magnitude(DODGEMCONTROL_DATA(local_3)->unk10) <= local_13) {
                    local_19 = (s32) func_800F1DF4(local_3->position, param_0->position);

                    local_14 = mlDiffDegF(local_3->rotation[1], (f32) local_19);

                    if (local_0->unk18 <= 0.0f) {
                        func_8010D930(1, 0, param_0->position, D_80804D5C_chdodgemcontrol);

                        local_0->unk18 = 1.0f;
                    }

                    if (-45.0f < local_14 && local_14 < 45.0f) {
                        func_80802764_chdodgemcontrol(local_3);
                    }

                    if (local_14 < -45.0f && -135.0f < local_14) {
                        func_80802824_chdodgemcontrol(local_3);
                    }

                    if (45.0f < local_14 && local_14 < 135.0f) {
                        func_80802884_chdodgemcontrol(local_3);
                    }

                    if (local_14 < -135.0f || 135.0f < local_14) {
                        func_808027C4_chdodgemcontrol(local_3);
                    }

                    if (DODGEMCONTROL_DATA(param_0)->unkC < 150.0f) {
                        DODGEMCONTROL_DATA(param_0)->unkC = 150.0f;
                    }

                    if ((param_0->unk6C_0 == 0) && (local_1->unk79_4 != 3)) {
                        DODGEMCONTROL_DATA(param_0)->unkC *= 0.8999938965f;

                        local_15 = (f32) local_19;

                        ml_vec3f_getVecFromYaw(local_0->vel, local_15, DODGEMCONTROL_DATA(param_0)->unkC * 0.5f);
                    } else {
                        DODGEMCONTROL_DATA(param_0)->unkC *= 0.6999969482f;

                        local_15 = (f32) local_19;

                        ml_vec3f_getVecFromYaw(local_0->vel, local_15, DODGEMCONTROL_DATA(param_0)->unkC * 1);
                    }

                    if (local_18 == 0 && (local_1->unk79_4 != 3)) {
                        DODGEMCONTROL_DATA(local_3)->unkC *= 0.5f;

                        ml_vec3f_getVecFromYaw(local_4->vel, local_15, -DODGEMCONTROL_DATA(param_0)->unkC * 3.0f);
                    } else {
                        DODGEMCONTROL_DATA(local_3)->unkC *= 0.6999969482f;

                        ml_vec3f_getVecFromYaw(local_4->vel, local_15, -DODGEMCONTROL_DATA(param_0)->unkC * 1);
                    }

                    ml_vec3f_getVecFromYaw(local_9, param_0->rotation[1], 48.75f);

                    ml_vec3f_getVecFromYaw(local_10, local_3->rotation[1], 48.75f);

                    func_80801084_chdodgemcontrol(param_0->position, local_3->position, 170.625f);

                    ml_vec3f_sum(local_11, local_9, param_0->position);

                    func_80801084_chdodgemcontrol(local_11, local_3->position, 170.625f);

                    ml_getdiff_vec3f(param_0->position, local_11, local_9);

                    ml_vec3f_sum(local_12, local_10, local_3->position);

                    func_80801084_chdodgemcontrol(param_0->position, local_12, 136.5f);

                    ml_getdiff_vec3f(local_3->position, local_12, local_10);

                    ml_vec3f_sum(local_11, local_9, param_0->position);

                    ml_vec3f_sum(local_12, local_10, local_3->position);

                    func_80801084_chdodgemcontrol(local_11, local_12, 136.5f);

                    ml_getdiff_vec3f(local_3->position, local_12, local_10);

                    ml_getdiff_vec3f(param_0->position, local_11, local_9);

                    local_14 = mlDiffDegF(param_0->rotation[1], (f32) (local_19 + 180));

                    if (-45.0f < local_14 && local_14 < 45.0f) {
                        func_80802104_chdodgemcontrol(param_0);
                    }

                    if (local_14 < -45.0f && -135.0f < local_14) {
                        func_80802104_chdodgemcontrol(param_0);
                    }

                    if (45.0f < local_14 && local_14 < 135.0f) {
                        func_80802104_chdodgemcontrol(param_0);
                    }

                    if (local_14 < -135.0f || 135.0f < local_14) {
                        func_80802104_chdodgemcontrol(param_0);
                    }

                    local_14 = mlDiffDegF(param_0->rotation[1], local_15);

                    if (-80.0f < local_14 && local_14 < 10.0f) {
                        local_0->unkC = DODGEMCONTROL_DATA(param_0)->unkC * 0.01f;
                    }

                    if (local_14 < 80.0f && 10.0f < local_14) {
                        local_0->unkC = DODGEMCONTROL_DATA(param_0)->unkC * -0.01f;
                    }

                    if (-170.0f < local_14 && local_14 < -100.0f) {
                        local_0->unkC = DODGEMCONTROL_DATA(param_0)->unkC * -0.01f;
                    }

                    if (local_14 < 170.0f && 80.0f < local_14) {
                        local_0->unkC = DODGEMCONTROL_DATA(param_0)->unkC * 0.01f;
                    }

                    local_14 = mlDiffDegF(local_3->rotation[1], local_15);

                    if (-80.0f < local_14 && local_14 < 10.0f) {
                        local_4->unkC = DODGEMCONTROL_DATA(param_0)->unkC * -0.01f;
                    }

                    if (local_14 < 80.0f && 10.0f < local_14) {
                        local_4->unkC = DODGEMCONTROL_DATA(param_0)->unkC * 0.01f;
                    }

                    if (-170.0f < local_14 && local_14 < -100.0f) {
                        local_4->unkC = DODGEMCONTROL_DATA(param_0)->unkC * 0.01f;
                    }

                    if (local_14 < 170.0f && 80.0f < local_14) {
                        local_4->unkC = DODGEMCONTROL_DATA(param_0)->unkC * -0.01f;
                    }
                }
            }
        }

        local_18++;
    }
}

void func_8080422C_chdodgemcontrol(Actor *param_0, s32 param_1)
{
    func_80101FDC(param_0, param_1);
    if (param_1 == 5 || param_1 == 6 || param_1 == 7) {
        anctrl_setPlaybackType(func_80104248(param_0), 2);
        return;
    }
    anctrl_setPlaybackType(func_80104248(param_0), 1);
}

void func_808042A4_chdodgemcontrol(Unk80132ED0 *param_0, s32 param_1)
{
    Actor *local_0;

    local_0 = actorList_getFromMarker(param_0);
    switch (param_1) {
        case 2:
            switch (local_0->unk6C_0) {
                case 1:
                    _subaddiedialog_entrypoint_11(local_0->unk3C, ASSET_10BB_DIALOG_DODGEM_CAR_TAUNT_1, 4, local_0->position,
                                                  ZOOMBOX_SPRITE_78_DODGEM_ORANGE);
                    break;
                case 2:
                    _subaddiedialog_entrypoint_11(local_0->unk3C, ASSET_10BD_DIALOG_DODGEM_CAR_TAUNT_2, 4, local_0->position,
                                                  ZOOMBOX_SPRITE_78_DODGEM_ORANGE);
                    break;
                case 3:
                    _subaddiedialog_entrypoint_11(local_0->unk3C, ASSET_10BC_DIALOG_DODGEM_CAR_TAUNT_3, 4, local_0->position,
                                                  ZOOMBOX_SPRITE_78_DODGEM_ORANGE);
            }
        case 3:
            switch (local_0->unk6C_0) {
                case 1:
                    func_8080422C_chdodgemcontrol(local_0, 5);
                    break;
                case 2:
                    func_8080422C_chdodgemcontrol(local_0, 7);
                    break;
                case 3:
                    func_8080422C_chdodgemcontrol(local_0, 6);
                    break;
            }
            break;
        case 0:
            func_8080422C_chdodgemcontrol(local_0, 2);
            break;
        case 1:
            func_8080422C_chdodgemcontrol(local_0, 4);
    }
}

void func_8080440C_chdodgemcontrol(Actor *param_0)
{
    DodgemCarMem *local_0;

    local_0 = actor_getAdditionalMem(param_0, 0);
    param_0->scale = 0.65f;
    ml_vec3f_clear(local_0->vel);
    local_0->unkC = 0.0f;
    switch (param_0->unk79_4) {
        case 0:
        case 1:
        case 2:
            switch (param_0->unk6C_0) {
                case 0:
                    func_80103140(param_0, ASSET_828_MODEL_WW_DODGEM_CAR_PLAYER, param_0->unk0->unk16);
                    func_800904F4(0x27, param_0->unk0);
                    func_800904C8(0x74);
                    param_0->unk64_20 = 1;
                    return;
                case 1:
                    func_8080422C_chdodgemcontrol(param_0, 5);
                    return;
                case 2:
                    func_8080422C_chdodgemcontrol(param_0, 7);
                    return;
                case 3:
                    func_8080422C_chdodgemcontrol(param_0, 6);
            }
            break;
        case 3:
            if (param_0->unk6C_0 < _gcstatusDll_entrypoint_11()) {
                param_0->unk64_29 = 1;
            }
    }
}

void func_8080455C_chdodgemcontrol(Actor *param_0)
{
    if (param_0->unk64_20)
        func_800904C8(0x28);
}

f32 func_8080458C_chdodgemcontrol(Actor *param_0)
{
    u32 temp_t6;
    temp_t6 = param_0->unk79_4;
    switch (temp_t6) {
        case 0:

        case 1:

        case 2:
            if (!param_0->unk6C_0) {
                return 60.0f;
            }
            return 50.0f;

        case 3:
            return 60.0f;

        default:
            return 0.0f;
    }
}

f32 func_8080460C_chdodgemcontrol(Actor *param_0)
{
    switch (param_0->unk79_4) {
        case 0:
            if (param_0->unk6C_0 == 0) {
                return 600.0f;
            }
            return 400.0f;

        case 1:
            if (param_0->unk6C_0 == 0) {
                return 600.0f;
            }
            return 500.0f;

        case 2:
            if (param_0->unk6C_0 == 0) {
                return 600.0f;
            }
            return 600.0f;

        case 3:
            return 600.0f;

        default:
            return 0.0f;
    }
}

f32 func_808046EC_chdodgemcontrol(Actor *param_0)
{
    u32 local_0;

    local_0 = param_0->unk79_4;
    switch (local_0) {
        case 0:
        case 1:
        case 2:
            if (!param_0->unk6C_0) {
                return 800.0f;
            }
            return 600.0f;
        case 3:
            return 600.0f;
        default:
            return 0.0f;
    }
}

void func_8080476C_chdodgemcontrol(Actor *param_0)
{
    Actor *local_1;
    Actor *local_2;
    DodgemControlMem *local_3;
    s32 local_4;
    s32 local_5;
    s32 local_6;
    s32 local_7;
    f32 local_0[3];

    local_1 = actorList_getFromMarker(param_0->unk3C);
    local_3 = actor_getAdditionalMem(local_1, 0);
    if (local_1->unk79_4 == 3) {
        if (param_0->unk50 <= 0.0f) {
            local_4 = rand_iBounded(0, local_3->unkC5);
            if ((s32) local_3->unkAC[local_4] == 1) {
                DODGEMCONTROL_DATA(param_0)->unk1C = local_4;
            }
            param_0->unk50 = rand_fBounded(3.0f, 5.0f);
        }
        param_0->unk54 =
            func_800F1DF4(param_0->position,
                          local_3->unk34[(s32) DODGEMCONTROL_DATA(param_0)->unk1C]);
    } else {
        local_2 = func_8080000C_chdodgemcontrol(local_1, 0);
        local_5 = 0;
        for (local_6 = 1; local_6 < local_3->unkC2; local_6++) {
            if (local_6 != param_0->unk6C_0 &&
                ml_vec3f_distance_sq(func_8080000C_chdodgemcontrol(local_1, local_6)->position,
                              local_2->position) < 90000.0f) {
                local_5++;
            }
        }
        if (local_5 >= 2) {
            if (param_0->unk50 <= 0.0f) {
                local_0[1] = 0.0f;
                local_0[0] = rand_fBounded(-600.0f, 600.0f);
                local_0[2] = rand_fBounded(-600.0f, 600.0f);
                param_0->unk54 = func_800F1DF4(param_0->position, local_0);
                param_0->unk50 = rand_fBounded(0.5f, 1.5f);
            }
        } else {
            param_0->unk54 = func_800F1DF4(param_0->position, local_2->position);
        }
    }
}

ActorData* chdodgemcontrol_entrypoint_2(void)
{
    return &D_80804FAC_chdodgemcontrol;
}
