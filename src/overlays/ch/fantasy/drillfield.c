#include "ch/fantasy/drillfield.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ s32 index;
} DrillFieldData;

#define DRILLFIELD_DATA(a) ((DrillFieldData*)(a)->actorData)

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 yaw;
} DrillFieldSpot;

typedef struct {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 index;
} DrillFieldPile;

void func_808000C4_chfantasydrillfield(Actor *param_0);
s32 func_80800360_chfantasydrillfield(void);
void chfantasydrillfield_update(Actor* arg0);
void func_8080048C_chfantasydrillfield(Actor* arg0);
s32 chfantasydrillfield_eventHandler(Actor* arg0, s32 msg, s32 arg2);

DrillFieldPile B_80800A10_chfantasydrillfield[8];
s32 D_808008B0_chfantasydrillfield[8] = {PROP_40D_BEANSTALK_SEED, PROP_40D_BEANSTALK_SEED, PROP_229_HONEYCOMB, PROP_3DB_SPRINGY_STEP_SHOES, PROP_1F7_EMPTY_HONEYCOMB_SPAWN, PROP_1E9_EGG_NEST, PROP_4A6_FEATHER_NEST, 0};
DrillFieldSpot D_808008D0_chfantasydrillfield[8] = {{{4845.53f, 2.54e+03f, -5329.37f}, 0.0f}, {{3727.57f, 2.54e+03f, -5898.67f}, 45.0f},
    {{3982.39f, 2.54e+03f, -6356.72f}, 335.0f}, {{4253.13f, 2.54e+03f, -5679.16f},
    345.0f}, {{4760.04f, 2.54e+03f, -5970.08f}, 0.0f}, {{5161.16f, 2.54e+03f, -5691.5f},
    25.0f}, {{4477.09f, 2.54e+03f, -6476.48f}, 6e+01f}, {{5202.73f, 2.54e+03f, -6440.36f},
    -2e+01f}};
s16 D_80800950_chfantasydrillfield[28] = {
    29, ASSET_929_MODEL_CCL_DIRT_PILE_PIECE, 20, 22, 4102, 45, 600, 800, 43, 256, 512, 27, -1000, -800, 34, 256, 204, 192, 192, 7,
    2, 13, 100, 49, -50, -25, 0, 0
};
s16 D_80800988_chfantasydrillfield[30] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 1024, 1280, 22, 4096, 34, 384, 512, 1152, 1536, 21, 0, 38, 25, 0, 7, 45, 50, 100,
    32, -8537, 29120, 13, 100, 49, -50, -25, 0
};
ActorData D_808009C4_chfantasydrillfield = {MARKER_354_CCL_DRILL_FIELD, PROP_40A_CCL_DRILL_FIELD, ASSET_82C_MODEL_CCL_DIRT_PILE, 1, NULL, chfantasydrillfield_update, func_80105834, actor_draw,
    0x7D0, 0, 0.0f, 0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_8080048C_chfantasydrillfield,
    actor_new, {{-32768, 9216}}, chfantasydrillfield_eventHandler, NULL};

void func_80800000_chfantasydrillfield(Actor* arg0)
{
    Actor* piles[8];
    s32 i;
    s32 count;

    i = _subaddiefind_entrypoint_4(PROP_40A_CCL_DRILL_FIELD, piles, 8) - 1;
    count = 0;
    for (; i >= 0; i--) {
        if (piles[i]->unk6C_21 < arg0->unk6C_21) {
            count++;
        }
    }
    ml_vec3f_assign_value(arg0->position, D_808008D0_chfantasydrillfield[count].position[0], D_808008D0_chfantasydrillfield[count].position[1], D_808008D0_chfantasydrillfield[count].position[2]);
    arg0->rotation[1] = D_808008D0_chfantasydrillfield[count].yaw;
    func_80103014(arg0);
}

// Assigns an item to each pile; the shuffle seed is stored in flags 0x1DD-0x1E0.
void func_808000C4_chfantasydrillfield(Actor *param_0)
{
    Prop *piles[8];
    s32 count;
    s32 m;
    s32 i;
    s32 saved_seed;
    s32 j;
    s32 s0;
    s32 seed;
    s32 sp50;
    s32 s2;
    s32 sp48;
    s32 tmp_key;

    count = _gccubesearch_entrypoint_9(PROP_40A_CCL_DRILL_FIELD, piles, 8);
    for (s2 = 0; s2 < count; s2++) {
        B_80800A10_chfantasydrillfield[s2].id = piles[s2]->unk10_21;
        B_80800A10_chfantasydrillfield[s2].index = -1;
    }
    for (s2 = 0; s2 < count; s2++) {
        for (j = 0; j < count; j++) {
            if (B_80800A10_chfantasydrillfield[s2].id <
                B_80800A10_chfantasydrillfield[j].id) {
                tmp_key = B_80800A10_chfantasydrillfield[j].id;
                B_80800A10_chfantasydrillfield[j].id =
                    B_80800A10_chfantasydrillfield[s2].id;
                B_80800A10_chfantasydrillfield[s2].id = tmp_key;
            }
        }
    }
    s2 = 0;
    if (flag_getValue(FLAG_1DC_CCL_DIRT_PILES_PATTERN_SET) != 0) {
        sp50 = 4;
        seed = 0;
        for (s0 = 0; s0 < sp50; s0++) {
            seed = seed << 1;
            seed = flag_getValue(s0 + FLAG_1DD_CCL_DIRT_PILES_PATTERN_1) | seed;
        }
    } else {
        sp48 = 4;
        seed = rand_iBounded(0, 0x10);
        for (s0 = 0; s0 < sp48; s0++) {
            flag_setValue(s0 + FLAG_1DD_CCL_DIRT_PILES_PATTERN_1, (seed >> (3 - s0)) & 1);
        }
        flag_setValueTrue(FLAG_1DC_CCL_DIRT_PILES_PATTERN_SET);
    }
    saved_seed = rand_i();
    rand_setSeed(seed);
    if (func_80800360_chfantasydrillfield() == 0) {
        do {
            i = rand_iBounded(0, 8);
            if (B_80800A10_chfantasydrillfield[i].index == -1) {
                B_80800A10_chfantasydrillfield[i].index = s2;
                s2++;
            }
        } while (func_80800360_chfantasydrillfield() == 0);
    }
    rand_setSeed(saved_seed);
}

s32 func_80800360_chfantasydrillfield(void)
{
    s32 i;
    s32 done;

    done = TRUE;
    for (i = 0; i < 8; i++) {
        done &= (B_80800A10_chfantasydrillfield[i].index != -1);
    }
    return done;
}

s32 func_808003C8_chfantasydrillfield(s32 id)
{
    s32 i;
    s32 index;
    s32 done;

    index = 0;
    for (i = 0; i < 8; i++) {
        if (id == B_80800A10_chfantasydrillfield[i].id) {
            index = B_80800A10_chfantasydrillfield[i].index;
            B_80800A10_chfantasydrillfield[i].id = 0;
            break;
        }
    }
    done = TRUE;
    // BUG: 9 passes over 8 piles. Past the table the N64 reads the next heap block's header, which is not 0.
#ifdef AVOID_UB
    for (i = 0; i < ARRLEN(B_80800A10_chfantasydrillfield); i++) {
#else
    for (i = 0; i <= 8; i++) {
#endif
        done &= (B_80800A10_chfantasydrillfield[i].id == 0);
    }
    if (done) {
        flag_setValueFalse(FLAG3_A0F_CCL_DIRT_PILE_PATTERN_APPLIED);
    }
    return index;
}

void func_8080048C_chfantasydrillfield(Actor* arg0)
{
    func_80800000_chfantasydrillfield(arg0);
    if (!flag_getValue(FLAG3_A0F_CCL_DIRT_PILE_PATTERN_APPLIED)) {
        flag_setValueTrue(FLAG3_A0F_CCL_DIRT_PILE_PATTERN_APPLIED);
        func_808000C4_chfantasydrillfield(arg0);
    }
    DRILLFIELD_DATA(arg0)->index = func_808003C8_chfantasydrillfield(arg0->unk6C_21);
}

// func_808004E8_chfantasydrillfield
void chfantasydrillfield_update(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 1:
            func_80103110(arg0, 0);
            break;

        case 2:
            if (_subaddieDll_entrypoint_6(arg0, 0xB)) {
                actor_queueSpawnCall(arg0, 1);
            }
            break;
    }
}

// func_8080054C_chfantasydrillfield
s32 chfantasydrillfield_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    f32 from[3];
    f32 to[3];
    f32 hit[3];
    Actor* other;
    Actor* found;

    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            if (_subaddieDll_entrypoint_5(arg0, (Unk80132ED0 *) arg2)) {
                func_80103110(arg0, 1);
                func_80101FDC(arg0, 2);
            }
            return TRUE;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            ml_vec3f_copy(to, arg0->position);
            ml_vec3f_copy(from, arg0->position);
            from[1] += 200.0f;
            to[1] -= 200.0f;
            mapModel_intersectLine(from, to, hit, 0);
            switch (D_808008B0_chfantasydrillfield[DRILLFIELD_DATA(arg0)->index]) {
                case 0:
                    actorMarker_mark_delete(arg0->unk0);
                    break;

                case PROP_1F7_EMPTY_HONEYCOMB_SPAWN:
                    actorList_getFromMarker(func_800D10D4(EMPTY_HONEYCOMB_16_CCL_UNDERGROUND, TYPE_2_EMPTY_HONEYCOMB, to, 3, NULL));
                    break;

                default:
                    other = func_80108528(D_808008B0_chfantasydrillfield[DRILLFIELD_DATA(arg0)->index], to, 0, &arg0);
                    if (other->unk6C_9 == PROP_3DB_SPRINGY_STEP_SHOES) {
                        other->rotation[1] = 20.0f;
                    } else if (other->unk6C_9 == PROP_40D_BEANSTALK_SEED) {
                        other->unk74_7 = DRILLFIELD_DATA(arg0)->index;
                    }
                    break;
            }
            if (arg2) {
                flag_setValueTrue(DRILLFIELD_DATA(arg0)->index + FLAG_335_CCL_DIRT_PILE_BEANSTALK_SEED_1_BROKEN);
                _chskeletonexplode_entrypoint_7(arg0, arg0->position);
                actor_disableCollision(arg0);
                func_8010A624(arg0);
                actorMarker_mark_delete(arg0->unk0);
            }
            return TRUE;

        case EVENT_0F_SKELETON_EXPLODE_CREATED:
            sfx_playFadeShorthand(0x59919000 + SFX_413_EXPLOSION_1, arg0->position, 0x4B000FA);
            func_800BBCB8(arg0->position, arg0->position, 1.0f, 6, D_80800950_chfantasydrillfield);
            func_800BBCB8(arg0->position, arg0->position, 1.0f, 3, D_80800988_chfantasydrillfield);
            return TRUE;

        case EVENT_95_ACTOR_SPAWNED:
            if (flag_getValue(DRILLFIELD_DATA(arg0)->index + FLAG_335_CCL_DIRT_PILE_BEANSTALK_SEED_1_BROKEN)) {
                arg0->unk64_16 = FALSE;
                actor_disableCollision(arg0);
                func_8010A624(arg0);
                switch (D_808008B0_chfantasydrillfield[DRILLFIELD_DATA(arg0)->index]) {
                    case 0:
                        actorMarker_mark_delete(arg0->unk0);
                        break;

                    case PROP_1F7_EMPTY_HONEYCOMB_SPAWN:
                        if (collectable_isCollected(EMPTY_HONEYCOMB_16_CCL_UNDERGROUND, TYPE_2_EMPTY_HONEYCOMB)) {
                            actorMarker_mark_delete(arg0->unk0);
                        } else {
                            actor_queueSpawnCall(arg0, 0);
                        }
                        break;

                    default:
                        if (!_subaddiefind_entrypoint_5(D_808008B0_chfantasydrillfield[DRILLFIELD_DATA(arg0)->index], &found, 1, arg0->position, func_80103EAC(arg0), ml_vec3f_distance_sq)) {
                            actor_queueSpawnCall(arg0, 0);
                        }
                        break;
                }
            }
            flag_setValueFalse(FLAG3_A0F_CCL_DIRT_PILE_PATTERN_APPLIED);
            return TRUE;
    }
    return FALSE;
}

ActorData* chfantasydrillfield_entrypoint_0(void)
{
    return &D_808009C4_chfantasydrillfield;
}
