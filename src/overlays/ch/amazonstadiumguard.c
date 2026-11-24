#include "ch/amazonstadiumguard.h"

#define GUARD_DATA(a) ((AmazonStadiumGuardData*)(a)->actorData)

void func_80800488_chamazonstadiumguard(Actor* arg0, s32 arg1, s32 arg2);
void func_80800530_chamazonstadiumguard(Actor* arg0);
void func_808005CC_chamazonstadiumguard(Actor* arg0);
void func_80800620_chamazonstadiumguard(Actor* arg0);
void func_80800648_chamazonstadiumguard(Actor* arg0);

void func_80800028_chamazonstadiumguard(Actor *actor);
void func_808002F4_chamazonstadiumguard(Actor* arg0);
void func_8080000C_chamazonstadiumguard(Actor* arg0);
s32 func_80800328_chamazonstadiumguard(Actor* arg0, s32 msg, s32 arg2);

f32 D_808006B0_chamazonstadiumguard[2] = {-6221.0f, -5709.0f};
u32 D_808006B8_chamazonstadiumguard[18] = {
    0x0,        0x0,       0x40E00000, 0x1990000, 0x3F8CCCCD, 0x19A004A,
    0x40800000, 0x19B0049, 0x40800000, 0x19B0000, 0x40400000, 0x19C004A,
    0x40E00000, 0x1990249, 0x40E00000, 0x1990000, 0x40E00000, 0x1990000};
ActorData D_80800700_chamazonstadiumguard = {351, 278, 0x661, 1, D_808006B8_chamazonstadiumguard, func_80800028_chamazonstadiumguard,
    func_80105834, func_80101870, 0x1F40, 0, 0.0f, 0, 0, {{0, 352}}, func_808002F4_chamazonstadiumguard,
    NULL, 0, 0, func_8080000C_chamazonstadiumguard, func_80107C2C, {{-31232, 25858}},
    func_80800328_chamazonstadiumguard, 0, 0};
f32 D_80800748_chamazonstadiumguard[3] = {-2e+02f, -1e+02f, -5.5e+02f};
f32 D_80800754_chamazonstadiumguard[3] = {2e+02f, 4.5e+02f, -5e+01f};
f32 D_80800760_chamazonstadiumguard[4] = {2.3e+02f, 1.6e+02f, 1e+02f, 1e+02f};
s32 D_80800770_chamazonstadiumguard[7] = {0x59012C, 0xF0A0000, -1, 0, 0x300000, 0xE0000, 0x4000000};
s32 D_8080078C_chamazonstadiumguard[7] = {0x58012C, 0xF090F0B, 513, 0x120E0000, 0x300000, 0xE0000, 0x4000000};
s32 D_808007A8_chamazonstadiumguard[7] = {300, 3852, 128, 0, 0x300000, 0xE0000, 0x7000000};
u32 D_808007C4_chamazonstadiumguard[3] = {0x130564, 0xD00F3, 0x10C0000};
u32 D_808007D0_chamazonstadiumguard[4] = {0x3F2E147B, 0x3F4CCCCD, 0x3F6B851F, 0xBF800000};

ActorData* chamazonstadiumguard_entrypoint_0()
{
    return &D_80800700_chamazonstadiumguard;
}

void func_8080000C_chamazonstadiumguard(Actor* arg0)
{
    GUARD_DATA(arg0)->unk10[0] = arg0->position[0];
    GUARD_DATA(arg0)->unk10[1] = arg0->position[1];
    GUARD_DATA(arg0)->unk10[2] = arg0->position[2];
}

// Stadium guard main update: proximity checks, state machine, deflects the player.
void func_80800028_chamazonstadiumguard(Actor *actor)
{
    s32 solid;
    f32 skel_pos[3];
    f32 hit_pos[3];
    f32 deflect_scale;
    f32 *pos;

    solid = 0;
    if (actor_getAdditionalMem(actor, 1)) {
        _suexpression_entrypoint_10(actor_getAdditionalMem(actor, 1), actor->unk0, 0);
    }
    switch (actor->unk70_10) {
        case 1:
            solid = 1;
            func_80800530_chamazonstadiumguard(actor);
            func_80800648_chamazonstadiumguard(actor);
            break;
        case 2:
            solid = 1;
            if (func_80101DDC(actor)) {
                func_80102424(actor, 3);
            }
            break;
        case 3:
            solid = 1;
            if (!func_8010CAC0(actor->position, 500)) {
                func_80102078(actor, 0.5f);
                func_80102424(actor, 1);
            } else {
                func_808005CC_chamazonstadiumguard(actor);
            }
            break;
        case 4:
            solid = 1;
            break;
        case 5:
            if (func_80101DDC(actor)) {
                if (_subaddieskeleton_entrypoint_2(actor->unk0, 4, skel_pos)) {
                    actor->position[0] = skel_pos[0];
                    actor->position[2] = skel_pos[2];
                } else {
                    actor->position[0] = D_808006B0_chamazonstadiumguard[0];
                    actor->position[2] = D_808006B0_chamazonstadiumguard[1];
                }
                func_80103014(actor);
                func_801020DC(actor, 0);
                func_80102424(actor, 6);
            }
            break;
        case 6:
            func_80800620_chamazonstadiumguard(actor);
            func_80800648_chamazonstadiumguard(actor);
            pos = actor->position;
            if (!func_800DB9B0() && !func_8010CAC0(pos, 3000) && !actor->unk7C_12) {
                ml_vec3f_copy(pos, (f32 *) &actor->actorData[4]);
                func_80103014(actor);
                func_80102424(actor, 1);
            }
            break;
        case 7:
            func_80800648_chamazonstadiumguard(actor);
            break;
        case 8:
            func_80800648_chamazonstadiumguard(actor);
    }
    if (actor->unk7C_12) {
        if ((s32) actor->unk70_10 >= 5) {
            deflect_scale = 0.8f;
        } else {
            deflect_scale = 1.0f;
        }
        if (_chbadshad_entrypoint_2(actor, 3, 2.5f, hit_pos)) {
            if (_sudeflect_entrypoint_1(hit_pos, 350.0f, 0.0f, deflect_scale * 160.0f, 10) & 2) {
                _sudeflect_entrypoint_4(9, actor->position);
            }
        }
    }
    if (solid) {
        _sudeflect_entrypoint_3((f32 *) &actor->actorData[4], actor->rotation,
                                D_80800748_chamazonstadiumguard, D_80800754_chamazonstadiumguard,
                                2);
    }
}

void func_808002F4_chamazonstadiumguard(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}

s32 func_80800328_chamazonstadiumguard(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg)
    {
        case 0x2E:
            func_80800488_chamazonstadiumguard(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            return TRUE;

        case 0x52:
            _gcdialogcamera_entrypoint_3(D_80800760_chamazonstadiumguard, arg0->scale);
            return TRUE;

        case 0x95:
            if (_glcutDll_entrypoint_20())
            {
                func_80102424(arg0, 8);
                return TRUE;
            }
            if (func_800EA090() == 4)
            {
                arg0->position[0] = D_808006B0_chamazonstadiumguard[0];
                arg0->position[2] = D_808006B0_chamazonstadiumguard[1];
                func_80103014(arg0);
                func_801020DC(arg0, 0);
                func_80102424(arg0, 6);
                return TRUE;
            }
            break;

        case 0x29:
            _suexpression_entrypoint_7(arg0, 1, 0x30);
            _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 65.0f, 15.0f);
            return TRUE;

        case 0x2A:
            if (actor_getAdditionalMem(arg0, 1))
            {
                _suexpression_entrypoint_8(arg0, 1);
                return TRUE;
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800488_chamazonstadiumguard(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
        case 0xF0A:
            func_800C01A8(100, 0);
            _capod_entrypoint_13(arg0->unk0, NULL, 0x24, 0x2010);
            func_80102424(arg0, 5);
            break;

        case 0xF0C:
            func_80102424(arg0, 6);
            break;

        case 0xF09:
        case 0xF0B:
            func_80102424(arg0, 3);
            break;
    }
}

void func_80800530_chamazonstadiumguard(Actor* arg0)
{
    if (func_8010CAC0(arg0->position, 500) && func_8010D284() != 5 && func_8010D284() != 0xA)
    {
        if (func_8010D278() == 8)
        {
            func_80102424(arg0, flag_getValue(FLAG_059_UNK) ? 5 : 2);
        }
        else
        {
            func_80102424(arg0, 2);
        }
    }
}

void func_808005CC_chamazonstadiumguard(Actor* arg0)
{
    if (func_8010D278() == 8)
    {
        _subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, D_80800770_chamazonstadiumguard);
    }
    else
    {
        _subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, D_8080078C_chamazonstadiumguard);
    }
}

void func_80800620_chamazonstadiumguard(Actor* arg0)
{
    _subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, D_808007A8_chamazonstadiumguard);
}

void func_80800648_chamazonstadiumguard(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808007C4_chamazonstadiumguard, D_808007D0_chamazonstadiumguard);
}
