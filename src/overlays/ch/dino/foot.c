#include "ch/dino/foot.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
} DinoFootData;

#define FOOT_DATA(a) ((DinoFootData*)(a)->actorData)

void func_8080035C_chdinofoot(Actor* arg0, Unk80132ED0* arg1);
s32 func_80800480_chdinofoot(Actor* arg0);
s32 func_8080055C_chdinofoot(Actor* arg0);
s32 func_808006BC_chdinofoot(Actor* arg0);

void func_80800084_chdinofoot(Actor* arg0);
void func_80800310_chdinofoot(Actor* arg0, GraphicsBuffers *arg1);
void func_8080000C_chdinofoot(Actor* arg0);
s32 func_808002A8_chdinofoot(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_808007E0_chdinofoot[7] = {
    {0.0f, 0, 0},
    {1.183f, ASSET_16A_ANIM_STOMPONADON_STOMP, 68},
    {1.183f, ASSET_16A_ANIM_STOMPONADON_STOMP, 68},
    {1.183f, ASSET_16A_ANIM_STOMPONADON_STOMP, 68},
    {1.183f, ASSET_16A_ANIM_STOMPONADON_STOMP, 2},
    {1.183f, ASSET_16A_ANIM_STOMPONADON_STOMP, 68},
    {1.183f, ASSET_16A_ANIM_STOMPONADON_STOMP, 2},
};
ActorData D_80800818_chdinofoot = {MARKER_2F5_STOMPONADON, PROP_362_STOMPONADON, ASSET_6D3_MODEL_STOMPONADON, 1, D_808007E0_chdinofoot, func_80800084_chdinofoot, func_80105834,
    func_80800310_chdinofoot, 0, 0, 0.0f, 0, 0, {{0, 1056}}, NULL, func_80108ED0,
    0, 0, func_8080000C_chdinofoot, actor_new, {{-32640, 1168}}, func_808002A8_chdinofoot,
    NULL};
Vec2f D_80800860_chdinofoot[4] = {{0.0f, 0.0f}, {0.2f, 1.0f}, {0.9f, 1.0f}, {1.0f, 0.0f}};
s16 D_80800880_chdinofoot[8] = {19, SFX_54E_UNKNOWN, 24, 13, 192, 217, 2, 0};
s16 D_80800890_chdinofoot[8] = {19, SFX_56E_BIG_STEP, 24, 13, 153, 204, 2, 0};
s16 D_808008A0_chdinofoot[40] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 512, 640, 34, 768, 1024, 1536, 2048, 21, 25, 153, 25, 0, 7, 39, -100, -100, 100,
    100, 45, 200, 300, 31, -14186, 25600, 11, 200, 400, 100, 50, 0, 0, 0, 0, 0, 0, 0, 0
};

ActorData* chdinofoot_entrypoint_0(void)
{
    return &D_80800818_chdinofoot;
}

void func_8080000C_chdinofoot(Actor* arg0)
{
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 5);
        arg0->unk58 = 1.4f;
    }
    _subaddiefade_entrypoint_12(arg0, 0x60, 0x80, 0x60);
    func_80102FDC(arg0, arg0->scale * 4.0f);
}

void func_80800084_chdinofoot(Actor* arg0)
{
    if (func_800F6438(character_getActiveIndex())) {
        func_8010D09C(character_getActiveIndex(), FOOT_DATA(arg0)->unk0, 0.79998779296875f);
        FOOT_DATA(arg0)->unk0[1] = arg0->position[1];
    }
    switch (arg0->unk70_10) {
        case 1:
            if (!func_80800480_chdinofoot(arg0) && !arg0->unk64_20 && timer_reachedZero_dupe(&arg0->unk58)) {
                func_80102424(arg0, 3);
            }
            break;
        case 2:
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                _chintrotext_entrypoint_1(ASSET_18B9_DIALOG_BOSS_NAMES, 7, 1, 0);
                func_80102424(arg0, 4);
                actor_enableCollision(arg0);
            }
            break;
        case 3:
            if (arg0->unk64_20 || func_8080055C_chdinofoot(arg0)) {
                func_80102424(arg0, 4);
                actor_enableCollision(arg0);
            }
            break;
        case 4:
            func_808006BC_chdinofoot(arg0);
            if (func_80101E14(arg0, 0.6f)) {
                actor_disableCollision(arg0);
            }
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 1);
                arg0->unk58 = 1.399993896484375f;
            }
            break;
        case 5:
            if (timer_reachedZero(&arg0->unk58)) {
                func_80102424(arg0, 6);
            }
            break;
        case 6:
            func_808006BC_chdinofoot(arg0);
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 5);
                arg0->unk58 = 1.4f;
            }
            break;
    }
    _subaddiefade_entrypoint_1(arg0, func_800F3780(func_80101F24(arg0), D_80800860_chdinofoot, 4) * 255.0f);
    _chbadshad_entrypoint_1(arg0, arg0->position, 8.5f);
}

s32 func_808002A8_chdinofoot(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_3F_ACTOR_HIT:
            func_8080035C_chdinofoot(arg0, *(Unk80132ED0**)&arg2);
            break;
        case EVENT_0B_CAMERA_PATH_ENDED:
            arg0->unk64_20 = 0;
            func_800FDC28(0);
            return 3;
        default:
            return 0;
    }
    return 1;
}

void func_80800310_chdinofoot(Actor* arg0, GraphicsBuffers *arg1)
{
    s32 alpha;

    alpha = _subaddiefade_entrypoint_0(arg0);
    _subaddiefade_entrypoint_1(arg0, 0xFF);
    actor_draw(arg0, arg1);
    _subaddiefade_entrypoint_1(arg0, alpha);
}

void func_8080035C_chdinofoot(Actor* arg0, Unk80132ED0* arg1)
{
    if (arg1->unk24_22 == 0) {
        if ((arg0->unk70_10 == 4) && (func_80101F24(arg0) < 0.4f)) {
            func_800F7B9C(character_getActiveIndex(), 0x5A);
            actor_disableCollision(arg0);
        } else {
            func_800F79DC(character_getActiveIndex(), 0xA, arg0->unk0);
            actor_disableCollision(arg0);
        }
    }
}

s32 func_80800408_chdinofoot(Actor* arg0)
{
    f32 pos[3];

    if (!func_8010D248()) {
        return FALSE;
    }
    func_8010D254(pos);
    if ((pos[2] > 3500.0f) || (pos[2] < -4000.0f)) {
        return FALSE;
    }
    return TRUE;
}

s32 func_80800480_chdinofoot(Actor* arg0)
{
    s32 player;
    f32 pos[3];

    player = character_getActiveIndex();
    if (!func_800F6438(player) || !func_800F6478(player)) {
        return TRUE;
    }
    if (!flag_getValue(FLAG_0C5_DIALOG_TDL_STOMPONADON)) {
        character_getCoords(player, pos);
        if (pos[2] < 4500.0f) {
            flag_setValueTrue(FLAG_0C5_DIALOG_TDL_STOMPONADON);
            arg0->unk64_20 = 1;
            func_80102424(arg0, 2);
            arg0->unk58 = 21.5f;
            _capod_entrypoint_13(arg0->unk0, NULL, 1, 0x10);
            func_800FDC28(1);
        }
        return TRUE;
    }
    return FALSE;
}

s32 func_8080055C_chdinofoot(Actor* arg0)
{
    if (func_80800408_chdinofoot(arg0)) {
        arg0->position[0] = FOOT_DATA(arg0)->unk0[0];
        arg0->position[2] = FOOT_DATA(arg0)->unk0[2];
        arg0->rotation[1] = ml_normalizeAngle_f(func_8010CD28(arg0) + 180.0f);
        return TRUE;
    }
    return FALSE;
}

void func_808005C4_chdinofoot(Actor* arg0)
{
    f32 diff[3];
    f32 player[3];
    f32 target[3];

    if (!arg0->unk64_20 && !_glcutDll_entrypoint_20()) {
        character_getCoords(character_getActiveIndex(), player);
        player[1] = -200.0f;
        ml_vec3f_interpolate(target, FOOT_DATA(arg0)->unk0, player, 0.5f);
        if (ml_vec3f_distance_sq(arg0->position, target) > 10000.0f) {
            ml_getdiff_vec3f(diff, target, arg0->position);
            ml_vec3f_set_length(diff, time_getDelta() * 500.0f);
            arg0->position[0] += diff[0];
            arg0->position[2] += diff[2];
        }
    }
}

s32 func_808006BC_chdinofoot(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800880_chdinofoot, 0.0f);
    if (func_80101F24(arg0) < 0.4f) {
        func_808005C4_chdinofoot(arg0);
    }
    if (func_80101E14(arg0, 0.4f)) {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800890_chdinofoot);
        func_800BBCB8(arg0->position, arg0->position, 1.0f, 6, D_808008A0_chdinofoot);
        func_800E15CC(0, 40.0f, 0.8f);
        func_80018820(0, 3.0f, 0.25f);
        return TRUE;
    }
    return FALSE;
}
