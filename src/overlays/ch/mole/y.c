#include "ch/moley.h"

typedef struct {
    f32 value[4];
} MoleyAnimationTriggers;

void func_80800274_chmoley(Actor *actor);
void func_808000AC_chmoley(Actor* arg0, GraphicsBuffers *arg1);
void func_8080088C_chmoley(Actor* arg0);
void func_808008C0_chmoley(Actor* arg0);
s32 func_80800000_chmoley(Actor* arg0, s32 arg1, s32 arg2);

s16 D_80800A90_chmoley[12] = {19, SFX_614_UNKNOWN, 13, 371, 396, 22, 28000, 1, 500, 2500, 0, 0};
s16 D_80800AA8_chmoley[12] = {19, SFX_5A4_MUMBO_DISAPPEAR, 13, 371, 396, 22, 15000, 1, 500, 2500, 0, 0};
s16 D_80800AC0_chmoley[12] = {19, SFX_449_BANJO_HEADSCRATCH, 13, 358, 396, 22, 8000, 1, 500, 2500, 0, 0};
s16 D_80800AD8_chmoley[12] = {19, SFX_449_BANJO_HEADSCRATCH, 13, 345, 384, 22, 8000, 1, 500, 2500, 0, 0};
s16 D_80800AF0_chmoley[12] = {19, SFX_402_BANJO_LANDING_02, 13, 243, 268, 22, 24000, 1, 500, 2500, 0, 0};
s16 D_80800B08_chmoley[12] = {19, SFX_62D_JAMJARS_UNKNOWN_1, 13, 243, 268, 22, 22000, 1, 500, 2500, 0, 0};
s16 D_80800B20_chmoley[12] = {19, SFX_62E_JAMJARS_UNKNOWN_2, 13, 243, 268, 22, 22000, 1, 500, 2500, 0, 0};
s16 D_80800B38_chmoley[10] = {19, SFX_653_JAMJARS_DISMISS, 22, 28000, 1, 500, 2500, 32, 0, 0};
s16 D_80800B4C_chmoley[10] = {19, SFX_679_UNKNOWN, 10, 307, 22, 18000, 1, 1500, 2500, 0};
ActorAnimation D_80800B60_chmoley[14] = {
    {0.0f, 0, 0},
    {1.7f, ASSET_2BE_ANIM_JAMJARS_ENTER, 68},
    {1.7f, ASSET_2BE_ANIM_JAMJARS_ENTER, 2},
    {1.6f, ASSET_2C1_ANIM_JAMJARS_EXIT, 2},
    {4.7f, ASSET_2BF_ANIM_JAMJARS_IDLE_2, 2},
    {0.7f, ASSET_2BC_ANIM_JAMJARS_UNKNOWN, 1},
    {1.3f, ASSET_2BB_ANIM_JAMJARS_DISMISS, 2},
    {0.8f, ASSET_2C2_ANIM_JAMJARS_ENTER_2, 2},
    {0.9f, ASSET_2C3_ANIM_JAMJARS_EXIT_3, 2},
    {4.0f, ASSET_2C4_ANIM_JAMJARS_IDLE_3, 1},
    {9.5f, ASSET_2C8_ANIM_JAMJARS_IDLE, 1},
    {6.0f, ASSET_2C9_ANIM_JAMJARS_EXIT_2, 2},
    {4.0f, ASSET_2C4_ANIM_JAMJARS_IDLE_3, 1},
    {9.5f, ASSET_2C8_ANIM_JAMJARS_IDLE, 513},
};
f32 D_80800BD0_chmoley[4] = {1.5e+02f, 65.0f, 65.0f, 25.0f};
MoleyAnimationTriggers D_80800BE0_chmoley = {{0.6999f, 0.7399f, 0.7699f, -1.0f}};
MoleyAnimationTriggers D_80800BF0_chmoley = {{0.8799f, 0.8999f, 0.9175f, -1.0f}};
MoleyAnimationTriggers D_80800C00_chmoley = {{0.1899f, 0.2399f, 0.2699f, -1.0f}};
ActorData D_80800C10_chmoley = {MARKER_0B7_JAMJARS, PROP_18F_JAMJARS, ASSET_7D6_MODEL_JAMJARS, 1, D_80800B60_chmoley, func_80800274_chmoley, func_80105834, func_808000AC_chmoley,
    0x9C4, 0, 0.0f, 0, 0, {{0, 332}}, func_8080088C_chmoley, NULL, 0, 0, func_808008C0_chmoley,
    actor_new, {{-32768, 8194}}, func_80800000_chmoley, NULL};

s32 func_80800000_chmoley(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg0->unk64_17)
    {
        return 0;
    }
    switch (arg1)
    {
    case EVENT_2E_ACTOR_DIALOG_ENDED:
    case EVENT_2F_ACTOR_DIALOG_EVENT:
    case EVENT_30_ACTOR_DIALOG_GET_VALUE:
        return event_sendToActorByMarker(_chmolehill_entrypoint_5(actorList_getFromMarker(arg0->unk3C)), arg1, arg2);
    case EVENT_52_DIALOG_CAMERA_FRAMING:
        _gcdialogcamera_entrypoint_3(D_80800BD0_chmoley, 1.0f);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_808000AC_chmoley(Actor* arg0, GraphicsBuffers *arg1)
{
    if (arg0->unk64_20)
    {
        modelRender_setAppendageVisibility(3, 1);
        modelRender_setAppendageVisibility(5, 0);
    }
    else
    {
        modelRender_setAppendageVisibility(3, 0);
        modelRender_setAppendageVisibility(5, 1);
    }
    if (arg0->unk64_19)
    {
        modelRender_setAppendageVisibility(4, 1);
        modelRender_setAppendageVisibility(6, 0);
        modelRender_setAppendageVisibility(7, 1);
    }
    else
    {
        modelRender_setAppendageVisibility(4, 0);
        modelRender_setAppendageVisibility(6, 1);
        modelRender_setAppendageVisibility(7, 0);
    }
    modelRender_setAppendageVisibility(8, 0);
    actor_draw(arg0, arg1);
}

s32 func_80800190_chmoley(Actor* arg0)
{
    if (func_80104248(arg0) == NULL)
    {
        return 1;
    }
    switch (func_801022E4(arg0))
    {
    case 0x2BC:
    case 0x2C8:
        return 1;
    case 0x2BF:
        if (func_80101E14(arg0, 0.0909f) != 0)
        {
            arg0->unk64_19 = 1;
        }
        else if (func_80101E14(arg0, 0.8295f) != 0)
        {
            arg0->unk64_19 = 0;
        }
        if (func_80101DDC(arg0) != 0)
        {
            return 1;
        }
        break;
    default:
        if (func_80101E14(arg0, 0.999f) != 0)
        {
            return 1;
        }
        break;
    }
    return 0;
}

// Per-frame update: state transitions, sound cues, and hand-offs to the hill.
void func_80800274_chmoley(Actor *actor)
{
    f32 progress;
    MoleyAnimationTriggers times_0;
    MoleyAnimationTriggers times_1;
    MoleyAnimationTriggers times_2;

    _suexpression_entrypoint_10(actor_getAdditionalMem(actor, 1), actor->unk0, 0);
    switch (actor->unk79_4) {
        case 2:
            if (func_80800190_chmoley(actor)) {
                _chmolehill_entrypoint_1(actor, 0);
                _chmolehill_entrypoint_2(actorList_getFromMarker(actor->unk3C), 6);
            }
            break;
        case 5:
            if (func_80800190_chmoley(actor)) {
                _chmolehill_entrypoint_1(actor, 0);
                _chmolehill_entrypoint_2(actorList_getFromMarker(actor->unk3C), 5);
            }
            break;
        case 6:
            if (func_80800190_chmoley(actor)) {
                _chmolehill_entrypoint_1(actor, 0);
                _chmolehill_entrypoint_2(actorList_getFromMarker(actor->unk3C), 10);
            }
        case 0:
        case 1:
            break;
    }
    // Per-state animation events: set part flags and report finished animations to the hill.
    switch (actor->unk70_10) {
        case 2:
            if (func_80101E14(actor, 0.583f)) {
                actor->unk64_20 = 1;
            } else if (func_80101E14(actor, 0.931f)) {
                actor->unk64_20 = 0;
            }
            if (func_80101DDC(actor)) {
                _chmolehill_entrypoint_2(actorList_getFromMarker(actor->unk3C), 10);
            }
            break;
        case 7:
            if (func_80101DDC(actor)) {
                _chmolehill_entrypoint_2(actorList_getFromMarker(actor->unk3C), 9);
            }
            break;
        case 8:
            if (func_80101DDC(actor)) {
                _chmolehill_entrypoint_2(actorList_getFromMarker(actor->unk3C), 1);
            }
            break;
        case 6:
            if (func_80101E14(actor, 0.0f)) {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_DBD_DIALOG_JAMJARS_DISMISSED, 4, actor->position, ZOOMBOX_SPRITE_6F_JAMJARS);
            } else if (func_80101DDC(actor)) {
                if (rand_percentChance(0.09999084473f)) {
                    _chmolehill_entrypoint_2(actorList_getFromMarker(actor->unk3C), 11);
                } else {
                    _chmolehill_entrypoint_2(actorList_getFromMarker(actor->unk3C), 3);
                }
            }
            break;
        case 3:
            if (func_80101DDC(actor)) {
                _chmolehill_entrypoint_2(actorList_getFromMarker(actor->unk3C), 1);
            }
            break;
        case 11:
            if (func_80101E14(actor, 0.0921f)) {
                actor->unk64_20 = 1;
            } else if (func_80101DDC(actor)) {
                actor->unk64_20 = 0;
                _chmolehill_entrypoint_2(actorList_getFromMarker(actor->unk3C), 1);
            }
            break;
        case 10:
            if (func_80101E14(actor, 0.999f) && rand_percentChance(0.25f)) {
                _chmolehill_entrypoint_2(actorList_getFromMarker(actor->unk3C), 4);
            }
            break;
        case 4:
            if (func_80101E14(actor, 0.0909f)) {
                actor->unk64_19 = 1;
            } else if (func_80101E14(actor, 0.8295f)) {
                actor->unk64_19 = 0;
            } else if (func_80101E14(actor, 0.999f)) {
                _chmolehill_entrypoint_2(actorList_getFromMarker(actor->unk3C), 10);
            }
    }
    if (func_80104248(actor)) {
        switch (func_801022E4(actor)) {
            case 0x2C9:
                progress = func_80101F24(actor);
                if (progress >= 0.6f && progress <= 0.7f) {
                    _subaddieaudioloop_entrypoint_4(actor, actor->position, 1,
                                                    D_80800B4C_chmoley);
                }
                _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80800A90_chmoley,
                                                 0.16f);
                _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80800AA8_chmoley,
                                                 0.3f);
                break;
            case 0x2C8:
                times_0 = D_80800BE0_chmoley;
                times_1 = D_80800BF0_chmoley;
                times_2 = D_80800C00_chmoley;
                if (func_80101E4C(actor, times_0.value)) {
                    _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                     D_80800AC0_chmoley);
                } else if (func_80101E4C(actor, times_1.value)) {
                    _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                     D_80800AD8_chmoley);
                } else if (func_80101E4C(actor, times_2.value)) {
                    _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                     D_80800AF0_chmoley);
                }
                break;
            case 0x2BC:
                if (func_80101E14(actor, 0.24f)) {
                    _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                     D_80800B08_chmoley);
                }
                if (func_80101E14(actor, 0.74f)) {
                    _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                     D_80800B20_chmoley);
                }
                break;
            case 0x2BB:
                if (func_80101E14(actor, 0.26f)) {
                    _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                     D_80800B38_chmoley);
                }
            case 0x2BE:
                break;
        }
    }
}

void func_8080088C_chmoley(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
void func_808008C0_chmoley(Actor* arg0)
{
    arg0->scale = 0.5f;
    _suexpression_entrypoint_7(arg0, 1, 0x6F);
    _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 0.0f, 0.0f);
}

void chmoley_entrypoint_0(Actor* arg0, s32 arg1)
{
    arg0->unk79_4 = arg1;
}

void chmoley_entrypoint_1(Actor* arg0, s32 arg1)
{
    if (arg1 != arg0->unk70_10)
    {
        if (arg0->unk70_10 == 5)
        {
            func_800FCAE0(0x3A, 0, 2000);
            func_800FCA90(0x3A);
        }
        func_80102424(arg0, arg1);
        switch (arg0->unk70_10)
        {
        default:
            arg0->unk64_16 = 1;
            break;
        case 5:
            func_800FCAE0(0x3A, -1, 2000);
            break;
        case 1:
            arg0->unk64_16 = 0;
            break;
        }
    }
}

ActorData* chmoley_entrypoint_2(void)
{
    return &D_80800C10_chmoley;
}
