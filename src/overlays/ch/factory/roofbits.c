#include "ch/factory/roofbits.h"
#include "ch/switch.h"

typedef struct {
    /* 0x18 */ u8 pad18[0x10];
    /* 0x28 */ f32 scale[3];
} RoofBitsData;

#define ROOFBITS_DATA(a) ((RoofBitsData*)(a)->actorData)

void func_808000D4_chfactoryroofbits(Actor* arg0);
s32 func_8080015C_chfactoryroofbits(s32 arg0);

extern ActorAnimation D_8011A248[];

void func_80800000_chfactoryroofbits(Actor* arg0);
s32 func_8080003C_chfactoryroofbits(Actor* arg0, s32 msg, s32 arg2);
void func_808005DC_chfactoryroofbits(Actor* arg0, GraphicsBuffers* arg1);
void func_808003C4_chfactoryroofbits(Actor* arg0);
s32 func_80800414_chfactoryroofbits(Actor* arg0, s32 msg, s32 arg2);
void func_80800624_chfactoryroofbits(Actor* arg0);
void func_808006E8_chfactoryroofbits(Actor *arg0);
s32 func_80800708_chfactoryroofbits(Actor* arg0, s32 msg, s32 arg2);
void func_808007B8_chfactoryroofbits(Actor *arg0);
s32 func_808007E4_chfactoryroofbits(Actor* arg0, s32 msg, s32 arg2);
void func_80800840_chfactoryroofbits(Actor* arg0);
s32 func_80800890_chfactoryroofbits(Actor* arg0, s32 msg, s32 arg2);

s16 D_80800920_chfactoryroofbits[36] = {
    1296, 29, ASSET_9DD_SPRITE_SMOKE_1, 43, 1536, 2048, 34, 512, 640, 1536, 2048, 21, 0, 38, 25, 0, 7, 44, -20, 20,
    -20, 20, 40, 20, 32, 24672, 24704, 10, -20, -50, -20, 20, 50, 20, 1306, 0
};
s16 D_80800968_chfactoryroofbits[6] = {19, SFX_4A0_METAL_BREAK, 22, 28000, 0, 0};
ActorData D_80800974_chfactoryroofbits = {MARKER_123_GI_ROOF_BREAKABLE, PROP_28B_GI_ROOF_BREAKABLE, ASSET_710_MODEL_GI_ROOF_BREAKABLE, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f,
    FLAG_196_GI_OUTSIDE_ROOF_BREAKABLE_BROKEN, 0, {{0, 3072}}, NULL, func_80108ED0, 0, 0, func_80800000_chfactoryroofbits,
    actor_new, {{-32768, 11264}}, func_8080003C_chfactoryroofbits, NULL};
s16 D_808009BC_chfactoryroofbits[32] = {
    29, ASSET_70F_MODEL_GI_OUTSIDE_WINDOW_DEBRIS, 22, 4096, 43, 1024, 1536, 27, -400, -400, 34, 102, 128, 102, 128, 39, -400, -400,
    400, 400, 10, -75, 15, -75, 75, 50, 75, 21, 0, 204, 0, 0
};
s16 D_808009FC_chfactoryroofbits[6] = {19, SFX_48D_GLASS_BREAKING_7, 22, 28000, 0, 0};
ActorData D_80800A08_chfactoryroofbits = {MARKER_135_GI_OUTSIDE_BREAKABLE, PROP_3F2_GI_OUTSIDE_BREAKABLE, ASSET_70E_MODEL_GI_OUTSIDE_WINDOW, 1, NULL, func_80102EC0, func_80105834, func_808005DC_chfactoryroofbits,
    0, 0, 0.0f, 0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_808003C4_chfactoryroofbits,
    actor_new, {{-32768, 11264}}, func_80800414_chfactoryroofbits, NULL};
ActorData D_80800A50_chfactoryroofbits = {MARKER_0AC_DOOR, PROP_3F3_GI_OUTSIDE_SWITCH_DOOR, ASSET_70D_MODEL_GI_OUTSIDE_SWITCH_DOOR, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 3076}}, NULL, NULL, 0, 0, func_80800624_chfactoryroofbits,
    actor_new, {{-32768, 9218}}, _chdoor_eventHandler, NULL};

void func_80800000_chfactoryroofbits(Actor* arg0)
{
    ml_vec3f_assign_value(arg0->position, -1124.0f, 9002.0f, 1596.0f);
}

s32 func_8080003C_chfactoryroofbits(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];

    if (msg == EVENT_40_ACTOR_KILLED) {
        ml_vec3f_copy(pos, arg0->position);
        ml_translateAngleDist(pos, arg0->rotation[1], -150.0f);
        pos[1] -= 50.0f;
        _chexploder_entrypoint_3(arg0, pos, 0xC);
        return TRUE;
    }
    if (msg == EVENT_90_EXPLODER_CREATED) {
        func_808000D4_chfactoryroofbits(arg0);
        return TRUE;
    }
    return FALSE;
}

void func_808000D4_chfactoryroofbits(Actor* arg0)
{
    _chexploder_entrypoint_6(actorList_getFromMarker(event_getPointer()), 600.0f, 800.0f);
    flag_setValueTrue(FLAG_196_GI_OUTSIDE_ROOF_BREAKABLE_BROKEN);
    func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800920_chfactoryroofbits);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800968_chfactoryroofbits);
}

ActorData* chfactoryroofbits_entrypoint_0(void)
{
    return &D_80800974_chfactoryroofbits;
}
s32 func_8080015C_chfactoryroofbits(s32 arg0)
{
    switch (arg0) {
        case 0x4B:
            return FLAG_197_GI_OUTSIDE_WINDOW_1_BROKEN;

        case 0x4C:
            return FLAG_198_GI_OUTSIDE_WINDOW_2_BROKEN;

        case 0x4D:
            return FLAG_199_GI_OUTSIDE_WINDOW_3_BROKEN;

        case 0x4E:
            return FLAG_19A_GI_OUTSIDE_WINDOW_4_BROKEN;

        case 0xE:
            return FLAG_19B_GI_OUTSIDE_WINDOW_5_BROKEN;
    }
    return 0;
}

s32 func_808001C0_chfactoryroofbits(s32 arg0, f32* pos, f32* scale, f32* rot)
{
    switch (arg0) {
        case 0x4B:
            ml_vec3f_assign_value(pos, -1397.0f, 8063.0f, -632.0f);
            ml_vec3f_assign_value(scale, 0.94f, 0.73f, 1.0f);
            *rot = 312.0f;
            break;

        case 0x4C:
            ml_vec3f_assign_value(pos, 174.0f, 8066.0f, -1017.0f);
            ml_vec3f_assign_value(scale, 0.94f, 0.73f, 1.0f);
            *rot = 312.0f;
            break;

        case 0x4D:
            ml_vec3f_assign_value(pos, -1138.0f, 2148.0f, 2300.0f);
            ml_vec3f_assign_value(scale, 1.8f, 1.8f, 1.8f);
            *rot = 0.0f;
            break;

        case 0x4E:
            ml_vec3f_assign_value(pos, 2303.0f, 2143.0f, -376.0f);
            ml_vec3f_assign_value(scale, 1.8f, 1.8f, 1.8f);
            *rot = 0.0f;
            break;

        case 0xE:
            ml_vec3f_assign_value(pos, 2645.0f, 1494.0f, 2645.0f);
            ml_vec3f_assign_value(scale, 1.14f, 1.0f, 1.0f);
            *rot = 0.0f;
            break;

        default:
            return TRUE;
    }
    return flag_getValue(func_8080015C_chfactoryroofbits(arg0));
}

void func_808003C4_chfactoryroofbits(Actor* arg0)
{
    if (func_808001C0_chfactoryroofbits(arg0->unk6C_21, arg0->position, ROOFBITS_DATA(arg0)->scale, arg0->rotation)) {
        actorMarker_mark_delete(arg0->unk0);
    }
}

s32 func_80800414_chfactoryroofbits(Actor* arg0, s32 msg, s32 arg2)
{
    Emitter *temp;
    Unk80132ED0* marker;

    if (msg == EVENT_40_ACTOR_KILLED) {
        marker = *(Unk80132ED0**)&arg2;
        if (marker->unk18_16) {
            if (actorList_getFromMarker(marker)->unk6C_9 == PROP_15D_GRENADE_EGG) {
                temp = func_800B53A4(0x20);
                func_800BABB8(temp, arg0->position, NULL, ROOFBITS_DATA(arg0)->scale[2] * 0.5f, D_808009BC_chfactoryroofbits);
                func_800BA930(temp, -200, 400, -200, 200, 800, 200);
                func_800BA22C(temp, 0x20);
            } else {
                temp = func_800B53A4(0x10);
                func_800BABB8(temp, arg0->position, NULL, ROOFBITS_DATA(arg0)->scale[2], D_808009BC_chfactoryroofbits);
                func_800BA22C(temp, 0x10);
            }
        } else {
            temp = func_800B53A4(8);
            func_800BABB8(temp, arg0->position, NULL, ROOFBITS_DATA(arg0)->scale[2] * 1.25f, D_808009BC_chfactoryroofbits);
            func_800BA22C(temp, 8);
        }
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808009FC_chfactoryroofbits);
        flag_setValueTrue(func_8080015C_chfactoryroofbits(arg0->unk6C_21));
        actor_mark_delete(arg0);
        return TRUE;
    }
    return FALSE;
}

void func_808005DC_chfactoryroofbits(Actor* arg0, GraphicsBuffers* arg1)
{
    func_800DF500(ROOFBITS_DATA(arg0)->scale[0], ROOFBITS_DATA(arg0)->scale[1], ROOFBITS_DATA(arg0)->scale[2]);
    actor_draw(arg0, arg1);
}

ActorData* chfactoryroofbits_entrypoint_1(void)
{
    return &D_80800A08_chfactoryroofbits;
}
void func_80800624_chfactoryroofbits(Actor* arg0)
{
    _chdoormake_entrypoint_3(arg0, arg0->rotation[1], 90.0f, func_80103EF4(arg0), 0x20AE, FLAG3_A08_GI_OUTSIDE_DOOR_SWITCH_PRESSED);
    _chdoormake_entrypoint_5(arg0, 3.0f);
    _chdoormake_entrypoint_6(arg0, 7.0f);
    _chdoormake_entrypoint_8(arg0, 4);
    _chdoormake_entrypoint_9(arg0, 0, 1, 0x10);
    _chdoormake_entrypoint_10(arg0, 0, FLAG_19C_GI_OUTSIDE_SWITCH_DOOR_OPENS_CUTSCENE);
    _chdoormake_entrypoint_9(arg0, 1, 0xB, 0x10);
    _chdoormake_entrypoint_10(arg0, 1, FLAG_19D_GI_OUTSIDE_SWITCH_DOOR_CLOSES_CUTSCENE);
}

ActorData* chfactoryroofbits_entrypoint_2(void)
{
    return &D_80800A50_chfactoryroofbits;
}
void func_808006E8_chfactoryroofbits(Actor *arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG3_A08_GI_OUTSIDE_DOOR_SWITCH_PRESSED);
}

s32 func_80800708_chfactoryroofbits(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_3D_SPAWN_QUEUE_CALL:
            { f32 pos[3] = {-2.26e+03f, 5.5e+03f, -1139.0f};
            func_80108528(PROP_3F3_GI_OUTSIDE_SWITCH_DOOR, pos, 0x10E, &arg0);
            break; }

        case EVENT_95_ACTOR_SPAWNED:
            if (_subaddiefind_entrypoint_2(PROP_3F3_GI_OUTSIDE_SWITCH_DOOR, 0) == NULL) {
                actor_queueSpawnCall(arg0, 0);
            }
            break;
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

ActorData D_80800AA4_chfactoryroofbits = {MARKER_343_SWITCH, PROP_3F4_GI_OUTSIDE_DOOR_SWITCH, ASSET_889_MODEL_GI_DOOR_SWITCH, 1, D_8011A220, _chswitch_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, func_80108ED0, 0, 0, func_808006E8_chfactoryroofbits,
    actor_new, {{-32768, 11266}}, func_80800708_chfactoryroofbits, NULL};
ActorData D_80800AEC_chfactoryroofbits = {MARKER_343_SWITCH, PROP_474_GI_TRAIN_STATION_SWITCH, ASSET_86D_MODEL_CHUFFY_SWITCH, 1, D_8011A248, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, NULL, 0, 0, func_808007B8_chfactoryroofbits,
    actor_new, {{-32768, 11282}}, func_808007E4_chfactoryroofbits, NULL};
ActorData D_80800B34_chfactoryroofbits = {MARKER_0AC_DOOR, PROP_4D9_GI_EMERGENCY_EXIT_DOOR, ASSET_8CD_MODEL_EMERGENCY_EXIT_DOOR, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{16384, 3072}}, NULL, NULL, 0, 0, func_80800840_chfactoryroofbits,
    actor_new, {{-32768, 11282}}, func_80800890_chfactoryroofbits, NULL};

ActorData* chfactoryroofbits_entrypoint_3(void)
{
    return &D_80800AA4_chfactoryroofbits;
}
void func_808007B8_chfactoryroofbits(Actor *arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_163_GI_TRAIN_STATION_UNLOCKED);
    _chswitch_entrypoint_9(arg0);
}

s32 func_808007E4_chfactoryroofbits(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_07_ACTIVATE) {
        _glcutDll_entrypoint_6(MAP_102_GI_TRAIN_STATION, 0x44);
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

ActorData* chfactoryroofbits_entrypoint_4(void)
{
    return &D_80800AEC_chfactoryroofbits;
}
void func_80800840_chfactoryroofbits(Actor* arg0)
{
    _chdoormake_entrypoint_0(arg0, 90.0f, 0x80, FLAG_355_GI_EMERGENCY_EXIT_DOOR_OPEN);
    _chdoormake_entrypoint_5(arg0, 3.0f);
    _chdoormake_entrypoint_6(arg0, 1.0f);
    _chdoormake_entrypoint_8(arg0, 4);
}

s32 func_80800890_chfactoryroofbits(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_49_MAP_LOADED) {
        if (arg2 == 0x86) {
            _capod_entrypoint_13(arg0->unk0, NULL, 0x12, 0x910);
            return _chdoor_eventHandler(arg0, EVENT_07_ACTIVATE, 0);
        }
        return FALSE;
    }
    return _chdoor_eventHandler(arg0, msg, arg2);
}

ActorData* chfactoryroofbits_entrypoint_5(void)
{
    return &D_80800B34_chfactoryroofbits;
}
