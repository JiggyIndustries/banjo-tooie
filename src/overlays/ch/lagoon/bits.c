#include "ch/lagoon/bits.h"

void func_8080023C_chlagoonbits(Actor* arg0);
void func_808002CC_chlagoonbits(Actor* arg0);
void func_80800360_chlagoonbits(Actor* arg0);
void func_8080041C_chlagoonbits(Actor* arg0);
void func_808004B0_chlagoonbits(Actor* arg0);
void func_80800548_chlagoonbits(Actor* arg0);
void func_80800730_chlagoonbits(Actor* arg0, s32 arg1);

void func_80800048_chlagoonbits(Actor *arg0);
s32 func_80800658_chlagoonbits(Actor* arg0, s32 msg, s32 arg2);
void func_80800050_chlagoonbits(Actor* arg0);
void func_808001F4_chlagoonbits(Actor* arg0);
void func_808000A4_chlagoonbits(Actor *arg0);
void func_808000AC_chlagoonbits(Actor* arg0);
void func_80800108_chlagoonbits(Actor* arg0);

s16 D_808007D0_chlagoonbits[26] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 768, 1024, 34, 384, 512, 1152, 1536, 21, 0, 153, 25, 0, 7, 45, 50, 75, 32, -32568,
    -16192, 14, 80, 100, 0
};
ActorData D_80800804_chlagoonbits = {MARKER_198_JRL_ATLANTIS_BREAKABLE_UNKNOWN_1, PROP_366_JRL_ATLANTIS_BREAKABLE_UNKNOWN_1, ASSET_75F_MODEL_JRL_ATLANTIS_BREAKABLE_1, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f,
    FLAG_0CE_JRL_ATLANTIS_BREAKABLE_1_BROKEN, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_80800048_chlagoonbits,
    actor_new, {{-32768, 11264}}, func_80800658_chlagoonbits, NULL};
ActorData D_8080084C_chlagoonbits = {MARKER_302_JRL_BREAKABLE_UNKNOWN, PROP_367_JRL_SMUGGLERS_CAVERN_BREAKABLE_UNKNOWN, ASSET_761_MODEL_JRL_BREAKABLE, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f,
    0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_80800050_chlagoonbits, actor_new,
    {{-32768, 11264}}, func_80800658_chlagoonbits, NULL};
ActorData D_80800894_chlagoonbits = {MARKER_302_JRL_BREAKABLE_UNKNOWN, PROP_368_JRL_ATLANTIS_BREAKABLE_UNKNOWN_2, ASSET_761_MODEL_JRL_BREAKABLE, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f,
    0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_80800050_chlagoonbits, actor_new,
    {{-32768, 11264}}, func_80800658_chlagoonbits, NULL};
ActorData D_808008DC_chlagoonbits = {MARKER_303_JRL_DRILLABLE_UNKNOWN, PROP_369_JRL_DRILLABLE_UNKNOWN, ASSET_762_MODEL_JRL_DRILLABLE, 1, NULL, func_808001F4_chlagoonbits, func_80105834, actor_draw,
    0, 0, 0.0f, FLAG_0CD_JRL_DRILLABLE_BROKEN, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_808000A4_chlagoonbits,
    actor_new, {{-32768, 11264}}, func_80800658_chlagoonbits, NULL};
ActorData D_80800924_chlagoonbits = {MARKER_301_JRL_MONUMENT, PROP_36C_JRL_MONUMENT, ASSET_786_MODEL_JRL_MONUMENT, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f,
    0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_808000AC_chlagoonbits, actor_new,
    {{-32768, 11264}}, func_80800658_chlagoonbits, NULL};
ActorData D_8080096C_chlagoonbits = {MARKER_2F9_JRL_SUNKEN_SHIP_JINJO_BOX, PROP_36D_JRL_SUNKEN_SHIP_JINJO_BOX, ASSET_765_MODEL_JRL_SUNKEN_SHIP_JINJO_BOX, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f,
    0, 0, {{0, 2052}}, NULL, func_80108ED0, 0, 0, func_80800108_chlagoonbits, actor_new,
    {{-32768, 11264}}, func_80800658_chlagoonbits, NULL};
s16 D_808009B4_chlagoonbits[12] = {27, 19, SFX_4F4_SMASH, 10, 204, 22, 28000, 1, 1250, 2500, 0, 0};
s16 D_808009CC_chlagoonbits[12] = {27, 19, SFX_4C8_BREAK, 13, 243, 268, 22, 28000, 1, 1250, 2500, 0};
s16 D_808009E4_chlagoonbits[12] = {27, 19, SFX_4C8_BREAK, 13, 243, 268, 22, 28000, 1, 1250, 2500, 0};
s16 D_808009FC_chlagoonbits[26] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 768, 1024, 34, 384, 512, 1152, 1536, 21, 0, 153, 25, 0, 7, 45, 50, 75, 32, -32576,
    -16192, 14, 80, 100, 0
};
s16 D_80800A30_chlagoonbits[26] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 768, 1024, 34, 384, 512, 1152, 1536, 21, 0, 153, 25, 0, 7, 45, 50, 75, 32, 30860,
    -32576, 14, 80, 100, 0
};
s16 D_80800A64_chlagoonbits[12] = {27, 19, SFX_413_EXPLOSION_1, 10, 230, 22, 28000, 1, 1250, 2500, 0, 0};
f32 D_80800A7C_chlagoonbits[3] = {-8.89e+03f, 9175.0f, -9.99e+03f};
f32 D_80800A88_chlagoonbits[6] = {-9.11e+03f, 9175.0f, -9.99e+03f, 0.0f, 0.0f, 0.0f};

ActorData* chlagoonbits_entrypoint_0(void)
{
    return &D_80800804_chlagoonbits;
}
ActorData* chlagoonbits_entrypoint_1(void)
{
    return &D_8080084C_chlagoonbits;
}
ActorData* chlagoonbits_entrypoint_2(void)
{
    return &D_80800894_chlagoonbits;
}
ActorData* chlagoonbits_entrypoint_3(void)
{
    return &D_808008DC_chlagoonbits;
}
ActorData* chlagoonbits_entrypoint_4(void)
{
    return &D_80800924_chlagoonbits;
}
ActorData* chlagoonbits_entrypoint_5(void)
{
    return &D_8080096C_chlagoonbits;
}
void func_80800048_chlagoonbits(Actor *arg0)
{
}
void func_80800050_chlagoonbits(Actor* arg0)
{
    if (flag_getValue((arg0->unk6C_9 == PROP_368_JRL_ATLANTIS_BREAKABLE_UNKNOWN_2) ? FLAG_0CB_JRL_ATLANTIS_BREAKABLE_2_BROKEN : FLAG_0CC_JRL_SMUGGLERS_CAVERN_BREAKABLE_BROKEN)) {
        actor_mark_delete(arg0);
    }
}

void func_808000A4_chlagoonbits(Actor *arg0)
{
}
void func_808000AC_chlagoonbits(Actor* arg0)
{
    arg0->actorData[4] = _subaddiesect_entrypoint_1(arg0);
    if (flag_getValue(FLAG_0CF_JRL_STONE_CHEST_BLOWN_UP)) {
        actor_queueSpawnCall(arg0, 0);
        func_80101FDC(arg0, 3);
        arg0->unk64_16 = FALSE;
    }
}

void func_80800108_chlagoonbits(Actor* arg0)
{
    s32 box;
    s32 index;

    arg0->actorData[4] = _subaddiesect_entrypoint_1(arg0);
    func_80102FDC(arg0, 0.6f);
    if (!flag_getAndSetValue(FLAG_0D0_JRL_JINJO_BOX_PATTERN_SET, 1)) {
        flag_setMultipleValue(FLAG_0D1_JRL_JINJO_BOX_PATTERN, rand_iBounded(0, 4), 2);
    }
    box = flag_getMultipleValue(FLAG_0D1_JRL_JINJO_BOX_PATTERN, 2);
    index = arg0->unk74_7 - 0x32;
    if (flag_getValue(FLAG_045_JRL_SUNKEN_SHIP_JINJO_BOX_BROKEN) || box != index) {
        if (box == index && !collectable_isCollected(JINJO_14_JRL_SUNKEN_SHIP, TYPE_0_JINJO)) {
            collectable_spawnItem(JINJO_14_JRL_SUNKEN_SHIP, TYPE_0_JINJO, arg0->position, 3, NULL);
        }
        actor_mark_delete(arg0);
    } else {
        _subaddiesect_entrypoint_2(arg0, arg0->actorData[4], 1);
    }
}

void func_808001F4_chlagoonbits(Actor* arg0)
{
    if (arg0->unk70_10 == 2 && _subaddieDll_entrypoint_6(arg0, 0xB)) {
        func_8080023C_chlagoonbits(arg0);
    }
}

void func_8080023C_chlagoonbits(Actor* arg0)
{
    switch (arg0->unk6C_9) {
        case PROP_366_JRL_ATLANTIS_BREAKABLE_UNKNOWN_1:
            func_808002CC_chlagoonbits(arg0);
            break;
        case PROP_367_JRL_SMUGGLERS_CAVERN_BREAKABLE_UNKNOWN:
        case PROP_368_JRL_ATLANTIS_BREAKABLE_UNKNOWN_2:
            func_80800360_chlagoonbits(arg0);
            break;
        case PROP_369_JRL_DRILLABLE_UNKNOWN:
            func_8080041C_chlagoonbits(arg0);
            break;
        case PROP_36C_JRL_MONUMENT:
            func_808004B0_chlagoonbits(arg0);
            break;
        case PROP_36D_JRL_SUNKEN_SHIP_JINJO_BOX:
            func_80800548_chlagoonbits(arg0);
            break;
    }
}

void func_808002CC_chlagoonbits(Actor* arg0)
{
    f32 pos[3];

    ml_vec3f_copy(pos, arg0->position);
    ml_translateAngleDist(pos, arg0->rotation[1], -100.0f);
    _chexploder_entrypoint_3(arg0, pos, 0xE);
    func_800BBCB8(arg0->position, pos, 0.8f, 5, D_808007D0_chlagoonbits);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808009B4_chlagoonbits);
    flag_setValueTrue(FLAG_0CE_JRL_ATLANTIS_BREAKABLE_1_BROKEN);
}

void func_80800360_chlagoonbits(Actor* arg0)
{
    s32 flag;
    f32 pos[3];

    if (arg0->unk6C_9 == PROP_368_JRL_ATLANTIS_BREAKABLE_UNKNOWN_2) {
        flag = FLAG_0CB_JRL_ATLANTIS_BREAKABLE_2_BROKEN;
    } else {
        flag = FLAG_0CC_JRL_SMUGGLERS_CAVERN_BREAKABLE_BROKEN;
    }
    ml_vec3f_copy(pos, arg0->position);
    ml_translateAngleDist(pos, arg0->rotation[1], -100.0f);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808009CC_chlagoonbits);
    func_800BBCB8(arg0->position, pos, 0.8f, 5, D_808007D0_chlagoonbits);
    _chexploder_entrypoint_3(arg0, pos, 0xE);
    flag_setValueTrue(flag);
}

void func_8080041C_chlagoonbits(Actor* arg0)
{
    f32 pos[3];

    ml_vec3f_copy(pos, arg0->position);
    pos[1] -= 100.0f;
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808009E4_chlagoonbits);
    func_800BBCB8(arg0->position, pos, 0.8f, 5, D_808009FC_chlagoonbits);
    _chexploder_entrypoint_3(arg0, pos, 0xE);
    flag_setValueTrue(FLAG_0CD_JRL_DRILLABLE_BROKEN);
}

void func_808004B0_chlagoonbits(Actor* arg0)
{
    _chexploder_entrypoint_3(arg0, arg0->position, 7);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800A64_chlagoonbits);
    func_800BBCB8(arg0->position, arg0->position, 2.0f, 6, D_80800A30_chlagoonbits);
    actor_queueSpawnCall(arg0, 0);
    func_80101FDC(arg0, 3);
    arg0->unk64_16 = FALSE;
    flag_setValueTrue(FLAG_0CF_JRL_STONE_CHEST_BLOWN_UP);
}

void func_80800548_chlagoonbits(Actor* arg0)
{
    collectable_spawnItem(JINJO_14_JRL_SUNKEN_SHIP, TYPE_0_JINJO, arg0->position, 1, NULL);
    _chexploder_entrypoint_3(arg0, arg0->position, 7);
    func_800BBCB8(arg0->position, arg0->position, 0.8f, 5, D_808007D0_chlagoonbits);
    flag_setValueTrue(FLAG_045_JRL_SUNKEN_SHIP_JINJO_BOX_BROKEN);
    actor_mark_delete(arg0);
}

void func_808005D0_chlagoonbits(Actor* arg0, s32 arg1)
{
    if (arg0->unk70_10 == 3) {
        actor_mark_delete(arg0);
    }
    if (arg1 == 0) {
        func_80102FDC(actor_spawnWithYaw_f32(PROP_156_SPLIT_UP_PAD_KAZOOIE, D_80800A88_chlagoonbits, 0), 0.9f);
        func_80102FDC(actor_spawnWithYaw_f32(PROP_157_SPLIT_UP_PAD_BANJO, D_80800A7C_chlagoonbits, 0), 0.9f);
    }
}

s32 func_80800658_chlagoonbits(Actor* arg0, s32 msg, s32 arg2)
{
    Actor* actor;

    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            func_80800730_chlagoonbits(arg0, *(s32*)&arg2);
            break;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_808005D0_chlagoonbits(arg0, arg2);
            break;

        case EVENT_90_EXPLODER_CREATED:
            actor = actorList_getFromMarker(event_getPointer());
            switch (arg2) {
                case 0x761:
                    _chexploder_entrypoint_6(actor, 500.0f, 600.0f);
                    _chexploder_entrypoint_7(actor, -500.0f, -400.0f);
                    break;

                case 0x786:
                    _chexploder_entrypoint_12(actor, 0x32);
                    break;
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800730_chlagoonbits(Actor* arg0, s32 arg1)
{
    if (arg0->unk6C_9 == PROP_369_JRL_DRILLABLE_UNKNOWN) {
        if (_subaddieDll_entrypoint_5(arg0, (Unk80132ED0 *) arg1)) {
            func_80103110(arg0, 1);
            func_80101FDC(arg0, 2);
        } else {
            func_8080023C_chlagoonbits(arg0);
        }
    } else {
        func_8080023C_chlagoonbits(arg0);
    }
}
