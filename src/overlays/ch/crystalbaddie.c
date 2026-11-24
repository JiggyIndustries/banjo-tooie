#include "ch/crystalbaddie.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 pad10[4];
    /* 0x14 */ f32 unk14;
} CrystalBaddieData;

typedef struct {
    /* 0x00 */ u8 pad0[6];
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ s32 unkC;
} CrystalBaddieRoute;

#define CRYSTALBADDIE_DATA(a) ((CrystalBaddieData*)(a)->actorData)

void func_808003C4_chcrystalbaddie(Actor* arg0, s32 state);
s32 func_80800424_chcrystalbaddie(Actor* arg0);
void func_808004B4_chcrystalbaddie(Actor* arg0);
void func_808004D4_chcrystalbaddie(Actor* arg0, Unk80132ED0* model);
void func_8080052C_chcrystalbaddie(Actor* arg0);

void func_80800054_chcrystalbaddie(Actor* arg0);
void func_8080038C_chcrystalbaddie(Actor* arg0, GraphicsBuffers* arg1);
void func_80800384_chcrystalbaddie(s32 arg0);
void func_8080000C_chcrystalbaddie(Actor* arg0);
s32 func_808002E0_chcrystalbaddie(Actor* arg0, s32 msg, s32 arg2);

u32 D_80800610_chcrystalbaddie[5] = {0x10000, 0x50000, 0x50000, 0x60000, 0x70000};
u32 D_80800624_chcrystalbaddie[16] = {
    0x0,        0x0,       0x3F19999A, 0x38D0044, 0x3F19999A, 0x38D004A, 0x3F0F5C29, 0x38E0401,
    0x3F19999A, 0x38D0092, 0x0,        0x0,       0x0,        0x0,       0x3F19999A, 0x38D0044};
int D_80800664_chcrystalbaddie[18] = {0x3040426,
                                      0x88F0001,
                                      (u32) &D_80800624_chcrystalbaddie,
                                      (u32) func_80800054_chcrystalbaddie,
                                      (u32) func_80105834,
                                      (u32) func_8080038C_chcrystalbaddie,
                                      0x7D00000,
                                      0x0,
                                      0x0,
                                      0x42840121,
                                      (u32) func_80800384_chcrystalbaddie,
                                      (u32) func_80108ED0,
                                      0x100000,
                                      (u32) func_8080000C_chcrystalbaddie,
                                      (u32) func_80107C2C,
                                      -0x7FCFAFE3,
                                      (u32) func_808002E0_chcrystalbaddie,
                                      (u32) &D_80800610_chcrystalbaddie};
u32 D_808006AC_chcrystalbaddie[4] = {0x1305E9, 0xD018C, 0x1A60016, 0x36B00000};
s32 D_808006BC_chcrystalbaddie[4] = {0x13048D, 0xD00F3, 0x10C0016, 0x6D600000};
s32 D_808006CC_chcrystalbaddie[13] = {0x1D09DD, 0x2D0064, 0xC8000B, 0x1E0028, 0xFFEC0050, 0x220133, 0x1660200, 0x2660015,
    0x1900CC, 0x2B0100, 0x1800000, 0, 0};

ActorData* chcrystalbaddie_entrypoint_0()
{
    return &D_80800664_chcrystalbaddie;
}
void func_8080000C_chcrystalbaddie(Actor* arg0)
{
    _subaddierouteDll_entrypoint_3(arg0, actor_getAdditionalMem(arg0, 0), arg0->position);
    CRYSTALBADDIE_DATA(arg0)->unk14 = 0.0f;
    CRYSTALBADDIE_DATA(arg0)->unkC = 0.0f;
}

void func_80800054_chcrystalbaddie(Actor* arg0)
{
    CrystalBaddieRoute* route;
    f32 joy;

    route = actor_getAdditionalMem(arg0, 0);
    func_8010D254(CRYSTALBADDIE_DATA(arg0)->target);
    timer_reachedZero(&arg0->unk58);
    switch (arg0->unk70_10) {
        case 1:
            if (arg0->unk64_29) {
                func_808003C4_chcrystalbaddie(arg0, 2);
            } else if (func_80800424_chcrystalbaddie(arg0)) {
                func_808003C4_chcrystalbaddie(arg0, 2);
            }
            break;

        case 2:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808006AC_chcrystalbaddie, 0.0f);
            if (func_80101DDC(arg0)) {
                func_808003C4_chcrystalbaddie(arg0, 3);
            }
            break;

        case 3:
            if (arg0->unk64_29) {
                joy = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
                CRYSTALBADDIE_DATA(arg0)->unkC = CRYSTALBADDIE_DATA(arg0)->unk14;
                func_80102BF8(arg0, 0.2f, 8.0f, 500.0f);
                func_8010C3A8(arg0, 0x205015, joy);
            } else {
                if (_subaddierouteDll_entrypoint_4(arg0)) {
                    arg0->unk54 = func_80102D78(arg0, CRYSTALBADDIE_DATA(arg0)->target);
                    _subaddierouteDll_entrypoint_7(arg0, route, arg0->rotation[1], arg0->unk54, 200.0f, 0x5800);
                    route->unkC = route->unk6;
                }
                _subaddierouteDll_entrypoint_5(arg0, route, route->unkC, 0.15f, 8.0f, 200.0f);
                CRYSTALBADDIE_DATA(arg0)->unkC = func_800F15F8(CRYSTALBADDIE_DATA(arg0)->unkC, CRYSTALBADDIE_DATA(arg0)->unk14, time_getDelta() * 400.0f);
                func_8010B990(arg0, 0x305115);
                if (_subaddierouteDll_entrypoint_4(arg0) && rand_percentChance(0.2f)
                    && (!func_8010C9B0(arg0->position, 1200) || !func_8010C500(arg0))) {
                    func_808003C4_chcrystalbaddie(arg0, 4);
                }
            }
            func_808004B4_chcrystalbaddie(arg0);
            break;

        case 4:
            if (func_80101DDC(arg0)) {
                func_808003C4_chcrystalbaddie(arg0, 1);
                arg0->unk58 = 1.4f;
            }
            break;
    }
}

s32 func_808002E0_chcrystalbaddie(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x90:
            func_8080052C_chcrystalbaddie(arg0);
            break;

        case 0x40:
            func_808004D4_chcrystalbaddie(arg0, *(Unk80132ED0**)&arg2);
            break;

        case 2:
            if (!_subaddieDll_entrypoint_3(arg0)) {
                func_80107070(arg0, 1);
            }
            break;

        case EVENT_95_ACTOR_SPAWNED:
            _subaddierouteDll_entrypoint_1(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800384_chcrystalbaddie(s32 arg0) 
{
}

void func_8080038C_chcrystalbaddie(Actor* arg0, GraphicsBuffers* arg1)
{
    func_800DF744(3, 1);
    func_80101870(arg0, arg1);
}

void func_808003C4_chcrystalbaddie(Actor* arg0, s32 state)
{
    func_80102424(arg0, state);
    switch (state) {
        case 1:
            break;

        case 3:
            CRYSTALBADDIE_DATA(arg0)->unk14 = rand_fBounded(400.0f, 450.0f);
            CRYSTALBADDIE_DATA(arg0)->unkC = 0.0f;
            break;
    }
}

s32 func_80800424_chcrystalbaddie(Actor* arg0)
{
    if (arg0->unk58 > 0.0f) {
        return FALSE;
    }
    if (_subaddierouteDll_entrypoint_4(arg0)) {
        if (func_8010C9B0(arg0->position, 1200) && _suchase_entrypoint_1(arg0) && func_8010C500(arg0)) {
            return TRUE;
        }
    }
    return FALSE;
}

void func_808004B4_chcrystalbaddie(Actor* arg0)
{
    func_80105230(arg0, NULL);
}

void func_808004D4_chcrystalbaddie(Actor* arg0, Unk80132ED0* model)
{
    _subaddiejoy_entrypoint_10(arg0, 1.0f, 0.3f);
    _chexploder_entrypoint_4(arg0, &model->unk0->unk4, 4);
    arg0->unk64_24 = FALSE;
}

void func_8080052C_chcrystalbaddie(Actor* arg0)
{
    Actor* exploder;

    exploder = func_80106790(func_80101080());
    _chexploder_entrypoint_12(exploder, 0x14);
    _chexploder_entrypoint_14(exploder, 3);
    _chexploder_entrypoint_9(exploder, 2, 0);
    _chexploder_entrypoint_9(exploder, 3, 2);
    _chexploder_entrypoint_15((s32)exploder, 2, 0.5f);
    func_800BBCB8((f32*)exploder->actorData, (f32*)exploder->actorData, 1.0f, 4, D_808006CC_chcrystalbaddie);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808006BC_chcrystalbaddie);
    if (!func_80107070(arg0, 3)) {
        actor_mark_delete(arg0);
    }
}
