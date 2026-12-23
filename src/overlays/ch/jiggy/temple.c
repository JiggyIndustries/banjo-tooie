#include "ch/jiggytemple.h"

#define TEMPLE_DATA(a) ((JiggyTempleData*)(a)->actorData)

void func_80800784_chjiggytemple(Actor* this);
void func_80800034_chjiggytemple(Actor* this);
void func_808000A8_chjiggytemple(Actor *arg0);
s32 func_808000B0_chjiggytemple(Actor* this, s32 msg, s32 arg2);
void func_80800320_chjiggytemple(Actor* this);
s32 func_80800438_chjiggytemple(Actor* this, s32 msg, s32 arg2);
void func_808004D8_chjiggytemple(Actor* this);
void func_80800688_chjiggytemple(Actor* this, GraphicsBuffers *gfx);
s32 func_808007F4_chjiggytemple(Actor* this, s32 msg, s32 arg2);
void func_800B5450_raw(s32);

ActorAnimation D_808008B0_chjiggytemple[3] = {{0.0f, 0, 0}, {16.79f, ASSET_4C9_ANIM_JIGGYWIGGY_DISCIPLE_IDLE, 0}, {16.79f, ASSET_4C9_ANIM_JIGGYWIGGY_DISCIPLE_IDLE, 0}};
ActorData D_808008C8_chjiggytemple = {MARKER_158_GENERIC, PROP_1E6_DISCIPLE_JIGGYWIGGY, ASSET_937_MODEL_DISCIPLE_JIGGYWIGGY, 1, D_808008B0_chjiggytemple, func_80800034_chjiggytemple, func_80102EC0,
    actor_draw, 0x3E8, 0, 0.0f, 0, 0, {{0, 296}}, func_808000A8_chjiggytemple,
    NULL, 0, 0, NULL, actor_new, {{-32768, 9218}}, func_808000B0_chjiggytemple,
    NULL};
subaddiedialog_UnkStruct0 D_80800910_chjiggytemple = {FLAG_3ED_DIALOG_IOH_JIGGYWIGGY_DISCIPLE, 300, ASSET_1505_DIALOG_JIGGYWIGGY_DISCIPLE_FIRST_MEET, ASSET_1506_DIALOG_JIGGYWIGGY_DISCIPLE_REPEAT, 0xFFFFFFFF, 0, 0, ZOOMBOX_SPRITE_98_JIGGYWIGGY_DISCIPLE, 0, 8, 6, 40, 0};
ActorData D_8080092C_chjiggytemple = {MARKER_0AC_DOOR, PROP_1E7_IOH_JIGGYWIGGY_TEMPLE_DOOR, ASSET_968_MODEL_IOH_JIGGYWIGGY_TEMPLE_DOOR, 1, NULL, _chdoor_update, func_80102EC0, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_80800320_chjiggytemple, actor_new,
    {{-32768, 9218}}, func_80800438_chjiggytemple, NULL};
ActorData D_80800974_chjiggytemple = {MARKER_158_GENERIC, PROP_4B2_JIGGY_TEMPLE_BEAM, ASSET_81B_MODEL_BEAM, 1, NULL, func_808004D8_chjiggytemple, func_80102EC0, func_80800688_chjiggytemple,
    0, 0x4E20, 0.0f, 0, 0, {{2, 1024}}, func_80800784_chjiggytemple, NULL, 0, 0,
    NULL, actor_new, {{-32768, 1026}}, func_808007F4_chjiggytemple, NULL};
s16 D_808009BC_chjiggytemple[10] = {19, SFX_673_UNKNOWN, 32, 2, 22, 13000, 10, 217, 0, 0};
s16 D_808009D0_chjiggytemple[8] = {19, SFX_4A9_UNKNOWN, 22, 24000, 10, 256, 0, 0};
s16 D_808009E0_chjiggytemple[34] = {
    29, ASSET_9E5_SPRITE_LIGHT_BLUE_SPARKLE, 27, -200, -300, 45, 700, 1200, 11, 130, 190, 50, 0, 22, 514, 36, 51, 89, 21, 0, 76,
    30, 100, 100, 42, 0, 25, 128, 192, 4, 76, 7, 2, 0
};
f32 D_80800A24_chjiggytemple[3] = {0.0f, -3.3e+02f, 0.0f};
Vec2f D_80800A30_chjiggytemple[4] = {{0.0f, 0.0f}, {0.2f, 0.0f}, {0.8f, 1.0f}, {1.0f, 1.0f}};
s32 D_80800A50_chjiggytemple[4] = {255, 255, 255, 0};

ActorData* chjiggytemple_entrypoint_0(void)
{
    return &D_808008C8_chjiggytemple;
}

void func_8080000C_chjiggytemple(Actor* this)
{
    _subaddiedialog_entrypoint_7(this, this->position, &D_80800910_chjiggytemple);
}

void func_80800034_chjiggytemple(Actor* this)
{
    func_8010C908(this, this->position);
    func_8080000C_chjiggytemple(this);
    if (!func_800DB9B0()) {
        func_800D2498(0x10E, collectable_getCollectedTotal(TYPE_1_JIGGY), 0);
        func_800D2498(0x106, _world_getJiggyRequirement(_sujiggy_entrypoint_0()), 0);
    }
}

void func_808000A8_chjiggytemple(Actor *arg0)
{
}

s32 func_808000B0_chjiggytemple(Actor* this, s32 msg, s32 arg2)
{
    s32 textId;
    f32 camera[4];

    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            textId = 0;
            switch (*(s16*)&arg2) {
                case ASSET_1505_DIALOG_JIGGYWIGGY_DISCIPLE_FIRST_MEET:
                case ASSET_1506_DIALOG_JIGGYWIGGY_DISCIPLE_REPEAT:
                    switch (_sujiggy_entrypoint_17()) {
                        case -1:
                            textId = ASSET_1509_DIALOG_JIGGYWIGGY_DISCIPLE_ALL_CHALLENGES_DONE;
                            break;

                        case 0:
                            if (_sujiggy_entrypoint_16() == 1) {
                                textId = ASSET_154A_DIALOG_JIGGYWIGGY_DISCIPLE_NOT_ENOUGH_JIGGIES_1_MORE;
                            } else {
                                textId = ASSET_1508_DIALOG_JIGGYWIGGY_DISCIPLE_NOT_ENOUGH_JIGGIES;
                            }
                            break;

                        case 1:
                            textId = ASSET_1507_DIALOG_JIGGYWIGGY_DISCIPLE_ENOUGH_JIGGIES;
                            break;
                    }
                    break;

                case ASSET_1507_DIALOG_JIGGYWIGGY_DISCIPLE_ENOUGH_JIGGIES:
                    if (!flag_getValue(FLAG_532_IOH_JIGGYWIGGY_TEMPLE_DOOR_OPEN)) {
                        flag_setValueTrue(FLAG_532_IOH_JIGGYWIGGY_TEMPLE_DOOR_OPEN);
                        _capod_entrypoint_14();
                    } else {
                        func_800C01A8(0x6B, 0);
                    }
                    break;
            }
            if (textId) {
                _subaddiedialog_entrypoint_11(this->unk0, textId, 0xF, this->position, ZOOMBOX_SPRITE_98_JIGGYWIGGY_DISCIPLE);
            }
            break;

        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            return _sujiggy_entrypoint_16();

        case EVENT_2F_ACTOR_DIALOG_EVENT:
            if (!flag_getValue(FLAG_532_IOH_JIGGYWIGGY_TEMPLE_DOOR_OPEN)) {
                event_sendToActorsOfType(PROP_1E7_IOH_JIGGYWIGGY_TEMPLE_DOOR, EVENT_07_ACTIVATE, 0);
                func_800C01A8(0x6B, 0);
                _capod_entrypoint_13(this->unk0, NULL, 5, 0x2020);
            }
            break;

        case EVENT_95_ACTOR_SPAWNED:
            if (_sujiggy_entrypoint_17()) {
                func_80102424(this, 2);
            } else {
                func_80102424(this, 1);
            }
            break;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            camera[0] = (1.0f / this->scale) * 180.0f;
            camera[1] = func_80103EAC(this) * 2.5f;
            camera[2] = camera[1] * 2.5f;
            camera[3] = (1.0f / this->scale) * 120.0f;
            _gcdialogcamera_entrypoint_4(this->position);
            _gcdialogcamera_entrypoint_3(camera, this->scale);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chjiggytemple_entrypoint_1(void)
{
    return &D_8080092C_chjiggytemple;
}

void func_80800320_chjiggytemple(Actor* this)
{
    s32 sp2C;
    s32 cutscene;

    sp2C = map_getCurrentExit();
    if (flag_getValue(FLAG_532_IOH_JIGGYWIGGY_TEMPLE_DOOR_OPEN) && (sp2C == 1 || _sujiggy_entrypoint_17())) {
        func_80101FDC(this, 4);
    }
    _chdoormake_entrypoint_3(this, 0.0f, 90.0f, func_80103EF4(this), 2, -1);
    _chdoormake_entrypoint_5(this, 1.0f);
    _chdoormake_entrypoint_6(this, 0.5f);
    _chdoormake_entrypoint_7(this, 0.5f);
    _chdoormake_entrypoint_8(this, 5);
    _chdoormake_entrypoint_9(this, 1, 0x12, 0x10);
    if (flag_getValue(FLAG_532_IOH_JIGGYWIGGY_TEMPLE_DOOR_OPEN)) {
        cutscene = _glcutDll_entrypoint_18();
        if (!_sujiggy_entrypoint_17() && cutscene != 0x67 && cutscene != 0x7A) {
            event_sendToActor(this, EVENT_08_DEACTIVATE, 0);
        }
    }
}

s32 func_80800438_chjiggytemple(Actor* this, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_07_ACTIVATE:
            return _chdoor_eventHandler(this, msg, arg2);
    }
    return _chdoor_eventHandler(this, msg, arg2);
}

ActorData* chjiggytemple_entrypoint_2(void)
{
    return &D_80800974_chjiggytemple;
}

void func_8080047C_chjiggytemple(Actor* this)
{
    _subaddieaudioloop_entrypoint_4(this, this->position, 1, D_808009BC_chjiggytemple);
    TEMPLE_DATA(this)->sfx = _subaddieaudioloop_entrypoint_7(TEMPLE_DATA(this)->sfx, this->position, 1, D_808009D0_chjiggytemple, 0);
}

void func_808004D8_chjiggytemple(Actor* this)
{
    f32 dt;
    s32 done;
    f32 pos[3];

    dt = time_getDelta();
    done = FALSE;
    if (TEMPLE_DATA(this)->progress < 1.0f) {
        TEMPLE_DATA(this)->progress += dt * TEMPLE_DATA(this)->rate;
        if (TEMPLE_DATA(this)->progress >= 1.0f) {
            TEMPLE_DATA(this)->progress = 1.0f;
            done = TRUE;
        }
    }
    if (!TEMPLE_DATA(this)->particles) {
        ml_vec3f_sum(pos, this->position, D_80800A24_chjiggytemple);
        TEMPLE_DATA(this)->particles = func_800B53A4(0x32);
        func_800B5534(TEMPLE_DATA(this)->particles);
        TEMPLE_DATA(this)->particles = func_800BABB8(TEMPLE_DATA(this)->particles, this->position, pos, 1.0f, D_808009E0_chjiggytemple);
    }
    func_800BA22C(TEMPLE_DATA(this)->particles, 4);
    if (_glcutDll_entrypoint_19(0x67)) {
        if (!TEMPLE_DATA(this)->unk18) {
            TEMPLE_DATA(this)->unk18 = func_800E15CC(0, 0.0f, 1.0f) + 1;
        }
        func_800E13F0(TEMPLE_DATA(this)->unk18 - 1, 10.0f);
    }
    switch (this->unk70_10) {
        case 1:
            if (_glcutDll_entrypoint_19(0x67)) {
                func_80018820(0, 0.75f, 0.5f);
                func_8080047C_chjiggytemple(this);
            }
            break;

        case 2:
            TEMPLE_DATA(this)->fade = func_800F3780(TEMPLE_DATA(this)->progress, D_80800A30_chjiggytemple, 4);
            if (done) {
                _capod_entrypoint_14();
                _sujiggy_entrypoint_15(_sujiggy_entrypoint_0() - 1, 0);
            }
            func_8080047C_chjiggytemple(this);
            break;
    }
}

void func_80800688_chjiggytemple(Actor* this, GraphicsBuffers *gfx)
{
    f32 rotation[3];
    f32 yaw;
    f32 pos[3];
    f32 diff;

    viewport_getRotation_vec3f(rotation);
    this->rotation[1] = rotation[1];
    actor_draw(this, gfx);
    if (TEMPLE_DATA(this)->fade > 0.0f) {
        _sufade_entrypoint_0(TEMPLE_DATA(this)->fade * 255.0f, D_80800A50_chjiggytemple);
    }
    viewport_getPosition_vec3f(pos);
    if (func_800F1E6C(this->position, pos, &yaw)) {
        diff = mlAbsF(mlDiffDegF(yaw, rotation[1])) / 25.0f;
        if (diff < 1.0f) {
            _sufade_entrypoint_0((1.0f - diff) * 100.0f, D_80800A50_chjiggytemple);
        }
    }
}

void func_80800784_chjiggytemple(Actor* this)
{
    if (TEMPLE_DATA(this)->particles) {
        func_800B5450(TEMPLE_DATA(this)->particles);
        TEMPLE_DATA(this)->particles = 0;
    }
    if (TEMPLE_DATA(this)->unk18) {
        func_800E1720(TEMPLE_DATA(this)->unk18 - 1);
        TEMPLE_DATA(this)->unk18 = 0;
    }
    if (TEMPLE_DATA(this)->sfx) {
        TEMPLE_DATA(this)->sfx = _subaddieaudioloop_entrypoint_3(TEMPLE_DATA(this)->sfx);
    }
}

s32 func_808007F4_chjiggytemple(Actor* this, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            if (!_glcutDll_entrypoint_19(0x67) && !_glcutDll_entrypoint_19(0x7A)) {
                actor_mark_delete(this);
            } else {
                _capod_entrypoint_13(this->unk0, NULL, 0x14, 0x2820);
            }
            break;

        case EVENT_0B_CAMERA_PATH_ENDED:
            func_80101FDC(this, 2);
            TEMPLE_DATA(this)->progress = 0.0f;
            TEMPLE_DATA(this)->rate = 2.0f;
            return 3;

        default:
            return FALSE;
    }
    return TRUE;
}
