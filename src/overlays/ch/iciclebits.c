#include "ch/iciclebits.h"

#define ICICLEBITS_DATA(a) ((IcicleBitsData*)((a)->actorData))

void func_808000D0_chiciclebits(Actor* arg0);
void func_8080000C_chiciclebits(Actor* arg0);
s32 func_80800240_chiciclebits(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808003A0_chiciclebits = {175, 1052, 0x7B1, 1, NULL, func_808000D0_chiciclebits, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_8080000C_chiciclebits,
    func_80107C2C, {{-32768, 3072}}, func_80800240_chiciclebits, 0, 0};
IcicleBitsInfo D_808003E8_chiciclebits[7] = {{{53, 20, -18}, 0x1ED, 0x7B1}, {{53, 21, -14}, 0x1EE, 0x7B2}, {{53, 22, -9}, 0x1EF,
    0x7B3}, {{53, 23, -5}, 0x1F0, 0x7B4}, {{53, 24, -1}, 0x1F1, 0x7B5}, {{53, 25,
    2}, 0x1F2, 0x7B6}, {{53, 26, 8}, 0x1F3, 0x7B7}};
s32 D_80800430_chiciclebits[14] = {0x1D09DD, 0x2080FF, 0xC0800016, 0x2080022, 0x19901CC, 0x2800300, 0x150033, 0x99002B,
    0x1330166, 0xB003C, 0x500014, 45, 0x640096, 0};
s32 D_80800468_chiciclebits[16] = {0x1D075E, 0x160200, 0x2B0133, 0x1660027, 0xC800C8, 0x1900190, 0x2D015E, 0x1C2001B,
    0xFC18FCE0, 0x220180, 0x20000C0, 0x1000015, 204, 0xB003C, 0x500014, 0};
s32 D_808004A8_chiciclebits[4] = {0x1305B8, 0xD00F3, 0x10C0018, 0x20000};
s32 D_808004B8_chiciclebits[4] = {0x13052B, 0x180002, 0xD00E6, 0x1190000};
s32 D_808004C8_chiciclebits[6] = {0x130407, 0x2000D, 0x14C0166, 0, 0, 0};

ActorData* chiciclebits_entrypoint_0()
{
    return &D_808003A0_chiciclebits;
}

void func_8080000C_chiciclebits(Actor* arg0)
{
    s32 index;

    index = arg0->unk74_7 - 0x32;
    ml_vec3s_to_vec3f(arg0->position, D_808003E8_chiciclebits[index].position);
    ml_vec3f_apply_scale(arg0->position, 100.0f);
    ICICLEBITS_DATA(arg0)->index = index;
    ICICLEBITS_DATA(arg0)->baseY = arg0->position[1];
    ICICLEBITS_DATA(arg0)->speed = 600.0f;
    arg0->position[1] += 2500.0f;
    if (flag_getValue(D_808003E8_chiciclebits[index].flag)) {
        arg0->position[1] = ICICLEBITS_DATA(arg0)->baseY;
        actor_disableCollision(arg0);
        func_80101FDC(arg0, 4);
    }
}

void func_808000D0_chiciclebits(Actor* arg0)
{
    f32 dt;

    switch (arg0->unk70_10) {
        case 1:
            break;

        case 2:
            _subaddieDll_entrypoint_7(arg0, 8);
            if (timer_reachedZero(&arg0->unk58)) {
                func_800BBCB8(arg0->position, arg0->position, 1.0f, 6, D_80800430_chiciclebits);
                func_800BBCB8(arg0->position, arg0->position, 1.0f, 8, D_80800468_chiciclebits);
                func_80101FDC(arg0, 3);
            }
            break;

        case 3:
            dt = time_getDelta();
            arg0->position[1] -= ICICLEBITS_DATA(arg0)->speed * dt;
            ICICLEBITS_DATA(arg0)->speed += 2500.0f * dt;
            if (arg0->position[1] < ICICLEBITS_DATA(arg0)->baseY) {
                arg0->position[1] = ICICLEBITS_DATA(arg0)->baseY;
                ICICLEBITS_DATA(arg0)->speed = 600.0f;
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808004A8_chiciclebits);
                func_80101FDC(arg0, 4);
                func_80103110(arg0, 0);
                flag_setValueTrue(D_808003E8_chiciclebits[ICICLEBITS_DATA(arg0)->index].flag);
                func_80018820(0, 5.0f, 0.4f);
            }
            break;
    }
}

s32 func_80800240_chiciclebits(Actor* arg0, s32 msg, s32 arg2)
{
    s32 podless;

    switch (msg) {
        case 0x40:
            podless = !event_sendToActorsOfType(0x41C, 0x43, 0);
            _subaddieaudioquick_entrypoint_2(arg0, NULL, D_808004B8_chiciclebits);
            _subaddieaudioquick_entrypoint_2(arg0, NULL, D_808004C8_chiciclebits);
            actor_disableCollision(arg0);
            func_80101FDC(arg0, 2);
            func_80103110(arg0, 1);
            func_80018820(0, 3.0f, 0.5f);
            arg0->unk58 = 1.4f;
            if (podless) {
                _capod_entrypoint_13(arg0->unk0, NULL, 0, 0x11);
            }
            break;

        case 0x43:
            if (arg0->unk70_10 == 1) {
                return FALSE;
            }
            break;

        case EVENT_95_ACTOR_SPAWNED:
            func_80103140(arg0, D_808003E8_chiciclebits[ICICLEBITS_DATA(arg0)->index].sfx, arg0->unk0->unk16);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}
