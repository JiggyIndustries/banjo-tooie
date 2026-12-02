#include "ch/honey.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
} HoneyData;

#define HONEY_DATA(a) ((HoneyData*)(a)->actorData)

s32 func_80800EB0_chhoney(Actor* arg0);

extern s32 D_80127194;
extern u8 D_8012762C;

void func_80800688_chhoney(Actor *current);
void func_80800A5C_chhoney(Actor* arg0);
void func_80800634_chhoney(Actor* arg0);
void func_80800244_chhoney(Actor* arg0);
s32 func_8080046C_chhoney(Actor* arg0, s32 arg1, s32 arg2);

s16 D_80801020_chhoney[4] = {PROP_229_HONEYCOMB, PROP_196_RANDOM_STOP_HONEYCOMB, PROP_197_SKILL_STOP_HONEYCOMB, -1};
s16 D_80801028_chhoney[8] = {19, SFX_657_HONEYCOMB_HEALTH_CYCLE, 22, 10000, 290, 2, 29, 0};
s16 D_80801038_chhoney[8] = {19, SFX_679_UNKNOWN, 22, 18000, 1, 1500, 2500, 0};
ActorData D_80801048_chhoney = {MARKER_055_HONEYCOMB, PROP_229_HONEYCOMB, ASSET_704_MODEL_HONEYCOMB_1, 1, NULL, func_80800A5C_chhoney, func_80105834, actor_drawWithPreDrawEvent, 0xBB8,
    0, 1.8f, 0, 0, {{16384, 0}}, func_80800634_chhoney, func_80108ED0, 0, 0, func_80800244_chhoney,
    actor_new, {{-32256, 28752}}, func_8080046C_chhoney, NULL};
ActorData D_80801090_chhoney = {MARKER_22B_RANDOM_STOP_HONEYCOMB, PROP_196_RANDOM_STOP_HONEYCOMB, ASSET_705_MODEL_HONEYCOMB_2, 1, NULL, func_80800A5C_chhoney, func_80105834, actor_drawWithPreDrawEvent, 0xBB8,
    0, 1.8f, 0, 0, {{16544, 0}}, func_80800634_chhoney, func_80108ED0, 0, 0, func_80800244_chhoney,
    actor_new, {{-32256, 28752}}, func_8080046C_chhoney, NULL};
ActorData D_808010D8_chhoney = {MARKER_22C_SKILL_STOP_HONEYCOMB, PROP_197_SKILL_STOP_HONEYCOMB, ASSET_705_MODEL_HONEYCOMB_2, 1, NULL, func_80800A5C_chhoney, func_80105834, actor_drawWithPreDrawEvent, 0xBB8,
    0, 1.8f, 0, 0, {{16544, 0}}, func_80800634_chhoney, func_80108ED0, 0, 0, func_80800244_chhoney,
    actor_new, {{-32256, 28752}}, func_8080046C_chhoney, NULL};

f32 func_80800000_chhoney(void)
{
    switch (D_8012762C) {
        case LEVEL_13_SPIRAL_MOUNTAIN:
            return 1.0f;
        case LEVEL_10_MAYAHEM_TEMPLE:
            return 0.7999878f;
        case LEVEL_F_GLITTER_GULCH_MINE:
            return 0.59999084f;
        case LEVEL_12_WITCHYWORLD:
            return 0.3999939f;
        case LEVEL_14_JOLLY_ROGERS_LAGOON:
            return 0.2999878f;
        case LEVEL_15_TERRYDACTYLAND:
            return 0.19999695f;
        case LEVEL_16_GRUNTY_INDUSTRIES:
            return 0.099990845f;
        case LEVEL_17_HAILFIRE_PEAKS:
            return 0.07499695f;
        case LEVEL_18_CLOUD_CUCKOOLAND:
            return 0.049987793f;
        case LEVEL_19_CAULDRON_KEEP:
            return 0.049987793f;
        case LEVEL_1A_ISLE_O_HAGS:
            return 0.7999878f;
        default:
            return 0.0f;
    }
}

void func_808000C4_chhoney(Actor* arg0, s32 arg1)
{
    if (arg0->unk70_10 == 2 || arg0->unk70_10 == 3) {
        HONEY_DATA(arg0)->unkC = 0.0f;
    }
    func_80101FDC(arg0, arg1);
    switch (arg0->unk70_10) {
        case 7:
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_CE6_DIALOG_RANDOM_STOP_HONEYCOMB_MEET, 0xC, arg0->position, 0);
            break;
        case 8:
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_CE7_DIALOG_SKILL_STOP_HONEYCOMB_MEET, 0xC, arg0->position, 0);
            break;
        case 3:
            func_80090708(2);
            func_800CE8D8(6, 10.0f, 10);
            func_800CE88C(6, 1);
            func_800FA9F4(0, 1);
            arg0->unk58 = HONEY_DATA(arg0)->unk14;
            break;
        case 2:
            func_80090708(2);
            func_800CE8D8(6, 10.0f, 10);
            func_800CE88C(6, 1);
            func_800FA9F4(0, 1);
            arg0->unk58 = HONEY_DATA(arg0)->unk14;
            break;
        case 5:
        case 6:
            arg0->unk58 = 0.0f;
            break;
        case 4:
            func_800FA9F4(0, 0);
            arg0->unk6C_0 = activePlayer_getCurrentHealth();
            func_8008FC70(0);
            arg0->unk58 = 0.2f;
            break;
    }
}

void func_80800244_chhoney(Actor* arg0)
{
    arg0->unk54s = globalTimer_getTime();
    HONEY_DATA(arg0)->unk10 = 20.0f;
    _subaddieDll_entrypoint_4(arg0, !arg0->unk78_5);
    arg0->scale = 0.5f;
    switch (arg0->unk0->unk24_22) {
        case MARKER_055_HONEYCOMB:
            arg0->unk79_4 = 0;
            break;
        case MARKER_22C_SKILL_STOP_HONEYCOMB:
            arg0->unk79_4 = 2;
            HONEY_DATA(arg0)->unk14 = func_80800000_chhoney();
            break;
        case MARKER_22B_RANDOM_STOP_HONEYCOMB:
            arg0->unk79_4 = 1;
            HONEY_DATA(arg0)->unk14 = func_80800000_chhoney();
            break;
    }
    actor_setCollision(arg0, flag_getValue(FLAG2_64C_ANTI_TAMPER_HONEY));
}

void func_80800328_chhoney(Actor* arg0, Unk80132ED0* arg1)
{
    if (func_800F4B4C(arg1->unk18_5)) {
        switch (arg0->unk79_4) {
            case 0:
                timedFunc_set_2(0.75f, (void (*)()) _sudialog_entrypoint_0, FLAG_02F_DIALOG_HONEYCOMB, 0);
                activePlayer_incrementCurrentHealth();
                func_800FC660(8);
                actor_mark_delete(arg0);
                break;
            case 2:
                func_800FC660(0x81);
                if (!flag_getAndSetValue(FLAG_40E_DIALOG_SKILL_STOP_HONEYCOMB, 1)) {
                    func_808000C4_chhoney(arg0, 8);
                } else {
                    func_808000C4_chhoney(arg0, 3);
                }
                break;
            case 1:
                func_800FC660(0x80);
                if (!flag_getAndSetValue(FLAG_40D_DIALOG_RANDOM_STOP_HONEYCOMB, 1)) {
                    func_808000C4_chhoney(arg0, 7);
                } else {
                    func_808000C4_chhoney(arg0, 2);
                }
                break;
        }
        _fxsparkle_entrypoint_1(arg0->position, 1);
        actor_disableCollision(arg0);
        arg0->unk64_16 = 0;
        arg0->unk74_20 = 0;
    }
}

s32 func_8080046C_chhoney(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case EVENT_3E_ACTOR_TOUCHED:
            arg0->unk79_0 = 0;
            func_80800328_chhoney(arg0, (Unk80132ED0*)arg2);
            break;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            switch (((s16*)&arg2)[0]) {
                case ASSET_CE6_DIALOG_RANDOM_STOP_HONEYCOMB_MEET:
                    func_808000C4_chhoney(arg0, 2);
                    break;
                case ASSET_CE7_DIALOG_SKILL_STOP_HONEYCOMB_MEET:
                    func_808000C4_chhoney(arg0, 3);
                    break;
            }
            break;
        case EVENT_1F_ACTOR_PRE_DRAW:
            func_8010DD20(arg0, arg0->unk78_3 ? 2 : 3, (ModelBin *) arg2);
            if (arg0->unk0->unk24_22 != MARKER_055_HONEYCOMB) {
                modelRender_setAppendageVisibility(3, arg0->unk79_4);
            }
            break;
        case EVENT_95_ACTOR_SPAWNED:
            arg0->unk64_19 = 0;
            arg0->unk64_20 = 1 - arg0->unk78_3;
            func_80109EEC(arg0, 0x44);
            switch (arg0->unk0->unk24_22) {
                case MARKER_055_HONEYCOMB:
                case MARKER_22B_RANDOM_STOP_HONEYCOMB:
                case MARKER_22C_SKILL_STOP_HONEYCOMB:
                    if (!arg0->unk78_5) {
                        D_80127194++;
                        if (D_80127194 >= 11) {
                            func_80800688_chhoney(arg0);
                        }
                    }
                    break;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80800634_chhoney(Actor* arg0)
{
    D_80127194--;
    if (arg0->unk64_19) {
        func_8010DCB4(arg0->unk64_20 ? 2 : 3);
    }
}

// Too many live drops: sparkles and removes the oldest one.
void func_80800688_chhoney(Actor *current)
{
    Actor *found[14];
    Actor *target_ptr[2];
    Unk80132ED0 *target;
    s32 oldest_time;
    s32 count;
    s32 i;
    Actor *other;
    s32 spawn_time;

    target = NULL;
    // Matching: empty block steers IDO's register allocation.
    if (1) {
    }
    oldest_time = globalTimer_getTime();
    count = _subaddiefind_entrypoint_6(D_80801020_chhoney, found, 14);
    for (i = 0; i < count; i++) {
        other = found[i];
        if (current != other) {
            spawn_time = other->unk54s;
            if (spawn_time <= oldest_time && other->unk64_16) {
                target = other->unk0;
                oldest_time = spawn_time;
                target_ptr[0] = other;
            }
        }
    }
    if (target == NULL) {
        target = found[0]->unk0;
        target_ptr[0] = found[0];
    }
    _fxsparkle_entrypoint_1(target_ptr[0]->position, 0);
    actorMarker_mark_delete(target);
}

void func_80800754_chhoney(Actor* arg0)
{
    s32 i;
    f32 pos[3];

    switch (arg0->unk0->unk24_22) {
        case MARKER_055_HONEYCOMB:
            break;
        case MARKER_22B_RANDOM_STOP_HONEYCOMB:
        case MARKER_22C_SKILL_STOP_HONEYCOMB:
            if (arg0->unk7C_12) {
                for (i = 0; i < 4; i++) {
                    if (rand_percentChance(0.03f)) {
                        _subaddieskeleton_entrypoint_0(arg0, 1, pos);
                        ml_translateAngleDist_3D(pos, rand_fBounded(0.0f, 360.0f), rand_fBounded(0.0f, 360.0f), 50.0f);
                        _fxtwinkle_entrypoint_0(pos);
                    }
                }
            }
            break;
    }
}

void func_80800870_chhoney(Actor* arg0, s32 arg1)
{
    if (HONEY_DATA(arg0)->unk18 <= 0.0f) {
        func_800C4B64(ml_map_f(arg1, 1.0f, 10.0f, 0.8f, 1.5f));
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801028_chhoney);
        HONEY_DATA(arg0)->unk18 = 0.1f;
    }
}

void func_808008F8_chhoney(Actor* arg0, s32 arg1)
{
    f32 dt;
    s32 max;
    s32 health;
    s32 value;

    dt = time_getDelta();
    arg0->unk58 -= dt;
    HONEY_DATA(arg0)->unk18 -= dt;
    if (arg0->unk58 <= 0.0f) {
        max = activePlayer_getMaxHealth() + 1;
        health = activePlayer_getCurrentHealth();
        value = rand_iBounded(1, max);
        while (value == health) {
            value = rand_iBounded(1, max);
        }
        func_8008FC70(value);
        func_80800870_chhoney(arg0, value);
        arg0->unk58 = HONEY_DATA(arg0)->unk14;
    }
}

void func_808009BC_chhoney(Actor* arg0)
{
    f32 dt;
    s32 value;

    dt = time_getDelta();
    arg0->unk58 -= dt;
    HONEY_DATA(arg0)->unk18 -= dt;
    if (arg0->unk58 <= 0.0f) {
        value = activePlayer_getCurrentHealth() + 1;
        if (activePlayer_getMaxHealth() < value) {
            value = 1;
        }
        func_8008FC70(value);
        func_80800870_chhoney(arg0, value);
        arg0->unk58 = HONEY_DATA(arg0)->unk14;
    }
}

void func_80800A5C_chhoney(Actor* arg0)
{
    f32 dt;
    s32 max;
    s32 health;

    func_80800EB0_chhoney(arg0);
    if (arg0->unk64_20 != arg0->unk78_3) {
        if (arg0->unk78_3) {
            if (arg0->unk64_19) {
                func_8010DCB4(3);
            }
            func_8010DC50(2);
        } else {
            if (arg0->unk64_19) {
                func_8010DCB4(2);
            }
            func_8010DC50(3);
        }
        arg0->unk64_20 = arg0->unk78_3;
        arg0->unk64_19 = 1;
    }
    dt = time_getDelta();
    max = activePlayer_getMaxHealth();
    switch (arg0->unk70_10) {
        case 1:
            if (!max) {
                actor_disableCollision(arg0);
            } else {
                actor_enableCollision(arg0);
            }
            if ((arg0->unk0->unk24_22 == MARKER_22B_RANDOM_STOP_HONEYCOMB || arg0->unk0->unk24_22 == MARKER_22C_SKILL_STOP_HONEYCOMB) && func_8010CAC0(arg0->position, 500) && max) {
                func_8008FBE0(1);
            }
            func_80800754_chhoney(arg0);
            break;
        case 7:
            func_8008FBE0(1);
            break;
        case 2:
            func_8008FBE0(1);
            func_808008F8_chhoney(arg0, 1);
            if (func_80090080() && controller_getHeldFrames(0, 1)) {
                func_800CE88C(6, 0);
                func_808000C4_chhoney(arg0, 5);
            } else if (func_800CEAD0(6)) {
                func_808000C4_chhoney(arg0, 5);
            }
            break;
        case 8:
            func_8008FBE0(1);
            break;
        case 3:
            func_8008FBE0(1);
            func_808009BC_chhoney(arg0);
            if (func_80090080() && controller_getHeldFrames(0, 1)) {
                func_800CE88C(6, 0);
                func_808000C4_chhoney(arg0, 5);
            } else if (func_800CEAD0(6)) {
                func_808000C4_chhoney(arg0, 5);
            }
            break;
        case 5:
            func_8008FBE0(1);
            func_800FA9F4(0, 1);
            arg0->unk58 += dt * 4.0f;
            if (arg0->unk58 > 0.2f) {
                HONEY_DATA(arg0)->unkC += 1.0f;
                if (HONEY_DATA(arg0)->unkC > 10.0f) {
                    func_808000C4_chhoney(arg0, 4);
                } else {
                    func_808000C4_chhoney(arg0, 6);
                }
            }
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80801038_chhoney);
            break;
        case 6:
            func_8008FBE0(1);
            func_800FA9F4(0, 2);
            arg0->unk58 += dt * 4.0f;
            if (arg0->unk58 > 0.2f) {
                func_808000C4_chhoney(arg0, 5);
            }
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80801038_chhoney);
            break;
        case 4:
            func_8008FBE0(1);
            arg0->unk58 -= time_getDelta();
            if (arg0->unk58 <= 0.0f) {
                health = activePlayer_getCurrentHealth();
                arg0->unk58 = 0.2f;
                health++;
                gcsfx_playWithPitch(SFX_66C_DOUBLE_HEALTH_UPGRADE, ml_map_f(health, 1.0f, 10.0f, 0.8f, 1.5f), 16000);
                func_8008FC70(health);
                if (health == arg0->unk6C_0) {
                    func_80090708(0);
                    actor_mark_delete(arg0);
                }
            }
            break;
    }
}

s32 func_80800EB0_chhoney(Actor* arg0)
{
    if (arg0->unk78_5 || arg0->unk64_17) {
        return FALSE;
    }
    if (func_800EA068(2)) {
        return FALSE;
    }
    if (timer_reachedZero(&HONEY_DATA(arg0)->unk10) && arg0->unk64_16) {
        _subaddiefade_entrypoint_3(arg0);
        return TRUE;
    }
    return FALSE;
}

ActorData* chhoney_entrypoint_0(void)
{
    return &D_80801048_chhoney;
}
ActorData* chhoney_entrypoint_1(void)
{
    return &D_80801090_chhoney;
}
ActorData* chhoney_entrypoint_2(void)
{
    return &D_808010D8_chhoney;
}
