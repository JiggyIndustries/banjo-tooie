#include "ch/fire/imp.h"
#include "core2/actorrespawn.h"

extern void _sucoasterfly_entrypoint_6(Actor *, GraphicsBuffers *);
extern void _sucoasterfly_entrypoint_2(Actor *);
extern CallbackTable *_sucoasterfly_entrypoint_0(void);
extern s32 _sucoasterfly_eventHandler(Actor *, s32, s32);

void chfireimp_update(Actor* arg0);
void func_8080000C_chfireimp(Actor* arg0);

ActorAnimation D_80800170_chfireimp[17] = {
    {0.0f, 0, 0},
    {2.0f, ASSET_15A_ANIM_CAPTAIN_BLUBBER_UNKNOWN_SHARED, 1},
    {4.0f, ASSET_189_ANIM_TIPTUP_UNKNOWN_SHARED, 1},
    {4.0f, ASSET_189_ANIM_TIPTUP_UNKNOWN_SHARED, 1},
    {4.0f, ASSET_189_ANIM_TIPTUP_UNKNOWN_SHARED, 1},
    {0.0f, 0, 0},
    {6.0f, ASSET_100_ANIM_HOTHEAD_CHASE, 1},
    {6.0f, ASSET_100_ANIM_HOTHEAD_CHASE, 1},
    {2.0f, ASSET_15A_ANIM_CAPTAIN_BLUBBER_UNKNOWN_SHARED, 1},
    {2.0f, ASSET_15A_ANIM_CAPTAIN_BLUBBER_UNKNOWN_SHARED, 1},
    {0.5f, ASSET_165_ANIM_TERRY_BABY_OW_SHARED, 2},
    {0.2f, ASSET_3CD_ANIM_ZUBBA_FALL_SHARED, 1},
    {2.0f, ASSET_F7_ANIM_BADDY_DIE, 2},
    {2.0f, ASSET_F7_ANIM_BADDY_DIE, 132},
    {0.0f, 0, 0},
    {4.0f, ASSET_189_ANIM_TIPTUP_UNKNOWN_SHARED, 1},
    {4.0f, ASSET_189_ANIM_TIPTUP_UNKNOWN_SHARED, 1},
};
ActorData D_808001F8_chfireimp = {MARKER_2AD_FIRE_IMP, PROP_462_FIRE_IMP, ASSET_6B8_MODEL_HOTHEAD, 1, D_80800170_chfireimp, chfireimp_update, func_80105834,
    _sucoasterfly_entrypoint_6, 0x9C4, 0, 1.0f, 0, 0, {{807, 4905}}, _sucoasterfly_entrypoint_2,
    _sucoasterfly_entrypoint_0, 0, 0, func_8080000C_chfireimp, actor_new, {{-32718,
    16477}}, _sucoasterfly_eventHandler, D_80124564};
s16 D_80800240_chfireimp[16] = {19, SFX_63C_HOTHEAD_IDLE, 13, 243, 268, 1, 400, 1800, 0, 0, 0, 0, 0, 0, 0, 0};

ActorData* chfireimp_entrypoint_0(void)
{
    return &D_808001F8_chfireimp;
}

void func_8080000C_chfireimp(Actor* arg0) {
    if (_sucoasterfly_entrypoint_1(arg0, 4)) {
        *_sucoasterfly_entrypoint_5(arg0) = 3.4f;
    }
    func_8010A3E8(arg0, 0.65f);
}

// func_8080005C_chfireimp
void chfireimp_update(Actor* arg0) {
    f32* timer;
    s32 active;
    f32 playerPos[3];

    timer = _sucoasterfly_entrypoint_5(arg0);
    active = TRUE;
    _sucoasterfly_entrypoint_3(arg0);
    switch (arg0->unk70_10) {
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            active = FALSE;
            break;
    }
    if (active && timer_reachedZero_dupe(timer)) {
        func_8010D640(playerPos);
        if (position_isWithinRangeOf(arg0->position, 1800.0f, playerPos)) {
            *timer = rand_fBounded(2.4f, 3.4f);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800240_chfireimp);
        }
    }
}
