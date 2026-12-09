#include "ch/stoneballcoach.h"

void func_80800140_chstoneballcoach(Actor* arg0);
void func_8080035C_chstoneballcoach(Actor* arg0);
s32 func_80800000_chstoneballcoach(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_808003A0_chstoneballcoach[3] = {{0.0f, 0, 0}, {4.0f, ASSET_7B_ANIM_FRIENDLY_STONY_IDLE, 0}, {4.0f, ASSET_7B_ANIM_FRIENDLY_STONY_IDLE, 0}};
f32 D_808003B8_chstoneballcoach[4] = {1.6e+02f, 1e+02f, 1e+02f, 4e+01f};
f32 D_808003C8_chstoneballcoach[3] = {-1.2e+03f, -3.5e+02f, -3.5e+02f};
ActorData D_808003D4_chstoneballcoach = {MARKER_257_STONE_BALL_COACH, PROP_173_STONE_BALL_COACH, ASSET_676_MODEL_FRIENDLY_STONY, 1, D_808003A0_chstoneballcoach, func_80800140_chstoneballcoach,
    func_80105834, actor_drawWithPreDrawEvent, 0, 0, 0.0f, 0, 0, {{8, 4}}, NULL, NULL, 0, 0, func_8080035C_chstoneballcoach,
    actor_new, {{-32768, 2}}, func_80800000_chstoneballcoach, NULL};

s32 func_80800000_chstoneballcoach(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_808003B8_chstoneballcoach, arg0->scale);
            break;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            arg0->unk70_10 = 1;
            break;

        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(arg0);
            modelRender_setAppendageVisibility(3, 1);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800090_chstoneballcoach(Actor* arg0, s32 textId, s32 arg2)
{
    if (textId) {
        gcdialog_showDialog(textId, arg2, arg0->position, arg0->unk0, 0, 0, ZOOMBOX_SPRITE_34_FRIENDLY_STONY_COACH);
        arg0->unk70_10 = 2;
        arg0->unk74_30 = 1;
    }
}

void func_80800100_chstoneballcoach(Actor* arg0)
{
    arg0->unk54 = func_8010CD28(arg0);
    if (!func_80102CF4(arg0, 1.0f)) {
        func_80102B2C(arg0, 1.0f);
    }
}

void func_80800140_chstoneballcoach(Actor* arg0)
{
    s32 textId;
    s32 arg;

    if (func_80090128()) {
        func_8010C820(arg0, 0x8C, 0x1E);
        func_80800100_chstoneballcoach(arg0);
    }
    if (arg0->unk70_10 == 1) {
        if (activePlayer_includedInTransformMask(0x80)) {
            if (func_8010CAC0(D_808003C8_chstoneballcoach, 0x96)) {
                if (!flag_getAndSetValue(FLAG_428_DIALOG_MT_MAYAN_KICKBALL_TRAINING_AREA, 1)) {
                    func_80800090_chstoneballcoach(arg0, ASSET_F23_DIALOG_KICKBALL_COACH_TRAINING_AREA, 6);
                }
            } else if (func_8010CAC0(arg0->position, 200) && func_8008FA60(0x80, 0)) {
                arg = 6;
                textId = 0;
                if (!flag_getAndSetValue(arg0->unk74_7 - 0x32 + FLAG_425_DIALOG_MT_MAYAN_KICKBALL_COACH_1, 1)) {
                    if (flag_getValue(FLAG_05F_MT_MAYAN_KICKBALL_SEMIFINAL_WON)) {
                        textId = arg0->unk74_7 + 0xEF8;
                    } else if (flag_getValue(FLAG_05E_MT_MAYAN_KICKBALL_QUARTERFINAL_WON)) {
                        textId = arg0->unk74_7 + 0xEF5;
                    } else {
                        textId = arg0->unk74_7 + 0xEF2;
                    }
                    arg = 0xE;
                } else if (func_80090080() && controller_getHeldFrames(0, 1)) {
                    if (flag_getValue(FLAG_05F_MT_MAYAN_KICKBALL_SEMIFINAL_WON)) {
                        textId = arg0->unk74_7 + 0xF18;
                    } else if (flag_getValue(FLAG_05E_MT_MAYAN_KICKBALL_QUARTERFINAL_WON)) {
                        textId = arg0->unk74_7 + 0xF15;
                    } else {
                        textId = arg0->unk74_7 + 0xF12;
                    }
                    arg = 0xE;
                }
                func_80800090_chstoneballcoach(arg0, textId, arg);
            }
        } else if (_subaddiedialog_entrypoint_6(arg0->position, arg0->rotation[1], 0x96, 0x46, 6)) {
            func_80800090_chstoneballcoach(arg0, arg0->unk74_7 + 0xF21, 0xE);
        }
    }
}

void func_8080035C_chstoneballcoach(Actor* arg0)
{
    func_80101EE4(arg0, rand_f());
}

ActorData* chstoneballcoach_entrypoint_0(void)
{
    return &D_808003D4_chstoneballcoach;
}
