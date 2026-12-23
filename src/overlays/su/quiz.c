#include "su/quiz.h"
#include "core1/joy.h"
#include "core1/heap.h"
#include "core2/sfx/source.h"
#include "core2/huditem.h"
#include "core2/gamestate.h"
#include "core2/time.h"
#include "core2/timescore.h"
#include "core2/ml.h"
#include "core2/actorspawn.h"
#include "core2/rand.h"
#include "gc/frontend.h"
#include "gc/statusDll.h"
#include "gl/cutDll.h"
#include "memory.h"

typedef struct {
    s32 ids[4];
} Broad50QuizList;

extern QuizState *D_80127614;

typedef struct {
    f32 unk_0;
    f32 unk_4;
} QPair;
typedef struct {
    QPair p[6];
} QRow;
typedef struct {
    SfxId unk_0;
    f32 unk_4;
    s32 unk_8;
} QuizPackedColor27;
int suquiz_entrypoint_4(void);
int suquiz_entrypoint_10(s32 contestant);
int suquiz_entrypoint_11(s32 contestant);
void suquiz_entrypoint_21(s32 contestant, unsigned long value);
void suquiz_entrypoint_28(s32 param_0, s32 param_1, f32 *param_2);

QPair D_80800F70_suquiz[4] = {1.8e+02f, 0.33f, 1.8e+02f, 0.33f, 1.8e+02f, 0.0f, 0.0f, 0.33f};
QRow D_80800F90_suquiz[4] = {3.0f,  5.0f, 2.0f,  3.0f, 2.0f,  6.0f, -1.0f, 6.0f, 2.0f,  6.0f,
                             -1.0f, 6.0f, 3.0f,  5.0f, 2.0f,  3.0f, 2.0f,  6.0f, -1.0f, 6.0f,
                             1.5f,  6.0f, -1.0f, 6.0f, 2.0f,  5.0f, 2.0f,  3.0f, 2.0f,  6.0f,
                             -1.0f, 6.0f, 1.0f,  6.0f, -1.0f, 6.0f, 2.0f,  5.0f, 2.0f,  3.0f,
                             2.0f,  6.0f, -1.0f, 6.0f, 1.0f,  6.0f, -1.0f, 6.0f};
f32 D_80801050_suquiz[6][3][2] = {0.1f, 0.9f, 0.2f, 0.9f, 0.25f, 0.9f, 0.4f, 0.8f, 0.6f,
                                  0.8f, 0.7f, 0.8f, 0.4f, 0.8f,  0.6f, 0.8f, 0.7f, 0.8f,
                                  0.0f, 0.0f, 0.0f, 0.0f, 0.0f,  0.0f, 0.5f, 0.9f, 0.7f,
                                  0.9f, 0.8f, 0.9f, 0.0f, 0.0f,  0.0f, 0.0f, 0.0f, 0.0f};
Broad50QuizList D_808010E0_suquiz = {-0x1, -0x1, -0x1, -0x1};
f32 D_808010F0_suquiz[3] = {0.0f, 0.0f, 0.0f};
QuizPackedColor27 D_808010FC_suquiz[7][4] = {
    SFX_620_QUIZ_PODIUM_BUZZ_1, 1.0f, 0x7D00, SFX_650_MINGELLA_TALK_1, 1.0f, 0x7D00, SFX_652_MINGELLA_TALK_3, 1.0f, 0x7D00, SFX_681_MINGELLA_OW, 1.0f, 0x7D00,
    SFX_621_QUIZ_PODIUM_BUZZ_2, 1.0f, 0x7D00, SFX_64E_BLOBBELDA_TALK_2, 1.0f, 0x7D00, SFX_64F_BLOBBELDA_TALK_3, 1.0f, 0x7D00, SFX_680_BLOBBELDA_OW_2, 1.0f, 0x7D00,
    SFX_622_QUIZ_PODIUM_BUZZ_3, 1.0f, 0x7D00, SFX_3EA_BANJO_GUH_HUH, 1.0f, 0x7D00, SFX_3EB_BANJO_TIMEOUT, 1.0f, 0x7D00, SFX_427_BANJO_AYE_1, 1.0f, 0x7D00,
    SFX_620_QUIZ_PODIUM_BUZZ_1, 1.0f, 0x7D00, SFX_5A2_MUMBO_APPEAR, 1.0f, 0x7D00, SFX_5A4_MUMBO_DISAPPEAR, 1.0f, 0x7D00, SFX_50F_MUMBO_OW_1, 1.0f, 0x7D00,
    SFX_621_QUIZ_PODIUM_BUZZ_2, 1.0f, 0x7D00, SFX_68F_JAMJARS_TALK_4, 1.0f, 0x7D00, SFX_68C_JAMJARS_TALK_1, 1.0f, 0x7D00, SFX_683_JAMJARS_DIE, 1.0f, 0x7D00,
    SFX_659_TOWER_OF_TRAGEDY_BUZZER_BUZZ, 1.0f, 0x7D00, SFX_3EA_BANJO_GUH_HUH, 1.0f, 0x7D00, SFX_3EB_BANJO_TIMEOUT, 1.0f, 0x7D00, SFX_427_BANJO_AYE_1, 1.0f, 0x7D00,
    SFX_622_QUIZ_PODIUM_BUZZ_3, 1.0f, 0x7D00, SFX_654_WUMBA_TALK_1, 1.0f, 0x7D00, SFX_655_WUMBA_TALK_2, 1.0f, 0x7D00, SFX_67F_WUMBA_OW, 1.0f, 0x7D00};

s32 func_80800000_suquiz(u32 contestant)
{
    u8 result;

    switch (contestant) {
        case 0:
        case 1:
            if (suquiz_entrypoint_4() == 0) {
                result = D_80127614->unk31[contestant];
            } else {
                result = 2;
            }
            return result;
        case 3:
        case 4:
        case 5:
        case 6:
            return 1;
        default:
            return 0;
    }
}

f32 func_80800074_suquiz(s32 contestant, s32 round, s32 kind)
{
    return D_80801050_suquiz[round][kind][0];
}

f32 func_8080009C_suquiz(s32 contestant, s32 round, s32 kind)
{
    return D_80801050_suquiz[round][kind][1];
}

int func_808000C4_suquiz(s32 player)
{
    s32 arr[6];
    controller_copyFaceButtons(player, arr);
    return arr[1] == 1;
}

void suquiz_entrypoint_0(void)
{
    flag_setValueTrue(FLAG2_6B6_TOWER_OF_TRAGEDY_QUIZ_ACTIVE);
    if (!D_80127614)
        D_80127614 = heap_alloc(0x38);
    rare_memset(D_80127614, 0, 0x38);
    if (game_isMultiplayer()) {
        suquiz_entrypoint_21(3, 0);
        suquiz_entrypoint_21(4, 1);
        suquiz_entrypoint_21(5, _gcstatusDll_entrypoint_11() < 3 ? -1 : 2);
        suquiz_entrypoint_21(6, _gcstatusDll_entrypoint_11() < 4 ? -1 : 3);
    } else {
        suquiz_entrypoint_21(0, -1);
        suquiz_entrypoint_21(1, -1);
        suquiz_entrypoint_21(2, 0);
        if (rand_percentChance(0.5f))
            D_80127614->unk31[0] = 0;
        else
            D_80127614->unk31[0] = 1;
        if (!D_80127614->unk31[0])
            D_80127614->unk31[1] = 1;
        else
            D_80127614->unk31[1] = 0;
    }
}

// Per-frame: counts down the answer timer and picks who buzzes in.
void suquiz_entrypoint_1(void)
{
    f32 dt;
    s32 count;
    s32 start;
    s32 end;
    s32 i;
    Broad50QuizList list;
    s32 active;
    // Matching: empty block steers IDO's register allocation.
    if (1) {
    }

    dt = func_800D9004();
    list = D_808010E0_suquiz;
    count = 0;
    if (D_80127614) {
        active = D_80127614->timer_on;
        if (game_isMultiplayer())
            active = active && (f32) _gcstatusDll_entrypoint_17() > 0.0f;
        if (active) {
            D_80127614->time_left -= dt;
            if (D_80127614->time_left <= 0.0f) {
                func_800C3F48(0x7FFFF800 + SFX_690_TOWER_OF_TRAGEDY_TIME_UP);
                D_80127614->timer_on = 0;
            }
            func_800D2498(0x117, D_80127614->time_left, 0);
        }
        D_80127614->elapsed += dt;
        if (D_80127614->buzzed == -1) {
            if (game_isMultiplayer()) {
                start = 3;
                end = 6;
            } else {
                start = 0;
                end = 2;
            }
            for (i = start; i <= end; i++) {
                if (i != D_80127614->last_buzzed && suquiz_entrypoint_11(i) &&
                    func_808000C4_suquiz(suquiz_entrypoint_10(i))) {
                    list.ids[count++] = i;
                }
            }
            if (count)
                D_80127614->buzzed = list.ids[rand_iBounded(0, count)];
            if (D_80127614->buzzed == -1 &&
                D_80127614->buzz_delay <= D_80127614->elapsed) {
                D_80127614->buzzed = D_80127614->unk26;
            }
            if (func_800DB9B0() && D_80127614->buzzed != -1)
                suquiz_entrypoint_28(0, D_80127614->buzzed, 0);
        }
    }
}

void suquiz_entrypoint_2(void)
{
    if (D_80127614 != NULL) {
        flag_setValueFalse(FLAG2_6B6_TOWER_OF_TRAGEDY_QUIZ_ACTIVE);
        heap_free(D_80127614);
        D_80127614 = NULL;
    }
}

// Current quiz round from flags 0x441/0x442.
int suquiz_entrypoint_3(void)
{
    if (flag_getValue(FLAG_441_CK_TOWER_OF_TRAGEDY_WON)) {
        return 4;
    }
    if (flag_getValue(FLAG2_6E3_TOWER_OF_TRAGEDY_QUIZ_LOCATION_VIEW_ACTIVE)) {
        flag_setValueFalse(FLAG2_6E3_TOWER_OF_TRAGEDY_QUIZ_LOCATION_VIEW_ACTIVE);
        flag_setValueFalse(FLAG2_6EB_TOWER_OF_TRAGEDY_QUIZ_LOCATION_VIEW_ENDED);
        return 5;
    }
    switch (flag_getMultipleValue(FLAG_442_CK_TOWER_OF_TRAGEDY_STAGE, 3)) {
        case 0:
            return 0;

        case 1:
            return 1;

        case 2:
            return 2;

        case 3:
            return 3;

        case 4:
            return 6;
    }

    return 0;
}

int suquiz_entrypoint_4(void)
{
    switch (flag_getMultipleValue(FLAG_442_CK_TOWER_OF_TRAGEDY_STAGE, 3)) {
        case 2:
            return 1;

        case 3:
            return 2;

        case 4:
            return 3;

        default:
            return 0;
    }
}

int suquiz_entrypoint_5(void)
{
    if (flag_getValue(FLAG2_6B6_TOWER_OF_TRAGEDY_QUIZ_ACTIVE)) {
        // Matching: needed for the match.
        QuizState **ptr = &D_80127614;
        return (*ptr)->buzzed + 1 != 0;
    }
    // Matching: needed for the match.
    {
        return 0;
    }
}

s8 suquiz_entrypoint_6(void)
{
    if (flag_getValue(FLAG2_6B6_TOWER_OF_TRAGEDY_QUIZ_ACTIVE) != 0) {
        return D_80127614->buzzed;
    }
    return -1;
}

u8 suquiz_entrypoint_7(void)
{
    if (flag_getValue(FLAG2_6B6_TOWER_OF_TRAGEDY_QUIZ_ACTIVE) != 0) {
        return D_80127614->round;
    }
    return 6U;
}

f32 suquiz_entrypoint_8(s32 param_0)
{
    return D_80800F90_suquiz[suquiz_entrypoint_4()].p[param_0].unk_4;
}

s32 suquiz_entrypoint_9(s32 param_0)
{
    switch (param_0) {
        case 1:
            return flag_getValue(FLAG_582_CK_TOWER_OF_TRAGEDY_BLOBBELDA_OUT);
        case 0:
            return flag_getValue(FLAG_583_CK_TOWER_OF_TRAGEDY_MINGELLA_OUT);
    }
    return 0;
}

int suquiz_entrypoint_10(s32 contestant)
{
    if (flag_getValue(FLAG2_6B6_TOWER_OF_TRAGEDY_QUIZ_ACTIVE))
        return D_80127614->unk2A[contestant];
    return 0;
}

int suquiz_entrypoint_11(s32 contestant)
{
    if (flag_getValue(FLAG2_6B6_TOWER_OF_TRAGEDY_QUIZ_ACTIVE)) {
        return (suquiz_entrypoint_10(contestant) + 1) != 0;
    }
    return 0;
}

void suquiz_entrypoint_12(void)
{
    rand_percentChance(D_80800F70_suquiz[suquiz_entrypoint_4()].unk_4);
}

void suquiz_entrypoint_13(f32 *param_0)
{
    ml_vec3f_copy(param_0, D_80127614->unk0);
}

void suquiz_entrypoint_14(f32 *param_0)
{
    ml_vec3f_copy(param_0, D_80127614->unkC);
}

s8 suquiz_entrypoint_15(s32 param_0)
{
    if (flag_getValue(FLAG2_6B6_TOWER_OF_TRAGEDY_QUIZ_ACTIVE) != 0) {
        return D_80127614->unk27;
    }
    return 0;
}

s32 suquiz_entrypoint_16(void)
{
    if (flag_getValue(FLAG2_6B6_TOWER_OF_TRAGEDY_QUIZ_ACTIVE)) {
        return D_80127614->time_left <= 0.0f;
    }
    return 1;
}

s32 suquiz_entrypoint_17(void)
{
    return flag_getValue(FLAG2_6E3_TOWER_OF_TRAGEDY_QUIZ_LOCATION_VIEW_ACTIVE);
}

// Sets the round flags 0x441/0x442.
void suquiz_entrypoint_18(u32 param_0)
{
    switch (param_0) {
        case 0:
            flag_setValueFalse(FLAG_441_CK_TOWER_OF_TRAGEDY_WON);
            flag_setMultipleValue(FLAG_442_CK_TOWER_OF_TRAGEDY_STAGE, 0, 3);
            return;
        case 1:
            flag_setValueFalse(FLAG_441_CK_TOWER_OF_TRAGEDY_WON);
            flag_setMultipleValue(FLAG_442_CK_TOWER_OF_TRAGEDY_STAGE, 1, 3);
            _gcfrontend_entrypoint_9(0x74);
            return;
        case 2:
            flag_setValueFalse(FLAG_441_CK_TOWER_OF_TRAGEDY_WON);
            flag_setMultipleValue(FLAG_442_CK_TOWER_OF_TRAGEDY_STAGE, 2, 3);
            _gcfrontend_entrypoint_9(0x75);
            return;
        case 3:
            flag_setValueFalse(FLAG_441_CK_TOWER_OF_TRAGEDY_WON);
            flag_setMultipleValue(FLAG_442_CK_TOWER_OF_TRAGEDY_STAGE, 3, 3);
            _gcfrontend_entrypoint_9(0x76);
            return;
        case 4:
            flag_setValueTrue(FLAG_441_CK_TOWER_OF_TRAGEDY_WON);
            flag_setMultipleValue(FLAG_442_CK_TOWER_OF_TRAGEDY_STAGE, 4, 3);
            _gcfrontend_entrypoint_9(0x84);
    }
}

// Picks who buzzes in this round and after what delay.
void suquiz_entrypoint_19(s32 round)
{
    s32 i;
    s32 end;
    s32 start;
    s32 multi;
    s32 kind;
    s32 unused1;
    s32 unused2;
    f32 chance;
    f32 roll;
    f32 delay;

    switch (round) {
        case 0:
        case 2:
            D_80127614->unk26 = -1;
            D_80127614->buzzed = -1;
            D_80127614->last_buzzed = -1;
            break;
        case 1:
            D_80127614->unk26 = -1;
            break;
        case 4:
            D_80127614->last_buzzed = D_80127614->buzzed;
            D_80127614->unk26 = -1;
            D_80127614->buzzed = -1;
            break;
        case 5:
            break;
    }
    switch (round) {
        case 0:
        case 1:
        case 2:
        case 4:
            multi = game_isMultiplayer();
            end = 2;
            if (multi != 0) {
                start = 3;
                end = 6;
            } else {
                start = 0;
            }
            for (i = start; i <= end; i++) {
                if (i != D_80127614->last_buzzed && suquiz_entrypoint_9(i) == 0 &&
                    suquiz_entrypoint_11(i) == 0) {
                    kind = func_80800000_suquiz(i);
                    delay = func_80800074_suquiz(i, round, kind);
                    if (rand_f() <= delay) {
                        end = suquiz_entrypoint_4();
                        delay = rand_fBounded(D_80800F90_suquiz[end].p[round].unk_0,
                                            D_80800F90_suquiz[suquiz_entrypoint_4()].p[round].unk_4 -
                                                0.4f);
                        chance = func_8080009C_suquiz(i, round, kind);
                        roll = rand_f();
                        D_80127614->unk26 = i;
                        D_80127614->buzz_delay = delay;
                        D_80127614->unk27 = roll <= chance;
                        break;
                    }
                }
            }

            break;
    }
    D_80127614->elapsed = 0.0f;
    D_80127614->round = round;
}

void suquiz_entrypoint_20(s32 param_0)
{
    if (param_0 != 0) {
        if (param_0 == 1) {
            flag_setValueTrue(FLAG_582_CK_TOWER_OF_TRAGEDY_BLOBBELDA_OUT);
        }
    } else {
        flag_setValueTrue(FLAG_583_CK_TOWER_OF_TRAGEDY_MINGELLA_OUT);
    }
}

void suquiz_entrypoint_21(s32 contestant, unsigned long value)
{
    D_80127614->unk2A[contestant] = value;
}

void suquiz_entrypoint_22(f32 *param_0, f32 *param_1)
{
    ml_vec3f_copy(D_80127614->unk0, param_0);
    ml_vec3f_copy(D_80127614->unkC, param_1);
}

// Starts the answer timer.
void suquiz_entrypoint_23(void)
{
    if (game_isMultiplayer() != 0) {
        D_80127614->time_left =
            ((f32) _gcstatusDll_entrypoint_17() * 60.0f);
    } else {
        D_80127614->time_left =
            D_80800F70_suquiz[suquiz_entrypoint_4()].unk_0;
    }
    D_80127614->timer_on = 1;
}

void suquiz_entrypoint_24(s32 param_0, unsigned int param_1)
{
    D_80127614->unk34 = param_1;
    flag_setValueTrue(FLAG2_6E3_TOWER_OF_TRAGEDY_QUIZ_LOCATION_VIEW_ACTIVE);
    flag_setValueFalse(FLAG2_6EB_TOWER_OF_TRAGEDY_QUIZ_LOCATION_VIEW_ENDED);
    _glcutDll_entrypoint_6(param_0, 0x8A);
}

void suquiz_entrypoint_25(void)
{
    if (!flag_getValue(FLAG2_6EB_TOWER_OF_TRAGEDY_QUIZ_LOCATION_VIEW_ENDED)) {
        _glcutDll_entrypoint_17();
        flag_setValueTrue(FLAG2_6EB_TOWER_OF_TRAGEDY_QUIZ_LOCATION_VIEW_ENDED);
    }
}

int suquiz_entrypoint_26(void)
{
    return D_80127614->unk34;
}

void suquiz_entrypoint_27(void)
{
    actor_spawnWithYaw_f32(PROP_217_QUIZ_REMOTE_CTRL, D_808010F0_suquiz, 0);
}

void suquiz_entrypoint_28(s32 param_0, s32 param_1, f32 *param_2)
{
    func_800C3F48(
        ((D_808010FC_suquiz[param_1][param_0].unk_0 & 0x7FF) +
         (((D_808010FC_suquiz[param_1][param_0].unk_8 >> 5) & 0x3FF) << 11)) +
        (u32) ((u16) (u32) (D_808010FC_suquiz[param_1][param_0].unk_4 * 1023.0f) << 21));
}
