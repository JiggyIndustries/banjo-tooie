#include "ch/factory/crusher.h"

typedef struct {
    /* 0x18 */ f32 unk18[3];
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28[3];
    /* 0x34 */ f32 unk34;
} CrusherData;

typedef struct {
    /* 0x00 */ f32 min[3];
    /* 0x0C */ f32 max[3];
    /* 0x18 */ s32 unk18;
} CrusherMem;

#define CRUSHER_DATA(a) ((CrusherData*)(a)->actorData)

void func_808006CC_chfactorycrusher(Actor* arg0);
s32 func_80800738_chfactorycrusher(Actor* arg0, f32 pos[3]);
s32 func_80800800_chfactorycrusher(Actor* arg0);
Actor* func_80800898_chfactorycrusher(Actor* arg0);
void func_808008B8_chfactorycrusher(Actor* arg0, f32 arg1);
void func_808008F0_chfactorycrusher(Actor* arg0);

extern ActorAnimation D_8011A270[];

void func_80800150_chfactorycrusher(Actor* arg0);
void func_8080067C_chfactorycrusher(Actor* arg0, GraphicsBuffers* arg1);
void func_80800018_chfactorycrusher(Actor* arg0);
s32 func_80800580_chfactorycrusher(Actor* arg0, s32 msg, s32 arg2);
void func_80800984_chfactorycrusher(Actor* arg0);
s32 func_808009BC_chfactorycrusher(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800A50_chfactorycrusher = {MARKER_31F_GI_WALL_CRUSHER, PROP_3BA_GI_WALL_CRUSHER, ASSET_74A_MODEL_GI_WALL_CRUSHER, 1, NULL, func_80800150_chfactorycrusher, func_80105834, func_8080067C_chfactorycrusher,
    0, 0, 0.0f, 0, 0, {{8192, 1024}}, NULL, NULL, 0x1C, 0, func_80800018_chfactorycrusher,
    actor_new, {{-32760, 1026}}, func_80800580_chfactorycrusher, NULL};
ActorData D_80800A98_chfactorycrusher = {MARKER_343_SWITCH, PROP_3BB_WALL_CRUSHER_BANJO_KAZOOIE_SWITCH, ASSET_942_MODEL_BANJO_KAZOOIE_SWITCH, 1, D_8011A270, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, NULL, 0, 0, func_80800984_chfactorycrusher,
    actor_new, {{-32760, 11282}}, func_808009BC_chfactorycrusher, NULL};
s16 D_80800AE0_chfactorycrusher[16] = {
    19, SFX_4CE_SLAM, 13, 192, 217, 24, 1, 2000, 8000, 0, 0, 0, 0, 0, 0, 0
};

ActorData* chfactorycrusher_entrypoint_0(void)
{
    return &D_80800A50_chfactorycrusher;
}
ActorData* chfactorycrusher_entrypoint_1(void)
{
    return &D_80800A98_chfactorycrusher;
}
void func_80800018_chfactorycrusher(Actor* arg0)
{
    CrusherMem* mem;
    f32 a[3];
    f32 b[3];
    s32 i;

    ml_vec3f_copy(CRUSHER_DATA(arg0)->unk18, arg0->position);
    ml_vec3f_copy(CRUSHER_DATA(arg0)->unk28, arg0->position);
    ml_translateAngleDist(CRUSHER_DATA(arg0)->unk28, arg0->rotation[1], 500.0f);
    arg0->unk58 = 0.0f;
    func_8010A63C(arg0);
    mem = actor_getAdditionalMem(arg0, 0);
    if (func_80104004(arg0, a, b)) {
        ml_vec3f_yaw_rotate_copy(a, a, arg0->rotation[1]);
        ml_vec3f_yaw_rotate_copy(b, b, arg0->rotation[1]);
        for (i = 0; i < 3; i++) {
            mem->min[i] = ml_min_f(a[i], b[i]);
            mem->max[i] = ml_max_f(a[i], b[i]);
        }
    }
    if (arg0->unk74_7 != 0x32) {
        func_80101FDC(arg0, 6);
        func_80103110(arg0, 0);
    }
}

void func_80800150_chfactorycrusher(Actor* arg0)
{
    CrusherMem* mem;
    Actor* other;
    f32 pos[3];
    f32 strength;
    s32 done;
    f32 player[3];
    s32 pad[2];
    s32 anim;
    s32 finished;

    mem = actor_getAdditionalMem(arg0, 0);
    other = func_80800898_chfactorycrusher(arg0);
    switch (arg0->unk70_10) {
        case 1:
            if (!flag_getValue(FLAG_329_GI_WALL_CRUSHER_TURNED_OFF) && !arg0->unk64_19 && !mem->unk18 && timer_reachedZero_dupe(&arg0->unk58)) {
                arg0->unk64_20 = FALSE;
                if (func_80800738_chfactorycrusher(arg0, pos)) {
                    if (character_includedInTransformMask(character_getActiveIndex(), 0x10000) || character_getCurrentHealth(character_getActiveIndex()) >= 2) {
                        if (CRUSHER_DATA(arg0)->unk18[0] < pos[0]) {
                            anim = 0x22;
                        } else {
                            anim = 0x1E;
                        }
                        _capod_entrypoint_13(arg0->unk0, NULL, anim, 0);
                        arg0->unk64_19 = TRUE;
                    }
                    func_800F7F98(character_getActiveIndex(), 1);
                    arg0->unk64_20 = TRUE;
                    event_sendToActorsOfType(PROP_3EE_GI_EMP_SPELL, EVENT_B9_WALL_CRUSHER_CRUSH_STARTED, 0);
                    func_8010A624(arg0);
                    func_8010A624(other);
                }
                func_80101FDC(arg0, 2);
                arg0->unk58 = 0.25f;
            }
            CRUSHER_DATA(arg0)->unk34 = 0.0f;
            break;

        case 2:
            done = timer_reachedZero(&arg0->unk58);
            CRUSHER_DATA(arg0)->unk34 = func_800F12D4(arg0->unk58, 0.0f, 0.25f, 1.0f, 0.0f);
            func_808008B8_chfactorycrusher(arg0, CRUSHER_DATA(arg0)->unk34);
            func_808008B8_chfactorycrusher(other, CRUSHER_DATA(arg0)->unk34);
            if (arg0->unk64_20) {
                func_808008F0_chfactorycrusher(arg0);
            }
            if (done) {
                if (arg0->unk74_7 == 0x32) {
                    func_800E148C(func_800E1610(2, 80.0f, 0.85f, CRUSHER_DATA(arg0)->unk28), 2000.0f, 8000.0f);
                    func_8010D640(player);
                    strength = 800.0f / ml_max_f(800.0f, mlAbsF(player[2] - 4000.0f)) * 2.75f;
                    if (0.25f < strength) {
                        func_80018820(0, strength, 0.35f);
                    }
                    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800AE0_chfactorycrusher);
                }
                func_80800800_chfactorycrusher(arg0);
                func_80101FDC(arg0, 3);
                arg0->unk58 = 0.35f;
            }
            break;

        case 3:
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                func_80101FDC(arg0, 4);
                arg0->unk58 = 1.5f;
            }
            CRUSHER_DATA(arg0)->unk34 = 1.0f;
            break;

        case 4:
            finished = timer_reachedZero(&arg0->unk58);
            CRUSHER_DATA(arg0)->unk34 = func_800F12D4(arg0->unk58, 0.0f, 1.5f, 0.0f, 1.0f);
            func_808008B8_chfactorycrusher(arg0, CRUSHER_DATA(arg0)->unk34);
            func_808008B8_chfactorycrusher(other, CRUSHER_DATA(arg0)->unk34);
            if (finished) {
                func_80101FDC(arg0, 1);
                if (arg0->unk64_20) {
                    arg0->unk58 = 2.0f;
                } else {
                    arg0->unk58 = 0.0f;
                }
                arg0->unk64_20 = FALSE;
            }
            break;

        case 5:
            func_808008B8_chfactorycrusher(arg0, CRUSHER_DATA(arg0)->unk34);
            func_808008B8_chfactorycrusher(other, CRUSHER_DATA(arg0)->unk34);
            break;
    }
    if (!arg0->unk64_19) {
        func_808006CC_chfactorycrusher(arg0);
        func_808006CC_chfactorycrusher(other);
        if (!arg0->unk64_20) {
            func_8010A654(arg0, arg0->unk7C_12);
            func_8010A654(other, other->unk7C_12);
        }
    }
}

s32 func_80800580_chfactorycrusher(Actor* arg0, s32 msg, s32 arg2)
{
    CrusherMem* mem;
    Actor* other;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            other = _subaddiefind_entrypoint_1(arg0, PROP_3BA_GI_WALL_CRUSHER, -1, 0);
            if (other != NULL) {
                arg0->unk3C = other->unk0;
            }
            mem->unk18 = 0;
            break;

        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg2 == 0x1E || arg2 == 0x22) {
                other = func_80800898_chfactorycrusher(arg0);
                arg0->unk64_19 = FALSE;
                other->unk64_19 = arg0->unk64_19;
                func_800F7F98(character_getActiveIndex(), 0);
                event_sendToActorsOfType(PROP_3EE_GI_EMP_SPELL, EVENT_BA_WALL_CRUSHER_CRUSH_ENDED, 0);
            }
            return 3;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080067C_chfactorycrusher(Actor* arg0, GraphicsBuffers* arg1)
{
    f32 pos[3];

    viewport_getPosition_vec3f(pos);
    if (2500.0f < pos[2]) {
        actor_draw(arg0, arg1);
    }
}

void func_808006CC_chfactorycrusher(Actor* arg0)
{
    CrusherMem* mem;
    f32 min[3];
    f32 max[3];

    mem = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_sum(min, mem->min, arg0->position);
    ml_vec3f_sum(max, mem->max, arg0->position);
    func_800F4D18(character_getActiveIndex(), min, max);
}

s32 func_80800738_chfactorycrusher(Actor* arg0, f32 pos[3])
{
    if (!func_800F6478(character_getActiveIndex())) {
        return FALSE;
    }
    character_getCoords(character_getActiveIndex(), pos);
    if (-2350.0f < pos[0] && pos[0] < 3550.0f && 3400.0f < pos[2] && pos[2] < 4600.0f) {
        return TRUE;
    }
    return FALSE;
}

s32 func_80800800_chfactorycrusher(Actor* arg0)
{
    CrusherMem* mem;
    s32 chr;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk64_20) {
        chr = character_getActiveIndex();
        if (character_getCurrentHealth(chr) == 1 && !character_includedInTransformMask(chr, 0x10000)) {
            func_800F7F98(chr, 0);
            mem->unk18 = 1;
        }
        func_800F7B9C(chr, 0x5C);
        return TRUE;
    }
    return FALSE;
}

Actor* func_80800898_chfactorycrusher(Actor* arg0)
{
    return actorList_getFromMarker(arg0->unk3C);
}

void func_808008B8_chfactorycrusher(Actor* arg0, f32 arg1)
{
    ml_vec3f_interpolate(arg0->position, CRUSHER_DATA(arg0)->unk18, CRUSHER_DATA(arg0)->unk28, arg1);
}

void func_808008F0_chfactorycrusher(Actor* arg0)
{
    f32 min;
    f32 max;
    f32 pos[3];
    s32 chr;
    Actor* other;

    chr = character_getActiveIndex();
    other = func_80800898_chfactorycrusher(arg0);
    max = arg0->position[2];
    min = other->position[2];
    character_getCoords(chr, pos);
    if (pos[2] < min) {
        pos[2] = min;
        func_800F8418(chr, pos);
    } else if (max < pos[2]) {
        pos[2] = max;
        func_800F8418(chr, pos);
    }
}

void func_80800984_chfactorycrusher(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0, FLAG_329_GI_WALL_CRUSHER_TURNED_OFF);
    _chswitch_entrypoint_8(arg0, 1);
    _chswitch_entrypoint_9(arg0);
}

s32 func_808009BC_chfactorycrusher(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_07_ACTIVATE) {
        _chmrtannoy_entrypoint_0();
        _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1340_DIALOG_MR_TANNOY_WALL_CRUSHER_OFF, 4, arg0->position, ZOOMBOX_SPRITE_A3_MR_TANNOY);
        return TRUE;
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}
