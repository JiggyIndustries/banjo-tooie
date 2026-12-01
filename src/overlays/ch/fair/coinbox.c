#include "ch/fair/coinbox.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
} CoinBoxFlags;

typedef struct {
    /* 0x00 */ CoinBoxFlags flags[3];
    /* 0x18 */ s16 unk18[3];
} CoinBoxData;

typedef union {
    s32 local_0;
    s16 local_1[2];
} CoinboxMessage;
void func_808002CC_chfaircoinbox(Actor *param_0);

s32 func_80800050_chfaircoinbox(Actor* arg0);
void func_808000A4_chfaircoinbox(Actor* arg0, s32 arg1);
void chfaircoinbox_update(Actor *param_0);
s32 chfaircoinbox_eventHandler(Actor *param_0, s32 param_1, CoinboxMessage param_2);
void func_8080016C_chfaircoinbox(Actor *arg0);
void func_80800174_chfaircoinbox(Actor* arg0);

CoinBoxData D_80800470_chfaircoinbox = {{{FLAG2_695_WW_INFERNO_COIN_BOX_OPEN, FLAG_0A4_WW_INFERNO_PAID}, {FLAG2_696_WW_DODGEMS_COIN_BOX_OPEN, FLAG_0A5_WW_DODGEMS_PAID}, {FLAG2_697_WW_CAVE_OF_HORRORS_COIN_BOX_OPEN, FLAG_0A6_WW_CAVE_OF_HORRORS_PAID}}, {FLAG3_9E3_DIALOG_WW_GRUNTY_COIN_BOX_INFERNO, FLAG3_9E4_DIALOG_WW_GRUNTY_COIN_BOX_DODGEMS, FLAG3_9E5_DIALOG_WW_GRUNTY_COIN_BOX_CAVE_OF_HORRORS}};
subaddiedialog_UnkStruct0 D_80800490_chfaircoinbox = {0, 300, 0, 0, 0x8000, ASSET_10B4_DIALOG_GRUNTY_WW_COIN_BOX_REFUSE, FLAG3_9E1_DIALOG_WW_GRUNTY_COIN_BOX_REFUSE, 0x8C, 0, 6, 7, 0x32, 0};
s32 D_808004AC_chfaircoinbox[3] = {ASSET_10B5_DIALOG_GRUNTY_WW_COIN_BOX_INFERNO, ASSET_10B6_DIALOG_GRUNTY_WW_COIN_BOX_DODGEMS, ASSET_10B7_DIALOG_GRUNTY_WW_COIN_BOX_CAVE_OF_HORRORS};
f32 D_808004B8_chfaircoinbox[4] = {4e+01f, 5e+01f, 4e+01f, 0.0f};
ActorData D_808004C8_chfaircoinbox = {MARKER_277_WW_COIN_BOX, PROP_165_WW_COIN_BOX, ASSET_7D3_MODEL_WW_COIN_BOX, 1, NULL, chfaircoinbox_update, NULL, actor_draw, 0x258,
    0, 0.0f, 0, 0, {{16384, 0}}, func_8080016C_chfaircoinbox, NULL, 0, 0, func_80800174_chfaircoinbox,
    actor_new, {{-32760, 1042}}, (s32 (*)(Actor *, s32, s32)) chfaircoinbox_eventHandler, NULL};

s16 func_80800000_chfaircoinbox(Actor* arg0)
{
    return D_80800470_chfaircoinbox.unk18[arg0->unk74_7 - 0x32];
}

void func_8080001C_chfaircoinbox(Actor* arg0)
{
    flag_setValueTrue(D_80800470_chfaircoinbox.flags[arg0->unk74_7 - 0x32].unk4);
}

s32 func_80800050_chfaircoinbox(Actor* arg0)
{
    s32 idx;

    idx = arg0->unk74_7 - 0x32;
    if (flag_getValue(D_80800470_chfaircoinbox.flags[idx].unk4)) {
        flag_setValueTrue(D_80800470_chfaircoinbox.flags[idx].unk0);
    }
    return D_80800470_chfaircoinbox.flags[idx].unk0;
}

void func_808000A4_chfaircoinbox(Actor* arg0, s32 arg1)
{
    func_80101FDC(arg0, arg1);
    switch (arg0->unk70_10) {
        case 2:
            func_800904F4(0x46, arg0->unk0);
            break;

        case 3:
            func_800C01A8(0x64, 0);
            func_8080001C_chfaircoinbox(arg0);
            func_80090708(0);
            func_800FC660(0x10);
            switch (arg0->unk74_7 - 0x32) {
                case 0:
                    event_sendToActorsOfType(PROP_340_HELLTER_SKELTER_MOUTH, EVENT_0A_TRIGGER, 0);
                    break;

                case 1:
                    event_sendToActorsOfType(PROP_307_DODGEM_DOORS, EVENT_0A_TRIGGER, 0);
                    break;
            }
            break;
    }
}

void func_8080016C_chfaircoinbox(Actor *arg0) 
{
}

void func_80800174_chfaircoinbox(Actor* arg0)
{
    func_8010A63C(arg0);
    if (flag_getValue(func_80800050_chfaircoinbox(arg0))) {
        func_808000A4_chfaircoinbox(arg0, 4);
    } else {
        func_808000A4_chfaircoinbox(arg0, 1);
    }
}

// func_808001C8_chfaircoinbox
void chfaircoinbox_update(Actor *param_0)
{
    func_8008FB10(param_0->position, 120.0f, 0.0f, 92.0f);

    switch (param_0->unk70_10) {
        case 1:
            if (flag_getValue(func_80800050_chfaircoinbox(param_0))) {
                func_808000A4_chfaircoinbox(param_0, 3);
                break;
            }
            func_808002CC_chfaircoinbox(param_0);
        case 2:
        case 3:
        case 4:
            break;
    }
}

void func_80800264_chfaircoinbox(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0x10B4:
            func_80090708(0);
            break;

        case 0x10B5:
        case 0x10B6:
        case 0x10B7:
            func_808000A4_chfaircoinbox(arg0, 2);
            break;

        case 0x10B8:
            func_808000A4_chfaircoinbox(arg0, 3);
            break;
    }
}

void func_808002CC_chfaircoinbox(Actor *param_0)
{
    s32 dialog_id;

    D_80800490_chfaircoinbox.unk4 = D_808004AC_chfaircoinbox[param_0->unk74_7 - 0x32];
    dialog_id = func_80800000_chfaircoinbox(param_0);
    D_80800490_chfaircoinbox.unk0 = dialog_id;

    if (flag_getValue((u16) dialog_id)) {
        return;
    }

    dialog_id = _subaddiedialog_entrypoint_7(param_0, param_0->position, &D_80800490_chfaircoinbox);

    if (dialog_id != 0) {
        // Matching: empty else-if chain keeps the beq test for 0x10B5 (probably removed debug code).
        if (dialog_id == 0x10B5) {
        } else if (dialog_id == 0x10B6) {
        } else if (dialog_id == 0x10B7) {
        } else if (dialog_id == 0x10B4) {
        }
        func_80090734(1, param_0->position);
    }
}

s32 chfaircoinbox_entrypoint_0(Unk80132ED0* arg0, f32* arg1)
{
    ml_vec3f_copy(arg1, actorList_getFromMarker(arg0)->position);
    return TRUE;
}

void chfaircoinbox_entrypoint_1(Unk80132ED0* arg0)
{
    Actor* actor;

    actor = actorList_getFromMarker(arg0);
    _subaddiedialog_entrypoint_11(actor->unk0, ASSET_10B8_DIALOG_GRUNTY_WW_COIN_BOX_RIDE_OPEN, 4, actor->position, 0x8C);
}

// func_808003C4_chfaircoinbox
s32 chfaircoinbox_eventHandler(Actor *param_0, s32 param_1, CoinboxMessage param_2)
{
    switch (param_1) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800264_chfaircoinbox(param_0, param_2.local_1[0], param_2.local_1[1]);
            break;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_808004B8_chfaircoinbox, param_0->scale);
            break;
        default:
            return 0;
    }

    return 1;
}

ActorData* chfaircoinbox_entrypoint_2(void)
{
    return &D_808004C8_chfaircoinbox;
}
