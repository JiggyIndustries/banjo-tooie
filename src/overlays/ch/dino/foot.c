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
void func_80800310_chdinofoot(Actor* arg0, void* arg1);
void func_8080000C_chdinofoot(Actor* arg0);
s32 func_808002A8_chdinofoot(Actor* arg0, s32 msg, s32 arg2);

u32 D_808007E0_chdinofoot[14] = {0x0,        0x0,        0x3F976C8B, 0x16A0044,  0x3F976C8B,
                                 0x16A0044,  0x3F976C8B, 0x16A0044,  0x3F976C8B, 0x16A0002,
                                 0x3F976C8B, 0x16A0044,  0x3F976C8B, 0x16A0002};
ActorData D_80800818_chdinofoot = {757, 866, 0x6D3, 1, D_808007E0_chdinofoot, func_80800084_chdinofoot, func_80105834,
    func_80800310_chdinofoot, 0, 0, 0.0f, 0, 0, {{0, 1056}}, NULL, func_80108ED0,
    0, 0, func_8080000C_chdinofoot, func_80107C2C, {{-32640, 1168}}, func_808002A8_chdinofoot,
    0, 0};
s32 D_80800860_chdinofoot[8] = {0, 0, 0x3E4CCCCD, 0x3F800000, 0x3F666666, 0x3F800000, 0x3F800000, 0};
u32 D_80800880_chdinofoot[4] = {0x13054E, 0x18000D, 0xC000D9, 0x20000};
s32 D_80800890_chdinofoot[4] = {0x13056E, 0x18000D, 0x9900CC, 0x20000};
s32 D_808008A0_chdinofoot[20] = {0x1D09DD, 0x2B0200, 0x2800022, 0x3000400, 0x6000800, 0x150019, 0x990019, 7, 0x27FF9C,
    0xFF9C0064, 0x64002D, 0xC8012C, 0x1FC896, 0x6400000B, 0xC80190, 0x640032, 0,
    0, 0, 0};

ActorData* chdinofoot_entrypoint_0()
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
                _chintrotext_entrypoint_1(0x18B9, 7, 1, 0);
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
        case 0x3F:
            func_8080035C_chdinofoot(arg0, *(Unk80132ED0**)&arg2);
            break;
        case 0xB:
            arg0->unk64_20 = 0;
            func_800FDC28(0);
            return 3;
        default:
            return 0;
    }
    return 1;
}

void func_80800310_chdinofoot(Actor* arg0, void* arg1)
{
    s32 alpha;

    alpha = _subaddiefade_entrypoint_0(arg0);
    _subaddiefade_entrypoint_1(arg0, 0xFF);
    func_80101870(arg0, arg1);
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
    if (!flag_getValue(FLAG_0C5_UNK)) {
        character_getCoords(player, pos);
        if (pos[2] < 4500.0f) {
            flag_setValueTrue(FLAG_0C5_UNK);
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
        func_800EFE50(target, FOOT_DATA(arg0)->unk0, player, 0.5f);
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
