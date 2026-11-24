#include "ch/minisubgame.h"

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

typedef struct {
    u8 pad[0x18];
    u16 hi : 15;
    u16 b0 : 1;
} MS18;
extern s32 _subaddiemulti_entrypoint_5(Actor *);
extern void _chscorepoints_entrypoint_2(s32, s32, f32 *, s32);

s32 func_80801058_chminisubgame(Actor *actor, s32 msg, Actor *source);
void func_808000C8_chminisubgame(Actor* arg0);
void func_80800430_chminisubgame(Actor* arg0);
void func_80800018_chminisubgame(Actor* arg0);
s32 func_80800484_chminisubgame(Actor* arg0, s32 msg, s32 arg2);
void func_80800EC8_chminisubgame(Actor* arg0);
void actor_disableCollision_raw(Actor *);
void func_800F7A2C_raw(s32, s32, f32 *);
void func_8010114C_raw(Actor *, s32, s32);
s32 func_8010CC10_raw(f32 *, s32);

Prop* B_80801590_chminisubgame[1];
u8 B_80801590_chminisubgame_tail[4];
u8 B_80801590_chminisubgame_tail1[232];
MiniSubConfig D_80801400_chminisubgame[3] = {{0x76E, {200, 300}, {70, 70}, 50}, {0x76F, {200, 300}, {70, 70}, 75}, {0x770, {200,
    300}, {70, 70}, 100}};
ActorData D_80801424_chminisubgame = {344, 1197, 0, 1, NULL, func_808000C8_chminisubgame, func_80102EC0, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 0}}, func_80800430_chminisubgame, NULL, 0x324, 0, func_80800018_chminisubgame,
    func_80107C2C, {{-32768, 9218}}, func_80800484_chminisubgame, 0, 0};
ActorData D_8080146C_chminisubgame = {455, 1198, 0x76E, 3, NULL, func_80800EC8_chminisubgame, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 260}}, NULL, func_80108ED0, 0, 0, NULL, func_80107C2C,
    {{-32736, 0}}, func_80801058_chminisubgame, 0, 0};
s32 D_808014B4_chminisubgame[15] = {0x1130016, 0x10000015, 204, 0x2B0133, 0x1990022, 0x1000100, 0x660099, 0xE000A, 0x14002D,
    0x4B005DC, 0x1BFF9C, 0xFF380027, 0xC800C8, 0x1900190, 0};
s32 D_808014F0_chminisubgame[17] = {0x710001D, 0x9D60015, 0x20099, 0x161200, 0xE00DC, 0xF00026, 0, 0xFF9C0000, 100,
    0x190001, 0x10022, 0x1330199, 0x3330400, 0x2A000A, 0xA0080, 0x8C000F, 0};
s32 D_80801534_chminisubgame[17] = {0x510001D, 0x9D60015, 0x20099, 0x161200, 0xE003C, 0x780026, 0, 0xFF9C0000, 100,
    0x190000, 34, 0x1330199, 0x4000599, 0x2A0008, 0x80066, 0x66000F, 0};
s32 D_80801578_chminisubgame[6] = {0x130413, 0x1B0018, 0x103E8, 0x17700000, 0, 0};

ActorData* chminisubgame_entrypoint_0()
{
    return &D_80801424_chminisubgame;
}
ActorData* chminisubgame_entrypoint_1()
{
    return &D_8080146C_chminisubgame;
}
void func_80800018_chminisubgame(Actor* arg0)
{
    MiniSubGameMem* mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    MINISUBGAME_DATA(arg0)->propCount = _gccubesearch_entrypoint_9(0x1C0, B_80801590_chminisubgame, 0x3C);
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
                sp38 = func_800D2054(0, 0x88, MINISUBGAME_DATA(arg0)->score);
                mem = actor_getAdditionalMem(arg0, 0);
                func_800BF99C(0, 0x5AA, 1);
                func_80090708(2);
                _susubgame_entrypoint_5(arg0, &mem->game, 5, 1, 0);
                event_sendToActorsOfType(0x4AE, 0x3E, 0);
                if (func_800D395C()) {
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
                } else if (!collectable_isSpawned(JRL_MINI_SUB_CHALLENGE, TYPE_1_JIGGY) && MINISUBGAME_DATA(arg0)->score >= 60) {
                    textId[0] = 0x1030;
                    sp40 = 0x44;
                    sp3C = 0x16;
                } else {
                    sp40 = 6;
                    if (!collectable_isSpawned(JRL_MINI_SUB_CHALLENGE, TYPE_1_JIGGY)) {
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
                func_800FC6B0(sp3C);
                _subaddiedialog_entrypoint_11(arg0->unk0, textId[0], sp40, NULL, 0x22);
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
                    func_80108B04(arg0, *(u32*)payload);
                }
            }
            break;

        case 5:
            if (collectable_isCollected(JRL_MINI_SUB_CHALLENGE, TYPE_1_JIGGY) && timer_reachedZero_dupe(&MINISUBGAME_DATA(arg0)->timer)) {
                mem2 = actor_getAdditionalMem(arg0, 0);
                func_80090708(2);
                _susubgame_entrypoint_5(arg0, &mem2->game, 5, 1, 0);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEB, 0x46, NULL, 0x22);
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
            if (collectable_isSpawned(JRL_MINI_SUB_CHALLENGE, TYPE_1_JIGGY) && !collectable_isCollected(JRL_MINI_SUB_CHALLENGE, TYPE_1_JIGGY)) {
                func_80101FDC(arg0, 5);
                MINISUBGAME_DATA(arg0)->timer = 0.5f;
                break;
            }
            func_80090708(2);
            flag_setValueTrue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
            if (func_800D395C()) {
                _susubgame_entrypoint_5(arg0, &mem->game, 5, 1, 0);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1049, 6, NULL, 0x22);
                return TRUE;
            }
            if (flag_getValue(FLAG2_6E5_UNK)) {
                _susubgame_entrypoint_5(arg0, &mem->game, 5, 1, 0);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x102D, 6, NULL, 0x22);
                return TRUE;
            }
            _susubgame_entrypoint_6(arg0, &mem->game, 5, 0x20, NULL);
            _subaddiedialog_entrypoint_11(arg0->unk0, !collectable_isSpawned(JRL_MINI_SUB_CHALLENGE, TYPE_1_JIGGY) ? 0x102C : 0x102D, 6, NULL, 0x22);
            return TRUE;

        case 0x3D:
            index = ((s16*)&arg2)[1];
            type = ((s16*)&arg2)[0];
            if (index < 0) {
                ml_vec3f_copy(position, arg0->position);
            } else {
                ml_vec3f_copy(position, mem->position[index]);
                mem->state[index] = 1;
                MINISUBGAME_DATA(arg0)->count++;
            }
            sub = func_80108528(0x4AE, position, 0, &arg0);
            sub->unk3C = arg0->unk0;
            if (index >= 0) {
                func_800E3980(target);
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

        case 0x30:
            switch (((s16*)&arg2)[0]) {
                case 0x1032:
                    return MINISUBGAME_DATA(arg0)->score;

                case 0x102C:
                    return 60;

                case 0x1033:
                case 0x104C:
                    if (((s16*)&arg2)[1] == 0) {
                        return MINISUBGAME_DATA(arg0)->score;
                    }
                    break;
            }
            return func_800D211C(0x88);

        case 0x2F:
            payload[0] = ((s16*)&arg2)[1] - 1;
            payload[1] = -1;
            if (((s16*)&arg2)[1] == 3) {
                _susubgame_entrypoint_6(arg0, &mem->game, 9, 0xA0, NULL);
            }
            func_80108B04(arg0, *(u32*)payload);
            if (arg0->unk3C) {
                func_8010114C(arg0->unk3C, 0x3E, 0);
                arg0->unk3C = NULL;
            }
            break;

        case 0xE:
            if (arg2 == 9 && arg0->unk3C) {
                _capod_entrypoint_19(func_80106790(arg0->unk3C)->position);
            }
            return 3;

        case 0xB:
            if (arg2 == 1) {
                func_80090708(0);
                _susubgame_entrypoint_4(arg0, &mem->game);
                func_80101FDC(arg0, 5);
                MINISUBGAME_DATA(arg0)->timer = 0.5f;
                return 4;
            }
            return 3;

        case 0x57:
            return _susubgame_entrypoint_3(arg0, &mem->game, arg2 & 0xFFFF, (u32)(arg2 & 0xFFFF0000) >> 0x10);

        case 0x96:
            if (!func_800D395C()) {
                return FALSE;
            }
            func_800BF99C(0, 0x5AA, 1);
            event_sendToActorsOfType(0x4AE, 0x3E, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEB, 0x46, NULL, 0x22);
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
        case 0x102C:
        case 0x102D:
        case 0x1049:
            _susubgame_entrypoint_5(arg0, &mem->game, 5, 1, 0);
            if (flag_getValue(FLAG2_6E5_UNK) || func_800D395C()) {
                next = 0xCEC;
            } else {
                next = 0x102E;
                sp2C = 0x46;
            }
            break;

        case 0x102E:
            if (arg2 == 1) {
                next = 0x102F;
                sp2C = 0x46;
                _susubgame_entrypoint_6(arg0, &mem->game, 0xD, 0x20, NULL);
            } else {
                next = 0xCEC;
            }
            break;

        case 0x102F:
            if (arg0->unk3C) {
                func_8010114C(arg0->unk3C, 0x3E, 0);
                arg0->unk3C = NULL;
            }
            next = 0xCEC;
            _susubgame_entrypoint_5(arg0, &mem->game, 5, 1, 0);
            break;

        case 0xCEC:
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
            flag_setValueTrue(FLAG2_6E5_UNK);
            flag_setValueFalse(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
            func_800BF99C(0, 0x5AA, 0);
            break;

        case 0x1030:
            collectable_spawnItem(JRL_MINI_SUB_CHALLENGE, TYPE_1_JIGGY, NULL, 1, NULL);
            _susubgame_entrypoint_6(arg0, &mem->game, 1, 0, NULL);
            break;

        case 0x1031:
        case 0x1032:
        case 0x1033:
        case 0x1034:
        case 0x104A:
        case 0x104B:
        case 0x104C:
            next = 0xCEB;
            sp2C = 0x46;
            break;

        case 0xCEB:
            if (func_800D395C()) {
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
        _subaddiedialog_entrypoint_11(arg0->unk0, next, sp2C, NULL, 0x22);
    }
}

void func_80800EC8_chminisubgame(Actor* arg0)
{
    f32 target[3];
    f32 pos[3];

    switch (arg0->unk70_10) {
        case 3:
            if (MINISUB_DATA(arg0)->index >= 0) {
                func_800E3980(target);
                arg0->unk54 = func_80102D78(arg0, target);
                func_80102BF8(arg0, 0.1f, 4.0f, 180.0f);
            }
            if (!flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG)) {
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
            arg0->position[1] = func_80013970(MINISUB_DATA(arg0)->unk10) * arg0->unk50 + MINISUB_DATA(arg0)->baseY;
            if (timer_reachedZero(&arg0->unk58) || func_8010C9B0(arg0->position, MINISUB_DATA(arg0)->range)) {
                func_80801058_chminisubgame(arg0, 0x3E, 0);
            }
            break;
    }
}

s32 func_80801058_chminisubgame(Actor *actor, s32 msg, Actor *source)
{
    Actor *host;
    Actor *shooter;
    s32 unk_0;
    s32 points;
    s32 hit;

    host = NULL;
    switch (msg) {
        case 0x40:
            shooter = source;
            // Matching: empty block steers IDO's code generation.
            if (&source) {
            }
            unk_0 = _subaddiemulti_entrypoint_5(shooter);
            points = actor->unk6C_0 + 1;
            // Matching: empty block steers IDO's code generation.
            if (1) {
            }
            host = func_80106790(actor->unk3C);
            host->actorData[4] += points;
            // Matching: empty block steers IDO's code generation.
            if ((s32) actor == points) {
            }
            _chscorepoints_entrypoint_2(points, unk_0, actor->position, 1);
            if ((((((((MS18 *) shooter)->b0 & 1) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFF) & 0xFFFF) &
                 0xFFFF) &
                0xFFFF) {
                func_8010114C_raw(shooter, 0x98, 0);
            }
        case 0x3E:
            if (host == NULL) {
                host = func_80106790(actor->unk3C);
            }
            actor_disableCollision_raw(actor);
            if (!flag_getValue(0)) {
                if (func_8010CC10_raw(actor->position, *(s32 *) ((u8 *) actor + 0x24))) {
                    func_8010CCE0();
                    for (hit = func_8010CCEC(); hit != -1; hit = func_8010CCEC()) {
                        func_800F7A2C_raw(hit, 7, actor->position);
                    }
                }
            }
            func_80801248_chminisubgame(actor);
            if ((s32) actor->actorData[7] >= 0) {
                func_80800A64_chminisubgame(host, actor->actorData[7]);
            }
            actor_mark_delete(actor);
            return 1;
        default:
            return 0;
        case 0x29:
        case 0x2A:
            return 1;
    }
}

void func_808011DC_chminisubgame(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 particle;

    particle = func_800B53A4(arg2);
    func_800BA670(particle, arg1);
    func_800BABB8(particle, arg0->position, arg0->position, arg0->scale, D_808014B4_chminisubgame);
    func_800BA22C(particle, arg2);
}

void func_80801248_chminisubgame(Actor* arg0)
{
    if (!func_80090270()) {
        if (flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG) || !func_800CEAD0(0)) {
            func_800E1610(0, 20.0f, 0.6f, arg0->position);
            func_800C4AF0(arg0->position, D_80801578_chminisubgame);
        }
    }
    func_808011DC_chminisubgame(arg0, arg0->unk6C_0 * 3 + 0x9A4, 2);
    func_808011DC_chminisubgame(arg0, arg0->unk6C_0 * 3 + 0x9A5, 6);
    func_808011DC_chminisubgame(arg0, arg0->unk6C_0 * 3 + 0x9A6, 4);
    func_800BABB8(0, arg0->position, NULL, 1.0f, D_808014F0_chminisubgame);
    func_800BABB8(0, arg0->position, NULL, 1.0f, D_80801534_chminisubgame);
}
