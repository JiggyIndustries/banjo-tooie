#include "ch/digger/bossbattery.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
} DiggerBossbatteryData;

#define DIGGERBOSSBATTERY_DATA(a) ((DiggerBossbatteryData *) (a)->actorData)

void func_80800090_chdiggerbossbattery(Actor* arg0);
void func_8080000C_chdiggerbossbattery(Actor* arg0);
s32 func_80800170_chdiggerbossbattery(Actor* arg0, s32 arg1, s32 arg2);

ActorData D_808002F0_chdiggerbossbattery = {MARKER_158_GENERIC, PROP_4F5_HAG_1_BOSS_BATTERY, 0xFFFF, 1, NULL, func_80800090_chdiggerbossbattery, func_80102EC0, actor_drawWithPreDrawEvent,
    0, 0, 0.0f, 0, 0, {{0, 3072}}, NULL, func_80108ED0, 0, 0, func_8080000C_chdiggerbossbattery,
    actor_new, {{-32768, 1024}}, func_80800170_chdiggerbossbattery, NULL};
s16 D_80800338_chdiggerbossbattery[10] = {19, SFX_5B7_FORCE_FIELD_LOOP, 1, 200, 1000, 10, 358, 22, 32000, 0};
u16 D_8080034C_chdiggerbossbattery[2] = {ASSET_909_MODEL_BIGGA_BAZZA_1, ASSET_90A_MODEL_BIGGA_BAZZA_2};

ActorData* chdiggerbossbattery_entrypoint_0(void)
{
    return &D_808002F0_chdiggerbossbattery;
}
void func_8080000C_chdiggerbossbattery(Actor* arg0)
{
    ml_vec3f_copy(DIGGERBOSSBATTERY_DATA(arg0)->unk0, arg0->position);
    ml_vec3f_clear(arg0->position);
    func_80102FDC(arg0, 0.25f);
    arg0->unk58 = rand_fBounded(1.5f, 3.0f);
    if (flag_getValue(arg0->unk74_7 - 4 + FLAG3_A21_CK_DRAWBRIDGE_KAZOOIE_SWITCH_PRESSED) != 0)
    {
        actor_mark_delete(arg0);
    }
}

void func_80800090_chdiggerbossbattery(Actor* arg0)
{
    f32 sp2C[3];
    f32 var_f0;

    _subaddieaudioloop_entrypoint_4(arg0, DIGGERBOSSBATTERY_DATA(arg0)->unk0, 1U, D_80800338_chdiggerbossbattery);
    if (timer_reachedZero(&arg0->unk58) != 0) {
        ml_vec3f_copy(sp2C, DIGGERBOSSBATTERY_DATA(arg0)->unk0);
        if (rand_percentChance(0.5f) != 0)
        {
            var_f0 = 1.0f;
        }
        else
        {
            var_f0 = -1.0f;
        }
        ml_translateAngleDist(sp2C, var_f0 * 90.0f, 80.0f);
        sp2C[1] += 300.0f;
        _chelectricfence_entrypoint_1(arg0, sp2C);
        arg0->unk58 = rand_fBounded(1.5f, 3.0f);
    }
}

s32 func_80800170_chdiggerbossbattery(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp2C[3];
    Actor* temp_v0;
    Actor* temp_v0_2;

    switch (arg1)
    {
    case EVENT_40_ACTOR_KILLED:
        ml_vec3f_copy(sp2C, DIGGERBOSSBATTERY_DATA(arg0)->unk0);
        ml_translateAngleDist(sp2C, arg0->rotation[1], -400.0f);
        sp2C[1] -= 80.0f;
        flag_setValueTrue(arg0->unk74_7 - 4 + FLAG3_A21_CK_DRAWBRIDGE_KAZOOIE_SWITCH_PRESSED);
        func_8010A624(arg0);
        _chexploder_entrypoint_3(arg0, sp2C, 0xCU);
        func_800FC660(0xE);
        temp_v0 = _subaddiefind_entrypoint_1(arg0, arg0->unk6C_9, -1, 0);
        if (temp_v0 != NULL)
        {
            actor_disableCollision(temp_v0);
        }
        break;
    case EVENT_90_EXPLODER_CREATED:
        temp_v0_2 = actorList_getFromMarker(event_getPointer());
        _chexploder_entrypoint_9(temp_v0_2, 1, 2);
        _chexploder_entrypoint_15(temp_v0_2, 2U, 1.0f);
        _chexploder_entrypoint_13(temp_v0_2, 1U);
        break;
    case EVENT_95_ACTOR_SPAWNED:
        func_80103140(arg0, D_8080034C_chdiggerbossbattery[arg0->unk74_7 - 0x32], 0U);
        break;
    case EVENT_1F_ACTOR_PRE_DRAW:
        actor_predrawMethod(arg0);
        modelRender_setAppendageVisibility(1, 1);
        break;
    default:
        return 0;
    }
    return 1;
}