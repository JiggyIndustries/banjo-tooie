#include "ch/factory/flypad.h"

extern ActorAnimation D_8011A270[];

void func_80800018_chfactoryflypad(Actor* arg0);
s32 func_80800044_chfactoryflypad(Actor* arg0, s32 msg, s32 arg2);
void func_80800080_chfactoryflypad(Actor *arg0);
s32 func_80800130_chfactoryflypad(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800250_chfactoryflypad = {MARKER_343_SWITCH, PROP_42E_GI_FLIGHT_PAD_SWITCH, ASSET_7BA_MODEL_FLIGHT_PAD_SWITCH, 1, D_8011A270, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, NULL, 0, 0, func_80800018_chfactoryflypad,
    actor_new, {{-32760, 11282}}, func_80800044_chfactoryflypad, NULL};
ActorData D_80800298_chfactoryflypad = {MARKER_342_GI_FLIGHT_PAD_SPAWNER, PROP_42F_GI_FLIGHT_PAD_SPAWNER, 0, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f,
    0, 0, {{0, 0}}, NULL, NULL, 0, 0, func_80800080_chfactoryflypad, actor_new,
    {{-32768, 1538}}, func_80800130_chfactoryflypad, NULL};

ActorData* chfactoryflypad_entrypoint_0(void)
{
    return &D_80800250_chfactoryflypad;
}
ActorData* chfactoryflypad_entrypoint_1(void)
{
    return &D_80800298_chfactoryflypad;
}
void func_80800018_chfactoryflypad(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_16B_GI_FLIGHT_PAD_SWITCH_PRESSED);
    _chswitch_entrypoint_9(arg0);
}

s32 func_80800044_chfactoryflypad(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_07_ACTIVATE) {
        _glcutDll_entrypoint_6(0x100, 0x42);
        return TRUE;
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

void func_80800080_chfactoryflypad(Actor *arg0) 
{
}
void func_80800088_chfactoryflypad(Actor* arg0)
{
    s32 used;

    used = FALSE;
    if (arg0->unk74_7 == 0x32 && _glcutDll_entrypoint_19(0x42)) {
        actor_queueSpawnCall(arg0, 0);
        used = TRUE;
    }
    if (!_glcutDll_entrypoint_19(0x42) && flag_getValue(FLAG_16B_GI_FLIGHT_PAD_SWITCH_PRESSED)) {
        actor_queueSpawnCall(arg0, 0);
        used = TRUE;
    }
    if (!used && !_glcutDll_entrypoint_19(0x42)) {
        actor_mark_delete(arg0);
    }
}

s32 func_80800130_chfactoryflypad(Actor* arg0, s32 msg, s32 arg2)
{
    Actor* other;

    switch (msg) {
        case EVENT_3D_SPAWN_QUEUE_CALL:
            other = spawn_child_actor(PROP_234_FLIGHT_PAD, &arg0);
            if (_glcutDll_entrypoint_19(0x42)) {
                _chappearfx_entrypoint_1(other, 0x22, 2, 1.0f);
            }
            actor_mark_delete(arg0);
            break;

        case EVENT_49_MAP_LOADED:
            if (arg0->unk74_7 == 0x32 && _glcutDll_entrypoint_19(0x42)) {
                _capod_entrypoint_13(arg0->unk0, _subaddiefind_entrypoint_1(arg0, PROP_42F_GI_FLIGHT_PAD_SPAWNER, -1, 0)->unk0, 5, 0x900);
                return TRUE;
            }
            return FALSE;

        case EVENT_0C_CAMERA_AT_KEY_NODE:
            actor_queueSpawnCall(arg0, 0);
            return 3;

        case EVENT_95_ACTOR_SPAWNED:
            func_80800088_chfactoryflypad(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}
