#include "ch/weather.h"

typedef struct {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s32 (*check)(Actor*);
} WeatherEntry;

s32 func_80800000_chweather(Actor* arg0);
s32 func_8080000C_chweather(Actor* arg0);
s32 func_80800050_chweather(Actor* arg0);
s32 func_80800094_chweather(Actor* arg0);
void func_808002A8_chweather(Actor* arg0);
s32 func_808003BC_chweather(Actor* arg0, s32 msg, s32 arg2);
void func_8080035C_chweather(Actor* arg0);
void func_8080038C_chweather(Actor* arg0);

WeatherEntry D_80800410_chweather[6] = {{3, 1, func_80800000_chweather}, {3, 0, func_8080000C_chweather}, {4, 1, func_80800000_chweather},
    {4, 0, func_80800050_chweather}, {5, 1, func_80800000_chweather}, {5, 0, func_80800094_chweather}};
ActorData D_80800440_chweather = {MARKER_1C1_WEATHER, PROP_204_WEATHER_LEAVES, 0, 1, NULL, func_808002A8_chweather, NULL, func_8010A730, 0, 0, 0.0f,
    0, 0, {{0, 320}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768, 1538}}, func_808003BC_chweather,
    NULL};
ActorData D_80800488_chweather = {MARKER_1C1_WEATHER, PROP_205_WEATHER_LEAVES_AREA, 0, 1, NULL, func_808002A8_chweather, NULL, func_8010A730, 0, 0, 0.0f,
    0, 0, {{0, 320}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768, 1538}}, func_808003BC_chweather,
    NULL};
ActorData D_808004D0_chweather = {MARKER_1C1_WEATHER, PROP_206_WEATHER_RAIN, 0, 1, NULL, func_808002A8_chweather, NULL, func_8010A730, 0, 0, 0.0f,
    0, 0, {{0, 320}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768, 1538}}, func_808003BC_chweather,
    NULL};
ActorData D_80800518_chweather = {MARKER_1C1_WEATHER, PROP_207_WEATHER_RAIN_AREA, 0, 1, NULL, func_808002A8_chweather, NULL, func_8010A730, 0, 0, 0.0f,
    0, 0, {{0, 320}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768, 1538}}, func_808003BC_chweather,
    NULL};
ActorData D_80800560_chweather = {MARKER_1C1_WEATHER, PROP_208_WEATHER_SNOW, 0, 1, NULL, func_808002A8_chweather, NULL, func_8010A730, 0, 0, 0.0f,
    0, 0, {{0, 320}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768, 1538}}, func_808003BC_chweather,
    NULL};
ActorData D_808005A8_chweather = {MARKER_1C1_WEATHER, PROP_209_WEATHER_SNOW_AREA, 0, 1, NULL, func_808002A8_chweather, NULL, func_8010A730, 0, 0, 0.0f,
    0, 0, {{0, 320}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768, 1538}}, func_808003BC_chweather,
    NULL};
ActorData D_808005F0_chweather = {MARKER_1C1_WEATHER, PROP_20A_WEATHER_START_ZONE, 0, 1, NULL, func_8080035C_chweather, NULL, func_8010A730, 0, 0, 0.0f,
    0, 0, {{0, 1}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768, 1538}}, func_808003BC_chweather,
    NULL};
ActorData D_80800638_chweather = {MARKER_1C1_WEATHER, PROP_20B_WEATHER_STOP_ZONE, 0, 1, NULL, func_8080038C_chweather, NULL, func_8010A730, 0, 0, 0.0f,
    0, 0, {{0, 1}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768, 1538}}, func_808003BC_chweather,
    NULL};

s32 func_80800000_chweather(Actor* arg0)
{
    return TRUE;
}

s32 func_8080000C_chweather(Actor* arg0)
{
    f32 pos[3];

    func_8010D254(pos);
    return pos[2] < -1700.0f;
}

s32 func_80800050_chweather(Actor* arg0)
{
    f32 pos[3];

    func_8010D254(pos);
    return pos[2] > 1700.0f;
}

s32 func_80800094_chweather(Actor* arg0)
{
    f32 pos[3];

    func_8010D254(pos);
    return pos[0] > 1700.0f;
}

ActorData* chweather_entrypoint_0(void)
{
    return &D_80800440_chweather;
}
ActorData* chweather_entrypoint_1(void)
{
    return &D_80800488_chweather;
}
ActorData* chweather_entrypoint_2(void)
{
    return &D_808004D0_chweather;
}
ActorData* chweather_entrypoint_3(void)
{
    return &D_80800518_chweather;
}
ActorData* chweather_entrypoint_4(void)
{
    return &D_80800560_chweather;
}
ActorData* chweather_entrypoint_5(void)
{
    return &D_808005A8_chweather;
}
ActorData* chweather_entrypoint_6(void)
{
    return &D_808005F0_chweather;
}
ActorData* chweather_entrypoint_7(void)
{
    return &D_80800638_chweather;
}
void func_80800138_chweather(Actor* arg0, s32 state)
{
    FxRain *rain;
    WeatherEntry* entry;

    if (state == 3) {
        _fxleaves_entrypoint_5(func_800B7C10());
    }
    if (arg0->unk70_10 == 3) {
        _fxleaves_entrypoint_6(func_800B7C10());
    }
    if (state == 4) {
        rain = func_800B7C54();
        entry = D_80800410_chweather + (arg0->unk6C_9 - 0x204);
        _fxrain_entrypoint_7(rain);
        if (entry->unk2 != 0) {
            _fxrain_entrypoint_6(rain, 5.0f, 30.0f, 5.0f, 30.0f);
        }
    }
    if (arg0->unk70_10 == 4) {
        _fxrain_entrypoint_8(func_800B7C54());
    }
    if (state == 5) {
        func_800B7CA4();
        func_800B90C8();
    }
    if (arg0->unk70_10 == 5) {
        func_800B7CA4();
        func_800B90E8();
    }
    arg0->unk70_10 = state;
}

void func_808002A8_chweather(Actor* arg0)
{
    WeatherEntry* entry;

    entry = D_80800410_chweather + (arg0->unk6C_9 - 0x204);
    if (arg0->unk70_10 == 2) {
        if (entry->check(arg0)) {
            func_80800138_chweather(arg0, entry->state);
        }
    }
    if (arg0->unk70_10 != 2) {
        if (!entry->check(arg0)) {
            func_80800138_chweather(arg0, 2);
        }
    }
}

void func_8080035C_chweather(Actor* arg0)
{
    if (func_8010C500(arg0)) {
        func_800B7D28();
    }
}

void func_8080038C_chweather(Actor* arg0)
{
    if (func_8010C500(arg0)) {
        func_800B7DC8();
    }
}

s32 func_808003BC_chweather(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_95_ACTOR_SPAWNED) {
        func_80800138_chweather(arg0, 2);
        return TRUE;
    }
    return FALSE;
}
