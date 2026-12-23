#include "ch/LagoonInnBlockedWall.h"

extern void _bsbtrot_entrypoint_8(PlayerState *);

void func_80800000_chLagoonInnBlockedWall(Actor* arg0);
void func_808000C0_chLagoonInnBlockedWall(Actor* arg0);
s32 func_808000E0_chLagoonInnBlockedWall(Actor* arg0, s32 msg, s32 arg2);
s32 func_80800398_chLagoonInnBlockedWall(Actor* arg0, s32 msg, s32 arg2);

s16 D_80800400_chLagoonInnBlockedWall[54] = {
    1552, 29, ASSET_9DD_SPRITE_SMOKE_1, 43, 512, 768, 34, 384, 512, 1152, 1536, 21, 0, 38, 25, 0, 7, 45, 50, 100, 32,
    -8537, 29120, 10, -100, 25, -100, 100, 75, 100, 1562, 6416, 29, ASSET_6A0_MODEL_BOULDER_PIECE, 20, 45, 400, 600, 27,
    -800, -600, 34, 179, 204, 179, 179, 30, 50, 50, 13, 75, 6426, 0, 0
};
s16 D_8080046C_chLagoonInnBlockedWall[10] = {19, SFX_413_EXPLOSION_1, 10, 230, 22, 28000, 1, 6500, 6500, 0};
ActorData D_80800480_chLagoonInnBlockedWall = {MARKER_0AC_DOOR, PROP_488_JRL_INN_BLOCKED_WALL, ASSET_8EF_MODEL_JRL_INN_BLOCKED_WALL, 1, NULL, func_80800000_chLagoonInnBlockedWall, func_80105834,
    actor_draw, 0, 0, 0.0f, FLAG_3A9_JRL_SECRET_WALL_DESTROYED, 0, {{0, 1024}}, NULL, func_80108ED0, 0, 0,
    func_808000C0_chLagoonInnBlockedWall, actor_new, {{-32760, 11266}}, func_808000E0_chLagoonInnBlockedWall,
    NULL};
s16 D_808004C8_chLagoonInnBlockedWall[38] = {
    44, -420, 410, -420, 480, 860, 480, 27, -1200, -1000, 30, -20, 20, 36, 53, 99, 42, 0, 2, 204,
    307, 21, 0, 89, 22, 4, 29, ASSET_9EA_SPRITE_DARK_ORANGE_SPARKLE, 25, 1, 6, 39, -300, -300, 300, 300, 0, 0
};
s16 D_80800514_chLagoonInnBlockedWall[10] = {19, SFX_413_EXPLOSION_1, 13, 230, 256, 1, 1000, 6500, 0, 0};
s16 D_80800528_chLagoonInnBlockedWall[18] = {12, 80, 35, 768, 43, 384, 422, 21, 179, 204, 29, ASSET_9BB_SPRITE_PROP_UNKNOWN, 24, 0, 9, 3072, 3072, 0};
s16 D_8080054C_chLagoonInnBlockedWall[18] = {29, ASSET_6A3_MODEL_CRATE_PIECE, 20, 45, 600, 800, 34, 102, 128, 51, 76, 30, 20, 20, 13, 60, 0, 0};
ActorData D_80800570_chLagoonInnBlockedWall = {
    MARKER_376_JRL_SECRET_WALL, PROP_491_JRL_SECRET_WALL, ASSET_6AA_MODEL_JRL_SECRET_WALL, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f, FLAG_3A9_JRL_SECRET_WALL_DESTROYED, 0, {{0,
    2048}}, NULL, func_80108ED0, 0, 0, NULL, actor_new, {{-32760, 11264}},
    func_80800398_chLagoonInnBlockedWall, NULL
};

void func_80800000_chLagoonInnBlockedWall(Actor* arg0)
{
    f32 sp24[3];

    switch (arg0->unk70_10) {
        case 3:
            if (timer_reachedZero(&arg0->unk58)) {
                ml_vec3f_copy(sp24, arg0->position);
                ml_translateAngleDist(sp24, arg0->rotation[1], -100.0f);
                _chexploder_entrypoint_3(arg0, sp24, 3);
                flag_setValueTrue(FLAG_3A9_JRL_SECRET_WALL_DESTROYED);
            }
            break;
        case 2:
            if (timer_reachedZero(&arg0->unk58)) {
                func_800F82D4(character_getActiveIndex(), 0);
                _glcutDll_entrypoint_6(0x1A7, 0x32);
                actor_mark_delete(arg0);
            }
            break;
    }
}

void func_808000C0_chLagoonInnBlockedWall(Actor* arg0)
{
    func_8010A63C(arg0);
}

s32 func_808000E0_chLagoonInnBlockedWall(Actor* arg0, s32 msg, s32 arg2)
{
    f32 sp34[3];

    switch (msg) {
        case EVENT_49_MAP_LOADED:
            if (_glcutDll_entrypoint_19(0x32)) {
                arg0->unk58 = 0.4f;
                func_80103110(arg0, 1);
                func_80101FDC(arg0, 3);
                _capod_entrypoint_13(arg0->unk0, NULL, 0x1C, 0x910);
                return TRUE;
            }
            break;
        case EVENT_05_EXPLODE:
            actor_disableCollision(arg0);
            ml_vec3f_copy(sp34, arg0->position);
            ml_translateAngleDist(sp34, arg0->rotation[1], 100.0f);
            _chexploder_entrypoint_3(arg0, sp34, 3);
            func_800F8300(character_getActiveIndex(), 2, arg0->position);
            return TRUE;
        case EVENT_90_EXPLODER_CREATED:
            if (map_getCurrent() == MAP_ED_JRL_JOLLYS) {
                func_80101FDC(arg0, 2);
                func_80103110(arg0, 1);
                arg0->unk58 = 0.8f;
            } else {
                actor_mark_delete(arg0);
            }
            func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800400_chLagoonInnBlockedWall);
            sfx_playCommandList(arg0->position, D_8080046C_chLagoonInnBlockedWall);
            return TRUE;
    }
    return FALSE;
}

ActorData* chLagoonInnBlockedWall_entrypoint_0(void)
{
    return &D_80800480_chLagoonInnBlockedWall;
}
void func_8080025C_chLagoonInnBlockedWall(Actor* arg0, s32 arg1)
{
    f32 sp34[3];

    ml_vec3f_copy(sp34, arg0->position);
    sp34[1] += 80.0f;
    func_800BBCB8(sp34, NULL, arg0->scale * 1.2f, 8, D_80800528_chLagoonInnBlockedWall);
    func_800BBCB8(sp34, NULL, arg0->scale * 1.2f, 0x10, D_808004C8_chLagoonInnBlockedWall);
    func_800BBCB8(sp34, sp34, arg0->scale, 0xF, D_8080054C_chLagoonInnBlockedWall);
    func_80109704(arg0, 8, -0x28, 0xC8, 1.85f, 0xB4, 0x3C, 0x50);
    _subaddieaudioquick_entrypoint_2(arg0, sp34, D_80800514_chLagoonInnBlockedWall);
    actor_mark_delete(arg0);
    event_sendToActorsOfType(PROP_488_JRL_INN_BLOCKED_WALL, EVENT_05_EXPLODE, 0);
}

s32 func_80800398_chLagoonInnBlockedWall(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_40_ACTOR_KILLED) {
        func_8080025C_chLagoonInnBlockedWall(arg0, *(s32*)&arg2);
        return TRUE;
    }
    return FALSE;
}

ActorData* chLagoonInnBlockedWall_entrypoint_1(void)
{
    return &D_80800570_chLagoonInnBlockedWall;
}
