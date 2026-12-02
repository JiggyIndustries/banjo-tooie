#include "ch/digger/bossinterior.h"

Actor* func_80800178_chdiggerbossinterior(Actor* arg0, s32 marker);

void chdiggerbossinterior_update(Actor* arg0);
void func_8080000C_chdiggerbossinterior(Actor* arg0);
s32 chdiggerbossinterior_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800230_chdiggerbossinterior = {MARKER_158_GENERIC, PROP_4F7_HAG_1_BOSS_INTERIOR, 0, 1, NULL, chdiggerbossinterior_update, func_80102EC0, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0, 0, func_8080000C_chdiggerbossinterior,
    actor_new, {{-32768, 1026}}, chdiggerbossinterior_eventHandler, NULL};
s16 D_80800278_chdiggerbossinterior[12] = {19, SFX_5F0_UNKNOWN, 14, 230, 256, 102, 24, 20, 2, 0, 0, 0};

ActorData* chdiggerbossinterior_entrypoint_0(void)
{
    return &D_80800230_chdiggerbossinterior;
}

void func_8080000C_chdiggerbossinterior(Actor* arg0)
{
    func_800FE850();
}

// func_8080002C_chdiggerbossinterior
void chdiggerbossinterior_update(Actor* arg0)
{
    Actor* coaster;
    s32 iter;

    func_800D2498(0x10B, 2 - flag_countTrue(FLAG3_A4F_CK_HAG_1_BATTERY_1_DESTROYED, 2), 0);
    _subaddieaudioloop_entrypoint_4(arg0, NULL, TRUE, D_80800278_chdiggerbossinterior);
    if (arg0->unk70_10 == 2) {
        if (arg0->unk79_4-- == 0) {
            for (coaster = _subaddiefind_entrypoint_2(PROP_131_DIGGER_GROUND, &iter); coaster != NULL; coaster = _subaddiefind_entrypoint_3(PROP_131_DIGGER_GROUND, &iter)) {
                _sucoaster_entrypoint_5(coaster);
            }
        }
    }
}

// func_808000F4_chdiggerbossinterior
s32 chdiggerbossinterior_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_49_MAP_LOADED:
            arg0 = func_80800178_chdiggerbossinterior(arg0, 0x32);
            if (flag_countTrue(FLAG3_A4F_CK_HAG_1_BATTERY_1_DESTROYED, 2) > 0) {
                arg0 = func_80800178_chdiggerbossinterior(arg0, 0x33);
            }
            func_80101FDC(arg0, 2);
            arg0->unk79_4 = 1;
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

Actor* func_80800178_chdiggerbossinterior(Actor* arg0, s32 marker)
{
    MarkerRecord record;
    Actor* spawned;

    if (_subaddiemarker_entrypoint_1(arg0, PROP_154_POINT_A_UNKNOWN, marker, &record, 1)) {
        spawned = func_80108528(PROP_131_DIGGER_GROUND, record.position, record.rotation, &arg0);
        spawned->unk64_20 = 1;
        spawned->unk74_17 = 0;
        spawned->unk74_7 = 0x64;
        func_80102FDC(spawned, record.value);
        func_80108658(spawned, 0x20002000, 0, NULL);
    }
    return arg0;
}
