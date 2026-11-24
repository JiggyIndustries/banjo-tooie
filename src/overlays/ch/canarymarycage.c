#include "ch/canarymarycage.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
} CanaryMaryCageData;

#define CAGE_DATA(a) ((CanaryMaryCageData*)((a)->actorData))

void func_80800338_chcanarymarycage(Actor* arg0, s32 arg1);

void func_8080018C_chcanarymarycage(Actor* arg0);
void func_808002E0_chcanarymarycage(Actor* arg0);
void func_80800284_chcanarymarycage(Actor* arg0);
s32 func_80800410_chcanarymarycage(Actor* arg0, s32 msg, s32 arg2);

f32 D_80800610_chcanarymarycage[3] = {0.0f, 0.0f, 1592.0f};
f32 D_8080061C_chcanarymarycage[3] = {145.0f, -16.0f, 3.9e+02f};
s32 D_80800628_chcanarymarycage[16] = {0x1D09DC, 0x190001, 0x62302, 0xAFF6A, 0xFF38FF6A, 0x960032, 0x96002C, 0xFFB00060,
    0xFFB00050, 0xD80050, 0x220200, 0x4000200, 0x300002B, 0x4000700, 0x160004, 0};
s32 D_80800668_chcanarymarycage[3] = {0x1304C8, 0x167D00, 0};
ActorData D_80800674_chcanarymarycage = {602, 374, 0x67D, 1, NULL, func_8080018C_chcanarymarycage, func_80105834, func_8010A730,
    0x9C4, 0, 0.0f, 0, 0, {{8, 3076}}, func_808002E0_chcanarymarycage, func_80108ED0,
    8, 0, func_80800284_chcanarymarycage, func_80107C2C, {{-32768, 8192}}, func_80800410_chcanarymarycage,
    0, 0};

void func_80800000_chcanarymarycage(Actor* arg0, s32 state)
{
    f32 position[3];
    s32 i;

    func_80101FDC(arg0, state);
    switch (arg0->unk70_10) {
        case 2:
            break;

        case 3:
            for (i = 0; i < 8; i++) {
                if (!func_800F6438(i)) {
                    continue;
                }
                character_getCoords(i, position);
                if (!position_isWithinRangeOf(position, 420.0f, D_80800610_chcanarymarycage)) {
                    continue;
                }
                func_800F497C(i);
                func_800F49A8(i, 1);
                func_800F4A00(i, 1);
                func_800F49D4(i, func_8010D5DC, (s32)arg0->unk0);
                func_800F4AC0(i, D_8080061C_chcanarymarycage, 200.0f);
                arg0->unk79_4++;
            }
            if (arg0->unk79_4 == 0) {
                func_80800000_chcanarymarycage(arg0, 4);
            }
            break;

        case 4:
            flag_setValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG, TRUE);
            actor_disableCollision(arg0);
            break;
    }
}

void func_8080018C_chcanarymarycage(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 1:
            ml_vec3f_getVecFromYaw(CAGE_DATA(arg0)->unk0, arg0->rotation[1] + 180.0f, 60.0f);
            ml_vec3f_add(CAGE_DATA(arg0)->unk0, arg0->position);
            func_8008FB10(CAGE_DATA(arg0)->unk0, 440.0f, 0.0f, 280.0f);
            ml_vec3f_getVecFromYaw(CAGE_DATA(arg0)->unk0, arg0->rotation[1], 145.0f);
            ml_vec3f_add(CAGE_DATA(arg0)->unk0, arg0->position);
            CAGE_DATA(arg0)->unk0[1] += 150.0f;
            func_8008FAC8((Vec3f*)CAGE_DATA(arg0)->unk0, 150.0f, 300.0f, 50.0f);
            break;

        case 2:
            func_80800000_chcanarymarycage(arg0, 3);
            break;

        case 4:
            break;
    }
}

void func_80800284_chcanarymarycage(Actor* arg0)
{
    s32* link;

    link = actor_getAdditionalMem(arg0, 0);
    if (flag_getValue(FLAG_066_PROGRESS_GGM_CANARY_MARY_FREED_1) || _glcutDll_entrypoint_20()) {
        func_80800000_chcanarymarycage(arg0, 4);
    }
    _subaddielink_entrypoint_0(link);
}

void func_808002E0_chcanarymarycage(Actor* arg0)
{
    if (!func_800DB9B0() && flag_getValue(FLAG0_001_STATE_CANARY_MARY_CAGE_BROKEN) && !flag_getValue(FLAG_507_PROGRESS_GGM_CANARY_MARY_FREED_READY_TO_RACE)) {
        flag_setValueTrue(FLAG_066_PROGRESS_GGM_CANARY_MARY_FREED_1);
        flag_setValueTrue(FLAG_507_PROGRESS_GGM_CANARY_MARY_FREED_READY_TO_RACE);
    }
}

void func_80800338_chcanarymarycage(Actor* arg0, s32 arg1)
{
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800668_chcanarymarycage);
    ml_vec3f_getVecFromYaw(CAGE_DATA(arg0)->unk0, arg0->rotation[1] - 100.0f, 300.0f);
    CAGE_DATA(arg0)->unk0[1] = 180.0f;
    ml_vec3f_add(CAGE_DATA(arg0)->unk0, arg0->position);
    func_800BBCB8(CAGE_DATA(arg0)->unk0, NULL, 1.0f, 0xA, D_80800628_chcanarymarycage);
    _chexploder_entrypoint_4(arg0, &((Unk80132ED0*)arg1)->unk0->unk4, 0x44);
    arg0->unk64_16 = TRUE;
    flag_setValueTrue(FLAG0_001_STATE_CANARY_MARY_CAGE_BROKEN);
    func_80800000_chcanarymarycage(arg0, 2);
}

s32 func_80800410_chcanarymarycage(Actor* arg0, s32 msg, s32 arg2)
{
    s32* link;
    Actor* exploder;
    Actor* linked;

    link = actor_getAdditionalMem(arg0, 0);
    switch (msg) {
        case 0x90:
            exploder = func_80106790(func_80101080());
            _chexploder_entrypoint_9(exploder, 1, 0);
            _chexploder_entrypoint_9(exploder, 2, 1);
            _chexploder_entrypoint_9(exploder, 3, 0);
            _chexploder_entrypoint_6(exploder, 200.0f, 300.0f);
            _subaddielink_entrypoint_1(link, (s32)exploder->unk0);
            break;

        case 0xAB:
            linked = (Actor*)_subaddielink_entrypoint_4(link);
            func_801018A4(arg0, func_80101080());
            if (linked != NULL) {
                func_8010114C(linked->unk0, 0xAB, 0);
            }
            break;

        case EVENT_1F_ACTOR_ONSCREEN:
            func_801015D0(arg0);
            if (arg0->unk70_10 == 1) {
                func_800DF744(1, 1);
            } else {
                func_800DF744(1, 2);
            }
            func_800DF744(2, 0);
            func_800DF744(3, 1);
            break;

        case 0x32:
            arg0->unk79_4--;
            if (arg0->unk79_4 == 0) {
                func_80800000_chcanarymarycage(arg0, 4);
            }
            break;

        case 0x40:
            if (!func_80090270()) {
                func_80800338_chcanarymarycage(arg0, *(s32*)&arg2);
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chcanarymarycage_entrypoint_0()
{
    return &D_80800674_chcanarymarycage;
}
