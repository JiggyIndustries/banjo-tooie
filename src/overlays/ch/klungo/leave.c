#include "ch/klungo/leave.h"

void func_808000F0_chklungoleave(Actor* arg0);

void func_80800038_chklungoleave(Actor* arg0);
void func_8080000C_chklungoleave(Actor* arg0);
s32 chklungoleave_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_80800120_chklungoleave[2] = {{0.0f, 0, 0}, {0.7f, ASSET_264_ANIM_KLUNGO_WALK, 1}};
ActorData D_80800130_chklungoleave = {MARKER_158_GENERIC, PROP_323_KLUNGO_LEAVE, ASSET_90D_MODEL_KLUNGO_FIGHT_3, 1, D_80800120_chklungoleave, func_80102EC0, func_80800038_chklungoleave,
    actor_draw, 0, 0, 2.0f, 0, 0, {{4, 256}}, NULL, NULL, 0, 0, func_8080000C_chklungoleave,
    actor_new, {{-32768, 1026}}, chklungoleave_eventHandler, NULL};
f32 D_80800178_chklungoleave[6] = {0.0f, 0.5f, -1.0f, 0.0f, 0.0f, 0.0f};

ActorData* chklungoleave_entrypoint_0(void)
{
    return &D_80800130_chklungoleave;
}

void func_8080000C_chklungoleave(Actor* arg0)
{
    func_80105A9C(arg0, 300.0f);
    func_80105BAC(arg0);
}

void func_80800038_chklungoleave(Actor* arg0)
{
    func_80105834(arg0);
    func_808000F0_chklungoleave(arg0);
}

// func_80800060_chklungoleave
s32 chklungoleave_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            if (_glcutDll_entrypoint_19(0x5B)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_162E_DIALOG_KLUNGO_QUITS, 0x44, arg0->position, ZOOMBOX_SPRITE_AB_KLUNGO);
                _capod_entrypoint_13(arg0->unk0, NULL, 6, 0x2911);
            } else {
                actor_mark_delete(arg0);
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808000F0_chklungoleave(Actor* arg0)
{
    func_80105230(arg0, D_80800178_chklungoleave);
}
