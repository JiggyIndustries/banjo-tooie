#include "ch/masterjiggy.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 progress;
    /* 0x0C */ u8 unkC;
    /* 0x10 */ f32 rate;
    /* 0x14 */ s32 particle;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ f32 timer;
} MasterJiggyData;

#define MASTERJIGGY_DATA(a) ((MasterJiggyData*)(a)->actorData)

s32 func_808001D0_chmasterjiggy(Actor* arg0, s32 arg1);
void func_80800220_chmasterjiggy(Actor* arg0, s32 arg1);
void func_80800E58_chmasterjiggy(Actor* arg0, s32 state);
void func_808010E4_chmasterjiggy(Actor* arg0);
void func_80801448_chmasterjiggy(Actor* arg0);
void func_80801488_chmasterjiggy(Actor* arg0);

extern s32 _chmasterjiggy_entrypoint_2;

typedef union {
    s32 word;
    s16 half[2];
} MasterJiggyMessage37;

void func_808004FC_chmasterjiggy(Actor* actor);
void func_808001A8_chmasterjiggy(s32 arg0);
void func_8080000C_chmasterjiggy(Actor* arg0);
s32 func_808007F0_chmasterjiggy(Actor *actor, s32 message, MasterJiggyMessage37 event);
void func_80800A40_chmasterjiggy(Actor* arg0);
void func_80800C08_chmasterjiggy(Actor* arg0, GraphicsBuffers* gfx);
void func_80800DDC_chmasterjiggy(Actor* arg0);
void func_8080095C_chmasterjiggy(Actor* actor);
s32 func_80801030_chmasterjiggy(Actor* arg0, s32 msg, s32 arg2);

s32 B_808017F0_chmasterjiggy;
// TU-NOTE: the overlay .data is defined in C; its tables point to functions of this file, and IDO
// schedules some of them differently unless the tables are in the same unit. Values are from the ROM.
// The extern declarations of the D_ tables were adjusted to the object (same addresses).
// TU-NOTE: the overlay .data is defined in C; its tables point to functions of this file, and IDO
// schedules some of them differently unless the tables are in the same unit. Values are from the ROM.
// The extern declarations of the D_ tables were adjusted to the object (same addresses).
u8 D_808015C0_chmasterjiggy[96] = {
    0x0,  0x0,  0x0,  0x0,  0x0, 0x0,  0x0, 0x0,  0x41, 0x99, 0x99, 0x9A, 0x4, 0xC1, 0x0, 0x0,
    0x41, 0x99, 0x99, 0x9A, 0x4, 0xC1, 0x0, 0x0,  0x41, 0x99, 0x99, 0x9A, 0x4, 0xC1, 0x0, 0x0,
    0x41, 0x99, 0x99, 0x9A, 0x4, 0xC1, 0x0, 0x0,  0x41, 0x99, 0x99, 0x9A, 0x4, 0xC1, 0x0, 0x0,
    0x40, 0x28, 0x0,  0x0,  0x4, 0xCA, 0x0, 0x4A, 0x3F, 0x80, 0x0,  0x0,  0x4, 0xCB, 0x0, 0x9,
    0x41, 0x99, 0x99, 0x9A, 0x4, 0xC1, 0x0, 0x0,  0x41, 0x99, 0x99, 0x9A, 0x4, 0xC1, 0x0, 0xA,
    0x40, 0x28, 0x0,  0x0,  0x4, 0xCA, 0x0, 0xA,  0x3F, 0x80, 0x0,  0x0,  0x4, 0xCB, 0x0, 0x9};
s16 D_80801620_chmasterjiggy[11][2] = {{5366, 76}, {5367, 11}, {5432, 11}, {5368, 0}, {5372, 0}, {5393, 0}, {5392, 76},
    {5467, 11}, {5468, 11}, {5469, 11}, {5470, 11}};
int D_8080164C_chmasterjiggy[17] = {0x15801E1,
                                    0x9350001,
                                    (u32) &D_808015C0_chmasterjiggy,
                                    (u32) func_808004FC_chmasterjiggy,
                                    (u32) func_80102EC0,
                                    (u32) func_80101870,
                                    0x0,
                                    0x0,
                                    0x0,
                                    0x108,
                                    (u32) func_808001A8_chmasterjiggy,
                                    0x0,
                                    0x0,
                                    (u32) func_8080000C_chmasterjiggy,
                                    (u32) func_80107C2C,
                                    -0x7FFFDBFE,
                                    (u32) func_808007F0_chmasterjiggy};
f32 D_80801690_chmasterjiggy[8] = {0.0f, 0.0f, 0.0f, 5.0f, 0.5f, 0.5f, 1.5f, 0.0f};
MotorEntry D_808016B0_chmasterjiggy[7] = {{0.0f, 0.0f}, {0.1666f, 0.25f}, {0.3333f, 0.0f}, {0.5f, 0.5f}, {0.6667f, 0.0f},
    {0.8333f, 0.75f}, {1.0f, 0.0f}};
MotorEntry D_808016E8_chmasterjiggy[2] = {{0.0f, 1.0f}, {1.0f, 0.0f}};
ActorData D_808016F8_chmasterjiggy = {344, 1201, 0x81B, 1, NULL, func_80800A40_chmasterjiggy, func_80102EC0, func_80800C08_chmasterjiggy,
    0, 0, 0.0f, 0, 0, {{2, 1024}}, func_80800DDC_chmasterjiggy, NULL, 0, 0, func_8080095C_chmasterjiggy,
    func_80107C2C, {{-32768, 1026}}, func_80801030_chmasterjiggy, 0, 0};
s16 D_80801740_chmasterjiggy[8] = {19, 1651, 32, 2, 10, 217, 0, 0};
s32 D_80801750_chmasterjiggy[4] = {0x1304A9, 0x165DC0, 0xA0100, 0};
s32 D_80801760_chmasterjiggy[4] = {0, 0, 0x3F800000, 0x3F800000};
s32 D_80801770_chmasterjiggy[8] = {0, 0, 0x3E4CCCCD, 0, 0x3F4CCCCD, 0x3F800000, 0x3F800000, 0x3F800000};
s32 D_80801790_chmasterjiggy[3] = {255, 255, 255};
s32 D_8080179C_chmasterjiggy[17] = {0x1D09E5, 0x1BFF38, 0xFED4002D, 0x2BC04B0, 0xB0082, 0xBE0032, 22, 0x2020024, 0x330059,
    0x150000, 0x4C001E, 0x640064, 0x2A0000, 0x190080, 0xC00004, 0x4C0007, 0x20000};
f32 D_808017E0_chmasterjiggy[4] = {0.0f, -3.3e+02f, 0.0f, 0.0f};

ActorData* chmasterjiggy_entrypoint_0()
{
    return &D_8080164C_chmasterjiggy;
}
void func_8080000C_chmasterjiggy(Actor* arg0)
{
    Prop* prop;

    prop = _gccubesearch_entrypoint_0(3, arg0);
    if (prop != NULL)
    {
        _gspropctrl_entrypoint_11(prop, (f32*)arg0->actorData);
    }
    else
    {
        ml_vec3f_assign_value((f32*)arg0->actorData, 1650.0f, 200.0f, 0.0f);
    }
    prop = _gccubesearch_entrypoint_0(4, arg0);
    if (prop != NULL)
    {
        _gspropctrl_entrypoint_11(prop, (f32*)&arg0->actorData[4]);
    }
    else
    {
        ml_vec3f_assign_value((f32*)&arg0->actorData[4], 0.0f, 150.0f, 0.0f);
    }
    if (_glcutDll_entrypoint_20() || func_800A9C98())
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
    else if (!flag_getValue(FLAG_35B_FTT_CS_JIGGYWIGGY))
    {
        func_80800220_chmasterjiggy(arg0, 2);
    }
    else if (!_sujiggy_entrypoint_17())
    {
        func_80800220_chmasterjiggy(arg0, 8);
    }
    func_800FE734(0);
}

void func_808001A8_chmasterjiggy(s32 arg0) 
{
}
void func_808001B0_chmasterjiggy(s32 arg0)
{
    _sujiggy_entrypoint_8();
}

s32 func_808001D0_chmasterjiggy(Actor* arg0, s32 arg1)
{
   return _subaddiedialog_entrypoint_11(arg0->unk0, D_80801620_chmasterjiggy[arg1][0], D_80801620_chmasterjiggy[arg1][1], arg0->position, 0x97U);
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
        func_8008F904(func_8010D5DC, (s32)arg0->unk0);
        func_8008F938(1);
        func_8008F990((s32)&arg0->actorData[4], 500.0f);
        _capod_entrypoint_13(arg0->unk0, NULL, 0x11U, 0x60U);
        return;
    case 3:
        func_800C0658();
        func_8008F8B0();
        func_8008F904(func_8010D5DC, (s32)arg0->unk0);
        func_8008F9F8((f32*)arg0->actorData, 300.0f);
        func_8008F938(0);
        func_80090658(1);
        return;
    case 4:
        func_800DBEFC(func_800BEC10(), 4, sp24);
        func_80090734(4, sp24);
        arg0->unk58 = 1.0f;
        return;
    case 5:
        func_80108A30(0x4B1, &B_808017F0_chmasterjiggy, 0.0f, 0x32);
        ((f32*)&arg0->actorData)[7] = 1.0f;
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

int func_808003D4_chmasterjiggy(s32 arg0)
{
    return func_80090080() && func_80016B30(0U, 1U) == 1;
}

void func_80800414_chmasterjiggy(Actor* arg0)
{
    if (func_80800374_chmasterjiggy(arg0) != 0)
    {
        if ((flag_getValue(FLAG_533_UNK) == 0) && (func_808001D0_chmasterjiggy(arg0, 3) != 0))
        {
            flag_setValueTrue(FLAG_533_UNK);
        }
        if (func_808003D4_chmasterjiggy(arg0) != 0)
        {
            func_80800220_chmasterjiggy(arg0, 3);
        }
    }
}

void func_8080047C_chmasterjiggy(s32 arg0)
{
    if ((func_800C0638() == 0) && (flag_getValue(FLAG5_D4E_UNK) == 0) && (_glcutDll_entrypoint_20() == 0))
    {
        func_800D2498(0x10EU, func_800D035C(1), 0U);
        func_800D2498(0x106U, _sujiggy_entrypoint_2(_sujiggy_entrypoint_0()), 0U);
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
            func_80800414_chmasterjiggy((s32)actor);
        }
        func_8080047C_chmasterjiggy((s32)actor);
        return;
    case 2:
    case 3:
        func_8080047C_chmasterjiggy((s32)actor);
        return;
    case 4:
        if ((func_800C0638() == 0) && (timer_reachedZero(&actor->unk58) != 0))
        {
            func_808001B0_chmasterjiggy((s32)actor);
        }
        func_8080047C_chmasterjiggy((s32)actor);
        return;
    case 5:
        if (timer_reachedZero_dupe((f32*)&actor->actorData[7]) != 0)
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
        if ((func_80800374_chmasterjiggy((s32)actor) != 0) && (func_808003D4_chmasterjiggy((s32)actor) != 0))
        {
            func_808001D0_chmasterjiggy(actor, 5);
        }
        else if (_subaddiedialog_entrypoint_6(actor->position, actor->rotation[1], 0x190U, 0x3CU, 6) != 0)
        {
            func_808001D0_chmasterjiggy(actor, 2);
        }
        func_8080047C_chmasterjiggy((s32)actor);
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
            flag_setValueTrue(FLAG_35B_FTT_CS_JIGGYWIGGY);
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

s32 func_808007F0_chmasterjiggy(Actor *actor, s32 message, MasterJiggyMessage37 event)
{
    s32 tx;
    s32 ty;

switch (message) {
    case 0x2E:
        ty = event.half[1];
        tx = event.half[0];
        func_80800744_chmasterjiggy(actor, tx, ty);
        break;

    case 0x2F:
        func_80800704_chmasterjiggy(actor, event.half[0], event.half[1]);
        break;

    case 0xB:
        return 3;
    case 0x32:
        if (actor->unk70_10 == 3)
            func_80800220_chmasterjiggy(actor, 4);
        else
            func_808001D0_chmasterjiggy(actor, 0);
        break;

    case 0x31:
        func_80800220_chmasterjiggy(actor, 8);
        if (_sujiggy_entrypoint_21()) {
            func_808001D0_chmasterjiggy(actor, 7);
            return 1;
        }
        func_808001D0_chmasterjiggy(actor, _sujiggy_entrypoint_17() ? 4 : 5);
        break;

    case 0x30:
        // Matching: the empty branches are needed for the match.
        if (event.half[0] == 0x14F7) {
        } else if (event.half[0] == 0x14F8) {
        } else if (event.half[0] == 0x14F9) {
        } else if (event.half[0] == 0x14FA) {
        } else if (event.half[0] == 0x14FB) {
        }
        return _sujiggy_entrypoint_0() + 1;
    case 0x95:
        break;
    default:
        return 0;
}

return 1;
}


ActorData* chmasterjiggy_entrypoint_1()
{
    return &D_808016F8_chmasterjiggy;
}

void func_8080095C_chmasterjiggy(Actor* actor)
{
    actor->scale = 1.0f;
}

void func_8080096C_chmasterjiggy(Actor* arg0)
{
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, arg0->unk64_20 && MASTERJIGGY_DATA(arg0)->unk0 > 0.0f, D_80801740_chmasterjiggy);
    _subaddieaudioloop_entrypoint_1(arg0, ml_mapNormal_f(MASTERJIGGY_DATA(arg0)->unk0, 5000.0f, 13000.0f));
    MASTERJIGGY_DATA(arg0)->unkC = _subaddieaudioloop_entrypoint_7(MASTERJIGGY_DATA(arg0)->unkC, arg0->position, MASTERJIGGY_DATA(arg0)->unk0 > 0.0f, D_80801750_chmasterjiggy, 0);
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
                func_80800E58_chmasterjiggy(arg0, 3);
            }
            break;
        case 3:
            MASTERJIGGY_DATA(arg0)->unk0 = func_800F3780(MASTERJIGGY_DATA(arg0)->progress, (s32*)D_808016B0_chmasterjiggy, 7);
            if (done)
            {
                func_80800E58_chmasterjiggy(arg0, 4);
            }
            break;
        case 4:
            MASTERJIGGY_DATA(arg0)->unk0 = func_800F3780(MASTERJIGGY_DATA(arg0)->progress, D_80801760_chmasterjiggy, 2);
            func_80018820(0, 0.75f, 0.5f);
            if (done)
            {
                func_808001D0_chmasterjiggy(arg0, 6);
            }
            break;
        case 5:
            MASTERJIGGY_DATA(arg0)->unk4 = func_800F3780(MASTERJIGGY_DATA(arg0)->progress, D_80801770_chmasterjiggy, 4);
            if (done)
            {
                _capod_entrypoint_14();
                _sujiggy_entrypoint_15(_sujiggy_entrypoint_0() - 1, 1);
            }
            break;
        case 6:
            MASTERJIGGY_DATA(arg0)->unk0 = MASTERJIGGY_DATA(arg0)->unk4 = func_800F3780(MASTERJIGGY_DATA(arg0)->progress, (s32*)D_808016E8_chmasterjiggy, 2);
            break;
    }
}

void func_80800C08_chmasterjiggy(Actor* arg0, GraphicsBuffers* gfx)
{
    Vec3f rot;
    f32 yaw;
    f32 pos[3];
    f32 dist;

    func_800E3A58(&rot);
    arg0->rotation[1] = rot.f[1];
    arg0->alpha = MASTERJIGGY_DATA(arg0)->unk0 * 255.0f;
    if (arg0->unk64_20)
    {
        func_80101870(arg0, gfx);
    }
    if (0.0f < MASTERJIGGY_DATA(arg0)->unk4)
    {
        _sufade_entrypoint_0(MASTERJIGGY_DATA(arg0)->unk4 * 255.0f, D_80801790_chmasterjiggy);
    }
    if (0.0f < MASTERJIGGY_DATA(arg0)->unk0 && arg0->unk64_20)
    {
        func_800E3980(pos);
        if (func_800F1E6C(arg0->position, pos, &yaw))
        {
            dist = mlAbsF(func_800F1DCC(yaw, rot.f[1])) / 25.0f;
            if (dist < 1.0f)
            {
                _sufade_entrypoint_0(MASTERJIGGY_DATA(arg0)->unk0 * ((1.0f - dist) * 100.0f), D_80801790_chmasterjiggy);
            }
        }
    }
}

void func_80800DDC_chmasterjiggy(Actor* arg0)
{
    s32 particle;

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
    if (MASTERJIGGY_DATA(arg0)->unkC)
    {
        MASTERJIGGY_DATA(arg0)->unkC = _subaddieaudioloop_entrypoint_3(MASTERJIGGY_DATA(arg0)->unkC);
    }
    arg0->unk54 = 0.0f;
}

void func_80800E58_chmasterjiggy(Actor* arg0, s32 state)
{
    f32 duration;

    func_80101FDC(arg0, state);
    MASTERJIGGY_DATA(arg0)->progress = 0.0f;
    if (state > 0)
    {
        duration = D_80801690_chmasterjiggy[state];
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
            event_sendToActorsOfType(0x1E1, 0x31, 0);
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
        case 0x95:
            if (arg0->unk70_10 == 1)
            {
                func_80800E58_chmasterjiggy(arg0, 2);
            }
            else
            {
                func_80800E58_chmasterjiggy(arg0, 6);
            }
            break;
        case 0x2E:
            func_80800E58_chmasterjiggy(arg0, 5);
            break;
        case 0xB:
            if (arg2 == 0x17)
            {
                _capod_entrypoint_14();
                func_80800E58_chmasterjiggy(arg0, 7);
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

    if (0.0f < MASTERJIGGY_DATA(arg0)->unk0 && arg0->unk64_20)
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

void chmasterjiggy_entrypoint_2(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4)
{
    Actor* actor;
    Vtx* end;

    actor = func_80106790(arg4);
    for (end = src + count; src < end; src++, dst++)
    {
        dst->v.cn[0] = src->v.cn[0] + (255 - src->v.cn[0]) * MASTERJIGGY_DATA(actor)->unk0;
        dst->v.cn[1] = src->v.cn[0] + (255 - src->v.cn[1]) * MASTERJIGGY_DATA(actor)->unk0;
        dst->v.cn[2] = src->v.cn[0] + (255 - src->v.cn[2]) * MASTERJIGGY_DATA(actor)->unk0;
    }
}

void func_80801448_chmasterjiggy(Actor* arg0)
{
    _glid_entrypoint_0(func_800BEA88(0), 1, &_chmasterjiggy_entrypoint_2, arg0->unk0);
}

void func_80801488_chmasterjiggy(Actor* arg0)
{
    if (0.0f < MASTERJIGGY_DATA(arg0)->unk0)
    {
        if (MASTERJIGGY_DATA(arg0)->unk18 == 0)
        {
            MASTERJIGGY_DATA(arg0)->unk18 = func_800E15CC(0, 0.0f, 1.0f) + 1;
        }
        func_800E13F0(MASTERJIGGY_DATA(arg0)->unk18 - 1, MASTERJIGGY_DATA(arg0)->unk0 * 10.0f);
    }
    else if (MASTERJIGGY_DATA(arg0)->unk18)
    {
        func_800E1720(MASTERJIGGY_DATA(arg0)->unk18 - 1);
        MASTERJIGGY_DATA(arg0)->unk18 = 0;
    }
}
