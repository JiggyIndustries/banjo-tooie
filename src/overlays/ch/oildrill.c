#include "ch/oildrill.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 pad10[0x4];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ u8 pad18[0x4];
    /* 0x1C */ f32 speed;
} OilDrillData;

typedef struct {
    /* 0x00 */ f32 time;
    /* 0x04 */ f32 speed;
    /* 0x08 */ u8 flags;
    /* 0x0C */ f32 unkC;
} OilDrillEntry;

#define OILDRILL_DATA(a) ((OilDrillData*)(a)->actorData)

void func_808007DC_choildrill(Actor* arg0, f32 arg1, s32 arg2);
void func_808008AC_choildrill(f32* position);
void func_8080097C_choildrill(Actor* arg0);
void func_808009F8_choildrill(Actor* arg0, s32 arg1);
void func_80800B90_choildrill(Actor* arg0);
void func_80800CF0_choildrill(Actor* arg0, u8 arg1, f32 arg2);

typedef struct {
    f32 v[3];
} OilVector;
typedef struct {
    f32 time, speed;
    u8 event;
    u8 pad[3];
    f32 volume;
} OilKey;
typedef struct {
    void *marker;
    f32 position[3];
    u8 pad10[8];
    f32 origin[3];
    f32 soundTimer;
    f32 field28, soundPeriod, field30, speed;
    u8 pad38[16];
    f32 angle, field4C, phase, previousPhase, timer;
    u8 pad5C[22];
    unsigned short state : 6;
    unsigned short stateLow : 10;
    u16 pad74;
    unsigned short key : 9;
    unsigned short keyLow : 7;
    unsigned flags78 : 8;
    unsigned bounces : 4;
    unsigned flags79 : 20;
    unsigned flags7C : 19;
    unsigned sparkle : 1;
    unsigned flags7CLow : 12;
} OilActor;

void func_80800104_choildrill(OilActor *drill);
void func_80800F08_choildrill(Actor* arg0, GraphicsBuffers* arg1);
void func_80800000_choildrill(Actor* arg0);
s32 func_80800BCC_choildrill(Actor* arg0, s32 arg1, s32 arg2);
void func_808010C0_choildrill(Actor* arg0);
s32 func_80801110_choildrill(Actor* arg0, s32 arg1, s32 arg2);

u32 D_808012B0_choildrill[20] = {0x0,        0x0,        0x0,        0x0,        0x3F800000,
                                 0x4A0000,   0x3F800000, 0x4A0000,   0x3F800000, 0x4A0000,
                                 0x3F800000, 0x4A0000,   0x3F800000, 0x4A0000,   0x3F800000,
                                 0x4A0000,   0x3F800000, 0x4A0000,   0x3F800000, 0x4A0000};
Vec3f D_80801300_choildrill = {{-6.46e+03f, 0.0f, 1777.0f}};
OilDrillEntry D_8080130C_choildrill[8] = {{0.0f, 0.0f, 0, 0.0f}, {2.0f, 0.0f, 1, 0.0f}, {6.0f, 0.0f, 5, 1.1f}, {6.5f, 0.3f,
    5, 1.1f}, {7.0f, 0.1f, 5, 1.1f}, {9.0f, 0.4f, 1, 0.0f}, {18.0f, 1.0f, 1, 0.0f},
    {-1.0f, 0.0f, 0, 0.0f}};
s16 D_8080138C_choildrill[6] = {19, 1204, 1, 1000, 10000, 0};
s32 D_80801398_choildrill[14] = {0x1D09DC, 0x180000, 0x131400, 0x1E00001B, 0x12C020D, 0xD001E, 0x1F5A5A, 0x5A000016,
    0x12000025, 0x5000700, 0x15004F, 0x99002B, 0x2820300, 0};
f32 D_808013D0_choildrill[3] = {-5.26e+03f, 3.6e+03f, 4.51e+03f};
s32 D_808013DC_choildrill[10] = {0x1D09DB, 0x161001, 0x2B0200, 0x3000015, 0x4000C0, 0x220100, 0x1000300, 0x500001F,
    0xB4AA8C00, 0x88020000};
s32 D_80801404_choildrill[19] = {0x1D09D9, 0x1BFC18, 0xFC7C002D, 0x12C0190, 0x161000, 0x23001E, 0x15000C, 0xE6002B,
    0x4000400, 0x2F0080, 0x800000, 0x330059, 153, 0x31FFCE, 0xFFF60007, 0x1000B,
    0x140032, 0x50000, 0};
s32 D_80801450_choildrill[16] = {0x1D09F4, 0x1BFE3E, 0xFDDA002D, 0x9600FA, 0xD001E, 0x161400, 0x2600FA, 0xFA0000,
    0x1900190, 34, 0xB30100, 0x4C0080, 0x40099, 0x70002, 0x31FFF6, 0xFFE20000};
f32 D_80801490_choildrill[3] = {-5.53e+03f, 3015.0f, 4.6e+03f};
f32 D_8080149C_choildrill[3] = {-6.23e+03f, 2.98e+03f, 6.52e+03f};
ActorData D_808014A8_choildrill = {344, 1156, 0x91F, 2, D_808012B0_choildrill, func_80800104_choildrill, func_80105834,
    func_80800F08_choildrill, 0xFA0, 0x4E20, 0.0f, 0, 0, {{128, 3104}}, NULL, func_80108ED0,
    0, 0, func_80800000_choildrill, func_80107C2C, {{-32768, 1026}}, func_80800BCC_choildrill,
    0, 0};
ActorData D_808014F0_choildrill = {344, 1157, 0x932, 1, (void *)0x8011A220, _chswitch_entrypoint_6, func_80105834,
    func_80101870, 0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, func_80108ED0, 0, 0, func_808010C0_choildrill,
    func_80107C2C, {{-32768, 11266}}, func_80801110_choildrill, 0, 0};

void func_80800000_choildrill(Actor* arg0)
{
    f32 pos[3];
    f32 sp28[3];

    if (map_getCurrent() == MAP_111_GI_BASEMENT_WASTE_DISPOSAL) {
        if (collectable_isCollected(HFP_OIL_DRILL, TYPE_1_JIGGY)) {
            actor_mark_delete(arg0);
        } else if (collectable_isSpawned(HFP_OIL_DRILL, TYPE_1_JIGGY)) {
            func_808009F8_choildrill(arg0, 8);
        } else {
            func_808009F8_choildrill(arg0, 1);
        }
    } else {
        func_808009F8_choildrill(arg0, 2);
        if (flag_getValue(FLAG_351_UNK)) {
            func_80103110(arg0, 0);
        } else {
            _subaddieskeleton_entrypoint_0(arg0, 0x2B, pos);
            ml_vec3f_assign_value(OILDRILL_DATA(arg0)->unk0, pos[0], pos[1] - 5000.0f, pos[2]);
            func_800BEF00(pos, OILDRILL_DATA(arg0)->unk0, sp28, 0);
        }
    }
}

// Matching: the line breaks in this function are needed for the match.
void func_80800104_choildrill(OilActor *drill)
{
    s32 key_reached;
    s32 event_5;
    OilVector bounce_dir;
    s32 event_2;
    f32 rock_a;
    f32 rock_b;
    f32 sparkle_pos[3];
    void *model;
    f32 blend;
    f32 rand_angle;
    s32 i;
    f32 value;
    s32 event_9;

    switch (drill->state) {
        case 1:
        actor_mark_delete(drill);
        break;
        case 4:
        key_reached = timer_reachedValueInc(&drill->timer, ((OilKey *)&D_8080130C_choildrill)[drill->key].time);
        drill->speed = ml_map_f(drill->timer,
        ((OilKey *)&D_8080130C_choildrill)[drill->key - 1].time,
        ((OilKey *)&D_8080130C_choildrill)[drill->key].time,
        ((OilKey *)&D_8080130C_choildrill)[drill->key - 1].speed,
        ((OilKey *)&D_8080130C_choildrill)[drill->key].speed) * 180.0f;
        if (drill->timer > 3.0f) {
            func_808007DC_choildrill(drill,
            ml_map_f(drill->speed, 0.0f, 180.0f, 0.2f, 0.5f), 1);
        }
        if (key_reached) {
            if (((OilKey *)&D_8080130C_choildrill)[drill->key].event) {
                func_80800CF0_choildrill(drill, ((OilKey *)&D_8080130C_choildrill)[drill->key].event,
                ((OilKey *)&D_8080130C_choildrill)[drill->key].volume);
            }
            drill->key++;
            if (((OilKey *)&D_8080130C_choildrill)[drill->key].time == -1.0f) {
                func_808009F8_choildrill(drill, 5);
            }
        }
        break;
        case 5:
        if (timer_reachedZero_dupe(&drill->soundTimer)) {
            func_800C3F48(0x8CBB5BE9);
            drill->soundTimer = drill->soundPeriod = rand_fBounded(0.4f, 0.5f);
        }
        timer_reachedZero_dupe(&drill->timer);
        func_808007DC_choildrill(drill, 0.5f, 1);
        break;
        case 6:
        bounce_dir = (*(OilVector *)&D_80801300_choildrill);
        if (timer_reachedZero_dupe(&drill->timer)) {
            drill->bounces--;
            if (drill->bounces == 0) {
                func_800C3F48(0x7FFFFC09);
                func_808009F8_choildrill(drill, 7);
                ml_vec3f_copy(drill->position, drill->origin);
            } else {
                func_800C3F48(0x7FFFFC0A);
                drill->timer = 0.75f;
            }
            func_808008AC_choildrill(drill->position);
        }
        if (drill->bounces) {
            blend = ml_map_f(drill->timer, 0.75f, 0.0f, 0.25f, 0.0f);
            func_800EFE50(drill->position, drill->origin, bounce_dir.v,
            ml_map_f((f32)drill->bounces - 1, 3.0f, 0.0f, 1.0f, 0.0f) + blend);
            value = ml_map_f(drill->timer, 0.75f, 0.0f, 0.0f, 180.0f);
            drill->position[1] += func_80013970(value) * drill->bounces * 50.0f;
        }
        break;
        case 7:
        func_8080097C_choildrill(drill);
        break;
        case 8:
        func_8080097C_choildrill(drill);
        break;
        case 9:
        drill->speed = ml_map_f(drill->timer, 4.0f, 0.0f, 180.0f, 0.0f);
        if (timer_reachedZero_dupe(&drill->timer)) {
            func_808009F8_choildrill(drill, 2);
            func_80103110(drill, 0);
        }
    }
    if (*(u16 *)((u8 *)drill->marker + 0x14) == 0x91F) {
        value = time_getDelta();
        drill->phase += drill->speed * value;
        if (drill->phase >= 360.0f) drill->phase -= 360.0f;
        event_9 = (drill->phase > 272.0f && drill->previousPhase < 272.0f) ? 9 : 0;         event_5 = (drill->phase > 92.0f && drill->previousPhase < 92.0f) ? 5 : 0;         event_2 = (drill->phase > 180.0f && drill->phase < 270.0f) ? 2 : 0;         func_80800CF0_choildrill(drill, event_2 | event_5 | event_9,
        ml_map_f(drill->speed, 0.0f, 180.0f, 0.8f, 1.1f));
        drill->previousPhase = drill->phase;
        model = func_8010262C(drill->marker, 2);
        if (model) {
            value = func_80013970(drill->phase);
            rock_a = ml_normalizeAngle_f(value * 20.0f);
            rock_b = ml_normalizeAngle_f(-rock_a);
            func_800E0AFC(model, 0x2A, -1.0f, rock_a, 0.0f, 0.0f);
            func_800E0AFC(model, 0x2B, -1.0f, rock_b, 0.0f, 0.0f);
        }
    } else {
        if (drill->sparkle) {
            for (i = 0; i != 4; i++) {
                if (rand_f() < 0.015f) {
                    func_80103DFC(drill, sparkle_pos);
                    rand_angle = rand_fBounded(0.0f, 360.0f);
                    ml_translateAngleDist_3D(sparkle_pos, rand_angle,
                    rand_fBounded(0.0f, 360.0f), 40.0f);
                    _fxtwinkle_entrypoint_2(sparkle_pos, 0x9E2);
                }
            }
        }
        value = time_getDelta();
        drill->angle += value * 230.0f;
        drill->angle = ml_normalizeAngle_f(drill->angle);
    }
}

void func_808007DC_choildrill(Actor* arg0, f32 arg1, s32 arg2)
{
    if (arg2) {
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_8080138C_choildrill);
        _subaddieaudioloop_entrypoint_0(arg0, arg1);
        if (rand_f() < 0.4f) {
            func_800BBCB8(D_808013D0_choildrill, NULL, 1.0f, 1, D_80801398_choildrill);
        }
    } else {
        _subaddieaudioloop_entrypoint_2(arg0);
    }
}

void choildrill_entrypoint_0(s32 arg0, f32* position)
{
    func_800BBCB8(position, NULL, 1.0f, 1, D_808013DC_choildrill);
}

void func_808008AC_choildrill(f32* position)
{
    s32 handle;
    f32 y;

    handle = func_800B53A4(8);
    y = position[1];
    position[1] = func_800C6920(position, 200.0f, -200.0f, 0) + 5.0f;
    func_800BABB8(handle, position, position, 1.0f, D_80801404_choildrill);
    func_800BA4D0(handle, position[1]);
    func_800BA544(handle, &_choildrill_entrypoint_0);
    func_800BA22C(handle, 8);
    choildrill_entrypoint_0(0, position);
    position[1] = y;
}

void func_8080097C_choildrill(Actor* arg0)
{
    f32 pos[3];

    if (timer_reachedZero_dupe(&arg0->unk58)) {
        ml_vec3f_copy(pos, arg0->position);
        pos[1] = func_800C6920(pos, 200.0f, -200.0f, 0) + 5.0f;
        choildrill_entrypoint_0(0, pos);
        arg0->unk58 = rand_f() * 2.0f;
    }
}

void func_808009F8_choildrill(Actor* arg0, s32 arg1)
{
    switch (arg1) {
        case 1:
            func_80800B90_choildrill(arg0);
            arg0->unk64_16 = 0;
            break;
        case 2:
            arg0->unk50 = 0.0f;
            arg0->unk54 = 0.0f;
            OILDRILL_DATA(arg0)->speed = 0.0f;
            break;
        case 3:
            break;
        case 4:
            arg0->unk58 = 0.0f;
            _capod_entrypoint_13(arg0->unk0, NULL, 0x54, 0x810);
            func_800C3F48(0x7FFFFD1C);
            arg0->unk74_7 = 1;
            break;
        case 5:
            func_800FC6B0(0x18);
            OILDRILL_DATA(arg0)->speed = 180.0f;
            OILDRILL_DATA(arg0)->unkC = OILDRILL_DATA(arg0)->unk14 = rand_fBounded(0.4f, 0.5f);
            arg0->unk58 = 5.0f;
            break;
        case 6:
            ml_vec3f_copy(OILDRILL_DATA(arg0)->unk0, arg0->position);
            func_80800B90_choildrill(arg0);
            arg0->unk79_4 = 4;
            arg0->unk58 = 0.75f;
            break;
        case 7:
            arg0->unk58 = rand_f() * 2.0f;
            break;
        case 8:
            func_80800B90_choildrill(arg0);
            arg0->unk58 = rand_f() * 2.0f;
            break;
        case 9:
            OILDRILL_DATA(arg0)->speed = 180.0f;
            arg0->unk58 = 4.0f;
            func_808007DC_choildrill(arg0, 0.0f, 0);
            break;
    }
    func_80102424(arg0, arg1);
}

void func_80800B90_choildrill(Actor* arg0)
{
    func_8010A624(arg0);
    actor_enableCollision(arg0);
    func_80103140(arg0, 0x610, arg0->unk0->unk16);
}

s32 func_80800BCC_choildrill(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0xB:
            if (arg2 == 0x54) {
                func_808009F8_choildrill(arg0, 9);
                collectable_spawnItem(HFP_OIL_DRILL, TYPE_1_JIGGY, arg0->position, 3, NULL);
                _glcutDll_entrypoint_6(MAP_111_GI_BASEMENT_WASTE_DISPOSAL, 0x85);
            }
            return 3;
        case 0x49:
            if (arg2 == 0x85) {
                func_808009F8_choildrill(arg0, 6);
                _capod_entrypoint_13(arg0->unk0, NULL, 8, 0x900);
                return 1;
            }
            return 0;
        case 0x3D:
            _chjigsawcollect_entrypoint_1(&arg0, HFP_OIL_DRILL, 0);
            actor_mark_delete(arg0);
            return 1;
        case EVENT_3E_ACTOR_TOUCHED:
            func_80108B04(arg0, 0);
            collectable_collectItem(HFP_OIL_DRILL, TYPE_1_JIGGY);
            return 1;
        case 0xA:
            func_808009F8_choildrill(arg0, 4);
            return 1;
    }
    return 0;
}

void func_80800CF0_choildrill(Actor* arg0, u8 arg1, f32 arg2)
{
    if (arg1 & 4) {
        func_800C4140(((u16)(arg2 * 1023.0f) << 21) + 0x9C608, arg0->position, 0x12C000FA);
    }
    if (arg1 & 8) {
        func_800C4140(((u16)(arg2 * 1023.0f) << 21) + 0x9C609, arg0->position, 0x12C000FA);
    }
    if ((arg1 & 2) && OILDRILL_DATA(arg0)->speed > 135.0f && func_8001210C(1)) {
        func_800BBCB8(OILDRILL_DATA(arg0)->unk0, OILDRILL_DATA(arg0)->unk0, 1.0f, 1, D_80801450_choildrill);
    }
}

void func_80800F08_choildrill(Actor* arg0, GraphicsBuffers* arg1)
{
    s32 model;
    f32 t;
    f32 pos[3];
    f32 rot[3];
    f32 sp3C[3];
    s32 pad;
    f32 sp34;

    func_80101870(arg0, arg1);
    if (arg0->unk70_10 == 5) {
        model = (s32)asset_load(0x610);
        t = ml_map_f(arg0->unk58, 5.0f, 0.0f, 0.0f, 1.0f);
        func_800EFE50(pos, D_80801490_choildrill, D_8080149C_choildrill, t);
        rot[0] = rot[2] = 0.0f;
        rot[1] = t * 360.0f;
        t = ml_map_f(OILDRILL_DATA(arg0)->unkC, OILDRILL_DATA(arg0)->unk14, 0.0f, 0.0f, 1.0f);
        sp34 = ml_map_f(OILDRILL_DATA(arg0)->unk14, 0.5f, 0.4f, 300.0f, 200.0f);
        pos[1] += func_80013970(180.0f * t) * sp34;
        sp34 = rand_fBounded(0.0f, 360.0f);
        func_800EEC30(sp3C, sp34, rand_fBounded(0.0f, 360.0f), 40.0f);
        ml_vec3f_add(sp3C, pos);
        _fxtwinkle_entrypoint_0(sp3C);
        func_800DF830(1);
        func_800DE498(arg1, pos, rot, 1.0f, NULL, model);
    }
}

ActorData* choildrill_entrypoint_1()
{
    return &D_808014A8_choildrill;
}
void func_808010C0_choildrill(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0, FLAG_351_UNK);
    _chswitch_entrypoint_9(arg0);
    arg0->unk64_20 = flag_getValue(FLAG_351_UNK);
}

s32 func_80801110_choildrill(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case EVENT_91_ACTOR_STOOD_ON:
            if (func_800F6B94(character_getActiveIndex())) {
                if (!arg0->unk74_29 && !flag_getValue(FLAG_351_UNK)) {
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x12BE, 0xC, arg0->position, 0x6F);
                    arg0->unk74_29 = 1;
                    return _chswitch_entrypoint_10(arg0, arg1, arg2);
                }
            } else if (!arg0->unk74_30 && !flag_getValue(FLAG_351_UNK)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x12BD, 4, arg0->position, 0x6F);
                arg0->unk74_30 = 1;
            }
            return 0;
        case 7:
            event_sendToActorsOfType(0x484, 0xA, 0);
            break;
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}

ActorData* choildrill_entrypoint_2()
{
    return &D_808014F0_choildrill;
}
