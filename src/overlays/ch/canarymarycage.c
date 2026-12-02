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
s16 D_80800628_chcanarymarycage[32] = {
    29, ASSET_9DC_SPRITE_SMOKE_2, 25, 1, 6, 8962, 10, -150, -200, -150, 150, 50, 150, 44, -80, 96, -80, 80, 216, 80, 34,
    512, 1024, 512, 768, 43, 1024, 1792, 22, 4, 0, 0
};
s16 D_80800668_chcanarymarycage[6] = {19, SFX_4C8_BREAK, 22, 32000, 0, 0};
ActorData D_80800674_chcanarymarycage = {MARKER_25A_CANARY_MARY_CAGE, PROP_176_CANARY_MARY_CAGE, ASSET_67D_MODEL_CANARY_MARY_CAGE, 1, NULL, func_8080018C_chcanarymarycage, func_80105834, func_8010A730,
    0x9C4, 0, 0.0f, 0, 0, {{8, 3076}}, func_808002E0_chcanarymarycage, func_80108ED0,
    8, 0, func_80800284_chcanarymarycage, actor_new, {{-32768, 8192}}, func_80800410_chcanarymarycage,
    NULL};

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
                func_800F49D4(i, actor_sendGotoDone, arg0->unk0);
                func_800F4AC0(i, D_8080061C_chcanarymarycage, 200.0f);
                arg0->unk79_4++;
            }
            if (arg0->unk79_4 == 0) {
                func_80800000_chcanarymarycage(arg0, 4);
            }
            break;

        case 4:
            flag_setValue(GGM_CANARY_CAVE_SPECIFIC_FLAG_0_CAGE_BREAK_FINISHED, TRUE);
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
            func_8008FAC8(CAGE_DATA(arg0)->unk0, 150.0f, 300.0f, 50.0f);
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
    BaddieLink *link;

    link = actor_getAdditionalMem(arg0, 0);
    if (flag_getValue(FLAG_066_GGM_CANARY_MARY_FREED) || _glcutDll_entrypoint_20()) {
        func_80800000_chcanarymarycage(arg0, 4);
    }
    _subaddielink_entrypoint_0(link);
}

void func_808002E0_chcanarymarycage(Actor* arg0)
{
    if (!func_800DB9B0() && flag_getValue(GGM_CANARY_CAVE_SPECIFIC_FLAG_1_CAGE_BROKEN) && !flag_getValue(FLAG_507_GGM_CANARY_MARY_FREED_READY_TO_RACE)) {
        flag_setValueTrue(FLAG_066_GGM_CANARY_MARY_FREED);
        flag_setValueTrue(FLAG_507_GGM_CANARY_MARY_FREED_READY_TO_RACE);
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
    flag_setValueTrue(GGM_CANARY_CAVE_SPECIFIC_FLAG_1_CAGE_BROKEN);
    func_80800000_chcanarymarycage(arg0, 2);
}

s32 func_80800410_chcanarymarycage(Actor* arg0, s32 msg, s32 arg2)
{
    BaddieLink *link;
    Actor* exploder;
    Actor* linked;

    link = actor_getAdditionalMem(arg0, 0);
    switch (msg) {
        case EVENT_90_EXPLODER_CREATED:
            exploder = actorList_getFromMarker(event_getPointer());
            _chexploder_entrypoint_9(exploder, 1, 0);
            _chexploder_entrypoint_9(exploder, 2, 1);
            _chexploder_entrypoint_9(exploder, 3, 0);
            _chexploder_entrypoint_6(exploder, 200.0f, 300.0f);
            _subaddielink_entrypoint_1(link, exploder->unk0);
            break;

        case EVENT_AB_DRAW:
            linked = _subaddielink_entrypoint_4(link);
            actor_drawWithPreDrawEvent(arg0, event_getPointer());
            if (linked != NULL) {
                event_sendToActorByMarker(linked->unk0, EVENT_AB_DRAW, 0);
            }
            break;

        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(arg0);
            if (arg0->unk70_10 == 1) {
                modelRender_setAppendageVisibility(1, 1);
            } else {
                modelRender_setAppendageVisibility(1, 2);
            }
            modelRender_setAppendageVisibility(2, 0);
            modelRender_setAppendageVisibility(3, 1);
            break;

        case EVENT_32_PLAYER_GOTO_DONE:
            arg0->unk79_4--;
            if (arg0->unk79_4 == 0) {
                func_80800000_chcanarymarycage(arg0, 4);
            }
            break;

        case EVENT_40_ACTOR_KILLED:
            if (!func_80090270()) {
                func_80800338_chcanarymarycage(arg0, *(s32*)&arg2);
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chcanarymarycage_entrypoint_0(void)
{
    return &D_80800674_chcanarymarycage;
}
