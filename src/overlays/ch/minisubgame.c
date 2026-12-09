#include "ch/minisubgame.h"
#include "su/baddiemulti.h"
#include "ch/scorepoints.h"

typedef struct {
    /* 0x000 */ f32 position[0x3C][3];
    /* 0x2D0 */ u8 state[0x3C];
    /* 0x30C */ SubGame game;
} MiniSubGameMem;

typedef struct {
    /* 0x00 */ f32 timer;
    /* 0x04 */ u8 pad4[0xC];
    /* 0x10 */ s32 score;
    /* 0x14 */ s32 count;
    /* 0x18 */ s32 propCount;
} MiniSubGameData;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 range;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 duration;
    /* 0x18 */ f32 baseY;
    /* 0x1C */ s32 index;
} MiniSubData;

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ s16 range[2];
    /* 0x06 */ s16 time[2];
    /* 0x0A */ s16 unkA;
} MiniSubConfig;

#define MINISUBGAME_DATA(a) ((MiniSubGameData*)(a)->actorData)
#define MINISUB_DATA(a) ((MiniSubData*)(a)->actorData)

void func_80800A64_chminisubgame(Actor* arg0, s32 index);
s32 func_80800AAC_chminisubgame(Actor* arg0);
void func_80800BA8_chminisubgame(Actor* arg0, s32 textId, s32 arg2);
void func_808011DC_chminisubgame(Actor* arg0, s32 arg1, s32 arg2);
void func_80801248_chminisubgame(Actor* arg0);

s32 func_80801058_chminisubgame(Actor *actor, s32 msg, s32 source);
void func_808000C8_chminisubgame(Actor* arg0);
void func_80800430_chminisubgame(Actor* arg0);
void func_80800018_chminisubgame(Actor* arg0);
s32 func_80800484_chminisubgame(Actor* arg0, s32 msg, s32 arg2);
void func_80800EC8_chminisubgame(Actor* arg0);

Prop* B_80801590_chminisubgame[0x3C];
MiniSubConfig D_80801400_chminisubgame[3] = {{ASSET_76E_MODEL_MINI_SUB_CHALLENGE_MINE_RED, {200, 300}, {70, 70}, 50}, {ASSET_76F_MODEL_MINI_SUB_CHALLENGE_MINE_GREEN, {200, 300}, {70, 70}, 75}, {ASSET_770_MODEL_MINI_SUB_CHALLENGE_MINE_BLUE, {200,
    300}, {70, 70}, 100}};
ActorData D_80801424_chminisubgame = {MARKER_158_GENERIC, PROP_4AD_MINI_SUB_CHALLENGE_CONTROLLER, 0, 1, NULL, func_808000C8_chminisubgame, func_80102EC0, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 0}}, func_80800430_chminisubgame, NULL, 0x324, 0, func_80800018_chminisubgame,
    actor_new, {{-32768, 9218}}, func_80800484_chminisubgame, NULL};
ActorData D_8080146C_chminisubgame = {MARKER_1C7_MINI_SUB_CHALLENGE_SHRAPNEL, PROP_4AE_MINI_SUB_CHALLENGE_SHRAPNEL, ASSET_76E_MODEL_MINI_SUB_CHALLENGE_MINE_RED, 3, NULL, func_80800EC8_chminisubgame, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 260}}, NULL, func_80108ED0, 0, 0, NULL, actor_new,
    {{-32736, 0}}, func_80801058_chminisubgame, NULL};
s16 D_808014B4_chminisubgame[30] = {
    275, 22, 4096, 21, 0, 204, 43, 307, 409, 34, 256, 256, 102, 153, 14, 10, 20, 45, 1200, 1500, 27,
    -100, -200, 39, 200, 200, 400, 400, 0, 0
};
s16 D_808014F0_chminisubgame[34] = {
    1808, 29, ASSET_9D6_SPRITE_EXPLOSION, 21, 2, 153, 22, 4608, 14, 220, 240, 38, 0, 0, -100, 0, 0, 100, 25, 1, 1, 34,
    307, 409, 819, 1024, 42, 10, 10, 128, 140, 15, 0, 0
};
s16 D_80801534_chminisubgame[34] = {
    1296, 29, ASSET_9D6_SPRITE_EXPLOSION, 21, 2, 153, 22, 4608, 14, 60, 120, 38, 0, 0, -100, 0, 0, 100, 25, 0, 0, 34, 307,
    409, 1024, 1433, 42, 8, 8, 102, 102, 15, 0, 0
};
s16 D_80801578_chminisubgame[12] = {19, SFX_413_EXPLOSION_1, 27, 24, 1, 1000, 6000, 0, 0, 0, 0, 0};

ActorData* chminisubgame_entrypoint_0(void)
{
    return &D_80801424_chminisubgame;
}
ActorData* chminisubgame_entrypoint_1(void)
{
    return &D_8080146C_chminisubgame;
}
void func_80800018_chminisubgame(Actor* arg0)
{
    MiniSubGameMem* mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    MINISUBGAME_DATA(arg0)->propCount = _gccubesearch_entrypoint_9(PROP_1C0_SPAWN_POINT, B_80801590_chminisubgame, 0x3C);
    for (i = 0; i < MINISUBGAME_DATA(arg0)->propCount; i++) {
        _gspropctrl_entrypoint_11(B_80801590_chminisubgame[i], mem->position[i]);
    }
    _susubgame_entrypoint_0(arg0, &mem->game, 0);
    _susubgame_entrypoint_11(0);
}

void func_808000C8_chminisubgame(Actor* arg0)
{
    s32 textId[1];
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    MiniSubGameMem* mem;
    s32 index;
    s32 type;
    f32 r;
    s16 payload[2];
    MiniSubGameMem* mem2;

    switch (arg0->unk70_10) {
        case 2:
            func_800D24E8(0xFC, MINISUBGAME_DATA(arg0)->score, 0);
            if (func_800CEAD0(0)) {
                sp40 = 4;
                sp38 = minigameRecords_submit(0, RECORD_88_MINI_SUB_CHALLENGE_SCORE, MINISUBGAME_DATA(arg0)->score);
                mem = actor_getAdditionalMem(arg0, 0);
                func_800BF99C(0, 0x5AA, 1);
                func_80090708(2);
                _susubgame_entrypoint_5(arg0, &mem->game, 5, 1, 0);
                event_sendToActorsOfType(PROP_4AE_MINI_SUB_CHALLENGE_SHRAPNEL, EVENT_3E_ACTOR_TOUCHED, 0);
                if (game_isReplayMinigame()) {
                    if (sp38 == 1) {
                        textId[0] = 0x104A;
                        sp3C = 0x16;
                    } else if (sp38 == 0) {
                        textId[0] = 0x104B;
                        sp3C = 0x17;
                    } else {
                        textId[0] = 0x104C;
                        sp3C = 0x17;
                    }
                } else if (!collectable_isSpawned(JIGGY_1F_JRL_MINI_SUB_CHALLENGE, TYPE_1_JIGGY) && MINISUBGAME_DATA(arg0)->score >= 60) {
                    textId[0] = 0x1030;
                    sp40 = 0x44;
                    sp3C = 0x16;
                } else {
                    sp40 = 6;
                    if (!collectable_isSpawned(JIGGY_1F_JRL_MINI_SUB_CHALLENGE, TYPE_1_JIGGY)) {
                        switch (MINISUBGAME_DATA(arg0)->score) {
                            case 0:
                                textId[0] = 0x1034;
                                break;

                            case 1:
                                textId[0] = 0x1046;
                                break;

                            default:
                                textId[0] = 0x1032;
                                break;
                        }
                        sp3C = 0x17;
                    } else if (sp38 == 1) {
                        textId[0] = 0x1031;
                        sp3C = 0x16;
                    } else {
                        textId[0] = MINISUBGAME_DATA(arg0)->score ? 0x1033 : 0x1034;
                        sp3C = 0x17;
                    }
                }
                func_800FDC28(0);
                comusic_playTrack(sp3C);
                _subaddiedialog_entrypoint_11(arg0->unk0, textId[0], sp40, NULL, ZOOMBOX_SPRITE_22_GRUNTY);
                func_80101FDC(arg0, 3);
                break;
            }

        case 1:
            if (MINISUBGAME_DATA(arg0)->count < 15 && rand_percentChance(0.2f)) {
                index = func_80800AAC_chminisubgame(arg0);
                type = 0;
                r = rand_f();
                if (r < 0.1666666f) {
                    type = 2;
                } else if (r < 0.5f) {
                    type = 1;
                }
                if (index != -1) {
                    payload[0] = type;
                    payload[1] = index;
                    actor_queueSpawnCall(arg0, *(u32*)payload);
                }
            }
            break;

        case 5:
            if (collectable_isCollected(JIGGY_1F_JRL_MINI_SUB_CHALLENGE, TYPE_1_JIGGY) && timer_reachedZero_dupe(&MINISUBGAME_DATA(arg0)->timer)) {
                mem2 = actor_getAdditionalMem(arg0, 0);
                func_80090708(2);
                _susubgame_entrypoint_5(arg0, &mem2->game, 5, 1, 0);
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x46, NULL, ZOOMBOX_SPRITE_22_GRUNTY);
                func_80101FDC(arg0, 3);
            }
            break;
    }
}

void func_80800430_chminisubgame(Actor* arg0)
{
    MiniSubGameMem* mem = actor_getAdditionalMem(arg0, 0);

    _susubgame_entrypoint_11(0);
    if (_susubgame_entrypoint_2(arg0, &mem->game)) {
        _susubgame_entrypoint_4(arg0, &mem->game);
    }
}

s32 func_80800484_chminisubgame(Actor* arg0, s32 msg, s32 arg2)
{
    MiniSubGameMem* mem;
    Actor* sub;
    s32 index;
    s32 type;
    f32 position[3];
    f32 target[3];
    s16 payload[2];

    mem = actor_getAdditionalMem(arg0, 0);
    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            if (collectable_isSpawned(JIGGY_1F_JRL_MINI_SUB_CHALLENGE, TYPE_1_JIGGY) && !collectable_isCollected(JIGGY_1F_JRL_MINI_SUB_CHALLENGE, TYPE_1_JIGGY)) {
                func_80101FDC(arg0, 5);
                MINISUBGAME_DATA(arg0)->timer = 0.5f;
                break;
            }
            func_80090708(2);
            flag_setValueTrue(JRL_SEA_BOTTOM_CAVERN_SPECIFIC_FLAG_0_MINI_SUB_SHOOTOUT_INTRO_ACTIVE);
            if (game_isReplayMinigame()) {
                _susubgame_entrypoint_5(arg0, &mem->game, 5, 1, 0);
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1049_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_REPLAY_INTRO, 6, NULL, ZOOMBOX_SPRITE_22_GRUNTY);
                return TRUE;
            }
            if (flag_getValue(FLAG2_6E5_JRL_MINI_SUB_CHALLENGE_PLAYED)) {
                _susubgame_entrypoint_5(arg0, &mem->game, 5, 1, 0);
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_102D_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_RETURN, 6, NULL, ZOOMBOX_SPRITE_22_GRUNTY);
                return TRUE;
            }
            _susubgame_entrypoint_6(arg0, &mem->game, 5, 0x20, NULL);
            _subaddiedialog_entrypoint_11(arg0->unk0, !collectable_isSpawned(JIGGY_1F_JRL_MINI_SUB_CHALLENGE, TYPE_1_JIGGY) ? ASSET_102C_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_INTRO : ASSET_102D_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_RETURN, 6, NULL, ZOOMBOX_SPRITE_22_GRUNTY);
            return TRUE;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            index = ((s16*)&arg2)[1];
            type = ((s16*)&arg2)[0];
            if (index < 0) {
                ml_vec3f_copy(position, arg0->position);
            } else {
                ml_vec3f_copy(position, mem->position[index]);
                mem->state[index] = 1;
                MINISUBGAME_DATA(arg0)->count++;
            }
            sub = func_80108528(PROP_4AE_MINI_SUB_CHALLENGE_SHRAPNEL, position, 0, &arg0);
            sub->unk3C = arg0->unk0;
            if (index >= 0) {
                viewport_getPosition_vec3f(target);
                sub->rotation[1] = func_80102D78(arg0, target);
            }
            sub->unk6C_0 = type;
            MINISUB_DATA(sub)->index = index;
            func_80103140(sub, D_80801400_chminisubgame[type].unk0, 0);
            MINISUB_DATA(sub)->range = rand_fBounded(D_80801400_chminisubgame[type].range[0], D_80801400_chminisubgame[type].range[1]);
            sub->unk58 = MINISUB_DATA(sub)->duration = rand_fBounded(D_80801400_chminisubgame[type].time[0], D_80801400_chminisubgame[type].time[1]);
            MINISUB_DATA(sub)->baseY = sub->position[1];
            MINISUB_DATA(sub)->unk10 = 0.0f;
            sub->unk50 = D_80801400_chminisubgame[type].unkA;
            if (index < 0) {
                arg0->unk3C = sub->unk0;
            }
            if (index >= 0 || sub->unk6C_0 == 2) {
                _subaddiefade_entrypoint_2(sub);
            }
            return TRUE;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800BA8_chminisubgame(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            return TRUE;

        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            switch (((s16*)&arg2)[0]) {
                case ASSET_1032_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_LOSE:
                    return MINISUBGAME_DATA(arg0)->score;

                case ASSET_102C_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_INTRO:
                    return 60;

                case ASSET_1033_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_BEST_SCORE_NOT_BEATEN:
                case ASSET_104C_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_REPLAY_HIGH_SCORE_NOT_BEATEN:
                    if (((s16*)&arg2)[1] == 0) {
                        return MINISUBGAME_DATA(arg0)->score;
                    }
                    break;
            }
            return minigameRecords_get(RECORD_88_MINI_SUB_CHALLENGE_SCORE);

        case EVENT_2F_ACTOR_DIALOG_EVENT:
            payload[0] = ((s16*)&arg2)[1] - 1;
            payload[1] = -1;
            if (((s16*)&arg2)[1] == 3) {
                _susubgame_entrypoint_6(arg0, &mem->game, 9, 0xA0, NULL);
            }
            actor_queueSpawnCall(arg0, *(u32*)payload);
            if (arg0->unk3C) {
                event_sendToActorByMarker(arg0->unk3C, EVENT_3E_ACTOR_TOUCHED, 0);
                arg0->unk3C = NULL;
            }
            break;

        case EVENT_0E_CAMERA_UPDATE:
            if (arg2 == 9 && arg0->unk3C) {
                _capod_entrypoint_19(actorList_getFromMarker(arg0->unk3C)->position);
            }
            return 3;

        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg2 == 1) {
                func_80090708(0);
                _susubgame_entrypoint_4(arg0, &mem->game);
                func_80101FDC(arg0, 5);
                MINISUBGAME_DATA(arg0)->timer = 0.5f;
                return 4;
            }
            return 3;

        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return _susubgame_entrypoint_3(arg0, &mem->game, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 0x10);

        case EVENT_96_PLAYER_RESPAWN:
            if (!game_isReplayMinigame()) {
                return FALSE;
            }
            func_800BF99C(0, 0x5AA, 1);
            event_sendToActorsOfType(PROP_4AE_MINI_SUB_CHALLENGE_SHRAPNEL, EVENT_3E_ACTOR_TOUCHED, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x46, NULL, ZOOMBOX_SPRITE_22_GRUNTY);
            func_80101FDC(arg0, 3);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800A64_chminisubgame(Actor* arg0, s32 index)
{
    MiniSubGameMem* mem = actor_getAdditionalMem(arg0, 0);

    MINISUBGAME_DATA(arg0)->count--;
    mem->state[index] = 2;
}

s32 func_80800AAC_chminisubgame(Actor* arg0)
{
    MiniSubGameMem* mem;
    f32 playerPos[3];
    s32 i;
    s32 index;

    mem = actor_getAdditionalMem(arg0, 0);
    activePlayer_getCoords(playerPos);
    for (i = 0; i < MINISUBGAME_DATA(arg0)->propCount; i++) {
        index = rand_iBounded(0, MINISUBGAME_DATA(arg0)->propCount);
        if (ml_vec3f_distance(mem->position[index], playerPos) > 1200.0f) {
            if (mem->state[index] == 2) {
                mem->state[index] = 0;
            } else if (mem->state[index] == 0) {
                return index;
            }
        }
    }
    return -1;
}

void func_80800BA8_chminisubgame(Actor* arg0, s32 textId, s32 arg2)
{
    MiniSubGameMem* mem;
    s32 next;
    s32 sp2C;
    s32 mapId;
    s32 entrance;

    mem = actor_getAdditionalMem(arg0, 0);
    sp2C = 4;
    next = 0;
    switch (textId) {
        case ASSET_102C_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_INTRO:
        case ASSET_102D_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_RETURN:
        case ASSET_1049_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_REPLAY_INTRO:
            _susubgame_entrypoint_5(arg0, &mem->game, 5, 1, 0);
            if (flag_getValue(FLAG2_6E5_JRL_MINI_SUB_CHALLENGE_PLAYED) || game_isReplayMinigame()) {
                next = ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN;
            } else {
                next = ASSET_102E_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_INSTRUCTIONS_QUESTION;
                sp2C = 0x46;
            }
            break;

        case ASSET_102E_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_INSTRUCTIONS_QUESTION:
            if (arg2 == 1) {
                next = ASSET_102F_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_INSTRUCTIONS;
                sp2C = 0x46;
                _susubgame_entrypoint_6(arg0, &mem->game, 0xD, 0x20, NULL);
            } else {
                next = ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN;
            }
            break;

        case ASSET_102F_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_INSTRUCTIONS:
            if (arg0->unk3C) {
                event_sendToActorByMarker(arg0->unk3C, EVENT_3E_ACTOR_TOUCHED, 0);
                arg0->unk3C = NULL;
            }
            next = ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN;
            _susubgame_entrypoint_5(arg0, &mem->game, 5, 1, 0);
            break;

        case ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN:
            _susubgame_entrypoint_4(arg0, &mem->game);
            MINISUBGAME_DATA(arg0)->count = 0;
            MINISUBGAME_DATA(arg0)->score = 0;
            func_800D2770(0xFC, 0);
            func_800FDC28(0xC);
            func_8009055C(0x85, 1);
            func_80090708(0);
            func_80101FDC(arg0, 2);
            func_800CE8D8(0, 60.0f, 60);
            func_800CE88C(0, 1);
            _gcfrontend_entrypoint_9(0x6A);
            flag_setValueTrue(FLAG2_6E5_JRL_MINI_SUB_CHALLENGE_PLAYED);
            flag_setValueFalse(JRL_SEA_BOTTOM_CAVERN_SPECIFIC_FLAG_0_MINI_SUB_SHOOTOUT_INTRO_ACTIVE);
            func_800BF99C(0, 0x5AA, 0);
            break;

        case ASSET_1030_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_WIN:
            collectable_spawnItem(JIGGY_1F_JRL_MINI_SUB_CHALLENGE, TYPE_1_JIGGY, NULL, 1, NULL);
            _susubgame_entrypoint_6(arg0, &mem->game, 1, 0, NULL);
            break;

        case ASSET_1031_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_NEW_BEST_SCORE:
        case ASSET_1032_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_LOSE:
        case ASSET_1033_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_BEST_SCORE_NOT_BEATEN:
        case ASSET_1034_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_NO_POINTS:
        case ASSET_104A_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_REPLAY_NEW_HIGH_SCORE:
        case ASSET_104B_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_REPLAY_HIGH_SCORE_EQUALED:
        case ASSET_104C_DIALOG_GRUNTY_JRL_MINI_SUB_CHALLENGE_REPLAY_HIGH_SCORE_NOT_BEATEN:
            next = ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN;
            sp2C = 0x46;
            break;

        case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
            if (game_isReplayMinigame()) {
                if (arg2 == 1) {
                    _gcfrontend_entrypoint_11();
                } else {
                    _gcfrontend_entrypoint_10();
                }
            } else {
                if (arg2 == 1) {
                    mapId = MAP_181_JRL_SEA_BOTTOM_CAVERN;
                    entrance = 1;
                } else {
                    mapId = MAP_1A9_JRL_SEA_BOTTOM;
                    entrance = 0x1B;
                }
                func_8009055C(0x85, 0);
                func_80090708(0);
                func_80101FDC(arg0, 4);
                _gcgoto_entrypoint_1(mapId, entrance);
            }
            break;
    }
    if (next) {
        _subaddiedialog_entrypoint_11(arg0->unk0, next, sp2C, NULL, ZOOMBOX_SPRITE_22_GRUNTY);
    }
}

void func_80800EC8_chminisubgame(Actor* arg0)
{
    f32 target[3];
    f32 pos[3];

    switch (arg0->unk70_10) {
        case 3:
            if (MINISUB_DATA(arg0)->index >= 0) {
                viewport_getPosition_vec3f(target);
                arg0->unk54 = func_80102D78(arg0, target);
                func_80102BF8(arg0, 0.1f, 4.0f, 180.0f);
            }
            if (!flag_getValue(JRL_SEA_BOTTOM_CAVERN_SPECIFIC_FLAG_0_MINI_SUB_SHOOTOUT_INTRO_ACTIVE)) {
                func_80102424(arg0, 1);
            }
            break;

        case 1:
            if (arg0->unk58 < 5.0f) {
                func_80102424(arg0, 2);
            }

        case 2:
            func_8010D600(pos);
            arg0->unk54 = func_80102D78(arg0, pos);
            func_80102BF8(arg0, 0.1f, 4.0f, 180.0f);
            MINISUB_DATA(arg0)->unk10 += (240.0f + (arg0->unk58 / MINISUB_DATA(arg0)->duration) * -120.0f) * time_getDelta();
            arg0->position[1] = ml_sin_deg(MINISUB_DATA(arg0)->unk10) * arg0->unk50 + MINISUB_DATA(arg0)->baseY;
            if (timer_reachedZero(&arg0->unk58) || func_8010C9B0(arg0->position, MINISUB_DATA(arg0)->range)) {
                func_80801058_chminisubgame(arg0, EVENT_3E_ACTOR_TOUCHED, 0);
            }
            break;
    }
}

s32 func_80801058_chminisubgame(Actor *actor, s32 msg, s32 source)
{
    Actor *host;
    Unk80132ED0 *shooter;
    s32 unk_0;
    s32 points;
    s32 hit;

    host = NULL;
    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            shooter = (Unk80132ED0 *) source;
            // Matching: empty block steers IDO's code generation.
            if (&source) {
            }
            unk_0 = _subaddiemulti_entrypoint_5(shooter);
            points = actor->unk6C_0 + 1;
            // Matching: empty block steers IDO's code generation.
            if (1) {
            }
            host = actorList_getFromMarker(actor->unk3C);
            host->actorData[4] += points;
            // Matching: empty block steers IDO's code generation.
            if ((intptr_t) actor == points) {
            }
            _chscorepoints_entrypoint_2(points, unk_0, actor->position, 1);
            if (((((((shooter->unk18_16 & 1) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFF) & 0xFFFF) &
                 0xFFFF) &
                0xFFFF)) {
                event_sendToActorByMarker(shooter, EVENT_98_SHOT_SCORED, 0);
            }
        case EVENT_3E_ACTOR_TOUCHED:
            if (host == NULL) {
                host = actorList_getFromMarker(actor->unk3C);
            }
            actor_disableCollision(actor);
            if (!flag_getValue(JRL_SEA_BOTTOM_CAVERN_SPECIFIC_FLAG_0_MINI_SUB_SHOOTOUT_INTRO_ACTIVE)) {
                if (func_8010CC10(actor->position, MINISUB_DATA(actor)->range)) {
                    func_8010CCE0();
                    for (hit = func_8010CCEC(); hit != -1; hit = func_8010CCEC()) {
                        func_800F7A2C(hit, 7, actor->position);
                    }
                }
            }
            func_80801248_chminisubgame(actor);
            if (MINISUB_DATA(actor)->index >= 0) {
                func_80800A64_chminisubgame(host, MINISUB_DATA(actor)->index);
            }
            actor_mark_delete(actor);
            return 1;
        default:
            return 0;
        case EVENT_29_MODEL_LOADED:
        case EVENT_2A_MODEL_UNLOADED:
            return 1;
    }
}

void func_808011DC_chminisubgame(Actor* arg0, s32 arg1, s32 arg2)
{
    Emitter *particle;

    particle = func_800B53A4(arg2);
    func_800BA670(particle, arg1);
    func_800BABB8(particle, arg0->position, arg0->position, arg0->scale, D_808014B4_chminisubgame);
    func_800BA22C(particle, arg2);
}

void func_80801248_chminisubgame(Actor* arg0)
{
    if (!func_80090270()) {
        if (flag_getValue(JRL_SEA_BOTTOM_CAVERN_SPECIFIC_FLAG_0_MINI_SUB_SHOOTOUT_INTRO_ACTIVE) || !func_800CEAD0(0)) {
            func_800E1610(0, 20.0f, 0.6f, arg0->position);
            sfx_playCommandList(arg0->position, D_80801578_chminisubgame);
        }
    }
    func_808011DC_chminisubgame(arg0, arg0->unk6C_0 * 3 + 0x9A4, 2);
    func_808011DC_chminisubgame(arg0, arg0->unk6C_0 * 3 + 0x9A5, 6);
    func_808011DC_chminisubgame(arg0, arg0->unk6C_0 * 3 + 0x9A6, 4);
    func_800BABB8(0, arg0->position, NULL, 1.0f, D_808014F0_chminisubgame);
    func_800BABB8(0, arg0->position, NULL, 1.0f, D_80801534_chminisubgame);
}
