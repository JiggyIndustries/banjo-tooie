#include "su/mole.h"

#define MOLEACTOR_DATA(a) ((MoleActorData *) (a)->actorData)

#define MOLE_DATA(arg0) ((MoleActorData*)(arg0->actorData))

#ifdef NON_MATCHING
#define D_808025B4_sumole (&D_8080256C_sumole[18])
#else
extern s32 D_808025B4_sumole[];
#endif

extern s32 _sumole_entrypoint_21;
s32 sumole_entrypoint_17(Actor* arg0, s16 arg1, s32 arg2, s32 arg3);
Unk80132ED0* func_80802178_sumole(Actor* arg0);

f32 D_80802510_sumole[4] = {2e+02f, 2e+02f, 2e+02f, 0.0f};
f32 D_80802520_sumole[4] = {1.2e+02f, 9e+01f, 1e+02f, 8e+01f};
f32 D_80802530_sumole[4] = {80.0f, 90.0f, 100.0f, 0.0f};
s32 D_80802540_sumole[3] = {66, 30, 37};
s32 D_8080254C_sumole[4] = {13, 33, 7, 15};
s32 D_8080255C_sumole[4] = {PROP_1C9_NEST_FIRE_EGGS, PROP_1CA_NEST_ICE_EGGS, PROP_1CB_NEST_GRENADE_EGGS, PROP_1CC_NEST_CLOCKWORK_EGGS};
s32 D_8080256C_sumole[27] = {3469, 4, 66, 3470, 4, 66, 3484, 5, 30, 3485, 5, 30, 3432, 6, 37, 3431, 6, 37, 3499,
    0, 3505, 1, 3501, 2, 3503, 3, 0};

s32 func_80800000_sumole(Actor* arg0, MoveData* arg1)
{
    return arg1[(s32)arg0->unk54].price;
}

void sumole_entrypoint_0(Actor* arg0, s32 arg1)
{
    Prop* temp_v0;

    temp_v0 = _gccubesearch_entrypoint_1(PROP_387_MOLE_ITEM_SPAWN, arg0->position);
    if (temp_v0 == NULL)
    {
        ml_vec3f_copy(MOLE_DATA(arg0)->unk0, arg0->position);
        ml_translateAngleDist(MOLE_DATA(arg0)->unk0, arg0->rotation[1] - 90.0f, 200.0f);
    }
    else
    {
        _gspropctrl_entrypoint_11(temp_v0, MOLE_DATA(arg0)->unk0);
    }
    if ((arg0->unk3C == NULL) && !(arg0->unk64_20))
    {
        _chbaddiesetup_entrypoint_2((void (*)()) &_sumole_entrypoint_21, (s32) arg0->unk0, arg1);
        arg0->unk64_20 = 1;
    }
    _subaddieDll_entrypoint_4(arg0, 1U);
}

s32 sumole_entrypoint_1(Actor* arg0, s32 arg1, u32 arg2, s32 arg3)
{
    //Control who can talk to jamjars at all
    if (activePlayer_includedInTransformMask(ALLOW_BK | ALLOW_BANJO | ALLOW_KAZOOIE | ALLOW_MUMBO | ALLOW_FIRSTPERSON) == 0)
    {
        return 0;
    }
    if ((arg2 != 0) && (func_8010CAC0(arg0->position, 0x177U) != 0) && ((arg3 == -1) || (ability_getValue(arg3) == 0)))
    {
        func_800D2498(0xD0U, collectable_getCollectedTotal(TYPE_6_NOTE), 0U);
        func_800D2498(0xEAU, arg2, 0U);
    }
    if (_subaddiedialog_entrypoint_4(arg0->position, 0xFA, 0) != 0)
    {
        if (arg1 != -1)
        {
            arg0->unk70_10 = arg1;
        }
        arg0->unk6C_0 = 0;
        return 1;
    }
    return 0;
}

void func_808001E0_sumole(Actor* arg0, s32 arg1)
{
    f32 sp2C[3];


    ml_vec3f_copy(sp2C, arg0->position);
    ml_translateAngleDist(sp2C, arg0->rotation[1] + 15.0f, 150.0f);
    switch (arg1)
    {
    case 1:
        _gcdialogcamera_entrypoint_3(D_80802510_sumole, arg0->scale);
        break;
    case 2:
    case 3:
        _gcdialogcamera_entrypoint_3(D_80802520_sumole, arg0->scale);
        break;
    case 0:
        _gcdialogcamera_entrypoint_3(D_80802530_sumole, arg0->scale);
        break;
    }
    _capod_entrypoint_10(0U, arg0->position);
    _capod_entrypoint_11(0U, arg0->rotation);
    _capod_entrypoint_12(1);
    _gcdialogcamera_entrypoint_8();
    _capod_entrypoint_10(1U, sp2C);
}

void func_808002E0_sumole(Actor* arg0, s32 arg1, s32 arg2, s32 arg3)
{
    switch (arg0->unk7A_9)
    {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 4U, 0x800);
    case 1:
        _capod_entrypoint_8(1);
        arg0->unk7A_9 = 2;
    case 2:
        func_808001E0_sumole(arg0, arg3);
        _capod_entrypoint_7(arg1, arg2);
        return;
    }
}

void func_8080037C_sumole(Actor* arg0, s32 arg1, s32 arg2, Unk80132ED0 *arg3)
{

    switch (arg0->unk7A_9)
    {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 4, 0x800);
    case 2:
        arg0->unk7A_9 = 1;
    case 1:
        _capod_entrypoint_6(arg3, arg1, arg2);
        return;
    }
}

void func_80800408_sumole(Actor* arg0)
{
    if (arg0->unk7A_9 != 0)
    {
        _capod_entrypoint_3(0U);
        arg0->unk7A_9 = 0;
    }
}

// Leaves the current state and enters new_state, running exit and entry actions.
void sumole_entrypoint_2(Actor *actor, s32 new_state)
{
    for (;;) {
        switch (actor->unk70_10) {
            case 1:
                if (new_state != 12)
                    func_800C78CC(1);
                break;
            case 7:
            case 22:
                flag_setValueTrue(FLAG3_9F1_JAMJARS_LESSON_ENDED);
                func_808002E0_sumole(actor, 2, 1, 2);
                break;
            case 3:
                func_808002E0_sumole(actor, 2, 0, 2);
                break;
            case 8:
                sumole_entrypoint_19(actor, 3);
        }
        actor->unk70_10 = new_state;
        switch (actor->unk70_10) {
            case 13:
                _chmolehill_entrypoint_1(actorList_getFromMarker(actor->unk3C), 7);
                break;
            case 3:
                func_808002E0_sumole(actor, 2, 1, 3);
                sumole_entrypoint_7(actor);
                sumole_entrypoint_19(actor, 3);
                break;
            case 14:
                func_808002E0_sumole(actor, 2, 1, 0);
                sumole_entrypoint_9(actor);
                sumole_entrypoint_19(actor, 3);
                break;
            case 7:
                if ((s32) actor->unk58 == 0)
                    return;
                break;
            case 11:
                func_808002E0_sumole(actor, 2, 1, 1);
                sumole_entrypoint_13(actor);
                break;
            case 17:
                // Matching: no-op reassignments raise actor's register priority above new_state.
                actor = (Actor *) ((intptr_t) actor * 1);
                actor = (Actor *) ((intptr_t) actor * 1);
                actor = (Actor *) ((intptr_t) actor * 1);
                actor = (Actor *) ((intptr_t) actor * 1);
                actor = (Actor *) ((intptr_t) actor * 1);
                actor = (Actor *) ((intptr_t) actor * 1);
                new_state = activePlayer_getMaxHealth();
                if (activePlayer_getCurrentHealth() < new_state) {
                    if (!flag_getAndSetValue(FLAG_422_DIALOG_JAMJARS_HEALTH_REFILL, 1))
                        return;
                    new_state = 20;
                    continue;
                }
                if (_chmolehill_entrypoint_3(actorList_getFromMarker(actor->unk3C))) {
                    new_state = 9;
                } else {
                    new_state = 18;
                    func_800C0850();
                }
                continue;
            case 20:
                new_state = activePlayer_getCurrentHealth();
                if (new_state >= activePlayer_getMaxHealth()) {
                    if (_chmolehill_entrypoint_3(actorList_getFromMarker(actor->unk3C))) {
                        new_state = 9;
                    } else {
                        new_state = 18;
                        func_800C0850();
                    }
                    continue;
                }
                MOLEACTOR_DATA(actor)->unk18 = 0.2f;
                break;
            case 1:
                func_800C78CC(0);
                flag_setValueFalse(FLAG3_9F1_JAMJARS_LESSON_ENDED);
                func_80800408_sumole(actor);
                sumole_entrypoint_19(actor, 0);
                actor->unk54 = (s32) actor->unk74_7;
        }
        return;
    }
}

typedef union {
    s32 i;
    struct { s16 s_0; s16 s_1; };
} Arg2;

// sumole_entrypoint_3
s32 sumole_eventHandler(Actor* arg0, s32 arg1, Arg2 arg2, MoveData* arg3)
{
    s32 a1;
    Actor* temp_v0;
    Actor* sp24;
    s32 i;

    switch (arg1)
    {
    case EVENT_95_ACTOR_SPAWNED:
        if (_glcutDll_entrypoint_20() != 0)
        {
            sumole_entrypoint_2(arg0, 0xC);
        }
        break;
    case EVENT_21_UNKNOWN:
        event_setPointer(arg3);
        break;
    case EVENT_3D_SPAWN_QUEUE_CALL:
        switch (arg2.i)
        {
        case 4:
        case 5:
        case 6:
            temp_v0 = func_80108528(PROP_0B7_JAMJARS_DUMMY, MOLE_DATA(arg0)->unk0, (s32)arg0->rotation[1], &arg0);
            temp_v0->unk6C_0 = arg2.i - 4;
            func_8080037C_sumole(arg0, D_80802540_sumole[arg2.i - 4], 0x6000, NULL);
            break;
        case 0:
        case 1:
        case 2:
        case 3:
            func_8080037C_sumole(arg0, D_8080254C_sumole[arg2.i], 0x6000, NULL);
            _chappearfx_entrypoint_2(_chbounce_entrypoint_7(0x1D, MOLE_DATA(arg0)->unk0, D_8080255C_sumole[arg2.i]), 0x2A, 0, 1.0f);
            break;
        }
        break;
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        a1 = arg2.s_0;
        if (a1 == 0xD6C)
        {
            sumole_entrypoint_16(arg0, 0xD6C);
            if (arg2.s_1 == 1)
            {
                sumole_entrypoint_2(arg0, 7);
            }
            else
            {
                sumole_entrypoint_2(arg0, 6);
            }
        }
        else
        {
            sumole_entrypoint_16(arg0, a1);
        }
        break;
    case EVENT_2F_ACTOR_DIALOG_EVENT:
        sp24 = actorList_getFromMarker(arg0->unk3C);
        switch (arg2.s_1)
        {
        case 1:
            if (_chmolehill_entrypoint_3(sp24) != 0)
            {
                _chmolehill_entrypoint_1(sp24, 5);
            }
            break;
        case 2:
            if (_chmolehill_entrypoint_3(sp24) != 0)
            {
                _chmolehill_entrypoint_1(sp24, 6);
            }
            break;
        case 4:
            if (arg3[(s32)arg0->unk54].titleToShow > 0)
            {
                _chintrotext_entrypoint_1(ASSET_18BB_DIALOG_MOVE_TITLES, arg3[(s32)arg0->unk54].titleToShow - 1, 0, 1);
            }
            break;
        case 5:
            for (i = 0; i < 27; i += 3) {
                if (D_8080256C_sumole[i + 0] == arg3[(s32)arg0->unk54].MoveTutorialDialog)
                {
                    actor_queueSpawnCall(arg0, D_8080256C_sumole[i + 1]);
                }
            }
            break;
        }
        break;
    case EVENT_AC_DIALOG_CAMERA_BLOCKED:
        if (arg3[(s32)arg0->unk54].unkF != 0)
        {
            return _ncpoddialog_entrypoint_8(event_getPointer(), arg3[(s32)arg0->unk54].unkF);
        }
        return 3;
    case EVENT_0B_CAMERA_PATH_ENDED:
        switch (arg2.i)
        {
        case 30:
        case 37:
        case 0x42:
            func_808002E0_sumole(arg0, 2, 1, 2);
            return 4;
        case 7:
        case 13:
        case 15:
        case 33:
            func_808002E0_sumole(arg0, 2, 1, 2);
            if (ability_getValue(ABILITY_18_EGG_SELECT) != 0)
            {
                sumole_entrypoint_2(arg0, 0x11);
                return 4;
            }
            arg0->unk54 = 4.0f;
            sumole_entrypoint_2(arg0, 7);
        default:
            return 4;
        }
        break;
    case EVENT_30_ACTOR_DIALOG_GET_VALUE:
        return func_80800000_sumole(arg0, arg3);
    default:
        return 0;
    }
    return 1;
}

void sumole_entrypoint_4(Actor* arg0, MoveData* arg1)
{
    Actor* temp_v0;
    f32 temp_a1;
    s32 pad;
    s32 pad2;
    s32 var_v1;

    if (arg0->unk3C != NULL)
    {
        if (!(arg0->unk7A_8))
        {
            _subaddieDll_entrypoint_4(arg0, 0U);
            arg0->unk7A_8 = 1;
        }
        if (arg1[(s32)arg0->unk54].AbilityToLearn != -1)
        {
            var_v1 = arg1[(s32)arg0->unk54].AbilityToLearn == 0x18;
            if (var_v1 == 0)
            {
                var_v1 = ability_getValue(arg1[(s32)arg0->unk54].AbilityToLearn) != 0;
            }
            if (var_v1 != arg0->unk74_29)
            {
                temp_v0 = actorList_getFromMarker(arg0->unk3C);
                temp_v0->unk74_29 = var_v1;
                arg0->unk74_29 = var_v1;
            }
        }
        switch (arg0->unk70_10)
        {
            case 1:
                if (sumole_entrypoint_1(arg0, -1, func_80800000_sumole(arg0, arg1), (s32)arg1[(s32)arg0->unk54].AbilityToLearn) != 0)
                {
                    if (sumole_entrypoint_5(arg0, arg1[(s32)arg0->unk54].charactersAllowed, -1, -1) != 0)
                    {
                        if (flag_getValue(FLAG_40C_DIALOG_JAMJARS) == 0)
                        {
                            sumole_entrypoint_2(arg0, 3);
                            return;
                        }
                        if ((arg1[(s32)arg0->unk54].AbilityToLearn != -1) && (ability_getValue((s32)arg1[(s32)arg0->unk54].AbilityToLearn) == 0))
                        {
                            var_v1 = func_80800000_sumole(arg0, arg1);
                            if (var_v1 > collectable_getCollectedTotal(TYPE_6_NOTE))
                            {
                                sumole_entrypoint_2(arg0, 0xE);
                                arg0->unk6C_0 = 0xF;
                                return;
                            }
                            sumole_entrypoint_7(arg0);
                            sumole_entrypoint_2(arg0, 3);
                            return;
                        }
                        sumole_entrypoint_2(arg0, 0xE);
                        arg0->unk6C_0 = 0xA;
                        return;
                    }
                    sumole_entrypoint_2(arg0, 0xE);
                    if (activePlayer_includedInTransformMask(ALLOW_BK | ALLOW_KAZOOIE | ALLOW_BANJO) != 0)
                    {
                        if ((arg1[(s32)arg0->unk54].AbilityToLearn != -1) && (ability_getValue(arg1[(s32)arg0->unk54].AbilityToLearn) == 0))
                        {
                            arg0->unk6C_0 = 2;
                            return;
                        }
                        arg0->unk6C_0 = 0xA;
                        return;
                    }
                    arg0->unk6C_0 = 2;
                    return;
                }
                break;
            case 2:
                sumole_entrypoint_15(arg0, (s32)arg1[(s32)arg0->unk54].charactersAllowed, -1);
                return;
            case 4:
                sumole_entrypoint_17(arg0, (s16)arg1[(s32)arg0->unk54].CannotAffordDialog, -1, 0);
                return;
            case 7:
                sumole_entrypoint_17(arg0, arg1[(s32)arg0->unk54].MoveTutorialDialog, -1, 1);
                return;
            case 8:
                if (arg0->unk79_4 != 4)
                {
                    sumole_entrypoint_19(arg0, 4);
                }
                sumole_entrypoint_18(arg0, 250.0f);
                if (sumole_entrypoint_20(arg0, (s32)(s8)arg1[(s32)arg0->unk54].unk11, -1) != 0)
                {
                    sumole_entrypoint_2(arg0, 0x11);
                    return;
                }
                break;
            case 10:
                sumole_entrypoint_17(arg0, (s16)arg1[(s32)arg0->unk54].AlreadyLearnedDialog, -1, 0);
                return;
            case 11:
                if (sumole_entrypoint_14(arg0) != 0)
                {
                    sumole_entrypoint_2(arg0, 1);
                    return;
                }
                break;
            case 3:
                if (sumole_entrypoint_8(arg0, -1) != 0)
                {
                    if (flag_getAndSetValue(FLAG_40C_DIALOG_JAMJARS, 1) == 0)
                    {
                        sumole_entrypoint_2(arg0, 0x10);
                        return;
                    }
                    if (flag_getAndSetValue(FLAG_424_DIALOG_JAMJARS_FIRST_LESSON_INTRO, 1) == 0)
                    {
                        sumole_entrypoint_2(arg0, 0x13);
                        return;
                    }
                    sumole_entrypoint_2(arg0, 7);
                    return;
                }
                break;
            case 16:
                sumole_entrypoint_17(arg0, ASSET_DB6_DIALOG_JAMJARS_MEET, -1, 0);
                return;
            case 19:
                sumole_entrypoint_17(arg0, ASSET_DBE_DIALOG_JAMJARS_FIRST_LESSON_INTRO, -1, 0);
                return;
            // Unreached: only state 4 leads here, and nothing sets state 4.
            case 5:
                sumole_entrypoint_17(arg0, ASSET_D6C_DIALOG_JAMJARS_LEARN_MOVE_QUESTION, -1, 0);
                return;
            case 6:
                sumole_entrypoint_17(arg0, ASSET_D6D_DIALOG_JAMJARS_PLAYER_DECLINED, -1, 0);
                return;
            case 14:
                if (sumole_entrypoint_10(arg0, -1) != 0) {
                    sumole_entrypoint_2(arg0, arg0->unk6C_0);
                    return;
                }
                break;
            case 15:
                sumole_entrypoint_17(arg0, arg1[(s32)arg0->unk54].CannotAffordDialog, -1, 0);
                return;
            case 9:
                sumole_entrypoint_17(arg0, ASSET_D6E_DIALOG_JAMJARS_VISIT_END, -1, 0);
                return;
            case 18:
                sumole_entrypoint_11(arg0);
                sumole_entrypoint_2(arg0, 0x15);
                return;
            case 21:
                if (sumole_entrypoint_12(arg0) != 0) {
                    sumole_entrypoint_2(arg0, 1);
                    return;
                }
                break;
            case 17:
                func_8008FBE0(1U);
                sumole_entrypoint_17(arg0, ASSET_DB7_DIALOG_JAMJARS_HEALTH_REFILL, -1, 0);
                return;
            case 20:
                var_v1 = activePlayer_getCurrentHealth();
                if (var_v1 >= activePlayer_getMaxHealth())
                {
                    if (_chmolehill_entrypoint_3(actorList_getFromMarker(arg0->unk3C)) != 0)
                    {
                        sumole_entrypoint_2(arg0, 9);
                        return;
                    }
                    sumole_entrypoint_2(arg0, 0x12);
                    return;
                }
                MOLE_DATA(arg0)->unk18 -= time_getDelta();
                if (MOLE_DATA(arg0)->unk18 <= 0.0f)
                {
                    temp_a1 = ml_map_f((f32)(activePlayer_getCurrentHealth() + 1), 1.0f, 10.0f, 0.8f, 1.5f);
                    MOLE_DATA(arg0)->unk18 = 0.2f;
                    gcsfx_playWithPitch(SFX_66C_DOUBLE_HEALTH_UPGRADE, temp_a1, 0x3E80);
                    activePlayer_incrementCurrentHealth();
                    return;
                }
                break;
            case 12:
                sumole_entrypoint_2(arg0, 0xD);
                break;
            case 22:
                break;
        }
    }
}

s32 sumole_entrypoint_5(Actor* arg0, AllowedTransformation arg1, s32 arg2, s32 arg3)
{
    if (arg2 != -1)
    {
        if (arg1 == -1U)
        {
            arg0->unk70_10 = arg2;
        }
        else if (activePlayer_includedInTransformMask(arg1) != 0)
        {
            arg0->unk70_10 = arg2;
        }
        else
        {
            arg0->unk70_10 = arg3;
        }
        return 0;
    }
    else
    {
        if (arg1 == -1U)
        {
            return 1;
        }
        if (activePlayer_includedInTransformMask(arg1) != 0)
        {
            return 1;
        }
    }
    return 0;
}

s32 sumole_entrypoint_6(Actor* arg0, s32 arg1, f32 arg2)
{
    f32 sp1C[3];
    func_8010D254(sp1C);
    if (_subaddiedialog_entrypoint_0(arg0, (s32)arg2, 0) != 0)
    {
        if (arg1 != -1)
        {
            arg0->unk70_10 = arg1;
        }
        return 1;
    }
    return 0;
}

void sumole_entrypoint_7(Actor* arg0)
{
    _chmolehill_entrypoint_1(actorList_getFromMarker(arg0->unk3C), 1);
}

s32 sumole_entrypoint_8(Actor* arg0, s32 arg1)
{
    Actor* sp1C;

    sp1C = actorList_getFromMarker(arg0->unk3C);
    if ((gcdialog_getCurrentTextId() == -1) && ((sp1C->unk64_19) == 1) && (sp1C->unk3C != NULL))
    {
        if (arg1 != -1)
        {
            arg0->unk70_10 = arg1;
        }
        return 1;
    }
    return 0;
}

void sumole_entrypoint_9(Actor* arg0)
{
    _chmolehill_entrypoint_1(actorList_getFromMarker(arg0->unk3C), 3);
}

s32 sumole_entrypoint_10(Actor* arg0, s32 arg1)
{
    Actor* sp1C;

    sp1C = actorList_getFromMarker(arg0->unk3C);
    if ((gcdialog_getCurrentTextId() == -1) && ((sp1C->unk64_19) == 1) && (sp1C->unk3C != NULL))
    {
        if (arg1 != -1)
        {
            arg0->unk70_10 = arg1;
        }
        return 1;
    }
    return 0;
}

void sumole_entrypoint_11(Actor* arg0)
{
    _chmolehill_entrypoint_1(actorList_getFromMarker(arg0->unk3C), 4);
}

s32 sumole_entrypoint_12(Actor* arg0)
{
    if ((actorList_getFromMarker(arg0->unk3C)->unk70_10) == 1)
    {
        return 1;
    }
    return 0;
}

void sumole_entrypoint_13(Actor* arg0)
{
    _chmolehill_entrypoint_1(actorList_getFromMarker(arg0->unk3C), 2);
}

s32 sumole_entrypoint_14(Actor* arg0)
{
    if ((actorList_getFromMarker(arg0->unk3C)->unk70_10) == 1)
    {
        return 1;
    }
    return 0;
}

s32 sumole_entrypoint_15(Actor* arg0, s32 arg1, s32 arg2)
{
    s16 var_a1;
    s16 sp1E;

    var_a1 = rand_iBounded(ASSET_D7B_DIALOG_JAMJARS_REFUSE_TRANSFORMED_1, ASSET_D7C_DIALOG_JAMJARS_REFUSE_TRANSFORMED_2 + 1);
    switch (arg1)
    {
        case ALLOW_BANJO: //Banjo Moves
            sp1E = var_a1;
            if (func_8010D278() == TRANSFORM_B_KAZOOIE)
            {
                //Randomize kazooie Refusal message to use for Banjo Move
                var_a1 = rand_iBounded(ASSET_D71_DIALOG_JAMJARS_REFUSE_BANJO_MOVE_AS_KAZOOIE_1, ASSET_D72_DIALOG_JAMJARS_REFUSE_BANJO_MOVE_AS_KAZOOIE_2 + 1);
            }
            else
            {
                sp1E = var_a1;
                if (func_8010D278() == TRANSFORM_1_BK)
                {
                    //Randomize message saying to get rid of kazooie
                    var_a1 = rand_iBounded(ASSET_D6F_DIALOG_JAMJARS_REFUSE_BANJO_MOVE_WITH_KAZOOIE_1, ASSET_D70_DIALOG_JAMJARS_REFUSE_BANJO_MOVE_WITH_KAZOOIE_2 + 1);
                }
            }
            break;
        case ALLOW_KAZOOIE: //Kazooie Moves
            sp1E = var_a1;
            if (func_8010D278() == TRANSFORM_A_BANJO)
            {
                //Randomize Banjo Refusal message to use for Kazooie Move
                var_a1 = rand_iBounded(ASSET_D73_DIALOG_JAMJARS_REFUSE_KAZOOIE_MOVE_AS_BANJO_1, ASSET_D74_DIALOG_JAMJARS_REFUSE_KAZOOIE_MOVE_AS_BANJO_2 + 1);
            }
            else
            {
                sp1E = var_a1;
                if (func_8010D278() == TRANSFORM_1_BK)
                {
                    //Randomize message saying to get rid of Banjo
                    var_a1 = rand_iBounded(ASSET_D75_DIALOG_JAMJARS_REFUSE_KAZOOIE_MOVE_WITH_BANJO_1, ASSET_D76_DIALOG_JAMJARS_REFUSE_KAZOOIE_MOVE_WITH_BANJO_2 + 1);
                }
            }
            break;
        case ALLOW_BK: //BK Moves
            sp1E = var_a1;
            if (func_8010D278() == TRANSFORM_B_KAZOOIE)
            {
                //Randomize Kazooie Refusal message to use for BK Move
                var_a1 = rand_iBounded(ASSET_D79_DIALOG_JAMJARS_REFUSE_BK_MOVE_AS_KAZOOIE_1, ASSET_D7A_DIALOG_JAMJARS_REFUSE_BK_MOVE_AS_KAZOOIE_2 + 1);
            }
            else
            {
                sp1E = var_a1;
                if (func_8010D278() == TRANSFORM_A_BANJO)
                {
                    //Randomize Banjo Refusal message to use for BK Move
                    var_a1 = rand_iBounded(ASSET_D77_DIALOG_JAMJARS_REFUSE_BK_MOVE_AS_BANJO_1, ASSET_D78_DIALOG_JAMJARS_REFUSE_BK_MOVE_AS_BANJO_2 + 1);
                }
            }
            break;
    }
    return sumole_entrypoint_17(arg0, var_a1, arg2, 0);
}

void sumole_entrypoint_16(Actor* arg0, s32 arg1)
{
    MoveData* temp_v0;
    s32 sp28;

    event_sendToActorByMarker(arg0->unk0, EVENT_21_UNKNOWN, 0);
    temp_v0 = (MoveData*)event_getPointer();
    arg0->unk58 = 0.0f;
    switch (arg0->unk70_10)
    {
    case 16:
        if (temp_v0[(s32)arg0->unk54].AbilityToLearn != -1)
        {
            if (ability_getValue(temp_v0[(s32)arg0->unk54].AbilityToLearn) == 0)
            {
                if (func_80800000_sumole(arg0, temp_v0) > collectable_getCollectedTotal(TYPE_6_NOTE))
                {
                    sumole_entrypoint_2(arg0, 0xF);
                    return;
                }
                if (flag_getAndSetValue(FLAG_424_DIALOG_JAMJARS_FIRST_LESSON_INTRO, 1) == 0)
                {
                    sumole_entrypoint_2(arg0, 0x13);
                    return;
                }
                sumole_entrypoint_2(arg0, 7);
                return;
            }
        }
        sumole_entrypoint_2(arg0, 0xA);
        return;
    case 2:
        if (activePlayer_includedInTransformMask(ALLOW_BK | ALLOW_KAZOOIE | ALLOW_BANJO) != 0)
        {
            sumole_entrypoint_2(arg0, 0x11);
            return;
        }
        sumole_entrypoint_11(arg0);
        sumole_entrypoint_2(arg0, 0x15);
        return;
    case 15:
        sumole_entrypoint_2(arg0, 0x11);
        return;
    case 4:
        sumole_entrypoint_2(arg0, 5);
        return;
    case 6:
        sumole_entrypoint_2(arg0, 0x11);
        return;
    case 19:
        if (func_80800000_sumole(arg0, temp_v0) > collectable_getCollectedTotal(TYPE_6_NOTE))
        {
            sumole_entrypoint_2(arg0, 0xF);
            return;
        }
        sumole_entrypoint_2(arg0, 7);
        return;
    case 10:
        if (_chmolehill_entrypoint_3(actorList_getFromMarker(arg0->unk3C)) == 0)
        {
            func_800C0850();
        }
        sumole_entrypoint_2(arg0, 0x11);
        return;
    case 17:
        if (_chmolehill_entrypoint_3(actorList_getFromMarker(arg0->unk3C)) == 0)
        {
            func_800C0850();
        }
        sumole_entrypoint_2(arg0, 0x14);
        return;
    case 9:
        sumole_entrypoint_2(arg0, 0xB);
        return;
    case 7:
        comusic_playTrack(0x10U);
        if (temp_v0[(s32)arg0->unk54].AbilityToLearn != -1)
        {
            ability_setValueWithEvent((s32)temp_v0[(s32)arg0->unk54].AbilityToLearn, flag_getValue(FLAG2_660_ANTI_TAMPER_JAMJARS));
        }
        for (sp28 = 0; sp28 < 8; sp28++) {
            if (D_808025B4_sumole[sp28 * 2 + 0] == temp_v0[(s32)arg0->unk54].MoveTutorialDialog)
            {
                actor_queueSpawnCall(arg0, D_808025B4_sumole[sp28 * 2 + 1]);
                sumole_entrypoint_2(arg0, 0x16);
                break;
            }
        }
        if (sp28 >= 8U)
        {
            sumole_entrypoint_2(arg0, 0x11);
        }
        return;
    default:
        return;
    }
}

s32 sumole_entrypoint_17(Actor* arg0, s16 message, s32 arg2, s32 arg3)
{
    Unk80132ED0* temp_v0;

    temp_v0 = func_80802178_sumole(arg0);
    switch ((s32)arg0->unk58)
    {
    case 0:
        if (temp_v0 != NULL)
        {
            gcdialog_showDialog(message, 7, arg0->position, temp_v0, 0, 0, 0);
        }
        else
        {
            gcdialog_showDialog(message, 7, arg0->position, NULL, 0, 0, flag_getValue(FLAG_578_BOTTLES_ENERGY_RESTORED) != 0 ? ZOOMBOX_SPRITE_0F_BOTTLES : ZOOMBOX_SPRITE_84_ANGEL_BOTTLES_OTHER_SIDE);
        }
        arg0->unk58 = 1.0f;
    default:
        break;
    case 1:
        if (gcdialog_getCurrentTextId() == message)
        {
            arg0->unk58 = 2.0f;
        }
        break;
    case 2:
        if (gcdialog_getCurrentTextId() == -1)
        {
            arg0->unk58 = 0.0f;
            if (arg2 != -1)
            {
                arg0->unk70_10 = arg2;
            }
            return 1;
        }
        break;
    }
    return 0;
}

void sumole_entrypoint_18(Actor* arg0, f32 arg1)
{
    f32 sp2C[3];
    f32 temp_f0;

    if ((arg0->unk6C_0 == 2) || (arg0->unk6C_0 == 4))
    {
        func_8010D254(sp2C);
        ml_vec3f_subtract(sp2C, arg0->position);
        temp_f0 = ml_vec3f_magnitude(sp2C);
        if (temp_f0 != 0.0f)
        {
            temp_f0 = arg1 / temp_f0;
            if (temp_f0 < 1.0f)
            {
                ml_vec3f_apply_scale(sp2C, temp_f0);
                ml_vec3f_add(sp2C, arg0->position);
                func_800907C0(sp2C);
            }
        }
    }
}

void sumole_entrypoint_19(Actor* arg0, s32 arg1)
{
    if (arg1 != arg0->unk79_4)
    {
        switch (arg0->unk79_4)
        {
        case 0:
            switch (arg1)
            {
            case 1:
                func_80090708(0);
                arg0->unk79_4 = arg1;
                return;
            case 2:
                func_8010D254(arg0->position);
                arg0->unk79_4 = arg1;
                return;
            case 3:
                func_80090734(1, arg0->position);
                arg0->unk79_4 = arg1;
                return;
            case 4:
                arg0->unk79_4 = arg1;
                return;
            }
            break;
        case 1:
            switch (arg1)
            {
            case 0:
                func_80090708(0);
                arg0->unk79_4 = arg1;
                break;
            case 2:
                func_8010D254(arg0->position);
                func_80090708(0);
                arg0->unk79_4 = arg1;
                return;
            case 3:
                func_80090708(0);
                func_80090734(1, arg0->position);
                arg0->unk79_4 = arg1;
                return;
            case 4:
                func_80090708(0);
                arg0->unk79_4 = arg1;
                return;
            }
            break;
        case 2:
            switch (arg1)
            {
            case 0:
                arg0->unk79_4 = arg1;
                return;
            case 1:
                func_80090708(1);
                arg0->unk79_4 = arg1;
                break;
            case 3:
                func_80090734(1, arg0->position);
                arg0->unk79_4 = arg1;
                return;
            case 4:
                arg0->unk79_4 = arg1;
                return;
            }
            break;
        case 3:
            switch (arg1)
            {
            case 0:
                func_80090708(0);
                arg0->unk79_4 = arg1;
                return;
            case 1:
                func_80090708(0);
                func_80090708(1);
                return;
            case 2:
                func_8010D254(arg0->position);
                func_80090708(0);
                arg0->unk79_4 = arg1;
                return;
            case 4:
                func_80090708(0);
                arg0->unk79_4 = arg1;
                return;
            }
            break;
        case 4:
            switch (arg1)
            {
            case 0:
                arg0->unk79_4 = arg1;
                return;
            case 1:
                func_80090708(1);
                arg0->unk79_4 = arg1;
                return;
            case 2:
                arg0->unk79_4 = arg1;
                return;
            case 3:
                func_80090734(1, arg0->position);
                arg0->unk79_4 = arg1;
                break;
            }
            break;
        }
    }
}

s32 sumole_entrypoint_20(Actor* arg0, s32 arg1, s32 arg2)
{
    if (ability_hasUsed(arg1) != 0)
    {
        if (arg2 != -1)
        {
            arg0->unk70_10 = arg2;
        }
        return 1;
    }
    return 0;
}

Unk80132ED0* func_80802178_sumole(Actor* arg0)
{
    Actor* temp_v0;

    temp_v0 = _subaddiefind_entrypoint_0(arg0->position, PROP_18F_JAMJARS, -1, 0);
    if (temp_v0 != NULL)
    {
        return temp_v0->unk0;
    }
    return 0;
}

void sumole_entrypoint_21(Unk80132ED0* arg0, s32 arg1)
{
    Actor* sp24;
    Actor* sp20;
    Actor* temp_v0;
    if (&arg0) {}

    sp24 = actorList_getFromMarker(arg0);
    temp_v0 = spawn_child_actor(PROP_247_MOLEHILL, &sp24);
    sp20 = temp_v0;
    sp24->unk3C = temp_v0->unk0;
    _chmolehill_entrypoint_4(temp_v0, sp24->unk0);
    func_80108944(sp20, sp24);
    if (arg1 != 0)
    {
        func_80103140(sp20, ASSET_629_MODEL_MOLEHILL, sp24->unk0->unk16);
    }
}
