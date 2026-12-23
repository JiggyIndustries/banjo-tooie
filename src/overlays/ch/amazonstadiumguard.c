#include "ch/amazonstadiumguard.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10[3];
} AmazonstadiumguardData;

#define AMAZONSTADIUMGUARD_DATA(a) ((AmazonstadiumguardData *) (a)->actorData)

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
ActorAnimation D_808006B8_chamazonstadiumguard[9] = {
    {0.0f, 0, 0},
    {7.0f, ASSET_199_ANIM_OFFICER_UNOGOPAZ_IDLE, 0},
    {1.1f, ASSET_19A_ANIM_OFFICER_UNOGOPAZ_ALERT, 74},
    {4.0f, ASSET_19B_ANIM_OFFICER_UNOGOPAZ_ALERT_IDLE, 73},
    {4.0f, ASSET_19B_ANIM_OFFICER_UNOGOPAZ_ALERT_IDLE, 0},
    {3.0f, ASSET_19C_ANIM_OFFICER_UNOGOPAZ_MOVE, 74},
    {7.0f, ASSET_199_ANIM_OFFICER_UNOGOPAZ_IDLE, 585},
    {7.0f, ASSET_199_ANIM_OFFICER_UNOGOPAZ_IDLE, 0},
    {7.0f, ASSET_199_ANIM_OFFICER_UNOGOPAZ_IDLE, 0},
};
ActorData D_80800700_chamazonstadiumguard = {MARKER_15F_OFFICER_UNOGOPAZ, PROP_116_OFFICER_UNOGOPAZ, ASSET_661_MODEL_OFFICER_UNOGOPAZ, 1, D_808006B8_chamazonstadiumguard, func_80800028_chamazonstadiumguard,
    func_80105834, actor_draw, 0x1F40, 0, 0.0f, 0, 0, {{0, 352}}, func_808002F4_chamazonstadiumguard,
    NULL, 0, 0, func_8080000C_chamazonstadiumguard, actor_new, {{-31232, 25858}},
    func_80800328_chamazonstadiumguard, NULL};
f32 D_80800748_chamazonstadiumguard[3] = {-2e+02f, -1e+02f, -5.5e+02f};
f32 D_80800754_chamazonstadiumguard[3] = {2e+02f, 4.5e+02f, -5e+01f};
f32 D_80800760_chamazonstadiumguard[4] = {2.3e+02f, 1.6e+02f, 1e+02f, 1e+02f};
subaddiedialog_UnkStruct0 D_80800770_chamazonstadiumguard = {FLAG_059_DIALOG_MT_OFFICER_UNOGOPAZ_AS_STONY, 300, ASSET_F0A_DIALOG_OFFICER_UNOGOPAZ_MEET_AS_STONY, 0, 0xFFFFFFFF, 0, 0, ZOOMBOX_SPRITE_30_OFFICER_UNOGOPAZ, 0, 14, 0, 0, 4};
subaddiedialog_UnkStruct0 D_8080078C_chamazonstadiumguard = {FLAG_058_DIALOG_MT_OFFICER_UNOGOPAZ, 300, ASSET_F09_DIALOG_OFFICER_UNOGOPAZ_FIRST_MEET, ASSET_F0B_DIALOG_OFFICER_UNOGOPAZ_REMINDER, 513, ASSET_120E_DIALOG_NPC_REFUSE_ENTRY, 0, ZOOMBOX_SPRITE_30_OFFICER_UNOGOPAZ, 0, 14, 0, 0, 4};
subaddiedialog_UnkStruct0 D_808007A8_chamazonstadiumguard = {0, 300, 0, ASSET_F0C_DIALOG_OFFICER_UNOGOPAZ_REMINDER_AS_STONY, 128, 0, 0, ZOOMBOX_SPRITE_30_OFFICER_UNOGOPAZ, 0, 14, 0, 0, 7};
s16 D_808007C4_chamazonstadiumguard[6] = {19, SFX_564_UNKNOWN, 13, 243, 268, 0};
f32 D_808007D0_chamazonstadiumguard[4] = {0.68f, 0.8f, 0.92f, -1.0f};

ActorData* chamazonstadiumguard_entrypoint_0(void)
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
                ml_vec3f_copy(pos, AMAZONSTADIUMGUARD_DATA(actor)->unk10);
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
        _sudeflect_entrypoint_3(AMAZONSTADIUMGUARD_DATA(actor)->unk10, actor->rotation,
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
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800488_chamazonstadiumguard(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            return TRUE;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_80800760_chamazonstadiumguard, arg0->scale);
            return TRUE;

        case EVENT_95_ACTOR_SPAWNED:
            if (_glcutDll_entrypoint_20())
            {
                func_80102424(arg0, 8);
                return TRUE;
            }
            if (map_getCurrentExit() == 4)
            {
                arg0->position[0] = D_808006B0_chamazonstadiumguard[0];
                arg0->position[2] = D_808006B0_chamazonstadiumguard[1];
                func_80103014(arg0);
                func_801020DC(arg0, 0);
                func_80102424(arg0, 6);
                return TRUE;
            }
            break;

        case EVENT_29_MODEL_LOADED:
            _suexpression_entrypoint_7(arg0, 1, 0x30);
            _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 65.0f, 15.0f);
            return TRUE;

        case EVENT_2A_MODEL_UNLOADED:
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
        case ASSET_F0A_DIALOG_OFFICER_UNOGOPAZ_MEET_AS_STONY:
            func_800C01A8(100, 0);
            _capod_entrypoint_13(arg0->unk0, NULL, 0x24, 0x2010);
            func_80102424(arg0, 5);
            break;

        case ASSET_F0C_DIALOG_OFFICER_UNOGOPAZ_REMINDER_AS_STONY:
            func_80102424(arg0, 6);
            break;

        case ASSET_F09_DIALOG_OFFICER_UNOGOPAZ_FIRST_MEET:
        case ASSET_F0B_DIALOG_OFFICER_UNOGOPAZ_REMINDER:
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
            func_80102424(arg0, flag_getValue(FLAG_059_DIALOG_MT_OFFICER_UNOGOPAZ_AS_STONY) ? 5 : 2);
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
        _subaddiedialog_entrypoint_7(arg0, arg0->position, &D_80800770_chamazonstadiumguard);
    }
    else
    {
        _subaddiedialog_entrypoint_7(arg0, arg0->position, &D_8080078C_chamazonstadiumguard);
    }
}

void func_80800620_chamazonstadiumguard(Actor* arg0)
{
    _subaddiedialog_entrypoint_7(arg0, arg0->position, &D_808007A8_chamazonstadiumguard);
}

void func_80800648_chamazonstadiumguard(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808007C4_chamazonstadiumguard, D_808007D0_chamazonstadiumguard);
}
