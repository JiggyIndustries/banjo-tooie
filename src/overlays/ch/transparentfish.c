#include "ch/transparentfish.h"
#include "core2/actorrespawn.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ u8 pad18[4];
    /* 0x1C */ f32 targetSpeed;
} TransparentFishData;

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
} TransparentFishArea;

typedef struct {
    /* 0x00 */ PropId unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
} TransparentFishConfig;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
} TransparentFishEntry;

#define TRANSPARENTFISH_DATA(a) ((TransparentFishData*)(a)->actorData)
#define TRANSPARENTFISH_CONFIG(i, field) (((i) != 0 && (i) < 13) ? D_80800FB4_chtransparentfish[i].field : 0)

void func_80800AC4_chtransparentfish(Actor* arg0, f32* arg1, s32 arg2);
void func_80800B60_chtransparentfish(void);
s32 func_80800E10_chtransparentfish(s32 count);
s32 func_80800EE0_chtransparentfish(s32 arg0);

void func_80800348_chtransparentfish(Actor* arg0);
void func_80800690_chtransparentfish(Actor* arg0, GraphicsBuffers* arg1);
void func_80800B30_chtransparentfish(Actor *arg0);
void func_808002B8_chtransparentfish(Actor* arg0);
s32 func_8080078C_chtransparentfish(Actor* arg0, s32 msg, s32 arg2);

TransparentFishEntry B_808010E0_chtransparentfish[20];
Unk80107388Entry D_80800F80_chtransparentfish[5] = {{1, 0}, {2, 0}, {2, 0}, {0, 0}, {3, 0}};
ActorAnimation D_80800F94_chtransparentfish[4] = {{0.0f, 0, 0}, {2.5f, ASSET_158_ANIM_SEEMEE_SWIM, 1}, {2.5f, ASSET_158_ANIM_SEEMEE_SWIM, 1}, {2.5f, ASSET_158_ANIM_SEEMEE_SWIM, 1}};
TransparentFishConfig D_80800FB4_chtransparentfish[13] = {{0, 0, 100}, {PROP_21F_JIGGY_REAL, -30, 100}, {PROP_136_CHEATO_PAGE_REAL, -50, 100}, {PROP_1C8_NEST_NORMAL_EGGS, -50, 100}, {PROP_1C9_NEST_FIRE_EGGS, -50, 100},
    {PROP_1CA_NEST_ICE_EGGS, -50, 100}, {PROP_1CB_NEST_GRENADE_EGGS, -50, 100}, {PROP_1CC_NEST_CLOCKWORK_EGGS, -70, 90}, {PROP_1CE_NEST_RED_FEATHERS, -70, 100}, {PROP_1CF_NEST_GOLD_FEATHERS, -70,
    100}, {PROP_1D7_NOTE, -50, 100}, {PROP_1D8_TREBLE_CLEF, -70, 70}, {PROP_220_EMPTY_HONEYCOMB_REAL, -50, 90}};
s16 D_80801050_chtransparentfish[36] = {
    29, ASSET_9D9_SPRITE_BUBBLE, 22, 4100, 27, 150, 150, 7, 1, 14, 10, 10, 21, 0, 204, 43, 768, 768, 32, -1, -257, 34,
    12, 23, 12, 23, 47, 64, 64, 0, 0, 25, 0, 51, 0, 0
};
ActorData D_80801098_chtransparentfish = {
    MARKER_12D_TRANSPARENT_FISH, PROP_295_TRANSPARENT_FISH, ASSET_6D9_MODEL_SEEMEE, 1, D_80800F94_chtransparentfish, func_80800348_chtransparentfish,
    func_80105834, func_80800690_chtransparentfish, 0x1388, 0, 0.0f, 0, 0, {{34, 291}},
    func_80800B30_chtransparentfish, func_80108ED0, 8, 0, func_808002B8_chtransparentfish,
    actor_new, {{-32704, 20495}}, func_8080078C_chtransparentfish, D_80800F80_chtransparentfish
};

void func_80800000_chtransparentfish(Actor* arg0)
{
    f32 turn;
    s32 atEdge;
    TransparentFishArea* area;

    area = func_800CC63C(arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    if (area->position[1] + area->unkE <= arg0->position[1]) {
        atEdge = TRUE;
        func_80102950(arg0, 355.0f);
    } else if (arg0->position[1] <= area->position[1] - area->unkE) {
        atEdge = TRUE;
        func_80102950(arg0, 5.0f);
    } else {
        atEdge = FALSE;
    }
    if (!_subaddieDll_entrypoint_11(arg0, arg0->unk54, arg0->scale * 3.0f * TRANSPARENTFISH_DATA(arg0)->speed)) {
        func_80102924(arg0, func_80102D78(arg0, area->position));
        arg0->unk58 = rand_fBounded(1.0f, 3.0f);
    } else {
        arg0->unk58 -= time_getDelta();
        if (arg0->unk58 <= 0.0f) {
            arg0->unk58 = rand_fBounded(1.0f, 3.0f);
            TRANSPARENTFISH_DATA(arg0)->targetSpeed = rand_fBounded(105.0f, 150.0f);
            if (!atEdge) {
                func_80102950(arg0, rand_fBounded(-8.333333f, 8.333333f));
            }
            turn = rand_fBounded(-35.0f, 35.0f);
            if (func_80102CCC(arg0)) {
                func_80102924(arg0, arg0->rotation[1] + turn);
            }
        }
    }
}

void func_80800204_chtransparentfish(Actor* arg0)
{
    f32 speed;

    speed = _subaddiejoy_entrypoint_3(arg0) * 300.0f;
    func_80102BAC(arg0, 0.5, 0.5f, 5.0f);
    if (TRANSPARENTFISH_DATA(arg0)->speed <= speed) {
        TRANSPARENTFISH_DATA(arg0)->speed = speed;
    } else {
        TRANSPARENTFISH_DATA(arg0)->speed -= TRANSPARENTFISH_DATA(arg0)->speed * 0.02f;
        if (TRANSPARENTFISH_DATA(arg0)->speed < 30.0f) {
            TRANSPARENTFISH_DATA(arg0)->speed = 0.0f;
        }
    }
    func_8010BA80(arg0, 0x200006, 0x20);
}

void func_808002B8_chtransparentfish(Actor* arg0)
{
    if (!flag_getValue(FLAG3_9F4_JRL_SEEMEE_PATTERN_APPLIED)) {
        flag_setValueTrue(FLAG3_9F4_JRL_SEEMEE_PATTERN_APPLIED);
        func_80800B60_chtransparentfish();
    }
    arg0->unk6C_0 = func_80800EE0_chtransparentfish(arg0->unk6C_21);
    TRANSPARENTFISH_DATA(arg0)->speed = 150.0f;
    TRANSPARENTFISH_DATA(arg0)->targetSpeed = 150.0f;
    TRANSPARENTFISH_DATA(arg0)->unk14 = _subaddiesect_entrypoint_1(arg0);
}

void func_80800348_chtransparentfish(Actor* arg0)
{
    s32 firstPerson;
    f32 pos[3];
    f32 size;
    s32 pad;
    Emitter *emitter;

    _subaddiesect_entrypoint_0(arg0, TRANSPARENTFISH_DATA(arg0)->unk14, 0xB);
    func_80800AC4_chtransparentfish(arg0, NULL, arg0->unk7C_12);
    if (func_800F52B8(character_getActiveIndex(), arg0->unk0) != 0x14) {
        firstPerson = func_800F690C(character_getActiveIndex());
        size = func_80103EAC(arg0);
        ml_vec3f_assign_value(pos, arg0->position[0], (firstPerson ? 0.5f : 0.25f) * size + arg0->position[1], arg0->position[2]);
        _sudeflect_entrypoint_0(pos, 0.0f, (firstPerson ? 0.75f : 0.5f) * size, 0x1E);
    }
    if (func_80101E14(arg0, 0.01f) && func_80102CCC(arg0)) {
        emitter = func_800B53A4(10);
        func_800BABB8(emitter, TRANSPARENTFISH_DATA(arg0)->unk0, NULL, arg0->scale, D_80801050_chtransparentfish);
        func_800BA994(emitter, arg0->rotation[0], arg0->rotation[1] - 35.0f, TRANSPARENTFISH_DATA(arg0)->speed * 1.1f,
            arg0->rotation[0], arg0->rotation[1] + 35.0f, TRANSPARENTFISH_DATA(arg0)->speed + TRANSPARENTFISH_DATA(arg0)->speed);
        func_800BA22C(emitter, 10);
    }
    if (arg0->unk70_10 == 1) {
        if (arg0->unk64_29) {
            func_80800204_chtransparentfish(arg0);
            func_80101CDC(arg0, ml_map_f(TRANSPARENTFISH_DATA(arg0)->speed, 0.0f, 300.0f, 3.0f, 1.5f));
        } else {
            func_80800000_chtransparentfish(arg0);
            func_80102BAC(arg0, 0.05f, 0.05f, 4.0f);
            func_80102C58(arg0, 0.05f, 0.01f, 0.5f);
            TRANSPARENTFISH_DATA(arg0)->speed = func_800F15F8(TRANSPARENTFISH_DATA(arg0)->speed, TRANSPARENTFISH_DATA(arg0)->targetSpeed, 2.0f);
            if (func_8010BA80(arg0, 0x26, 0x10)) {
                arg0->unk54 += 10.0f;
            }
        }
        TRANSPARENTFISH_DATA(arg0)->unk10 = ml_clamp_abs_f(mlDiffDegF(arg0->rotation[1], arg0->unk54) * 0.5f, 15.0f);
        arg0->rotation[2] = func_800F1FF0(arg0->rotation[2], TRANSPARENTFISH_DATA(arg0)->unk10, 0.01f, 0.005f, 0.1f);
    }
}

void func_80800690_chtransparentfish(Actor* arg0, GraphicsBuffers* arg1)
{
    f32 pos[3];

    actor_draw(arg0, arg1);
    if (arg0->unk7C_12) {
        func_800DBEFC(func_80104130(), 5, TRANSPARENTFISH_DATA(arg0)->unk0);
        if (TRANSPARENTFISH_CONFIG(arg0->unk6C_0, unk0) != 0) {
            func_800DBEFC(func_80104130(), 4, pos);
            pos[1] += TRANSPARENTFISH_CONFIG(arg0->unk6C_0, unk4);
            func_80800AC4_chtransparentfish(arg0, pos, 1);
        }
    }
}

s32 func_8080078C_chtransparentfish(Actor* arg0, s32 msg, s32 arg2)
{
    Actor* item;
    ActorMarker* marker;

    switch (msg) {
        case EVENT_3D_SPAWN_QUEUE_CALL:
            marker = arg0->unk0;
            if (TRANSPARENTFISH_CONFIG(arg0->unk6C_0, unk0) == PROP_21F_JIGGY_REAL) {
                if (!collectable_isCollected(JIGGY_26_JRL_SEEMEE, TYPE_1_JIGGY)) {
                    item = actorList_getFromMarker(func_800D10D4(JIGGY_26_JRL_SEEMEE, TYPE_1_JIGGY, arg0->position, 3, arg0->unk0));
                } else {
                    return FALSE;
                }
            } else if (TRANSPARENTFISH_CONFIG(arg0->unk6C_0, unk0) == PROP_136_CHEATO_PAGE_REAL) {
                if (!collectable_isCollected(CHEATO_PAGE_B_JRL_SEEMEE, TYPE_4_CHEATO)) {
                    item = actorList_getFromMarker(func_800D10D4(CHEATO_PAGE_B_JRL_SEEMEE, TYPE_4_CHEATO, arg0->position, 3, arg0->unk0));
                } else {
                    return FALSE;
                }
            } else if (TRANSPARENTFISH_CONFIG(arg0->unk6C_0, unk0) == PROP_220_EMPTY_HONEYCOMB_REAL) {
                if (!collectable_isCollected(EMPTY_HONEYCOMB_A_JRL_SEEMEE, TYPE_2_EMPTY_HONEYCOMB)) {
                    item = actorList_getFromMarker(func_800D10D4(EMPTY_HONEYCOMB_A_JRL_SEEMEE, TYPE_2_EMPTY_HONEYCOMB, arg0->position, 3, arg0->unk0));
                } else {
                    return FALSE;
                }
            } else {
                item = actor_spawnWithYaw_f32(TRANSPARENTFISH_CONFIG(arg0->unk6C_0, unk0), arg0->position, 0);
            }
            item->unk74_5 = FALSE;
            item->unk74_20 = FALSE;
            item->unk70_16 = FALSE;
            item->unk64_31 = FALSE;
            arg0 = actorList_getFromMarker(marker);
            _subaddielink_entrypoint_1(actor_getAdditionalMem(arg0, 0), item->unk0);
            func_80800AC4_chtransparentfish(arg0, arg0->position, 0);
            if (arg0->unk6C_0 != 0 && arg0->unk6C_0 < 13) {
                item->scale = D_80800FB4_chtransparentfish[arg0->unk6C_0].unk8 / 100.0f * arg0->scale;
            } else {
                item->scale = 0.0f;
            }
            return TRUE;

        case EVENT_01_EVIL_SPIRIT_POSSESS:
            func_80102424(arg0, 1);
            return TRUE;

        case EVENT_02_EVIL_SPIRIT_RELEASE:
            func_80107070(arg0, 1);
            return TRUE;

        case EVENT_95_ACTOR_SPAWNED:
            if (!_subaddielink_entrypoint_3(actor_getAdditionalMem(arg0, 0))) {
                actor_queueSpawnCall(arg0, 0);
            }
            return TRUE;

        default:
            return FALSE;
    }
}

void func_80800AC4_chtransparentfish(Actor* arg0, f32* arg1, s32 arg2)
{
    Actor* item;

    item = _subaddielink_entrypoint_4(actor_getAdditionalMem(arg0, 0));
    if (item != NULL) {
        if (arg1 != NULL) {
            ml_vec3f_copy(item->position, arg1);
        }
        item->unk64_16 = arg2;
    }
}

void func_80800B30_chtransparentfish(Actor *arg0)
{
    flag_setValueFalse(FLAG3_9F4_JRL_SEEMEE_PATTERN_APPLIED);
}

ActorData* chtransparentfish_entrypoint_0(void)
{
    return &D_80801098_chtransparentfish;
}
void func_80800B60_chtransparentfish(void)
{
    s32 i;
    s32 j;
    s32 count;
    s32 seed;
    s32 savedSeed;
    Prop* props[20];
    s32 tmp;
    s32 next;

    for (count = 0; count < 20; count++) {
        B_808010E0_chtransparentfish[count].unk0 = 0;
        B_808010E0_chtransparentfish[count].unk4 = -1;
        B_808010E0_chtransparentfish[count].unk8 = -1;
    }
    count = _gccubesearch_entrypoint_9(PROP_295_TRANSPARENT_FISH, props, 20);
    for (i = 0; i < count; i++) {
        B_808010E0_chtransparentfish[i].unk0 = props[i]->unk10_21;
        B_808010E0_chtransparentfish[i].unk4 = _gspropctrl_entrypoint_8(props[i]) - 50;
    }
    for (i = 0; i < count; i++) {
        for (j = 0; j < count; j++) {
            if (B_808010E0_chtransparentfish[i].unk0 < B_808010E0_chtransparentfish[j].unk0) {
                tmp = B_808010E0_chtransparentfish[j].unk0;
                B_808010E0_chtransparentfish[j].unk0 = B_808010E0_chtransparentfish[i].unk0;
                B_808010E0_chtransparentfish[i].unk0 = tmp;
            }
        }
    }
    if (flag_getValue(FLAG2_6C0_JRL_SEEMEE_PATTERN_SET)) {
        seed = flag_getMultipleValue(FLAG2_6C1_JRL_SEEMEE_PATTERN, 8);
    } else {
        seed = rand_iBounded(0, 0x100);
        flag_setMultipleValue(FLAG2_6C1_JRL_SEEMEE_PATTERN, seed, 8);
        flag_setValueTrue(FLAG2_6C0_JRL_SEEMEE_PATTERN_SET);
    }
    next = 0;
    savedSeed = rand_i();
    rand_setSeed(seed);
    while (!func_80800E10_chtransparentfish(count)) {
        i = rand_iBounded(0, count);
        if (B_808010E0_chtransparentfish[i].unk8 == -1) {
            B_808010E0_chtransparentfish[i].unk8 = B_808010E0_chtransparentfish[next++].unk4;
        }
    }
    rand_setSeed(savedSeed);
}

s32 func_80800E10_chtransparentfish(s32 count)
{
    s32 done;
    s32 i;

    done = TRUE;
    for (i = 0; i < count; i++) {
        done &= B_808010E0_chtransparentfish[i].unk8 != -1;
    }
    return done;
}

s32 func_80800EE0_chtransparentfish(s32 arg0)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        if (arg0 == B_808010E0_chtransparentfish[i].unk0) {
            return B_808010E0_chtransparentfish[i].unk8;
        }
    }
    return 0;
}
