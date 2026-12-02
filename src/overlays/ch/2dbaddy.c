#include "ch/2dbaddy.h"
#include "ch/newfreezy.h"
#include "core2/actorrespawn.h"

#define BADDY_DATA(a) ((Ch2dBaddyData*)(a)->actorData)

s32 func_808003C4_ch2dbaddy(Actor* arg0);
s32 func_8080041C_ch2dbaddy(Actor* arg0);
s32 func_80800468_ch2dbaddy(Actor* arg0);
void func_808004A8_ch2dbaddy(Actor* arg0);
void func_808004F4_ch2dbaddy(Actor* arg0);
s32 func_80800564_ch2dbaddy(Actor* arg0, s32 arg1, s32 arg2);
void func_80800700_ch2dbaddy(Actor* arg0, s32 state);
void func_80800820_ch2dbaddy(Actor* arg0);
void func_80800850_ch2dbaddy(Actor* arg0);

extern void _sucoaster_entrypoint_1(Actor *);
extern CallbackTable *_sucoasterhit_entrypoint_0(void);

void func_808000A0_ch2dbaddy(Actor* arg0);
void func_8080000C_ch2dbaddy(Actor* arg0);
s32 func_808002A8_ch2dbaddy(Actor* arg0, s32 msg, s32 arg2);

Unk80107388Entry D_80800970_ch2dbaddy[5] = {{19, 1}, {14, 1}, {13, 1}, {16, 1}, {19, 3}};
ActorAnimation D_80800984_ch2dbaddy[23] = {
    {0.0f, 0, 0},
    {5.2f, ASSET_380_ANIM_2D_BADDY_IDLE, 1},
    {5.2f, ASSET_380_ANIM_2D_BADDY_IDLE, 1},
    {1.0f, ASSET_37C_ANIM_2D_BADDY_WALK, 1},
    {1.0f, ASSET_37C_ANIM_2D_BADDY_WALK, 1},
    {1.0f, ASSET_37C_ANIM_2D_BADDY_WALK, 1},
    {1.0f, ASSET_37C_ANIM_2D_BADDY_WALK, 1},
    {0.0f, 0, 0},
    {1.0f, ASSET_37C_ANIM_2D_BADDY_WALK, 1},
    {0.71f, ASSET_37D_ANIM_2D_BADDY_ATTACK, 2},
    {1.0f, ASSET_37C_ANIM_2D_BADDY_WALK, 1},
    {0.5f, ASSET_37F_ANIM_2D_BADDY_OW, 2},
    {1.4f, ASSET_1EA_ANIM_DIGGER_GROUND_DIE_SHARED, 2},
    {1.4f, ASSET_1EA_ANIM_DIGGER_GROUND_DIE_SHARED, 132},
    {5.2f, ASSET_380_ANIM_2D_BADDY_IDLE, 1},
    {1.0f, ASSET_37C_ANIM_2D_BADDY_WALK, 32},
    {0.0f, 0, 0},
    {1.25f, ASSET_37B_ANIM_2D_BADDY_APPEAR, 68},
    {1.0f, ASSET_37C_ANIM_2D_BADDY_WALK, 1},
    {1.25f, ASSET_37B_ANIM_2D_BADDY_APPEAR, 68},
    {1.25f, ASSET_37B_ANIM_2D_BADDY_APPEAR, 2},
    {1.0f, ASSET_37C_ANIM_2D_BADDY_WALK, 1},
    {1.12f, ASSET_37E_ANIM_2D_BADDY_HIDE, 2},
};
FreezyConfig D_80800A3C_ch2dbaddy[8] = {
    {18, 3.6f, 0, 19},
    {28, 1.8f, 0, 30},
    {14, 1.8f, 0, 16},
    {43, 2.2f, 0, 30},
    {42, 2.2f, 0, 16},
    {26, 2.2f, 2, 24},
    {12, 2.2f, 2, 10},
    {70, 3.8f, 2, 68},
};
ActorData D_80800A9C_ch2dbaddy = {
    MARKER_2F7_2D_BADDY, PROP_464_2D_BADDY, 0, 19, D_80800984_ch2dbaddy, func_808000A0_ch2dbaddy, func_80105834,
    _sucoaster_entrypoint_20, 0xBB8, 0, 0.0f, 0, 0, {{17159, 809}}, _sucoaster_entrypoint_1,
    _sucoasterhit_entrypoint_0, 0, 0, func_8080000C_ch2dbaddy, actor_new, {{-31694, 21533}},
    func_808002A8_ch2dbaddy, D_80800970_ch2dbaddy
};
s16 D_80800AE4_ch2dbaddy[8] = {19, SFX_520_UNKNOWN, 13, 243, 268, 24, 0, 0};
s16 D_80800AF4_ch2dbaddy[6] = {19, SFX_5EC_UNKNOWN, 13, 243, 268, 0};
s16 D_80800B00_ch2dbaddy[8] = {ASSET_818_MODEL_2D_BADDY_1, ASSET_819_MODEL_2D_BADDY_2, ASSET_81A_MODEL_2D_BADDY_3, 0, 0, 0, 0, 0};

ActorData* ch2dbaddy_entrypoint_0(void)
{
    return &D_80800A9C_ch2dbaddy;
}

void func_8080000C_ch2dbaddy(Actor* arg0)
{
    Ch2dBaddyCoaster* coaster;

    if (_sucoaster_entrypoint_0(arg0, 0xA)) {
        func_8010A3E8(arg0, 0.55f);
        func_80102FDC(arg0, arg0->scale * 0.6f);
        coaster = _sucoaster_entrypoint_3(arg0);
        func_80800850_ch2dbaddy(arg0);
        ml_vec3f_to_vec3s(coaster->position, arg0->position);
        arg0->unk64_16 = FALSE;
        actor_disableCollision(arg0);
    }
}

void func_808000A0_ch2dbaddy(Actor* arg0)
{
    f32 position[3];

    _sucoaster_update(arg0);
    if (arg0->unk7A_2) {
        return;
    }
    switch (arg0->unk70_10) {
        case 2:
        case 3:
        case 8:
            if (func_80800468_ch2dbaddy(arg0)) {
                _sucoaster_entrypoint_10(arg0, 0x16);
                BADDY_DATA(arg0)->unkC = 0.0f;
            }
            break;

        case 0x13:
            _sucoaster_entrypoint_19(arg0);
            if (func_8080041C_ch2dbaddy(arg0)) {
                func_80800700_ch2dbaddy(arg0, 0x14);
            }
            break;

        case 0x14:
            func_80800820_ch2dbaddy(arg0);
            arg0->unk54 = func_8010CD28(arg0);
            func_80102BF8(arg0, 0.2f, 60.0f, 300.0f);
            actor_setCollision(arg0, arg0->unk64_20);
            arg0->unk64_20 = TRUE;
            if (func_80101DDC(arg0)) {
                _sucoaster_entrypoint_10(arg0, arg0->unk64_29 ? 2 : 8);
            }
            break;

        case 0x16:
            _sucoaster_entrypoint_19(arg0);
            if (func_80101F24(arg0) > 0.6f) {
                actor_disableCollision(arg0);
            }
            if (func_80101DDC(arg0)) {
                func_80800700_ch2dbaddy(arg0, 0x13);
            }
            break;

        case 0x15:
            _sucoaster_entrypoint_19(arg0);
            if (!_sucoaster_entrypoint_13(arg0)) {
                if (func_808003C4_ch2dbaddy(arg0)) {
                    _sucoaster_entrypoint_10(arg0, 0x16);
                    BADDY_DATA(arg0)->unkC = 0.0f;
                    break;
                }
                if (_subaddierouteDll_entrypoint_4(arg0)) {
                    ml_vec3s_to_vec3f(position, _sucoaster_entrypoint_3(arg0));
                    arg0->unk54 = func_80102D78(arg0, position);
                }
            }
            _sucoaster_entrypoint_7(arg0, 0x5802, 30.0f);
            break;
    }
}

s32 func_808002A8_ch2dbaddy(Actor* arg0, s32 msg, s32 arg2)
{
    Ch2dBaddyCoaster* coaster;
    s32 ret;

    switch (msg) {
        case EVENT_01_EVIL_SPIRIT_POSSESS:
        case EVENT_02_EVIL_SPIRIT_RELEASE:
            ret = _sucoaster_eventHandler(arg0, msg, arg2);
            if (!arg0->unk7A_2) {
                if (arg0->unk64_29) {
                    func_808004A8_ch2dbaddy(arg0);
                } else {
                    func_808004F4_ch2dbaddy(arg0);
                }
                return TRUE;
            }
            break;

        case EVENT_42_COASTER_STATE_REQUEST:
            ret = func_80800564_ch2dbaddy(arg0, ((s16*)&arg2)[0], ((u8*)&arg2)[2]);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            coaster = _sucoaster_entrypoint_3(arg0);
            func_801032B0(arg0, coaster->unk6, 0);
            ret = _sucoaster_eventHandler(arg0, msg, arg2);
            break;

        case EVENT_38_GET_FREEZY_CONFIG:
            event_setPointer(D_80800A3C_ch2dbaddy);
            return 8;

        default:
            ret = _sucoaster_eventHandler(arg0, msg, arg2);
            break;
    }
    return ret;
}

s32 func_808003C4_ch2dbaddy(Actor* arg0)
{
    f32 position[3];

    ml_vec3s_to_vec3f(position, _sucoaster_entrypoint_3(arg0));
    return ml_vec3f_horizontal_distance_squared_zero_likely(arg0->position, position) < 10000.0f;
}

s32 func_8080041C_ch2dbaddy(Actor* arg0)
{
    if (arg0->unk64_29) {
        return _subaddiejoy_entrypoint_6(arg0, 0) == 1;
    }
    return _sucoaster_entrypoint_13(arg0) == 1;
}

s32 func_80800468_ch2dbaddy(Actor* arg0)
{
    if (arg0->unk64_29) {
        return _subaddiejoy_entrypoint_6(arg0, 0) == 1;
    }
    return FALSE;
}

void func_808004A8_ch2dbaddy(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 0x15:
            _sucoaster_entrypoint_10(arg0, 3);
            break;

        case 0x13:
            func_80800700_ch2dbaddy(arg0, 0x14);
            break;
    }
}

void func_808004F4_ch2dbaddy(Actor* arg0)
{
    s32 state;

    switch (arg0->unk70_10) {
        case 2:
        case 3:
        case 8:
            state = _subaddieDll_entrypoint_3(arg0) ? 0x15 : 0xE;
            _sucoaster_entrypoint_6(arg0, 200.0f);
            _sucoaster_entrypoint_10(arg0, state);
            break;
    }
}

s32 func_80800564_ch2dbaddy(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg2) {
        case 0:
            if (arg0->unk70_10 == 0x13) {
                return FALSE;
            }
            switch (arg1) {
                case 2:
                case 3:
                    func_80800700_ch2dbaddy(arg0, 0x15);
                    return FALSE;

                case 4:
                    func_80800700_ch2dbaddy(arg0, 0x15);
                    return FALSE;

                case 5:
                case 8:
                case 9:
                case 0x12:
                    return TRUE;

                case 7:
                    _sucoaster_entrypoint_10(arg0, 8);
                    return FALSE;
            }
            break;

        case 2:
        case 7:
            func_80800700_ch2dbaddy(arg0, 0x15);
            return FALSE;

        case 3:
            arg0->unk6C_0 = time_secondsToFrames(2.0f);
            func_8010297C(arg0, arg0->unk54, 70.0f, 120.0f);
            if (arg0->unk70_10 == 8) {
                func_80800700_ch2dbaddy(arg0, 0x15);
            }
            return FALSE;

        case 4:
            if (arg0->unk70_10 != 0x13) {
                return TRUE;
            }
            break;

        case 1:
        case 6:
            return TRUE;

        case 5:
            func_80800700_ch2dbaddy(arg0, 0xC);
            return FALSE;

        case 8:
            if (arg1 == 0x11) {
                func_801020DC(arg0, 0);
            }
            return TRUE;

        case 9:
            if (arg0->unk64_29) {
                _sucoaster_entrypoint_10(arg0, 2);
                return FALSE;
            }
            return TRUE;
    }
    return FALSE;
}

void func_80800700_ch2dbaddy(Actor* arg0, s32 state)
{
    Ch2dBaddyCoaster* coaster;

    coaster = _sucoaster_entrypoint_3(arg0);
    switch (state) {
        case 0xC:
            actor_disableCollision(arg0);
            _sucoaster_entrypoint_10(arg0, state);
            break;

        case 0x15:
            _sucoaster_entrypoint_10(arg0, state);
            _sucoaster_entrypoint_6(arg0, 200.0f);
            break;

        case 0x13:
            _sucoaster_entrypoint_10(arg0, state);
            actor_disableCollision(arg0);
            if (!arg0->unk64_29) {
                func_80800850_ch2dbaddy(arg0);
                func_801032B0(arg0, coaster->unk6, 0);
            }
            arg0->unk64_16 = FALSE;
            break;

        case 0x14:
            _sucoaster_entrypoint_10(arg0, state);
            arg0->unk64_16 = TRUE;
            arg0->unk64_20 = FALSE;
            actor_disableCollision(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800AE4_ch2dbaddy);
            break;
    }
}

void func_80800820_ch2dbaddy(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800AF4_ch2dbaddy, 0.1f);
}

void func_80800850_ch2dbaddy(Actor* arg0)
{
    Ch2dBaddyCoaster* coaster;

    coaster = _sucoaster_entrypoint_3(arg0);
    coaster->unk6 = D_80800B00_ch2dbaddy[rand_iBounded(0, 3)];
}
