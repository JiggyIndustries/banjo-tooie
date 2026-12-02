#include "ch/lava/archgrill.h"

typedef struct {
    /* 0x00 */ f32 unk0;
} LavaArchgrillData;

#define LAVAARCHGRILL_DATA(a) ((LavaArchgrillData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 timer;
    /* 0x04 */ u8 pad4[0x10];
    /* 0x14 */ f32 baseY;
} ArchGrillData;

#define ARCHGRILL_DATA(a) ((ArchGrillData*)(a)->actorData)

typedef struct {
    u8 unk0;
    u8 pad1;
    u16 unk2;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
} GrillEvent;

void chlavaarchgrill_update(Actor* arg0);
void func_80800000_chlavaarchgrill(Actor* arg0);
s32 chlavaarchgrill_eventHandler(Actor *this, s32 arg1, s32 arg2);

GrillEvent D_80800610_chlavaarchgrill[12] = {
    0x32, 0x0,  EVENT_0B_CAMERA_PATH_ENDED,  0x20, 0x7,  0x7,  0x1E, 0x2,  0x0,  0x32, 0x0,  EVENT_0B_CAMERA_PATH_ENDED,  0x3F, 0x7,  0x7,  0x1E,
    0x2,  0x0,  0x33, 0x0,  EVENT_0B_CAMERA_PATH_ENDED,  0x1E, 0x7,  0x7,  0x1C, 0x4,  0x2,  0x32, 0x0,  EVENT_63_ARCH_GRILL_SWITCH_1_ON, 0x0,  0x1,
    0x2,  0x20, 0x1,  0x0,  0x32, 0x0,  EVENT_64_ARCH_GRILL_SWITCH_1_OFF, 0x0,  0x4,  0x8,  0x3F, 0x1,  0x0,  0x32, 0x0,  EVENT_61_ARCH_GRILL_SWITCH_2_ON,
    0x0,  0x4,  0x5,  0x3F, 0x1,  0x0,  0x33, 0x0,  EVENT_61_ARCH_GRILL_SWITCH_2_ON, 0x0,  0x1,  0x2,  0x0,  0x3,  0x1,  0x33,
    0x0,  EVENT_61_ARCH_GRILL_SWITCH_2_ON, 0x0,  0x1,  0x2,  0x1E, 0x1,  0x2,  0x33, 0x0,  EVENT_62_ARCH_GRILL_SWITCH_2_OFF, 0x0,  0x4,  0x8,  0x40, 0x1,
    0x2,  0x33, 0x0,  EVENT_5D_ARCH_GRILL_SWITCH_3_ON, 0x0,  0x4,  0x5,  0x40, 0x1,  0x2,  0x33, 0x0,  EVENT_0B_CAMERA_PATH_ENDED,  0x40, 0x7,  0x7,
    0x1C, 0x4,  0x2,  0x34, 0x0,  EVENT_5D_ARCH_GRILL_SWITCH_3_ON, 0x0,  0x1,  0xA,  0x0,  0x5,  0x3};
s16 D_80800688_chlavaarchgrill[8] = {19, SFX_507_UNKNOWN, 24, 2, 10, 140, 0, 0};
s16 D_80800698_chlavaarchgrill[6] = {19, SFX_4C7_HEAVYDOOR_SLAM, 24, 2, 0, 0};
ActorData D_808006A4_chlavaarchgrill = {MARKER_0AC_DOOR, PROP_288_HFP_ARCH_GRILL, ASSET_8D8_MODEL_HFP_ARCH_GRILL, 1, NULL, chlavaarchgrill_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_80800000_chlavaarchgrill,
    actor_new, {{-32768, 2}}, chlavaarchgrill_eventHandler, NULL};

void func_80800000_chlavaarchgrill(Actor* arg0)
{
    ARCHGRILL_DATA(arg0)->baseY = arg0->position[1];
    flag_setMultipleValue(FLAG3_A1A_HFP_ARCH_GRILL_STAGE, 0, 3);
    func_8010A800(arg0, 2);
}

// Message handler: table lookup (D_80800610) for stage transitions; stage counter is FLAG3_A1A (3 bits).
// func_80800044_chlavaarchgrill
s32 chlavaarchgrill_eventHandler(Actor *this, s32 arg1, s32 arg2)
{
    s32 stage;
    s32 count;
    s32 result;
    s32 i;

    stage = flag_getMultipleValue(FLAG3_A1A_HFP_ARCH_GRILL_STAGE, 3);
    count = 12;
    for (i = 0; i < count; i++) {
        if (D_80800610_chlavaarchgrill[i].unk0 != this->unk74_7) {
            continue;
        }
        if (arg1 != D_80800610_chlavaarchgrill[i].unk2) {
            continue;
        }
        if (D_80800610_chlavaarchgrill[i].unk5 == this->unk70_10 &&
            arg2 == D_80800610_chlavaarchgrill[i].unk4 && stage == D_80800610_chlavaarchgrill[i].unk9) {
            result = 1;
            func_80101FDC(this, D_80800610_chlavaarchgrill[i].unk6);
            if (D_80800610_chlavaarchgrill[i].unk7) {
                if (D_80800610_chlavaarchgrill[i].unk4) {
                    _capod_entrypoint_14();
                    _capod_entrypoint_13(this->unk0, 0, D_80800610_chlavaarchgrill[i].unk7, 0x2010);
                    result = 4;
                } else {
                    _capod_entrypoint_13(this->unk0, 0, D_80800610_chlavaarchgrill[i].unk7, 0x10);
                }
            }
            switch (D_80800610_chlavaarchgrill[i].unk8) {
                case 1:
                    LAVAARCHGRILL_DATA(this)->unk0 = 0.75f;
                    break;
                case 2:
                    flag_setMultipleValue(FLAG3_A1A_HFP_ARCH_GRILL_STAGE, 1, 3);
                    event_sendToActorsOfType(PROP_288_HFP_ARCH_GRILL, EVENT_61_ARCH_GRILL_SWITCH_2_ON, 0);
                    break;
                case 3:
                    LAVAARCHGRILL_DATA(this)->unk0 = 0.75f;
                    flag_setMultipleValue(FLAG3_A1A_HFP_ARCH_GRILL_STAGE, 2, 3);
                    break;
                case 4:
                    flag_setMultipleValue(FLAG3_A1A_HFP_ARCH_GRILL_STAGE, 3, 3);
                    event_sendToActorsOfType(PROP_288_HFP_ARCH_GRILL, EVENT_5D_ARCH_GRILL_SWITCH_3_ON, 0);
                    break;
                case 5:
                    LAVAARCHGRILL_DATA(this)->unk0 = 0.75f;
                    flag_setMultipleValue(FLAG3_A1A_HFP_ARCH_GRILL_STAGE, 4, 3);
            }
            return result;
        }
    }
    return 0;
}

void func_80800288_chlavaarchgrill(Actor* arg0, s32 state)
{
    if (timer_reachedZero(&ARCHGRILL_DATA(arg0)->timer)) {
        func_80101FDC(arg0, state);
        arg0->unk58 = 2.0f;
    }
}

// func_808002D0_chlavaarchgrill
void chlavaarchgrill_update(Actor* arg0)
{
    s32 done3;
    s32 done6;
    s32 done9;
    s32 done11;

    switch (arg0->unk70_10) {
        case 2:
            func_80800288_chlavaarchgrill(arg0, 3);
            break;

        case 3:
            done3 = timer_reachedZero(&arg0->unk58);
            arg0->position[1] = func_800F12D4(arg0->unk58, 0.0f, 2.0f, ARCHGRILL_DATA(arg0)->baseY + 190.0f * arg0->scale / 2, ARCHGRILL_DATA(arg0)->baseY);
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800688_chlavaarchgrill);
            if (done3) {
                func_80101FDC(arg0, 4);
            }
            break;

        case 5:
            func_80800288_chlavaarchgrill(arg0, 6);
            break;

        case 6:
            done6 = timer_reachedZero(&arg0->unk58);
            arg0->position[1] = func_800F12D4(arg0->unk58, 0.0f, 2.0f, ARCHGRILL_DATA(arg0)->baseY + 190.0f * arg0->scale, ARCHGRILL_DATA(arg0)->baseY + 190.0f * arg0->scale / 2);
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800688_chlavaarchgrill);
            if (done6) {
                func_80101FDC(arg0, 7);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800698_chlavaarchgrill);
            }
            break;

        case 8:
            func_80800288_chlavaarchgrill(arg0, 9);
            break;

        case 9:
            done9 = timer_reachedZero(&arg0->unk58);
            arg0->position[1] = func_800F12D4(arg0->unk58, 2.0f, 0.0f, ARCHGRILL_DATA(arg0)->baseY + 190.0f * arg0->scale / 2, ARCHGRILL_DATA(arg0)->baseY);
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800688_chlavaarchgrill);
            if (done9) {
                func_80101FDC(arg0, 1);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800698_chlavaarchgrill);
            }
            break;

        case 10:
            if (timer_reachedZero(&ARCHGRILL_DATA(arg0)->timer)) {
                func_80101FDC(arg0, 0xB);
                arg0->unk58 = 4.0f;
            }
            break;

        case 11:
            done11 = timer_reachedZero(&arg0->unk58);
            arg0->position[1] = func_800F12D4(arg0->unk58, 0.0f, 4.0f, ARCHGRILL_DATA(arg0)->baseY + 190.0f * arg0->scale, ARCHGRILL_DATA(arg0)->baseY);
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800688_chlavaarchgrill);
            if (done11) {
                func_80101FDC(arg0, 0xC);
            }
            break;
    }
}

ActorData* chlavaarchgrill_entrypoint_0(void)
{
    return &D_808006A4_chlavaarchgrill;
}
