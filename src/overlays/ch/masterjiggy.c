#include "ch/masterjiggy.h"

typedef struct {
    /* 0x00 */ f32 glow;
    /* 0x04 */ f32 fade;
    /* 0x08 */ f32 progress;
    /* 0x0C */ u8 sfx;
    /* 0x10 */ f32 rate;
    /* 0x14 */ Emitter *particle;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ f32 timer;
} MasterJiggyData;

#define MASTERJIGGY_DATA(a) ((MasterJiggyData*)(a)->actorData)

// The data of actor 481.
typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 timer;
} MasterJiggyData2;

s32 func_808001D0_chmasterjiggy(Actor* arg0, s32 arg1);
void func_80800220_chmasterjiggy(Actor* arg0, s32 arg1);
void __chMasterJiggyBeam_setState(Actor* arg0, s32 state);
void func_808010E4_chmasterjiggy(Actor* arg0);
void func_80801448_chmasterjiggy(Actor* arg0);
void func_80801488_chmasterjiggy(Actor* arg0);

extern s32 _chmasterjiggy_entrypoint_2;

void func_808004FC_chmasterjiggy(Actor* actor);
void func_808001A8_chmasterjiggy(Actor* arg0);
void func_8080000C_chmasterjiggy(Actor* arg0);
s32 func_808007F0_chmasterjiggy(Actor *actor, s32 message, s32 event);
void func_80800A40_chmasterjiggy(Actor* arg0);
void func_80800C08_chmasterjiggy(Actor* arg0, GraphicsBuffers* gfx);
void func_80800DDC_chmasterjiggy(Actor* arg0);
void func_8080095C_chmasterjiggy(Actor* actor);
s32 func_80801030_chmasterjiggy(Actor* arg0, s32 msg, s32 arg2);

f32 B_808017F0_chmasterjiggy[3];
ActorAnimation D_808015C0_chmasterjiggy[12] = {
    {0.0f, 0, 0},
    {19.2f, ASSET_4C1_ANIM_JIGGYWIGGY_IDLE, 0},
    {19.2f, ASSET_4C1_ANIM_JIGGYWIGGY_IDLE, 0},
    {19.2f, ASSET_4C1_ANIM_JIGGYWIGGY_IDLE, 0},
    {19.2f, ASSET_4C1_ANIM_JIGGYWIGGY_IDLE, 0},
    {19.2f, ASSET_4C1_ANIM_JIGGYWIGGY_IDLE, 0},
    {2.625f, ASSET_4CA_ANIM_JIGGYWIGGY_CHALLENGE_WON, 74},
    {1.0f, ASSET_4CB_ANIM_JIGGYWIGGY_CHALLENGE_WON_LOOP, 9},
    {19.2f, ASSET_4C1_ANIM_JIGGYWIGGY_IDLE, 0},
    {19.2f, ASSET_4C1_ANIM_JIGGYWIGGY_IDLE, 10},
    {2.625f, ASSET_4CA_ANIM_JIGGYWIGGY_CHALLENGE_WON, 10},
    {1.0f, ASSET_4CB_ANIM_JIGGYWIGGY_CHALLENGE_WON_LOOP, 9},
};
s16 D_80801620_chmasterjiggy[11][2] = {{ASSET_14F6_DIALOG_JIGGYWIGGY_MEET, 76}, {ASSET_14F7_DIALOG_JIGGYWIGGY_CHALLENGE_REMINDER, 11}, {ASSET_1538_DIALOG_JIGGYWIGGY_TEMPLE_NOT_ENOUGH_JIGGIES, 11}, {ASSET_14F8_DIALOG_JIGGYWIGGY_MONOLITH, 0}, {ASSET_14FC_DIALOG_JIGGYWIGGY_ENOUGH_JIGGIES_FOR_NEXT_CHALLENGE, 0}, {ASSET_1511_DIALOG_JIGGYWIGGY_NOT_ENOUGH_JIGGIES, 0}, {ASSET_1510_DIALOG_JIGGYWIGGY_BEHOLD_POWER, 76},
    {ASSET_155B_DIALOG_JIGGYWIGGY_SUPER_SPECIAL_CHALLENGE_UNLOCKED, 11}, {ASSET_155C_DIALOG_JIGGYWIGGY_SUPER_SPECIAL_CHALLENGE_HINT, 11}, {ASSET_155D_DIALOG_JIGGYWIGGY_SUPER_SPECIAL_CHALLENGE_COMPLETE, 11}, {ASSET_155E_DIALOG_JIGGYWIGGY_SUPER_SPECIAL_CHALLENGE_LOSE, 11}};
ActorData D_8080164C_chmasterjiggy = {MARKER_158_GENERIC, PROP_1E1_JIGGYWIGGY, ASSET_935_MODEL_JIGGYWIGGY, 1, D_808015C0_chmasterjiggy, func_808004FC_chmasterjiggy, func_80102EC0, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 264}}, func_808001A8_chmasterjiggy, NULL, 0, 0, func_8080000C_chmasterjiggy,
    actor_new, {{-32768, 9218}}, func_808007F0_chmasterjiggy, NULL};
f32 D_80801694_chmasterjiggy[7] = {0.0f, 0.0f, 5.0f, 0.5f, 0.5f, 1.5f, 0.0f};
Vec2f D_808016B0_chmasterjiggy[7] = {
    {0.0f, 0.0f},
    {0.1666f, 0.25f},
    {0.3333f, 0.0f},
    {0.5f, 0.5f},
    {0.6667f, 0.0f},
    {0.8333f, 0.75f},
    {1.0f, 0.0f},
};
Vec2f D_808016E8_chmasterjiggy[2] = {{0.0f, 1.0f}, {1.0f, 0.0f}};
ActorData D_808016F8_chmasterjiggy = {MARKER_158_GENERIC, PROP_4B1_MASTER_JIGGY_BEAM, ASSET_81B_MODEL_BEAM, 1, NULL, func_80800A40_chmasterjiggy, func_80102EC0, func_80800C08_chmasterjiggy,
    0, 0, 0.0f, 0, 0, {{2, 1024}}, func_80800DDC_chmasterjiggy, NULL, 0, 0, func_8080095C_chmasterjiggy,
    actor_new, {{-32768, 1026}}, func_80801030_chmasterjiggy, NULL};
s16 D_80801740_chmasterjiggy[8] = {19, SFX_673_UNKNOWN, 32, 2, 10, 217, 0, 0};
s16 D_80801750_chmasterjiggy[8] = {19, SFX_4A9_UNKNOWN, 22, 24000, 10, 256, 0, 0};
Vec2f D_80801760_chmasterjiggy[2] = {{0.0f, 0.0f}, {1.0f, 1.0f}};
Vec2f D_80801770_chmasterjiggy[4] = {{0.0f, 0.0f}, {0.2f, 0.0f}, {0.8f, 1.0f}, {1.0f, 1.0f}};
s32 D_80801790_chmasterjiggy[3] = {255, 255, 255};
s16 D_8080179C_chmasterjiggy[34] = {
    29, ASSET_9E5_SPRITE_LIGHT_BLUE_SPARKLE, 27, -200, -300, 45, 700, 1200, 11, 130, 190, 50, 0, 22, 514, 36, 51, 89, 21, 0, 76,
    30, 100, 100, 42, 0, 25, 128, 192, 4, 76, 7, 2, 0
};
f32 D_808017E0_chmasterjiggy[4] = {0.0f, -3.3e+02f, 0.0f, 0.0f};

ActorData* chmasterjiggy_entrypoint_0(void)
{
    return &D_8080164C_chmasterjiggy;
}
void func_8080000C_chmasterjiggy(Actor* arg0)
{
    Prop* prop;

    prop = _gccubesearch_entrypoint_0(PROP_003_EXIT_3, arg0);
    if (prop != NULL)
    {
        _gspropctrl_entrypoint_11(prop, ((MasterJiggyData2*)arg0->actorData)->unk0);
    }
    else
    {
        ml_vec3f_assign_value(((MasterJiggyData2*)arg0->actorData)->unk0, 1650.0f, 200.0f, 0.0f);
    }
    prop = _gccubesearch_entrypoint_0(PROP_004_EXIT_4, arg0);
    if (prop != NULL)
    {
        _gspropctrl_entrypoint_11(prop, ((MasterJiggyData2*)arg0->actorData)->unk10);
    }
    else
    {
        ml_vec3f_assign_value(((MasterJiggyData2*)arg0->actorData)->unk10, 0.0f, 150.0f, 0.0f);
    }
    if (_glcutDll_entrypoint_20() || demo_isActive())
    {
        func_80800220_chmasterjiggy(arg0, 9);
    }
    else if (_sujiggy_entrypoint_13())
    {
        switch (_sujiggy_entrypoint_14())
        {
            case 0:
                func_808001D0_chmasterjiggy(arg0, 3);
                break;
            case 1:
                func_80800220_chmasterjiggy(arg0, 5);
                break;
            case 2:
                func_808001D0_chmasterjiggy(arg0, 9);
                break;
            case 3:
                func_80800220_chmasterjiggy(arg0, 1);
                break;
        }
    }
    else if (!flag_getValue(FLAG_35B_JIGGYWIGGY_CUTSCENE))
    {
        func_80800220_chmasterjiggy(arg0, 2);
    }
    else if (!_sujiggy_entrypoint_17())
    {
        func_80800220_chmasterjiggy(arg0, 8);
    }
    func_800FE734(0);
}

void func_808001A8_chmasterjiggy(Actor* arg0) 
{
}
// func_808001B0_chmasterjiggy
void __chMasterJiggy_startChallenge(Actor *arg0)
{
    _sujiggy_entrypoint_8();
}

s32 func_808001D0_chmasterjiggy(Actor* arg0, s32 arg1)
{
   return _subaddiedialog_entrypoint_11(arg0->unk0, D_80801620_chmasterjiggy[arg1][0], D_80801620_chmasterjiggy[arg1][1], arg0->position, ZOOMBOX_SPRITE_97_JIGGYWIGGY);
}

void func_80800220_chmasterjiggy(Actor* arg0, s32 arg1)
{
    f32 sp24[3];

    func_80102424(arg0, arg1);
    switch (arg1)
    {
    case 2:
        func_8008F8B0();
        func_8008F8D8(1);
        func_8008F904(actor_sendGotoDone, arg0->unk0);
        func_8008F938(1);
        func_8008F990(((MasterJiggyData2*)arg0->actorData)->unk10, 500.0f);
        _capod_entrypoint_13(arg0->unk0, NULL, 0x11U, 0x60U);
        return;
    case 3:
        func_800C0658();
        func_8008F8B0();
        func_8008F904(actor_sendGotoDone, arg0->unk0);
        func_8008F9F8(((MasterJiggyData2*)arg0->actorData)->unk0, 300.0f);
        func_8008F938(0);
        func_80090658(1);
        return;
    case 4:
        func_800DBEFC(func_800BEC10(), 4, sp24);
        func_80090734(4, sp24);
        arg0->unk58 = 1.0f;
        return;
    case 5:
        func_80108A30(0x4B1, B_808017F0_chmasterjiggy, 0.0f, 0x32);
        ((MasterJiggyData2*)arg0->actorData)->timer = 1.0f;
        return;
    case 9:
        func_80101EE4(arg0, 0.8f);
    default:
        return;
    }
}

int func_80800374_chmasterjiggy(Actor* arg0)
{
    f32 sp1C[3];

    activePlayer_getCoords(sp1C);
    return sp1C[0] >= 1576.0f && activePlayer_getTransformation() == TRANSFORM_1_BK;
}

int func_808003D4_chmasterjiggy(Actor *arg0)
{
    return func_80090080() && controller_getHeldFrames(0U, 1U) == 1;
}

void func_80800414_chmasterjiggy(Actor* arg0)
{
    if (func_80800374_chmasterjiggy(arg0) != 0)
    {
        if ((flag_getValue(FLAG_533_DIALOG_IOH_JIGGYWIGGY_MONOLITH) == 0) && (func_808001D0_chmasterjiggy(arg0, 3) != 0))
        {
            flag_setValueTrue(FLAG_533_DIALOG_IOH_JIGGYWIGGY_MONOLITH);
        }
        if (func_808003D4_chmasterjiggy(arg0) != 0)
        {
            func_80800220_chmasterjiggy(arg0, 3);
        }
    }
}

void func_8080047C_chmasterjiggy(Actor *arg0)
{
    if ((gcdialog_hasCurrentTextId() == 0) && (flag_getValue(FLAG5_D4E_JIGGYWIGGY_CHALLENGE_ON) == 0) && (_glcutDll_entrypoint_20() == 0))
    {
        func_800D2498(0x10EU, collectable_getCollectedTotal(TYPE_1_JIGGY), 0U);
        func_800D2498(0x106U, _world_getJiggyRequirement(_sujiggy_entrypoint_0()), 0U);
    }
}

void func_808004FC_chmasterjiggy(Actor* actor)
{

    func_8008FB10(actor->position, 200.0f, 0.0f, 100.0f);
    switch (actor->unk70_10)
    {
    case 1:
        if (_subaddiedialog_entrypoint_6(actor->position, (s32)actor->rotation[1], 0x190U, 0x3CU, 6) != 0)
        {
            if (_sujiggy_entrypoint_21() != 0)
            {
                func_808001D0_chmasterjiggy(actor, 8);
            }
            else
            {
                func_808001D0_chmasterjiggy(actor, 1);
            }
        }
        else
        {
            func_80800414_chmasterjiggy(actor);
        }
        func_8080047C_chmasterjiggy(actor);
        return;
    case 2:
    case 3:
        func_8080047C_chmasterjiggy(actor);
        return;
    case 4:
        if ((gcdialog_hasCurrentTextId() == 0) && (timer_reachedZero(&actor->unk58) != 0))
        {
            __chMasterJiggy_startChallenge(actor);
        }
        func_8080047C_chmasterjiggy(actor);
        return;
    case 5:
        if (timer_reachedZero_dupe(&((MasterJiggyData2*)actor->actorData)->timer) != 0)
        {
            func_80800220_chmasterjiggy(actor, 6);
            return;
        }
    default:
        return;
    case 6:
        if (func_80101DDC(actor) != 0)
        {
            func_80800220_chmasterjiggy(actor, 7);
            return;
        }
        break;
    case 8:
        if ((func_80800374_chmasterjiggy(actor) != 0) && (func_808003D4_chmasterjiggy(actor) != 0))
        {
            func_808001D0_chmasterjiggy(actor, 5);
        }
        else if (_subaddiedialog_entrypoint_6(actor->position, actor->rotation[1], 0x190U, 0x3CU, 6) != 0)
        {
            func_808001D0_chmasterjiggy(actor, 2);
        }
        func_8080047C_chmasterjiggy(actor);
        return;
    case 9:
    case 10:
        if (func_80101DDC(actor) != 0)
        {
            func_80800220_chmasterjiggy(actor, actor->unk70_10 + 1);
        }
        break;
    }
}

void func_80800704_chmasterjiggy(Actor* arg0, s32 arg1, s32 arg2)
{
    _capod_entrypoint_14();
    _capod_entrypoint_13(arg0->unk0, 0, arg2, 0x2030);
}

void func_80800744_chmasterjiggy(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
        case 0x14F6:
            _capod_entrypoint_14();
            flag_setValueTrue(FLAG_35B_JIGGYWIGGY_CUTSCENE);
            func_80800220_chmasterjiggy(arg0, 1);
            return;
        case 0x14FC:
        case 0x155B:
        case 0x155C:
        case 0x155D:
        case 0x155E:
            func_80800220_chmasterjiggy(arg0, 1);
            return;
        case 0x1511:
            func_80800220_chmasterjiggy(arg0, 8);
            return;
    }
}

s32 func_808007F0_chmasterjiggy(Actor *actor, s32 message, s32 event)
{
    s32 tx;
    s32 ty;

    switch (message) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            ty = ((s16 *) &event)[1];
            tx = ((s16 *) &event)[0];
            func_80800744_chmasterjiggy(actor, tx, ty);
            break;

        case EVENT_2F_ACTOR_DIALOG_EVENT:
            func_80800704_chmasterjiggy(actor, ((s16 *) &event)[0], ((s16 *) &event)[1]);
            break;

        case EVENT_0B_CAMERA_PATH_ENDED:
            return 3;
        case EVENT_32_PLAYER_GOTO_DONE:
            if (actor->unk70_10 == 3)
                func_80800220_chmasterjiggy(actor, 4);
            else
                func_808001D0_chmasterjiggy(actor, 0);
            break;

        case EVENT_31_RETURNED:
            func_80800220_chmasterjiggy(actor, 8);
            if (_sujiggy_entrypoint_21()) {
                func_808001D0_chmasterjiggy(actor, 7);
                return 1;
            }
            func_808001D0_chmasterjiggy(actor, _sujiggy_entrypoint_17() ? 4 : 5);
            break;

        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            // Matching: the empty branches are needed for the match.
            if (((s16 *) &event)[0] == ASSET_14F7_DIALOG_JIGGYWIGGY_CHALLENGE_REMINDER) {
            } else if (((s16 *) &event)[0] == ASSET_14F8_DIALOG_JIGGYWIGGY_MONOLITH) {
            } else if (((s16 *) &event)[0] == ASSET_14F9_DIALOG_JIGGYWIGGY_CHALLENGE_INSTRUCTIONS) {
            } else if (((s16 *) &event)[0] == ASSET_14FA_DIALOG_JIGGYWIGGY_CHALLENGE_COMPLETE) {
            } else if (((s16 *) &event)[0] == ASSET_14FB_DIALOG_JIGGYWIGGY_CHALLENGE_TIME_UP) {
            }
            return _sujiggy_entrypoint_0() + 1;
        case EVENT_95_ACTOR_SPAWNED:
            break;
        default:
            return 0;
    }

    return 1;
}


ActorData* chmasterjiggy_entrypoint_1(void)
{
    return &D_808016F8_chmasterjiggy;
}

void func_8080095C_chmasterjiggy(Actor* actor)
{
    actor->scale = 1.0f;
}

void func_8080096C_chmasterjiggy(Actor* arg0)
{
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, arg0->unk64_20 && MASTERJIGGY_DATA(arg0)->glow > 0.0f, D_80801740_chmasterjiggy);
    _subaddieaudioloop_entrypoint_1(arg0, ml_mapNormal_f(MASTERJIGGY_DATA(arg0)->glow, 5000.0f, 13000.0f));
    MASTERJIGGY_DATA(arg0)->sfx = _subaddieaudioloop_entrypoint_7(MASTERJIGGY_DATA(arg0)->sfx, arg0->position, MASTERJIGGY_DATA(arg0)->glow > 0.0f, D_80801750_chmasterjiggy, 0);
}

void func_80800A40_chmasterjiggy(Actor* arg0)
{
    f32 delta;
    s32 done;

    delta = time_getDelta();
    done = FALSE;
    if (MASTERJIGGY_DATA(arg0)->progress < 1.0f)
    {
        MASTERJIGGY_DATA(arg0)->progress += delta * MASTERJIGGY_DATA(arg0)->rate;
        if (1.0f <= MASTERJIGGY_DATA(arg0)->progress)
        {
            MASTERJIGGY_DATA(arg0)->progress = 1.0f;
            done = TRUE;
        }
    }
    func_808010E4_chmasterjiggy(arg0);
    func_80801448_chmasterjiggy(arg0);
    func_80801488_chmasterjiggy(arg0);
    func_8080096C_chmasterjiggy(arg0);
    switch (arg0->unk70_10)
    {
        case 2:
            if (timer_reachedZero_dupe(&MASTERJIGGY_DATA(arg0)->timer))
            {
                __chMasterJiggyBeam_setState(arg0, 3);
            }
            break;
        case 3:
            MASTERJIGGY_DATA(arg0)->glow = func_800F3780(MASTERJIGGY_DATA(arg0)->progress, D_808016B0_chmasterjiggy, 7);
            if (done)
            {
                __chMasterJiggyBeam_setState(arg0, 4);
            }
            break;
        case 4:
            MASTERJIGGY_DATA(arg0)->glow = func_800F3780(MASTERJIGGY_DATA(arg0)->progress, D_80801760_chmasterjiggy, 2);
            func_80018820(0, 0.75f, 0.5f);
            if (done)
            {
                func_808001D0_chmasterjiggy(arg0, 6);
            }
            break;
        case 5:
            MASTERJIGGY_DATA(arg0)->fade = func_800F3780(MASTERJIGGY_DATA(arg0)->progress, D_80801770_chmasterjiggy, 4);
            if (done)
            {
                _capod_entrypoint_14();
                _sujiggy_entrypoint_15(_sujiggy_entrypoint_0() - 1, 1);
            }
            break;
        case 6:
            MASTERJIGGY_DATA(arg0)->glow = MASTERJIGGY_DATA(arg0)->fade = func_800F3780(MASTERJIGGY_DATA(arg0)->progress, D_808016E8_chmasterjiggy, 2);
            break;
    }
}

void func_80800C08_chmasterjiggy(Actor* arg0, GraphicsBuffers* gfx)
{
    f32 rot[3];
    f32 yaw;
    f32 pos[3];
    f32 dist;

    viewport_getRotation_vec3f(rot);
    arg0->rotation[1] = rot[1];
    arg0->alpha = MASTERJIGGY_DATA(arg0)->glow * 255.0f;
    if (arg0->unk64_20)
    {
        actor_draw(arg0, gfx);
    }
    if (0.0f < MASTERJIGGY_DATA(arg0)->fade)
    {
        _sufade_entrypoint_0(MASTERJIGGY_DATA(arg0)->fade * 255.0f, D_80801790_chmasterjiggy);
    }
    if (0.0f < MASTERJIGGY_DATA(arg0)->glow && arg0->unk64_20)
    {
        viewport_getPosition_vec3f(pos);
        if (func_800F1E6C(arg0->position, pos, &yaw))
        {
            dist = mlAbsF(mlDiffDegF(yaw, rot[1])) / 25.0f;
            if (dist < 1.0f)
            {
                _sufade_entrypoint_0(MASTERJIGGY_DATA(arg0)->glow * ((1.0f - dist) * 100.0f), D_80801790_chmasterjiggy);
            }
        }
    }
}

void func_80800DDC_chmasterjiggy(Actor* arg0)
{
    Emitter *particle;

    particle = MASTERJIGGY_DATA(arg0)->particle;
    if (particle)
    {
        func_800B5450(particle);
        MASTERJIGGY_DATA(arg0)->particle = 0;
    }
    if (MASTERJIGGY_DATA(arg0)->unk18)
    {
        func_800E1720(MASTERJIGGY_DATA(arg0)->unk18 - 1);
        MASTERJIGGY_DATA(arg0)->unk18 = 0;
    }
    if (MASTERJIGGY_DATA(arg0)->sfx)
    {
        MASTERJIGGY_DATA(arg0)->sfx = _subaddieaudioloop_entrypoint_3(MASTERJIGGY_DATA(arg0)->sfx);
    }
    arg0->unk54 = 0.0f;
}

// func_80800E58_chmasterjiggy
void __chMasterJiggyBeam_setState(Actor* arg0, s32 state)
{
    f32 duration;

    func_80101FDC(arg0, state);
    MASTERJIGGY_DATA(arg0)->progress = 0.0f;
    if (state > 0)
    {
        duration = D_80801694_chmasterjiggy[state - 1];
        if (0.0f < duration)
        {
            MASTERJIGGY_DATA(arg0)->rate = 1.0f / duration;
        }
        else
        {
            MASTERJIGGY_DATA(arg0)->rate = 0.0f;
        }
    }
    switch (state)
    {
        case 2:
            _capod_entrypoint_13(arg0->unk0, NULL, 9, 0x6030);
            arg0->unk64_20 = FALSE;
            MASTERJIGGY_DATA(arg0)->timer = 7.5f;
            break;
        case 3:
            arg0->unk64_20 = FALSE;
            func_800189A8(0, D_808016B0_chmasterjiggy, 7, duration, 2.0f);
            arg0->unk54 = 0.0f;
            break;
        case 4:
            arg0->unk64_20 = TRUE;
            func_800FC660(0x1C);
            break;
        case 5:
            arg0->unk64_20 = TRUE;
            break;
        case 6:
            _capod_entrypoint_13(arg0->unk0, NULL, 0x17, 0x2030);
            arg0->unk64_20 = TRUE;
            func_800189A8(0, D_808016E8_chmasterjiggy, 2, duration, 2.0f);
            func_800FCAE0(0x1C, 0, 0x1BC);
            break;
        case 7:
            arg0->unk64_20 = FALSE;
            event_sendToActorsOfType(PROP_1E1_JIGGYWIGGY, EVENT_31_RETURNED, 0);
            actor_mark_delete(arg0);
            _subaddieaudioloop_entrypoint_2(arg0);
            func_800FC74C(0x1C);
            break;
    }
}

s32 func_80801030_chmasterjiggy(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg)
    {
        case EVENT_95_ACTOR_SPAWNED:
            if (arg0->unk70_10 == 1)
            {
                __chMasterJiggyBeam_setState(arg0, 2);
            }
            else
            {
                __chMasterJiggyBeam_setState(arg0, 6);
            }
            break;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            __chMasterJiggyBeam_setState(arg0, 5);
            break;
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg2 == 0x17)
            {
                _capod_entrypoint_14();
                __chMasterJiggyBeam_setState(arg0, 7);
                return 4;
            }
            return 3;
        default:
            return FALSE;
    }
    return TRUE;
}

void func_808010E4_chmasterjiggy(Actor* arg0)
{
    f32 pos[3];

    if (0.0f < MASTERJIGGY_DATA(arg0)->glow && arg0->unk64_20)
    {
        if (MASTERJIGGY_DATA(arg0)->particle == 0)
        {
            ml_vec3f_sum(pos, arg0->position, D_808017E0_chmasterjiggy);
            MASTERJIGGY_DATA(arg0)->particle = func_800B53A4(0x32);
            func_800B5534(MASTERJIGGY_DATA(arg0)->particle);
            MASTERJIGGY_DATA(arg0)->particle = func_800BABB8(MASTERJIGGY_DATA(arg0)->particle, arg0->position, pos, 1.0f, D_8080179C_chmasterjiggy);
        }
        func_800BA22C(MASTERJIGGY_DATA(arg0)->particle, 4);
    }
}

void chmasterjiggy_entrypoint_2(s32 arg0, Vtx* src, Vtx* dst, s32 count, ActorMarker* arg4)
{
    Actor* actor;
    Vtx* end;

    actor = actorList_getFromMarker(arg4);
    for (end = src + count; src < end; src++, dst++)
    {
        dst->v.cn[0] = src->v.cn[0] + (255 - src->v.cn[0]) * MASTERJIGGY_DATA(actor)->glow;
        dst->v.cn[1] = src->v.cn[0] + (255 - src->v.cn[1]) * MASTERJIGGY_DATA(actor)->glow;
        dst->v.cn[2] = src->v.cn[0] + (255 - src->v.cn[2]) * MASTERJIGGY_DATA(actor)->glow;
    }
}

void func_80801448_chmasterjiggy(Actor* arg0)
{
    _glid_entrypoint_0(func_800BEA88(0), 1, (GlIdRunFunc) &_chmasterjiggy_entrypoint_2, arg0->unk0);
}

void func_80801488_chmasterjiggy(Actor* arg0)
{
    if (0.0f < MASTERJIGGY_DATA(arg0)->glow)
    {
        if (MASTERJIGGY_DATA(arg0)->unk18 == 0)
        {
            MASTERJIGGY_DATA(arg0)->unk18 = func_800E15CC(0, 0.0f, 1.0f) + 1;
        }
        func_800E13F0(MASTERJIGGY_DATA(arg0)->unk18 - 1, MASTERJIGGY_DATA(arg0)->glow * 10.0f);
    }
    else if (MASTERJIGGY_DATA(arg0)->unk18)
    {
        func_800E1720(MASTERJIGGY_DATA(arg0)->unk18 - 1);
        MASTERJIGGY_DATA(arg0)->unk18 = 0;
    }
}
