#include "ch/flowerbaddie.h"
#include "ch/newfreezy.h"
#include "core2/actorrespawn.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ f32 unkC;
} FlowerBaddieData;

typedef struct {
    /* 0x00 */ RouteResult unk0;
    /* 0x0C */ s32 unkC;
} FlowerBaddieRoute;

#define FLOWERBADDIE_DATA(a) ((FlowerBaddieData*)(a)->actorData)

void func_808006A0_chflowerbaddie(Actor* arg0);
s32 func_808007F0_chflowerbaddie(Actor* arg0);
void func_80800980_chflowerbaddie(Actor* arg0, f32* frames);
s32 func_808009F0_chflowerbaddie(Actor* arg0, FlowerBaddieRoute* route, f32 arg2);

void func_8080005C_chflowerbaddie(Actor* arg0);
void func_80800610_chflowerbaddie(Actor* arg0, GraphicsBuffers* arg1);
void func_8080000C_chflowerbaddie(Actor* arg0);
s32 func_80800380_chflowerbaddie(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_80800B70_chflowerbaddie[9] = {
    {0.0f, 0, 0},
    {1.9f, ASSET_39D_ANIM_FLOWER_BADDY_IDLE, 1},
    {1.9f, ASSET_39E_ANIM_FLOWER_BADDY_ALERT, 2},
    {0.83f, ASSET_39F_ANIM_FLOWER_BADDY_CHASE, 769},
    {0.75f, ASSET_3A0_ANIM_FLOWER_BADDY_CHASE_EXIT, 2},
    {0.96f, ASSET_3A1_ANIM_FLOWER_BADDY_OW, 2},
    {1.9f, ASSET_39D_ANIM_FLOWER_BADDY_IDLE, 1},
    {0.0f, 0, 0},
    {1.9f, ASSET_39D_ANIM_FLOWER_BADDY_IDLE, 1},
};
Unk80107388Entry D_80800BB8_chflowerbaddie[5] = {{1, 0}, {6, 0}, {6, 0}, {7, 0}, {8, 0}};
FreezyConfig D_80800BCC_chflowerbaddie[6] = {
    {18, 1.5f, 0, -3},
    {1, 1.4f, 2, 3},
    {69, 1.8f, 0, 70},
    {81, 1.8f, 0, 82},
    {77, 1.8f, 0, 78},
    {73, 1.8f, 0, 74},
};
ActorData D_80800C14_chflowerbaddie = {
    MARKER_1A9_FLOWER_BADDY, PROP_46B_FLOWER_BADDY, ASSET_895_MODEL_FLOWER_BADDY, 1, D_80800B70_chflowerbaddie, func_8080005C_chflowerbaddie, func_80105834,
    func_80800610_chflowerbaddie, 0x7D0, 0, 0.6f, 0, 0, {{773, 545}}, NULL, func_80108ED0, 16, 0,
    func_8080000C_chflowerbaddie, actor_new, {{-32734, 21533}}, func_80800380_chflowerbaddie,
    D_80800BB8_chflowerbaddie
};
s16 D_80800C5C_chflowerbaddie[6] = {19, SFX_4D5_UNKNOWN, 13, 243, 268, 0};
Vec2f D_80800C68_chflowerbaddie[3] = {{0.5f, 1.0f}, {0.75f, 0.2f}, {1.0f, 1.0f}};
f32 D_80800C80_chflowerbaddie[5] = {0.56f, 0.68f, 0.79f, 0.89f, -1.0f};
f32 D_80800C94_chflowerbaddie[5] = {0.0f, 0.25f, 0.5f, 0.75f, -1.0f};
Vec2f D_80800CA8_chflowerbaddie[3] = {{0.0f, 1.0f}, {0.5f, 0.2f}, {1.0f, 1.0f}};
s16 D_80800CC0_chflowerbaddie[6] = {19, SFX_484_SWOOSH, 13, 243, 268, 0};
s16 D_80800CCC_chflowerbaddie[18] = {29, ASSET_9DD_SPRITE_SMOKE_1, 34, 384, 512, 512, 640, 21, 0, 153, 25, 0, 7, 45, 50, 100, 0, 0};
s16 D_80800CF0_chflowerbaddie[10] = {43, 358, 409, 14, 30, 60, 32, -128, -66, 0};
s16 D_80800D04_chflowerbaddie[10] = {43, 409, 460, 14, 60, 100, 32, -32576, -66, 0};
s16 D_80800D18_chflowerbaddie[8] = {43, 307, 358, 32, -1, 16608, 0, 0};
s16 D_80800D28_chflowerbaddie[12] = {774, 19, SFX_3FF_CLAW_SWIPE, 13, 294, 320, 22, 15000, 3, 0, 0, 0};

ActorData* chflowerbaddie_entrypoint_0(void)
{
    return &D_80800C14_chflowerbaddie;
}
void func_8080000C_chflowerbaddie(Actor* arg0)
{
    _subaddierouteDll_entrypoint_3(arg0, actor_getAdditionalMem(arg0, 0), arg0->position);
    FLOWERBADDIE_DATA(arg0)->unkC = 600.0f;
    arg0->unk64_20 = FALSE;
}

void func_8080005C_chflowerbaddie(Actor* arg0)
{
    FlowerBaddieRoute* route;

    route = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk78_2) {
        return;
    }
    func_8010D254(FLOWERBADDIE_DATA(arg0)->target);
    timer_reachedZero(&arg0->unk58);
    switch (arg0->unk70_10) {
        case 1:
            if (func_808007F0_chflowerbaddie(arg0)) {
                func_80102424(arg0, 2);
            }
            break;

        case 2:
            if (func_80101F24(arg0) > 0.1f) {
                arg0->unk64_20 = TRUE;
            } else {
                arg0->unk64_20 = FALSE;
            }
            func_80800980_chflowerbaddie(arg0, D_80800C80_chflowerbaddie);
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800C5C_chflowerbaddie, 0.15f);
            if (func_80101F24(arg0) > 0.5f) {
                if (!func_808009F0_chflowerbaddie(arg0, route, func_800F3780(func_80101F24(arg0), D_80800C68_chflowerbaddie, 3))) {
                    break;
                }
            } else {
                if (arg0->unk64_29) {
                    _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
                } else {
                    arg0->unk54 = func_80102D78(arg0, FLOWERBADDIE_DATA(arg0)->target);
                }
                func_80102B2C(arg0, time_getDelta() * 120.0f);
            }
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 3);
            }
            break;

        case 3:
            func_80800980_chflowerbaddie(arg0, D_80800C94_chflowerbaddie);
            if (arg0->unk58 > 0.0f) {
                break;
            }
            func_808009F0_chflowerbaddie(arg0, route, func_800F3780(func_80101F24(arg0), D_80800CA8_chflowerbaddie, 3));
            break;

        case 4:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800C5C_chflowerbaddie, 0.08f);
            if (func_80101F24(arg0) > 0.7f) {
                arg0->unk64_20 = FALSE;
            } else {
                arg0->unk64_20 = TRUE;
            }
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 1);
            }
            break;

        case 5:
            if (func_80101DDC(arg0)) {
                if (!func_808007F0_chflowerbaddie(arg0)) {
                    func_80102424(arg0, arg0->unk64_20 ? 4 : 1);
                } else {
                    func_80102424(arg0, arg0->unk64_20 ? 3 : 2);
                }
            }
            break;
    }
}

s32 func_80800380_chflowerbaddie(Actor* arg0, s32 msg, s32 arg2)
{
    s32 i;
    s16 ids[18];
    Actor* exploder;
    Unk80132ED0* other;
    f32 pos[3];

    switch (msg) {
        case EVENT_3E_ACTOR_TOUCHED:
            arg0->unk58 = 1.0f;
            break;

        case EVENT_3F_ACTOR_HIT:
            if (arg0->unk70_10 != 5 && !arg0->unk78_2) {
                _subaddieaudioloop_entrypoint_2(arg0);
                func_80102424(arg0, 5);
                arg0->unk58 = 1.0f;
            }
            break;

        case EVENT_40_ACTOR_KILLED:
            other = *(Unk80132ED0**)&arg2;
            _chexploder_entrypoint_4(arg0, &other->unk0->unk4, 4);
            _subaddieaudioloop_entrypoint_2(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800CC0_chflowerbaddie);
            break;

        case EVENT_90_EXPLODER_CREATED:
            exploder = actorList_getFromMarker(event_getPointer());
            for (i = 0x44; i < 0x53; i++) {
                ids[i - 0x44] = i;
            }
            ids[i++ - 0x44] = 0x5B;
            ids[i++ - 0x44] = 0x5C;
            ids[i - 0x44] = -1;
            _chexploder_entrypoint_9(exploder, 2, 0);
            _chexploder_entrypoint_9(exploder, 3, 0);
            _chexploder_entrypoint_9(exploder, 4, 1);
            _chexploder_entrypoint_9(exploder, 5, 2);
            _chexploder_entrypoint_9(exploder, 6, 1);
            _chexploder_entrypoint_10(exploder, ids);
            _chexploder_entrypoint_6(exploder, 600.0f, 800.0f);
            _chexploder_entrypoint_7(exploder, -800.0f, -600.0f);
            _chexploder_entrypoint_8(exploder, 80.0f, 160.0f);
            func_808006A0_chflowerbaddie(arg0);
            if (!func_80107070(arg0, 3)) {
                actor_mark_delete(arg0);
            }
            break;

        case EVENT_95_ACTOR_SPAWNED:
            _subaddierouteDll_entrypoint_1(arg0);
            break;

        case EVENT_38_GET_FREEZY_CONFIG:
            event_setPointer(D_80800BCC_chflowerbaddie);
            return 6;

        case EVENT_97_EVIL_SPIRIT_ATTACH_POINT:
            ml_vec3f_assign_value(pos, 0.0f, 300.0f, 0.0f);
            event_setVec3(pos);
            break;

        case EVENT_02_EVIL_SPIRIT_RELEASE:
            if (!_subaddieDll_entrypoint_3(arg0)) {
                func_80107070(arg0, 1);
                arg0->unk64_20 = FALSE;
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800610_chflowerbaddie(Actor* arg0, GraphicsBuffers* arg1)
{
    modelRender_setAppendageVisibility(3, arg0->unk64_20 ? 1 : 0);
    modelRender_setAppendageVisibility(4, arg0->unk64_20 ? 2 : 1);
    modelRender_setAppendageVisibility(5, 1);
    modelRender_setAppendageVisibility(6, 0);
    actor_draw(arg0, arg1);
}

void func_808006A0_chflowerbaddie(Actor* arg0)
{
    f32 pos[3];
    Emitter *fx;

    func_80103DFC(arg0, pos);
    fx = func_800B53A4(1);
    func_800BABB8(fx, pos, pos, arg0->scale, D_80800CCC_chflowerbaddie);
    func_800BABB8(fx, pos, pos, arg0->scale, D_80800D18_chflowerbaddie);
    func_800BA22C(fx, 1);
    fx = func_800B53A4(2);
    func_800BABB8(fx, pos, pos, arg0->scale, D_80800CCC_chflowerbaddie);
    func_800BABB8(fx, pos, pos, arg0->scale, D_80800CF0_chflowerbaddie);
    func_800BA22C(fx, 2);
    fx = func_800B53A4(4);
    func_800BABB8(fx, pos, pos, arg0->scale, D_80800CCC_chflowerbaddie);
    func_800BABB8(fx, pos, pos, arg0->scale, D_80800D04_chflowerbaddie);
    func_800BA22C(fx, 4);
    arg0->unk64_20 = FALSE;
}

s32 func_808007F0_chflowerbaddie(Actor* arg0)
{
    if (arg0->unk58 > 0.0f) {
        return FALSE;
    }
    if (arg0->unk64_29) {
        return TRUE;
    }
    if (func_801072A8(arg0)) {
        return FALSE;
    }
    if (!_subaddierouteDll_entrypoint_4(arg0)) {
        return FALSE;
    }
    if (!func_8010C9FC(arg0->position, 1000, 500, -50)) {
        return FALSE;
    }
    if (!func_8010C668(arg0, arg0->position, 1000.0f, -200.0f)) {
        return FALSE;
    }
    return _suchase_entrypoint_0() == arg0->unk0;
}

s32 func_808008D4_chflowerbaddie(Actor* arg0)
{
    if (arg0->unk64_29) {
        return FALSE;
    }
    if (!_subaddierouteDll_entrypoint_4(arg0)) {
        return FALSE;
    }
    if (!func_8010C9FC(arg0->position, 1000, 500, -50)) {
        return TRUE;
    }
    if (!func_8010C668(arg0, arg0->position, 1000.0f, -200.0f)) {
        return TRUE;
    }
    return _suchase_entrypoint_0() != arg0->unk0;
}

void func_80800980_chflowerbaddie(Actor* arg0, f32* frames)
{
    if (func_80101E4C(arg0, frames)) {
        if (arg0->unk5F == 0) {
            arg0->unk5F = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
            sfxsource_runCommandList(arg0->unk5F, arg0->position, D_80800D28_chflowerbaddie);
        }
        func_800C3BDC(arg0->unk5F);
    }
}

s32 func_808009F0_chflowerbaddie(Actor* arg0, FlowerBaddieRoute* route, f32 arg2)
{
    f32 dt;
    f32 joy;

    dt = time_getDelta();
    if (arg0->unk64_29) {
        joy = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
        func_80102B2C(arg0, dt * 120.0f);
        func_8010C3A8(arg0, 0x205025, joy * arg2);
    } else {
        if (_subaddierouteDll_entrypoint_4(arg0)) {
            arg0->unk54 = func_80102D78(arg0, FLOWERBADDIE_DATA(arg0)->target);
            _subaddierouteDll_entrypoint_7(arg0, &route->unk0, arg0->rotation[1], arg0->unk54, 350.0f, 0x5000);
            route->unkC = route->unk0.flags;
        }
        func_80102B2C(arg0, dt * 120.0f);
        func_8010C3A8(arg0, 0x5325, arg2);
    }
    if (func_808008D4_chflowerbaddie(arg0)) {
        _subaddieaudioloop_entrypoint_2(arg0);
        func_80102424(arg0, 4);
        return FALSE;
    }
    return TRUE;
}
