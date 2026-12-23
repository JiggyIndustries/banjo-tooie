#include "ch/crusher.h"
#include "ch/switch.h"

typedef struct {
    /* 0x18 */ f32 unk18[3];
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28[3];
    /* 0x34 */ f32 unk34;
} CrusherData;

#define CRUSHER_DATA(a) ((CrusherData*)(a)->actorData)

void func_80800394_chcrusher(Actor* arg0);
void func_808003E4_chcrusher(Actor* arg0);
void func_80800508_chcrusher(Actor* arg0);


void func_808000D4_chcrusher(Actor* arg0);
void func_80800068_chcrusher(Actor* arg0, GraphicsBuffers* arg1);
void func_808005C0_chcrusher(Actor *arg0);
void func_808005C8_chcrusher(Actor* arg0);
s32 func_80800000_chcrusher(Actor* arg0, s32 msg, s32 arg2);
void func_80800734_chcrusher(Actor* arg0);
void func_80800838_chcrusher(Actor* arg0);
s32 func_80800684_chcrusher(Actor* arg0, s32 msg, s32 arg2);
void func_808008FC_chcrusher(Actor* arg0);
void func_80800ACC_chcrusher(Actor *arg0);
void func_80800A98_chcrusher(Actor* arg0);
void func_80800AD4_chcrusher(Actor *arg0);

s16 D_80800B30_chcrusher[12] = {19, SFX_4CE_SLAM, 13, 230, 307, 22, 32000, 1, 500, 5000, 0, 0};
f32 D_80800B48_chcrusher[3][4] = {{0.5f, 1.0f, 2.0f, 1.0f}, {2.0f, 2.0f, 2.0f, 2.0f}, {1.0f, 2.0f, 0.5f, 2.0f}};
ActorAnimation D_80800B78_chcrusher[4] = {{0.0f, 0, 0}, {10000000.0f, ASSET_87_ANIM_CRUSHER_ATTACK, 0}, {0.8f, ASSET_87_ANIM_CRUSHER_ATTACK, 0}, {10000000.0f, ASSET_87_ANIM_CRUSHER_ATTACK, 0}};
ActorData D_80800B98_chcrusher = {MARKER_25E_GGM_CRUSHER, PROP_17A_GGM_CRUSHER, ASSET_683_MODEL_GGM_CRUSHER, 1, D_80800B78_chcrusher, func_808000D4_chcrusher, func_80105834,
    func_80800068_chcrusher, 0, 0, 0.0f, 0, 0, {{4104, 14}}, func_808005C0_chcrusher,
    NULL, 0, 0, func_808005C8_chcrusher, actor_new, {{-32767, 2}}, func_80800000_chcrusher,
    NULL};
s16 D_80800BE0_chcrusher[8] = {19, SFX_4DC_SIZZLING_NOISE, 22, 20000, 1, 500, 5000, 0};
s16 D_80800BF0_chcrusher[40] = {
    2576, 29, ASSET_9DD_SPRITE_SMOKE_1, 25, 0, 7, 10, -5, -5, 80, 5, 5, 0, 44, -30, -5, 200, 30, 5, 400, 27, 5, 10, 34,
    0, 51, 179, 384, 42, 12, 25, 64, 128, 21, 0, 217, 25602, 40, 115, 0
};
ActorData D_80800C40_chcrusher = {MARKER_260_GGM_CRUSHING_SHED_ROLLER, PROP_17C_GGM_CRUSHING_SHED_ROLLER, ASSET_686_MODEL_GGM_CRUSHING_SHED_ROLLER, 1, NULL, func_80800734_chcrusher, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{136, 1028}}, NULL, func_80108ED0, 0, 0, func_80800838_chcrusher,
    actor_new, {{0, 0}}, func_80800684_chcrusher, NULL};
Vec3f D_80800C88_chcrusher = {{-2.3e+03f, -5e+01f, -675.0f}};
Vec3f D_80800C94_chcrusher = {{-2245.0f, 7.2e+02f, -5e+01f}};
s16 D_80800CA0_chcrusher[8] = {19, SFX_4CB_UNKNOWN, 22, 32000, 1, 500, 5000, 0};
ActorAnimation D_80800CB0_chcrusher[3] = {{0.0f, 0, 0}, {10000000.0f, ASSET_8D_ANIM_CRUSHING_SHED_BELT_MOVE, 0}, {9.428572f, ASSET_8D_ANIM_CRUSHING_SHED_BELT_MOVE, 0}};
ActorData D_80800CC8_chcrusher = {MARKER_25F_GGM_CRUSHING_SHED_BELT, PROP_17B_GGM_CRUSHING_SHED_BELT, ASSET_684_MODEL_GGM_CRUSHING_SHED_BELT, 1, D_80800CB0_chcrusher, func_808008FC_chcrusher, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{8, 1028}}, func_80800ACC_chcrusher, NULL,
    0, 0, func_80800A98_chcrusher, actor_new, {{-32640, 2}}, NULL, NULL};
s16 D_80800D10_chcrusher[8] = {19, SFX_4CD_CRUSHING_SHED_BELT_LOOP, 22, 18000, 1, 500, 5000, 0};
ActorData D_80800D20_chcrusher = {MARKER_008_GGM_CRUSHING_SHED_SWITCH, PROP_17D_GGM_CRUSHING_SHED_SWITCH, ASSET_685_MODEL_SWITCH, 1, D_8011A298, _chswitch_entrypoint_13, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{4104, 2060}}, NULL, _chswitch_entrypoint_0, 0, 0, func_80800AD4_chcrusher,
    actor_new, {{-32767, 2048}}, NULL, NULL};
ActorData D_80800D68_chcrusher = {MARKER_158_GENERIC, PROP_386_GGM_CRUSHER_SHADOW, ASSET_6AC_MODEL_SHADOW_2, 1, NULL, NULL, func_80105834, actor_draw, 0, 0, 0.0f, 0, 0,
    {{2, 4}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768, 2050}}, NULL, NULL};

s32 func_80800000_chcrusher(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];

    switch (msg) {
        case EVENT_49_MAP_LOADED:
            pos[0] = arg0->position[0];
            pos[2] = arg0->position[2];
            pos[1] = 0.0f;
            actor_spawnWithYaw_f32(PROP_386_GGM_CRUSHER_SHADOW, pos, -0x5A);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chcrusher_entrypoint_0(void)
{
    return &D_80800B98_chcrusher;
}
void func_80800068_chcrusher(Actor* arg0, GraphicsBuffers* arg1)
{
    actor_draw(arg0, arg1);
    if (arg0->unk7C_12) {
        func_800DBEFC(func_80104130(), 6, CRUSHER_DATA(arg0)->unk18);
        func_800DBEFC(func_80104130(), 4, CRUSHER_DATA(arg0)->unk28);
    }
}

void func_808000D4_chcrusher(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 1:
            if (!flag_getValue(FLAG_4FB_GGM_CRUSHING_SHED_SWITCH_PRESSED)) {
                func_80101FDC(arg0, 3);
            }
            break;

        case 2:
            if (arg0->unk7C_12 && func_80101E14(arg0, 0.75f)) {
                func_80800394_chcrusher(arg0);
            }
            if (func_80101E14(arg0, 0.9f)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800B30_chcrusher);
                func_800E1610(2, 80.0f, 0.85f, arg0->position);
                func_80018820(0, 2.5f, 0.25f);
            }
            if (func_80101E14(arg0, 0.48f)) {
                if (flag_getValue(FLAG_4FB_GGM_CRUSHING_SHED_SWITCH_PRESSED)) {
                    func_80101FDC(arg0, 1);
                } else {
                    func_80101FDC(arg0, 3);
                    arg0->unk58 = 0.0f;
                }
            }
            break;

        case 3:
            arg0->unk64_20 = FALSE;
            arg0->unk58 += time_getDelta();
            if (D_80800B48_chcrusher[arg0->unk6C_0][(s32)CRUSHER_DATA(arg0)->unk34] <= arg0->unk58) {
                if ((s32)CRUSHER_DATA(arg0)->unk34 < 3) {
                    CRUSHER_DATA(arg0)->unk34 = CRUSHER_DATA(arg0)->unk34 + 1.0f;
                } else {
                    CRUSHER_DATA(arg0)->unk34 = 0.0f;
                }
                if (flag_getValue(FLAG_4FB_GGM_CRUSHING_SHED_SWITCH_PRESSED)) {
                    func_80101FDC(arg0, 1);
                } else {
                    func_80101FDC(arg0, 2);
                }
            }
            break;
    }
    if (arg0->unk7C_12 && !arg0->unk64_20 && arg0->unk70_10 == 2) {
        func_808003E4_chcrusher(arg0);
    }
    if (arg0->unk7C_12) {
        func_80800508_chcrusher(arg0);
    }
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, CRUSHER_DATA(arg0)->unk24 > 0.0f, D_80800BE0_chcrusher);
    if (CRUSHER_DATA(arg0)->unk24 > 0.0f) {
        CRUSHER_DATA(arg0)->unk24 -= time_getDelta();
    }
}

void func_80800394_chcrusher(Actor* arg0)
{
    func_800BABB8(0, CRUSHER_DATA(arg0)->unk28, NULL, 1.0f, D_80800BF0_chcrusher);
    CRUSHER_DATA(arg0)->unk24 = 0.3f;
}

void func_808003E4_chcrusher(Actor* arg0)
{
    f32 max[3];
    f32 min[3];
    f32 dx;
    f32 dz;
    f32 player[3];

    dx = arg0->position[0] - CRUSHER_DATA(arg0)->unk18[0];
    dz = CRUSHER_DATA(arg0)->unk18[2] - arg0->position[2];
    dx += 25.0f;
    dz += 25.0f;
    func_8008FE94(5, player);
    max[0] = arg0->position[0] + dx;
    min[0] = arg0->position[0] - dx;
    max[1] = CRUSHER_DATA(arg0)->unk18[1];
    min[1] = CRUSHER_DATA(arg0)->unk18[1] + 100.0f;
    max[2] = arg0->position[2] + dz;
    min[2] = arg0->position[2] - dz;
    if (player[2] < max[2] && CRUSHER_DATA(arg0)->unk18[1] < player[1] && player[0] < max[0] && min[0] < player[0]) {
        arg0->unk64_20 = TRUE;
        if (func_80090150()) {
            func_800904C8(0x59);
        }
    }
}

void func_80800508_chcrusher(Actor* arg0)
{
    f32 min[3];
    f32 max[3];
    f32 dx;
    f32 dz;
    f32 player[3];

    dx = arg0->position[0] - CRUSHER_DATA(arg0)->unk18[0];
    dz = CRUSHER_DATA(arg0)->unk18[2] - arg0->position[2];
    dz += 25.0f;
    func_8010D254(player);
    min[0] = arg0->position[0] - dx;
    max[0] = arg0->position[0] + dx;
    min[1] = CRUSHER_DATA(arg0)->unk18[1];
    max[1] = CRUSHER_DATA(arg0)->unk18[1] + 1000.0f;
    min[2] = arg0->position[2] - dz;
    max[2] = arg0->position[2] + dz;
    func_8008FA94(min, max);
}

void func_808005C0_chcrusher(Actor *arg0)
{
}
void func_808005C8_chcrusher(Actor* arg0)
{
    switch (arg0->unk74_7) {
        default:
            arg0->unk6C_0 = 0;
            break;

        case 0x32:
            arg0->unk6C_0 = 0;
            break;

        case 0x33:
            arg0->unk6C_0 = 1;
            break;

        case 0x34:
            arg0->unk6C_0 = 2;
            break;
    }
    CRUSHER_DATA(arg0)->unk34 = 0.0f;
    arg0->position[2] = -365.0f;
    arg0->position[1] = 10.0f;
    func_80101FDC(arg0, 1);
    func_80101EE4(arg0, 0.48f);
}

s32 func_80800684_chcrusher(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_3E_ACTOR_TOUCHED:
            if (arg0->unk70_10 == 2) {
                func_8010D254(CRUSHER_DATA(arg0)->unk18);
                if (CRUSHER_DATA(arg0)->unk18[2] < -50.0f) {
                    CRUSHER_DATA(arg0)->unk18[0] -= 50.0f;
                    func_80090494(6, CRUSHER_DATA(arg0)->unk18);
                }
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chcrusher_entrypoint_1(void)
{
    return &D_80800C40_chcrusher;
}
void func_80800734_chcrusher(Actor* arg0)
{
    s32 flag;
    Vec3f min;
    Vec3f max;

    flag = flag_getValue(FLAG_4FB_GGM_CRUSHING_SHED_SWITCH_PRESSED);
    if (arg0->unk74_7 == 0x32) {
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, flag, D_80800CA0_chcrusher);
        min = D_80800C88_chcrusher;
        max = D_80800C94_chcrusher;
        func_8008FA94(min.f, max.f);
    }
    switch (arg0->unk70_10) {
        case 1:
            if (flag) {
                func_80101FDC(arg0, 2);
            }
            break;

        case 2:
            if (!flag) {
                func_80101FDC(arg0, 1);
            }
            arg0->rotation[2] += arg0->unk54;
            break;
    }
}

void func_80800838_chcrusher(Actor* arg0)
{
    if (arg0->unk74_7 != 0x32) {
        arg0->unk54 = time_getDelta() * -240.0f;
        arg0->position[1] = 350.0f;
        arg0->rotation[2] += 22.5f;
        arg0->position[2] = -635.0f;
    } else {
        arg0->unk54 = time_getDelta() * 240.0f;
        arg0->position[1] = 100.0f;
        arg0->position[2] = -660.0f;
    }
    arg0->position[0] = -2350.0f;
}

ActorData* chcrusher_entrypoint_2(void)
{
    return &D_80800CC8_chcrusher;
}
void func_808008FC_chcrusher(Actor* arg0)
{
    s32 flag;
    f32 pos[3];

    flag = flag_getValue(FLAG_4FB_GGM_CRUSHING_SHED_SWITCH_PRESSED);
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, flag, D_80800D10_chcrusher);
    switch (arg0->unk70_10) {
        case 1:
            if (flag) {
                func_80101FDC(arg0, 2);
                arg0->unk74_27 = TRUE;
            }
            break;

        case 2:
            if (!flag) {
                func_80101FDC(arg0, 1);
                arg0->unk74_27 = FALSE;
            }
            func_8010D254(pos);
            if (activePlayer_isStable() && pos[0] < 2000.0f && -2300.0f < pos[0] && pos[2] < 0.0f) {
                if (flag_getValue(GGM_CRUSHING_SHED_SPECIFIC_FLAG_0_BELT_CARRYING_BOULDER)) {
                    pos[0] -= 144.0f * time_getDelta();
                } else {
                    pos[0] -= 504.0f * time_getDelta();
                }
                func_800907C0(pos);
            }
            if (flag_getValue(GGM_CRUSHING_SHED_SPECIFIC_FLAG_0_BELT_CARRYING_BOULDER)) {
                func_80101CDC(arg0, 33.0f);
            } else {
                func_80101CDC(arg0, 9.4285717f);
            }
            break;
    }
}

void func_80800A98_chcrusher(Actor* arg0)
{
    ml_vec3f_assign_value(arg0->position, 0.0f, -10.0f, 0.0f);
}

void func_80800ACC_chcrusher(Actor *arg0)
{
}
void func_80800AD4_chcrusher(Actor *arg0)
{
    _chswitch_entrypoint_14(arg0,FLAG_4FB_GGM_CRUSHING_SHED_SWITCH_PRESSED);
}

ActorData* chcrusher_entrypoint_3(void)
{
    return &D_80800D20_chcrusher;
}
ActorData* chcrusher_entrypoint_4(void)
{
    return &D_80800D68_chcrusher;
}
