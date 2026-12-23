#include "ch/beanstalkseed.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
} BeanstalkSeedData;


#define BEANSTALKSEED_DATA(a) ((BeanstalkSeedData*)(a)->actorData)

void func_80800804_chbeanstalkseed(Actor* arg0, s32 arg1);

void func_8080003C_chbeanstalkseed(Actor* arg0);
void func_80800000_chbeanstalkseed(Actor* arg0);
s32 func_8080026C_chbeanstalkseed(Actor* arg0, s32 msg, s32 arg2);
void func_808003D8_chbeanstalkseed(Actor *param_0);
void func_80800950_chbeanstalkseed(Actor* arg0, GraphicsBuffers* arg1);
s32 func_80800A0C_chbeanstalkseed(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_80800BD0_chbeanstalkseed[2] = {{0.0f, 0, 0}, {3.93f, ASSET_1FC_ANIM_COLLECTABLE_IDLE, 1}};

void func_80800000_chbeanstalkseed(Actor* arg0)
{
    if (flag_getValue(arg0->unk74_7 + FLAG_33D_CCL_SEED_1_COLLECTED)) {
        actorMarker_mark_delete(arg0->unk0);
    }
}

void func_8080003C_chbeanstalkseed(Actor* arg0)
{
    f32 frames1[5] = {0.07f, 0.2f, 0.57f, 0.7f, -1.0f};
    f32 frames2[3] = {0.37f, 0.87f, -1.0f};

    if (func_80101E4C(arg0, frames1)) {
        sfx_playFadeShorthand(((u16)(rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) + 0xDA800 + SFX_3F0_BOING, arg0->position, 0x3E800FA);
    } else if (func_80101E4C(arg0, frames2)) {
        sfx_playFadeShorthand(((u16)(rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) + 0xDA800 + SFX_4D5_UNKNOWN, arg0->position, 0x3E800FA);
    }
}

ActorData D_80800C00_chbeanstalkseed = {MARKER_127_BEANSTALK_SEED, PROP_40D_BEANSTALK_SEED, ASSET_8CF_MODEL_BEANSTALK_SEED, 1, D_80800BD0_chbeanstalkseed, func_8080003C_chbeanstalkseed,
    func_80105834, actor_draw, 0x3E8, 0, 0.0f, 0, 0, {{128, 0}}, NULL, func_80108ED0,
    0, 0, func_80800000_chbeanstalkseed, actor_new, {{-32768, 9216}}, func_8080026C_chbeanstalkseed,
    NULL};

s32 func_8080026C_chbeanstalkseed(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_3E_ACTOR_TOUCHED) {
        flag_setValueTrue(arg0->unk74_7 + FLAG_33D_CCL_SEED_1_COLLECTED);
        comusic_playTrack(0);
        inventory_incrementValue(ITEM_50_BEANSTALK_SEED);
        if (!flag_getValue(FLAG2_6BE_DIALOG_BEANSTALK_SEED) && character_getTransform(character_getActiveIndex()) == TRANSFORM_1_BK) {
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1430_DIALOG_BEANSTALK_SEED_MEET, 6, arg0->position, ZOOMBOX_SPRITE_0C_BANJO);
            flag_setValueTrue(FLAG2_6BE_DIALOG_BEANSTALK_SEED);
        }
        actorMarker_mark_delete(arg0->unk0);
        return TRUE;
    }
    return FALSE;
}

ActorData* chbeanstalkseed_entrypoint_0(void)
{
    return &D_80800C00_chbeanstalkseed;
}
s32 func_80800328_chbeanstalkseed(Actor* arg0)
{
    if (!func_8010C500(arg0)) {
        return FALSE;
    }
    if (!inventory_getValue(ITEM_50_BEANSTALK_SEED)) {
        return FALSE;
    }
    if (!character_includedInTransformMask(character_getActiveIndex(), ALLOW_BANJO | ALLOW_BK)) {
        return FALSE;
    }
    if (func_800F6720(character_getActiveIndex())) {
        return FALSE;
    }
    if (func_800F66F0(character_getActiveIndex())) {
        return FALSE;
    }
    return TRUE;
}

// Kind 2 (planting spot) update, by state.
void func_808003D8_chbeanstalkseed(Actor *param_0)
{
    s32 unk_0;
    f32 growth;
    s32 i;
    BaddieItem *item;
    Actor *found;
    f32 push;
    f32 hit_pos[3];

    switch (param_0->unk70_10) {
        case 1:
            if (func_80800328_chbeanstalkseed(param_0)) {
                item = actor_getOrAllocAdditionalMem(param_0, 1, 0x14);
                _subaddieitem_entrypoint_0(item, PROP_481_PICKUP_BEANSTALK_SEED, 0x3E8, 0);
                _subaddieitem_entrypoint_2(item);
                func_80101FDC(param_0, 2);
            }
            break;
        case 2:
            found = actor_getAdditionalMem(param_0, 1);
            if (_subaddieitem_entrypoint_3(param_0, param_0->position, (BaddieItem *) found)) {
                found = _subaddiefind_entrypoint_2(PROP_481_PICKUP_BEANSTALK_SEED, 0);
                if (found != NULL) {
                    param_0->rotation[1] = found->rotation[1];
                    actorMarker_mark_delete(found->unk0);
                }
                func_80800804_chbeanstalkseed(param_0, 3);
                actor_reallocAdditionalMem(param_0, 1, 0);
            }
            break;
        case 3:
            func_8010C964(param_0);
            break;
        case 4:
            if (timer_reachedValueInc(&param_0->unk58, 6.0f)) {
                func_80800804_chbeanstalkseed(param_0, 5);
                break;
            }
            growth = 0.00001f;
            for (i = 0; i < 8; i++) {
                if (param_0->unk58 < 0.75f * i) {
                    continue;
                }
                if (0.75f * (i + 1) < param_0[0].unk58) {
                    growth += 0.125f;
                } else {
                    growth += ml_sin_deg(ml_map_f(ml_remainder_f(param_0->unk58, 0.75f),
                                                           0.0f, 0.75f, 0.0f, 90.0f)) *
                               0.125f;
                }
            }
            BEANSTALKSEED_DATA(param_0)->unkC = param_0->unk54;
            param_0->unk54 = growth;
            param_0->scale = ml_map_f(param_0->unk58, 0.0f, 6.0f, 0.0f, 1.0f) * growth;
            if (ml_remainder_f(BEANSTALKSEED_DATA(param_0)->unkC, 0.125f) > ml_remainder_f(param_0->unk54, 0.125f)) {
                if (param_0->unk58 < 5.8f) {
                    func_800C3F48(
                        ((u16) (u32) (ml_map_f(param_0->unk58, 0.0f, 6.0f, 0.5f, 1.0f) *
                                      1023.0f)
                         << 21) +
                        0x1B5800 + SFX_41D_PULLING_NOISE);
                }
            }
            break;
        case 5:
            func_8010D254(hit_pos);
            if (ml_vec3f_within_horizontal_distance(hit_pos, param_0->scale * 150.0f, param_0->position)) {
                if (param_0->position[1] < hit_pos[1] && hit_pos[1] <= BEANSTALKSEED_DATA(param_0)->unk10[1]) {
                    _subaddieDll_entrypoint_4(param_0, 1);
                    push = ml_map_f(hit_pos[1], param_0->position[1], BEANSTALKSEED_DATA(param_0)->unk10[1],
                                            100.0f, 75.0f) *
                              param_0->scale;
                    i = character_getActiveIndex();
                    character_startPoleClimb(i, param_0->position, BEANSTALKSEED_DATA(param_0)->unk10, push, 1,
                                  1);
                    break;
                }
            }
            _subaddieDll_entrypoint_4(param_0, 0);
    }
}

void func_80800804_chbeanstalkseed(Actor* arg0, s32 arg1)
{
    switch (arg1) {
        case 1:
            arg0->unk64_16 = FALSE;
            break;

        case 3:
            arg0->unk64_16 = TRUE;
            func_80103140(arg0, ASSET_8CF_MODEL_BEANSTALK_SEED, arg0->unk0->unk16);
            flag_setValueTrue(arg0->unk74_7 - 0x33 + FLAG_356_CCL_BEANSTALK_1_PLANTED);
            break;

        case 4:
            _subaddieDll_entrypoint_4(arg0, 1);
            func_80103140(arg0, ASSET_8DD_MODEL_CCL_BEANSTALK, arg0->unk0->unk16);
            arg0->unk58 = 0.0f;
            arg0->scale = 0.01f;
            _capod_entrypoint_13(arg0->unk0, NULL, arg0->unk74_7 * 2 - 0x58, 0x6810);
            arg0->unk54 = 1.0f;
            func_800C3F48(0x3FFB5800 + SFX_41D_PULLING_NOISE);
            break;

        case 5:
            flag_setValueTrue(arg0->unk74_7 - 0x33 + FLAG_358_CCL_BEANSTALK_1_GROWN);
            _subaddieDll_entrypoint_4(arg0, 0);
            arg0->scale = 1.0f;
            func_8010A63C(arg0);
            break;
    }
    func_80102424(arg0, arg1);
}

void func_80800950_chbeanstalkseed(Actor* arg0, GraphicsBuffers* arg1)
{
    switch (arg0->unk70_10) {
        case 1:
        case 2:
            break;

        case 4:
            actor_draw(arg0, arg1);
            if (arg0->unk7C_12) {
                f32 rotation[3] = {0.0f, 0.0f, 0.0f};
                modelRender_setDepthMode(1);
                modelRender_draw(arg1, arg0->position, rotation, 1.0f, NULL, asset_load(ASSET_8CF_MODEL_BEANSTALK_SEED));
            }
            break;

        default:
            actor_draw(arg0, arg1);
            break;
    }
}

ActorData D_80800C54_chbeanstalkseed = {MARKER_158_GENERIC, PROP_480_CCL_BEANSTALK, ASSET_8DD_MODEL_CCL_BEANSTALK, 1, NULL, func_808003D8_chbeanstalkseed, func_80105834, func_80800950_chbeanstalkseed,
    0x7D0, 0, 0.0f, 0, 0, {{2, 1057}}, NULL, func_80108ED0, 0, 0, NULL, actor_new,
    {{-32736, 9218}}, func_80800A0C_chbeanstalkseed, NULL};

s32 func_80800A0C_chbeanstalkseed(Actor* arg0, s32 msg, s32 arg2)
{
    s32 id;

    switch (msg) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            _capod_entrypoint_14();
            event_sendToActorsOfType(PROP_40E_RAINBOW, EVENT_4C_SPELL_EFFECT_ENDED, 0);
            return 4;

        case EVENT_4B_MUMBO_MAGIC:
            if (arg0->unk70_10 == 3) {
                func_80800804_chbeanstalkseed(arg0, 4);
                return TRUE;
            }
            return FALSE;

        case EVENT_95_ACTOR_SPAWNED:
            ml_vec3f_copy(BEANSTALKSEED_DATA(arg0)->unk10, arg0->position);
            BEANSTALKSEED_DATA(arg0)->unk10[1] += 2412.0f * arg0->scale * 0.8f;
            id = arg0->unk74_7;
            if (id >= 0x33 || id < 0x35) {
                if (flag_getValue(id - 0x33 + FLAG_358_CCL_BEANSTALK_1_GROWN)) {
                    func_80800804_chbeanstalkseed(arg0, 5);
                    return TRUE;
                }
                if (flag_getValue(arg0->unk74_7 - 0x33 + FLAG_356_CCL_BEANSTALK_1_PLANTED)) {
                    func_80800804_chbeanstalkseed(arg0, 3);
                    return TRUE;
                }
                func_80800804_chbeanstalkseed(arg0, 1);
            }
            return TRUE;
    }
    return FALSE;
}

ActorData* chbeanstalkseed_entrypoint_1(void)
{
    return &D_80800C54_chbeanstalkseed;
}
