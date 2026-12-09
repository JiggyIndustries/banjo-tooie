#include "common.h"
#include "core1/trig.h"
#include "core1/1E35920.h"
#include "core2/hudtimer.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/anim/boneoverride.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/float_asm.h"
#include "core2/musicplayer.h"
#include "core2/actorlist.h"
#include "core2/rand.h"
#include "core2/demo.h"
#include "core2/fx/weather_snow.h"
#include "core2/vtx/gclights.h"
#include "core2/asset.h"
#include "core2/model/modelRender.h"
#include "core2/viewport.h"
#include "core2/string.h"
#include "core2/frame/framesetup.h"
#include "core2/frame/jigsawbuffer.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actorspawn.h"
#include "fx/kern.h"
#include "gl/dbstring.h"
#include "gl/globalsettings.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/jiggy.h"

// The board's data.
typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ u32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ Unk80132ED0 *unk1C;
} JiggyGamenewData;

#define JIGGYGAMENEW_DATA(a) ((JiggyGamenewData *) (a)->actorData)

// The cursor's data.
typedef struct {
    /* 0x00 */ f32 unk0[3];
} JiggyGamenewData2;

#define JIGGYGAMENEW2_DATA(a) ((JiggyGamenewData2 *) (a)->actorData)

typedef struct {
    union {
        struct {
            /* 0x00 */ s32 unk0 : 8;
            /* 0x01 */ s32 unk1 : 8;
            /* 0x02 */ u32 unk2 : 8;
            /* 0x03 */ u32 unk3 : 8;
        };
        struct {
            /* 0x00 */ u8 pad0;
            /* 0x01 */ s8 unk1s;
        };
    };
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u8 pad6[2];
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC[3];
} JiggyPiece;

// The board's memory.
typedef struct {
    /* 0x000 */ JiggyPiece pieces[20];
    /* 0x1E0 */ u8 unk1E0[20];
    /* 0x1F4 */ s8 unk1F4[20];
    /* 0x208 */ s8 unk208[20];
    /* 0x21C */ char text[3][30];
    /* 0x276 */ u8 pad276[2];
} JiggyGamenewMem;

typedef struct {
    /* 0x00 */ f32 origin[3];
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ f32 unk18[2];
    /* 0x20 */ f32 unk20[2];
    /* 0x28 */ s32 selected;
    /* 0x2C */ s32 hovered;
    /* 0x30 */ f32 accelerationX;
    /* 0x34 */ f32 accelerationY;
    /* 0x38 */ s32 previousButtons;
    /* 0x3C */ f32 previousX;
    /* 0x40 */ f32 previousY;
} JiggyCursorMem;

// The piece highlights' memory.
typedef struct {
    /* 0x00 */ u8 unk0[20];
} JiggyGamenewMem2;

#define JIGGY_DISTANCE49                                                                           \
    (((local_0[0] - local_1[0]) * (local_0[0] - local_1[0])) +                                     \
     ((local_0[1] - local_1[1]) * (local_0[1] - local_1[1])))
extern f32 _sujiggy_entrypoint_3(s32);
extern s32 _sujiggy_entrypoint_12(void);
extern s32 _sujiggy_entrypoint_24(void);
extern void func_800C9C34(f32, s32, s32, s32);
extern void func_800CE980(s32, f32, s32);
typedef union {
    s32 local_0;
    s16 local_1[2];
} JiggyGameDialogEvent;
extern OSContPad *joy_getInputsPrimary(void);
extern f32 controller_clampAndNormaliseJoyAxis(s32, s32, s32);
extern void func_800C3F14(SfxId, f32);
extern void sfxsource_playHighPriority(SfxId);
extern void depthbuffer_clearRegion(Gfx **, s32, s32, s32, s32);
extern void func_800EDE54(void *, void *, void *, f32);
void func_80803668_chjiggygamenew(Unk80132ED0 *handle, GraphicsBuffers *gfx);
void func_808007E4_chjiggygamenew(JiggyPiece *pieces, s32 half, s32 index);
void func_80800B88_chjiggygamenew(Actor *param_0);
void func_8080356C_chjiggygamenew(Unk80132ED0 *param_0);
void func_80803598_chjiggygamenew(Unk80132ED0 *param_0);
void func_808035C4_chjiggygamenew(Unk80132ED0 *handle, f32 *out);
void func_808035FC_chjiggygamenew(Unk80132ED0 *param_0, f32 *param_1);
int func_8080363C_chjiggygamenew(Unk80132ED0 *param_0);
void func_80803928_chjiggygamenew(Unk80132ED0 *param_0, GraphicsBuffers *param_1);

void chJiggyGameNew_boardUpdate(Actor *param_0);
void func_808024F0_chjiggygamenew(Actor *board, GraphicsBuffers *gfx);
void func_8080245C_chjiggygamenew(Actor *arg0);
void chJiggyGameNew_boardInit(Actor *param_0);
s32 chJiggyGameNew_boardHandleEvent(Actor *actor, s32 event, s32 data);
void func_80802F3C_chjiggygamenew(Actor *actor);
void func_80803564_chjiggygamenew(Actor *arg0);
void func_80802E80_chjiggygamenew(Actor *actor);
void func_8080377C_chjiggygamenew(Actor *actor);

// The pieces' places on the board and on the tray.
f32 D_80803AE0_chjiggygamenew[20][3] = {
    {572.6f, 381.28f, -150.43f}, {572.6f, 381.28f, -184.97f}, {572.6f, 347.05f, -122.36f},
    {572.6f, 277.43f, -150.43f}, {572.6f, 277.43f, -219.51f}, {572.6f, 277.43f, -254.05f},
    {572.6f, 277.43f, -122.36f}, {572.6f, 381.28f, -219.51f}, {572.6f, 312.51f, -122.36f},
    {572.6f, 347.05f, -219.51f}, {572.6f, 312.51f, -150.43f}, {572.6f, 347.05f, -254.05f},
    {572.6f, 277.43f, -184.97f}, {572.6f, 347.05f, -150.43f}, {572.6f, 312.51f, -254.05f},
    {572.6f, 312.51f, -184.97f}, {572.6f, 312.51f, -219.51f}, {572.6f, 347.05f, -184.97f},
    {572.6f, 381.28f, -254.05f}, {572.6f, 381.28f, -122.36f},
};
f32 D_80803BD0_chjiggygamenew[20][3] = {
    {578.26f, 427.89f, -157.76f}, {578.26f, 427.89f, -196.87f}, {562.1f, 351.84f, -73.7f},
    {537.95f, 238.23f, -126.61f}, {537.63f, 236.71f, -204.83f}, {537.63f, 236.71f, -282.88f},
    {537.95f, 238.23f, -89.28f}, {577.94f, 426.36f, -235.98f}, {554.29f, 315.11f, -75.26f},
    {562.1f, 351.84f, -307.64f}, {545.87f, 275.49f, -68.97f}, {570.52f, 391.46f, -307.81f},
    {537.63f, 236.71f, -165.72f}, {570.19f, 389.93f, -68.97f}, {553.97f, 313.58f, -309.36f},
    {537.77f, 237.4f, -243.61f}, {545.87f, 275.49f, -309.2f}, {578.29f, 428.03f, -118.98f},
    {577.94f, 426.36f, -276.65f}, {578.26f, 427.89f, -81.49f},
};
u8 D_80803CC0_chjiggygamenew[20][4] = {
        0x0, 0x0, 0x0, 0x3C, 0x0, 0x0, 0x0, 0x3D, 0x0, 0x0, 0x0, 0x3F, 0x0, 0x0, 0x0, 0x40,
        0x0, 0x0, 0x0, 0x42, 0x0, 0x0, 0x0, 0x41, 0x0, 0x0, 0x0, 0x43, 0x0, 0x0, 0x0, 0x3A,
        0x0, 0x0, 0x0, 0x32, 0x0, 0x0, 0x0, 0x30, 0x0, 0x0, 0x0, 0x2E, 0x0, 0x0, 0x0, 0x3E,
        0x0, 0x0, 0x0, 0x2A, 0x0, 0x0, 0x0, 0x33, 0x0, 0x0, 0x0, 0x2F, 0x0, 0x0, 0x0, 0x31,
        0x0, 0x0, 0x0, 0x2D, 0x0, 0x0, 0x0, 0x34, 0x0, 0x0, 0x0, 0x3B, 0x0, 0x0, 0x0, 0x39};
f32 D_80803D10_chjiggygamenew[3] = {222.38f, 328.9f, -186.4f};
f32 D_80803D1C_chjiggygamenew[3] = {0.0f, 2.7e+02f, 0.0f};
f32 D_80803D28_chjiggygamenew = 0.996982f;
s32 D_80803D2C_chjiggygamenew[2] = {100, 100};
ActorAnimation D_80803D34_chjiggygamenew[2] = {{0.0f, 0, 0}, {2.0f, ASSET_3D7_ANIM_JIGGY_BOARD_UNKNOWN, 68}};
ActorData D_80803D44_chjiggygamenew = {MARKER_158_GENERIC, PROP_1DF_JIGGYWIGGY_CHALLENGE_BOARD, ASSET_863_MODEL_JIGGYWIGGY_CHALLENGE_BOARD, 1, D_80803D34_chjiggygamenew, chJiggyGameNew_boardUpdate, func_80102EC0,
    func_808024F0_chjiggygamenew, 0, 0, 0.0f, 0, 0, {{64, 5156}}, func_8080245C_chjiggygamenew,
    NULL, 0x278, 0, chJiggyGameNew_boardInit, actor_new, {{-32768, 8194}},
    chJiggyGameNew_boardHandleEvent, NULL};
f32 D_80803D8C_chjiggygamenew[2][4] = {62.0f, 2.4e+02f, 48.0f, 183.0f,
                                           85.0f, 2.2e+02f, 48.0f, 183.0f};
s32 D_80803DAC_chjiggygamenew[4] = {0xD8, 0xD8, 0xD8, 0xFF};
s32 D_80803DBC_chjiggygamenew[4] = {0xFF, 0x60, 0x50, 0xFF};
f32 D_80803DCC_chjiggygamenew[3] = {0.7f, 0.0f, -0.6f};
f32 D_80803DD8_chjiggygamenew[3] = {530.0f, 328.9f, -186.4f};
u8 D_80803DE4_chjiggygamenew[20] = {0xC6, 0x5F, 0xD6, 0x68, 0xD9, 0x67, 0x96, 0x8D, 0x88, 0xA5,
                                        0x88, 0xA6, 0x88, 0xA8, 0x6D, 0xA8, 0x6B, 0x7D, 0x76, 0x8D};
u8 D_80803DF8_chjiggygamenew[14] = {0x76, 0x5F, 0x94, 0x67, 0x9F, 0x70, 0x8C,
                                        0xA5, 0x8C, 0xA6, 0x8C, 0xA8, 0x95, 0x64};
ActorAnimation D_80803E08_chjiggygamenew[9] = {
    {0.0f, 0, 0},
    {1.0f, ASSET_3D0_ANIM_JIGGY_CURSOR_IDLE, 73},
    {1.0f, ASSET_3D3_ANIM_JIGGY_CURSOR_HOLD, 73},
    {0.4f, ASSET_3D2_ANIM_JIGGY_CURSOR_ROTATE_LEFT, 74},
    {0.4f, ASSET_3D1_ANIM_JIGGY_CURSOR_ROTATE_RIGHT, 74},
    {0.3f, ASSET_3CF_ANIM_JIGGY_CURSOR_DROP, 73},
    {0.4f, ASSET_3D5_ANIM_JIGGY_CURSOR_PLACE, 74},
    {2.6f, ASSET_3D4_ANIM_JIGGY_CURSOR_WIN, 74},
    {2.6f, ASSET_3D6_ANIM_JIGGY_CURSOR_LOSE, 74},
};
ActorData D_80803E50_chjiggygamenew = {MARKER_158_GENERIC, PROP_1E2_JIGGYWIGGY_CHALLENGE_CURSOR, ASSET_862_MODEL_CURSOR, 1, D_80803E08_chjiggygamenew, func_80802F3C_chjiggygamenew, func_80102EC0,
    func_8010A730, 0, 0, 0.0f, 0, 0, {{64, 1092}}, func_80803564_chjiggygamenew,
    NULL, 0x44, 0, func_80802E80_chjiggygamenew, actor_new, {{-32768, 2}}, NULL,
    NULL};
s16 D_80803E98_chjiggygamenew[6] = {19, SFX_448_LOCKUP_CLOSING, 22, 24000, 27, 0};
f32 D_80803EA4_chjiggygamenew[3] = {-1e+01f, 15.0f, -35.0f};
f32 D_80803EB0_chjiggygamenew[3] = {-1e+01f, 5.0f, -5e+01f};
ActorData D_80803EBC_chjiggygamenew = {MARKER_158_GENERIC, PROP_1DE_JIGGYWIGGY_CHALLENGE_PIECE_HIGHLIGHT, ASSET_864_MODEL_JIGGYWIGGY_CHALLENGE_PIECE_HIGHLIGHT, 1, NULL, func_8080377C_chjiggygamenew, func_80102EC0, func_8010A730,
    0, 0, 0.0f, 0, 0, {{64, 5124}}, NULL, NULL, 0x14, 0, NULL, actor_new, {{-32768,
    8194}}, NULL, NULL};
s32 D_80803F04_chjiggygamenew[4] = {0x60, 0x60, 0x60, 0xFF};
s32 D_80803F14_chjiggygamenew[4] = {0xFF, 0xFF, 0xFF, 0xFF};
u8 D_80803F30[16];

ActorData* chjiggygamenew_entrypoint_0(void)
{
    return &D_80803D44_chjiggygamenew;
}
int func_8080000C_chjiggygamenew(Unk80132ED0 *param_0)
{
    Actor *data;
    data = actorList_getFromMarker(param_0);
    return JIGGYGAMENEW_DATA(data)->unk8;
}

s32 func_80800030_chjiggygamenew(Unk80132ED0 *param_0, s32 index)
{
    Actor *actor;
    JiggyGamenewMem *data;

    actor = actorList_getFromMarker(param_0);
    data = actor_getAdditionalMem(actor, 0);
    if (index < 20) {
        if (data->pieces[data->unk1F4[index]].unk4 == 0x6B54 ||
            data->pieces[data->unk1F4[index]].unk4 == 0xC) {
            data->pieces[data->unk1F4[index]].unk8 = 0.0f;
            func_808007E4_chjiggygamenew(data->pieces, ROM_HIDDEN(0x78, 0xF018), data->unk1F4[index]);
            JIGGYGAMENEW_DATA(actor)->unkC = data->unk1F4[index];
            data->unk1F4[index] = -1;
            return 1;
        }
        return 0;
    }
    index -= 20;
    if (data->unk208[index] != -1) {
        data->pieces[data->unk208[index]].unk8 = 0.0f;
        func_808007E4_chjiggygamenew(data->pieces, ROM_HIDDEN(0xF54, 0xB41D), data->unk208[index]);
        JIGGYGAMENEW_DATA(actor)->unkC = data->unk208[index];
        data->unk208[index] = -1;
        return 2;
    }
    return 0;
}

void func_80800158_chjiggygamenew(Unk80132ED0 *param_0)
{
    Actor *actor;
    JiggyGamenewMem *data;
    actor = actorList_getFromMarker(param_0);
    data = actor_getAdditionalMem(actor, 0);
    data->pieces[JIGGYGAMENEW_DATA(actor)->unkC].unk8 = 0;
    func_808007E4_chjiggygamenew(data->pieces, ROM_HIDDEN(0xEB0, 0x32D4), JIGGYGAMENEW_DATA(actor)->unkC);
    func_808035C4_chjiggygamenew(actor->unk3C,
                                 data->pieces[JIGGYGAMENEW_DATA(actor)->unkC].unkC);

    data->unk1F4[data->pieces[JIGGYGAMENEW_DATA(actor)->unkC].unk1] = (s8) JIGGYGAMENEW_DATA(actor)->unkC;
    JIGGYGAMENEW_DATA(actor)->unkC = -1;
}

s32 func_8080020C_chjiggygamenew(Unk80132ED0 *param_0, s32 index)
{
    Actor *actor;
    JiggyGamenewMem *data;

    actor = actorList_getFromMarker(param_0);
    data = actor_getAdditionalMem(actor, 0);
    if (data->unk208[index] == -1) {
        if (index == JIGGYGAMENEW_DATA(actor)->unkC &&
            data->pieces[JIGGYGAMENEW_DATA(actor)->unkC].unk0 == 0) {
            data->pieces[JIGGYGAMENEW_DATA(actor)->unkC].unk8 = 0.0f;
            func_808007E4_chjiggygamenew(data->pieces, ROM_HIDDEN(0x2E4, 0xE825), JIGGYGAMENEW_DATA(actor)->unkC);
            func_808035C4_chjiggygamenew(actor->unk3C,
                                         data->pieces[JIGGYGAMENEW_DATA(actor)->unkC].unkC);
            return 1;
        }
        if (data->pieces[index].unk4 != 0x18 && data->unk208[index] == -1) {
            data->pieces[JIGGYGAMENEW_DATA(actor)->unkC].unk8 = 0.0f;
            func_808007E4_chjiggygamenew(data->pieces, ROM_HIDDEN(0x194, 0xB825), JIGGYGAMENEW_DATA(actor)->unkC);
            func_808035C4_chjiggygamenew(actor->unk3C,
                                         data->pieces[JIGGYGAMENEW_DATA(actor)->unkC].unkC);
            data->pieces[JIGGYGAMENEW_DATA(actor)->unkC].unk3 = index;
            data->unk208[index] = JIGGYGAMENEW_DATA(actor)->unkC;
            return 0;
        }
    }
    return -1;
}

void func_80800368_chjiggygamenew(Unk80132ED0 *param_0)
{
    Actor *actor;
    JiggyPiece *pieces;
    s32 index;

    actor = actorList_getFromMarker(param_0);
    pieces = actor_getAdditionalMem(actor, 0);
    index = JIGGYGAMENEW_DATA(actor)->unkC;
    if (pieces[index].unk4 != 0x800) {
        if (pieces[index].unk4 == 0x1FFF) {
            pieces[index].unk0--;
        }
    } else {
        pieces[index].unk0++;
    }
    if (pieces[index].unk0 < 0) {
        pieces[index].unk0 += 4;
    }
    if (pieces[index].unk0 >= 4) {
        pieces[index].unk0 -= 4;
    }
    pieces[index].unk8 = 0.0f;
    func_808007E4_chjiggygamenew(pieces, ROM_HIDDEN(0x55C, 0x1FFF), index);
}

void func_80800424_chjiggygamenew(Unk80132ED0 *param_0)
{
    Actor *actor;
    JiggyPiece *pieces;
    s32 index;

    actor = actorList_getFromMarker(param_0);
    pieces = actor_getAdditionalMem(actor, 0);
    index = JIGGYGAMENEW_DATA(actor)->unkC;
    if (pieces[index].unk4 != 0x800) {
        if (pieces[index].unk4 == 0x1FFF) {
            pieces[index].unk0--;
        }
    } else {
        pieces[index].unk0++;
    }
    if (pieces[index].unk0 < 0) {
        pieces[index].unk0 += 4;
    }
    if (pieces[index].unk0 >= 4) {
        pieces[index].unk0 -= 4;
    }
    pieces[index].unk8 = 0.0f;
    func_808007E4_chjiggygamenew(pieces, ROM_HIDDEN(0x7F4, 0x800), index);
}

// Stops the timer and says the result, against the record for the super special challenge.
// func_808004E0_chjiggygamenew
void __chJiggyGameNew_onSolved(Unk80132ED0 *param_0)
{
    Actor *actor;
    s32 dialog_id;
    u32 unk_0;

    actor = actorList_getFromMarker(param_0);
    if (!actor->unk64_20 && func_800CEAA8(4)) {
        func_800CE88C(4, 0);
    }
    func_80803598_chjiggygamenew(actor->unk3C);
    if (_sujiggy_entrypoint_21()) {
        unk_0 = _sujiggy_entrypoint_24();
        actor->unk6C_0 =
            (s32) (JIGGYGAMENEW_DATA(actor)->unk18 - JIGGYGAMENEW_DATA(actor)->unk0);
        if (unk_0 == 0) {
            func_800C9C34(0.25f, 0x83, 0, 2000);
            timedFunc_set_1(0.3f, comusic_playTrack, 0x10);
            dialog_id = ASSET_1564_DIALOG_JIGGYWIGGY_SUPER_SPECIAL_CHALLENGE_FIRST_RECORD;
        } else if (unk_0 < actor->unk6C_0) {
            func_800C9C34(0.25f, 0x83, 0, 2000);
            timedFunc_set_1(0.3f, comusic_playTrack, 0x17);
            dialog_id = ASSET_1563_DIALOG_JIGGYWIGGY_SUPER_SPECIAL_CHALLENGE_RECORD_NOT_BEATEN;
        } else if (unk_0 == actor->unk6C_0) {
            func_800C9C34(0.25f, 0x83, 0, 2000);
            timedFunc_set_1(0.3f, comusic_playTrack, 0x17);
            dialog_id = ASSET_1562_DIALOG_JIGGYWIGGY_SUPER_SPECIAL_CHALLENGE_RECORD_EQUALED;
        } else {
            func_800C9C34(0.25f, 0x83, 0, 2000);
            timedFunc_set_1(0.3f, comusic_playTrack, 0x10);
            dialog_id = ASSET_1561_DIALOG_JIGGYWIGGY_SUPER_SPECIAL_CHALLENGE_NEW_RECORD;
        }
    } else {
        func_800C9C34(0.25f, 0x83, 0, 2000);
        timedFunc_set_1(0.3f, comusic_playTrack, 0x10);
        dialog_id = ASSET_14FA_DIALOG_JIGGYWIGGY_CHALLENGE_COMPLETE;
    }
    func_800C082C(0);
    _subaddiedialog_entrypoint_11(actor->unk0, dialog_id, 0x4C6, 0, ZOOMBOX_SPRITE_97_JIGGYWIGGY);
    func_800C082C(1);
    JIGGYGAMENEW_DATA(actor)->unk10 = 6;
}

// Stops the timer and asks whether to try again.
// func_808006E0_chjiggygamenew
void __chJiggyGameNew_onTimeUp(Unk80132ED0 *param_0, s32 param_1, s32 dialog_id)
{
    Actor *actor;
    actor = actorList_getFromMarker(param_0);
    if (!actor->unk64_20 && func_800CEAA8(4))
        func_800CE88C(4, 0);
    func_8080356C_chjiggygamenew(actor->unk3C);
    func_800C9C34(0.25f, 0x83, 0, 2000);
    timedFunc_set_1(0.3f, comusic_playTrack, 0x17);
    JIGGYGAMENEW_DATA(actor)->unk10 = 6;
    if (_sujiggy_entrypoint_21())
        dialog_id = 0x155E;
    func_800C082C(0);
    _subaddiedialog_entrypoint_11(actor->unk0, dialog_id, 0x4C6, 0, ZOOMBOX_SPRITE_97_JIGGYWIGGY);
    func_800C082C(1);
    func_80800B88_chjiggygamenew(actor);
}

int func_808007BC_chjiggygamenew(Unk80132ED0 *param_0)
{
    Actor *data = actorList_getFromMarker(param_0);
    return JIGGYGAMENEW_DATA(data)->unk10 == 5;
}

// half is ROM_HIDDEN(the offset of a halfword, the halfword).
void func_808007E4_chjiggygamenew(JiggyPiece *pieces, s32 half, s32 index)
{
#if ANTI_TAMPER
    u32 word;
    rom_read_word(half + 0xB0000000, &word);
    pieces[index].unk4 = word & 0xFFFF;
#else
    pieces[index].unk4 = half;
#endif
}

// Resets the board and scatters pieces, rotations and slot ids randomly.
void func_80800834_chjiggygamenew(Actor *param_0)
{
    s32 i;
    s32 i4; // Matching: unused local, needed for the stack frame slot.
    s32 taken[20];
    s32 order[20];
    JiggyPiece *tile;
    JiggyGamenewMem *board;
    s8 rotation;
    s32 slot;
    s32 pick;

    board = actor_getAdditionalMem(param_0, 0);
    for (i = 0; i < 20; i++) {
        board->pieces[i].unk1 = -1;
        board->pieces[i].unk0 = 0;
        board->pieces[i].unk2 = 0;
        func_808007E4_chjiggygamenew(board->pieces, ROM_HIDDEN(0x934, 0x18), i);
        taken[i] = 0;
        board->unk1F4[i] = -1;
        board->unk208[i] = -1;
    }
    for (i = 0; i < 20 - _sujiggy_entrypoint_6(JIGGYGAMENEW_DATA(param_0)->unk14); i++) {
        do {
            pick = rand2_iBounded(0, 20);
        } while (taken[pick]);

        order[i] = pick;
        taken[pick] = -1;
    }
    for (i = 0; i < 20 - _sujiggy_entrypoint_6(JIGGYGAMENEW_DATA(param_0)->unk14); i++) {
        do {
            slot = rand2_iBounded(0, 20);
        } while (board->pieces[slot].unk1 != -1);

        tile = &board->pieces[slot];
        tile->unk1 = order[i];
        func_808007E4_chjiggygamenew(board->pieces, ROM_HIDDEN(0xA4, 0x3000), slot);
        tile->unk8 = 2.0f;
        board->unk1F4[order[i]] = slot;
    }
    for (i = 0; i < _sujiggy_entrypoint_7(JIGGYGAMENEW_DATA(param_0)->unk14); i++) {
        rotation = rand2_iBounded(1, 3);

        if (!(rand2_f() < 0.5f)) {
            rotation = -rotation;
        }

        do {
            pick = rand2_iBounded(0, 20);
        } while (board->pieces[pick].unk0);
        board->pieces[pick].unk0 = rotation;
    }
    for (i = 1; i != 21; i++) {
        do {
            slot = rand2_iBounded(0, 20);
        } while (board->pieces[slot].unk2);

        board->pieces[slot].unk2 = i;
    }
    JIGGYGAMENEW_DATA(param_0)->unkC = -1;
}

void func_80800AF8_chjiggygamenew(Actor *param_0)
{
    JiggyPiece *cells;
    s32 i;
    cells = actor_getAdditionalMem(param_0, 0);
    for (i = 0; i < 20; i++) {
        if (cells[i].unk4 == 0x3000) {
            func_808007E4_chjiggygamenew(cells, ROM_HIDDEN(0x844, 0x6B54), i);
            cells[i].unk8 = 0.0f;
        }
    }
}

void func_80800B88_chjiggygamenew(Actor *param_0)
{
    JiggyPiece *pieces;
    s32 i;

    pieces = actor_getAdditionalMem(param_0, 0);
    for (i = 0; i < 20; i++) {
        if (pieces[i].unk4 != 0x18 && pieces[i].unk4 != 0x2A1) {
            switch (pieces[i].unk4) {
                case 0:
                case 0x800:
                case 0x1FFF:
                    func_808035C4_chjiggygamenew(param_0->unk3C, pieces[i].unkC);
                    break;
                case 0xA000:
                    ml_vec3f_copy(pieces[i].unkC, D_80803AE0_chjiggygamenew[pieces[i].unk3]);
                    break;
                default:
                    ml_vec3f_copy(pieces[i].unkC, D_80803BD0_chjiggygamenew[pieces[i].unk1]);
            }
            func_808007E4_chjiggygamenew(pieces, ROM_HIDDEN(0x9EC, 0x2A1), i);
            pieces[i].unk8 = 1.5f;
            return;
        }
    }
}

// Updates each piece's animation state and sets its model position, rotation and scale.
void func_80800CC0_chjiggygamenew(Actor *param_0)
{
    extern u8 D_80803CC0_chjiggygamenew[][4];

    JiggyPiece *pieces;
    s32 i;
    Unkfunc_800E0960_1 *handle;
    f32 scale;
    f32 rotation;
    f32 pos[3];
    f32 unk_0;

    pieces = actor_getAdditionalMem(param_0, 0);
    handle = func_8010262C(param_0->unk0, 0x3C);

    if (handle == 0) {
        return;
    }

    func_800E0ACC(handle);
    func_800E0AF0(handle, 1.0f);

    for (i = 0; i < 20; i++) {
        JiggyPiece *piece = &pieces[i];
        f32 progress;

        switch (piece->unk4) {
            case 0x18:
                scale = 1;
                rotation = 0.0f;
                unk_0 = 0.0f;

                ml_vec3f_assign_value(pos, 0.0f, 0.0f, 0.0f);
                break;

            case 0x3000:

                if (timer_reachedZero_dupe(&piece->unk8)) {
                    func_808007E4_chjiggygamenew(pieces, ROM_HIDDEN(0x844, 0x6B54), i);
                }

                unk_0 = func_800F12D4(piece->unk8, 2.0f, 0.0f, 0.0f, 1.0f);

                ml_getdiff_vec3f(pos, D_80803BD0_chjiggygamenew[piece->unk1],
                                 D_80803AE0_chjiggygamenew[i]);

                pos[0] -= ml_sin_deg(unk_0 * 180.0f) * (100.0f + 10.0f * (f32) piece->unk2);

                rotation = (f32) piece->unk0 * 90.0f;
                scale = 0.75f;
                break;

            case 0x6B54:
                if (JIGGYGAMENEW_DATA(param_0)->unk8 == (1 + (&piece->unk1s)[0])) {
                    if (func_8080363C_chjiggygamenew(param_0->unk3C)) {
                        piece->unk8 = 0.0f;
                        func_808007E4_chjiggygamenew(pieces, ROM_HIDDEN(0x12C, 0xC), i);
                    }
                }

                scale = 0.75f;
                unk_0 = 1;

                ml_getdiff_vec3f(pos, D_80803BD0_chjiggygamenew[piece->unk1],
                                 D_80803AE0_chjiggygamenew[i]);

                rotation = (f32) piece->unk0 * 90.0f;
                break;

            case 0x2A1: {
                progress = piece->unk8;

                if (timer_reachedZero_dupe(&piece->unk8)) {
                    func_808007E4_chjiggygamenew(pieces, ROM_HIDDEN(0x934, 0x18), i);
                    func_80800B88_chjiggygamenew(param_0);
                } else if (0.75f < progress && piece->unk8 <= 0.75f) {
                    func_80800B88_chjiggygamenew(param_0);
                }

                unk_0 = func_800F12D4(piece->unk8, 1.5f, 0.0f, 1.0f, 0.0f);

                ml_getdiff_vec3f(pos, piece->unkC, D_80803AE0_chjiggygamenew[i]);

                progress = unk_0 * 180.0f;
                pos[0] -= ml_sin_deg(progress) * 100.0f +
                          ml_sin_deg(progress) * 10.0f * (f32) piece->unk2;

                rotation = (f32) piece->unk0 * 90.0f;
                scale = 0.75f;
                break;
            }

            case 0xC: {
                if (timer_reachedValueInc(&piece->unk8, 0.2f)) {
                    piece->unk8 = 0.0f;

                    if (JIGGYGAMENEW_DATA(param_0)->unk8 != (1 + (&piece->unk1s)[0])) {
                        func_808007E4_chjiggygamenew(pieces, ROM_HIDDEN(0x844, 0x6B54), i);
                    }
                }

                unk_0 = 1;

                ml_getdiff_vec3f(pos, D_80803BD0_chjiggygamenew[piece->unk1],
                                 D_80803AE0_chjiggygamenew[i]);

                rotation = (f32) piece->unk0 * 90.0f;

                scale =
                    ml_sin_deg(ml_map_f(piece->unk8, 0.0f, 0.2f, 0.0f, 1.0f) * 360.0f) * 0.1f +
                    0.75f;
                break;
            }

            case 0xF018: {
                f32 dest[3];
                f32 progress;

                if (timer_reachedValueInc(&piece->unk8, 0.2f)) {
                    func_808007E4_chjiggygamenew(pieces, ROM_HIDDEN(0x470, 0x0), i);
                }

                progress = ml_map_f(piece->unk8, 0.0f, 0.2f, 0.0f, 1.0f);

                unk_0 = 1;

                ml_getdiff_vec3f(pos, D_80803BD0_chjiggygamenew[piece->unk1],
                                 D_80803AE0_chjiggygamenew[i]);

                func_808035C4_chjiggygamenew(param_0->unk3C, dest);

                ml_getdiff_vec3f(dest, dest, D_80803AE0_chjiggygamenew[i]);

                ml_vec3f_interpolate(pos, pos, dest, progress);

                rotation = (f32) piece->unk0 * 90.0f;

                scale = ml_mapNormal_f(progress, 0.75f, 1.1f);
                break;
            }

            case 0:
                unk_0 = 1;

                func_808035C4_chjiggygamenew(param_0->unk3C, pos);

                scale = 1.1f;

                ml_getdiff_vec3f(pos, pos, D_80803AE0_chjiggygamenew[i]);

                rotation = (f32) piece->unk0 * 90.0f;
                break;

            case 0x1FFF: {
                f32 progress;

                if (timer_reachedValueInc(&piece->unk8, 0.2f)) {
                    piece->unk8 = 0.0f;

                    func_808007E4_chjiggygamenew(pieces, ROM_HIDDEN(0x470, 0x0), i);

                    progress = 0.0f;

                    piece->unk0 -= 1;

                    if (piece->unk0 >= 4) {
                        piece->unk0 -= 4;
                    }
                } else {
                    progress = ml_map_f(piece->unk8, 0.0f, 0.2f, 0.0f, 1.0f);
                }

                unk_0 = 1;
                scale = 1.1f;

                func_808035C4_chjiggygamenew(param_0->unk3C, pos);

                ml_getdiff_vec3f(pos, pos, D_80803AE0_chjiggygamenew[i]);

                rotation = (f32) piece->unk0 * 90.0f - 90.0f * progress;
                break;
            }

            case 0x800: {
                f32 progress;

                if (timer_reachedValueInc(&piece->unk8, 0.2f)) {
                    func_808007E4_chjiggygamenew(pieces, ROM_HIDDEN(0x470, 0x0), i);

                    progress = 0.0f;

                    piece->unk0 += 1;

                    if (piece->unk0 >= 4) {
                        piece->unk0 -= 4;
                    }
                } else {
                    progress = ml_map_f(piece->unk8, 0.0f, 0.2f, 0.0f, 1.0f);
                }

                unk_0 = 1;
                scale = 1.1f;

                func_808035C4_chjiggygamenew(param_0->unk3C, pos);

                ml_getdiff_vec3f(pos, pos, D_80803AE0_chjiggygamenew[i]);

                rotation = (f32) piece->unk0 * 90.0f + 90.0f * progress;
                break;
            }

            case 0x32D4: {
                f32 dest[3];
                f32 progress;

                if (timer_reachedValueInc(&piece->unk8, 0.2f)) {
                    func_808007E4_chjiggygamenew(pieces, ROM_HIDDEN(0x844, 0x6B54), i);
                }

                progress = ml_map_f(piece->unk8, 0.0f, 0.2f, 1.0f, 0.0f);

                unk_0 = 1;

                ml_getdiff_vec3f(pos, D_80803BD0_chjiggygamenew[piece->unk1],
                                 D_80803AE0_chjiggygamenew[i]);

                ml_getdiff_vec3f(dest, piece->unkC, D_80803AE0_chjiggygamenew[i]);

                ml_vec3f_interpolate(pos, pos, dest, progress);

                rotation = (f32) piece->unk0 * 90.0f;

                scale = ml_mapNormal_f(progress, 0.75f, 1.1f);
                break;
            }

            case 0xB825: {
                f32 dest[3];
                f32 progress;

                if (timer_reachedValueInc(&piece->unk8, 0.2f)) {
                    func_808007E4_chjiggygamenew(pieces, ROM_HIDDEN(0x19C, 0xA000), i);
                }

                progress = ml_map_f(piece->unk8, 0.0f, 0.2f, 0.0f, 1.0f);

                unk_0 = 1;

                ml_getdiff_vec3f(dest, D_80803AE0_chjiggygamenew[piece->unk3],
                                 D_80803AE0_chjiggygamenew[i]);

                dest[0] -= progress * 20.0f;

                ml_getdiff_vec3f(pos, piece->unkC, D_80803AE0_chjiggygamenew[i]);

                ml_vec3f_interpolate(pos, pos, dest, progress);

                rotation = (f32) piece->unk0 * 90.0f;

                scale = ml_mapNormal_f(progress, 1.1f, 1.0f);
                break;
            }

            case 0xA000:
                unk_0 = 1;
                ml_getdiff_vec3f(pos, D_80803AE0_chjiggygamenew[piece->unk3],
                                 D_80803AE0_chjiggygamenew[i]);
                scale = 1.0f;
                pos[0] -= 20.0f;
                rotation = (f32) piece->unk0 * 90.0f;
                break;

            case 0xB41D: {
                f32 dest[3];

                if (timer_reachedValueInc(&piece->unk8, 0.2f)) {
                    func_808007E4_chjiggygamenew(pieces, ROM_HIDDEN(0x470, 0x0), i);
                }

                progress = ml_map_f(piece->unk8, 0.0f, 0.2f, 1.0f, 0.0f);

                unk_0 = 1;

                ml_getdiff_vec3f(dest, D_80803AE0_chjiggygamenew[piece->unk3],
                                 D_80803AE0_chjiggygamenew[i]);

                dest[0] -= progress * 20.0f;

                func_808035C4_chjiggygamenew(param_0->unk3C, pos);

                ml_getdiff_vec3f(pos, pos, D_80803AE0_chjiggygamenew[i]);

                ml_vec3f_interpolate(pos, pos, dest, progress);

                rotation = (f32) piece->unk0 * 90.0f;

                scale = ml_mapNormal_f(progress, 1.1f, 1.0f);
                break;
            }

            case 0xE825:

                if (timer_reachedValueInc(&piece->unk8, 0.2f)) {
                    func_808007E4_chjiggygamenew(pieces, ROM_HIDDEN(0x934, 0x18), i);
                }

                unk_0 = ml_map_f(piece->unk8, 0.0f, 0.2f, 1.0f, 0.0f);

                scale = 1;
                rotation = 0.0f;

                ml_getdiff_vec3f(pos, piece->unkC, D_80803AE0_chjiggygamenew[i]);
        }

        ml_vec3f_apply_scale(pos, 0.01f);

        func_800E0C20(handle, D_80803CC0_chjiggygamenew[i][3], unk_0, pos[0], pos[1],
                      pos[2]);

        func_800E0AFC(handle, D_80803CC0_chjiggygamenew[i][3], unk_0, rotation, 0.0f, 0.0f);

        func_800E0B8C(handle, D_80803CC0_chjiggygamenew[i][3], unk_0, scale, scale,
                      scale);
    }
}

// local_0/local_1 are used by the JIGGY_DISTANCE49 macro.
int func_808019E0_chjiggygamenew(Actor *param_0)
{
    f32 local_1[2];
    f32 local_0[2];
    f32 best_dist;
    f32 local_7;
    s32 best_index;
    s32 table;
    s32 i;
    f32 local_6;
    best_dist = -1.0f;
    best_index = 0;
    func_808035FC_chjiggygamenew(param_0->unk3C, local_0);
    table = _settings_isWideScreenEnabled() ? 1 : 0;
    if (local_0[0] >= D_80803D8C_chjiggygamenew[table][0] &&
        local_0[0] <= D_80803D8C_chjiggygamenew[table][1] &&
        local_0[1] >= D_80803D8C_chjiggygamenew[table][2] &&
        local_0[1] <= D_80803D8C_chjiggygamenew[table][3]) {
        for (i = 0; i != 20; i++) {
            func_800E4140(D_80803AE0_chjiggygamenew[i], local_1);

            if (best_dist == -1.0f || JIGGY_DISTANCE49 < best_dist) {
                best_index = i;
                best_dist = JIGGY_DISTANCE49;
            }
        }
        return best_index + 21;
    }
    for (i = 0; i != 20; i++) {
        func_800E4140(D_80803BD0_chjiggygamenew[i], local_1);
        if (best_dist == -1.0f || JIGGY_DISTANCE49 < best_dist) {
            best_index = i;
            best_dist = JIGGY_DISTANCE49;
        }
    }
    if (best_dist < 625.0f)
        return best_index + 1;
    return 0;
}

int func_80801C20_chjiggygamenew(Actor *param_0)
{
    JiggyPiece *cells;
    s32 i;
    cells = actor_getAdditionalMem(param_0, 0);
    for (i = 0; i < 20; i++) {
        if (cells[i].unk4 != 0x18)
            return 0;
    }
    return 1;
}

int func_80801CB0_chjiggygamenew(Actor *param_0, s32 param_1, JiggyPiece *param_2)
{
    s32 type;

    type = param_2[param_1].unk4;
    return (type == 0x6B54) || (type == 0xC);
}

void func_80801CE8_chjiggygamenew(Actor *param_0)
{
    JiggyGamenewMem *data;
    s32 target;
    s32 unk_0;
    s32 i;
    u8 prev_state;
    void *handle;

    data = actor_getAdditionalMem(param_0, 0);
    target = JIGGYGAMENEW_DATA(param_0)->unk8 - 1;
    unk_0 = func_8080363C_chjiggygamenew(param_0->unk3C);
    for (i = 0; i != 20; i++) {
        prev_state = data->unk1E0[i];
        if (target == data->pieces[i].unk1 && unk_0 &&
            func_80801CB0_chjiggygamenew(param_0, i, data->pieces)) {
            data->unk1E0[i] = 1;
        } else
            data->unk1E0[i] = 0;
        if (prev_state != data->unk1E0[i]) {
            handle = func_8010649C(param_0, i + 0x190);

            switch (data->unk1E0[i]) {
                case 1:
                    func_800EDE54(handle, D_80803DAC_chjiggygamenew, D_80803DBC_chjiggygamenew, 0.1f);
                    break;
                case 0:
                    func_800EDE54(handle, D_80803DBC_chjiggygamenew, D_80803DAC_chjiggygamenew, 0.3f);
            }
        }
    }
}

// param_1 0 sets up the time limit and the timer in core slot 4; 1 plays untimed.
// func_80801E4C_chjiggygamenew
void __chJiggyGameNew_startPlay(Actor *param_0, s32 param_1)
{
    f32 time_limit;

    flag_setValueTrue(FLAG5_D49_TEMPCOPY_ATTEMPTED_JIGGYWIGGY_PUZZLE);
    if (param_1 == 0) {
        time_limit = _sujiggy_entrypoint_3(JIGGYGAMENEW_DATA(param_0)->unk14);
        JIGGYGAMENEW_DATA(param_0)->unk0 = time_limit;
        JIGGYGAMENEW_DATA(param_0)->unk18 = time_limit;
        func_800CE8D8(4, time_limit, (s32) time_limit);
        func_800CE88C(4, 1);
        JIGGYGAMENEW_DATA(param_0)->unk4 = osGetCount();
    }
    JIGGYGAMENEW_DATA(param_0)->unk10 = 5;
    param_0->unk64_20 = param_1;
}

// Takes the challenge being played and splits its title into three lines.
// func_80801EE8_chjiggygamenew
void chJiggyGameNew_boardInit(Actor *param_0)
{
    char *text;
    char *line;
    s32 i;
    s32 j;
    s32 k;

    JIGGYGAMENEW_DATA(param_0)->unk14 = _sujiggy_entrypoint_12();
    JIGGYGAMENEW_DATA(param_0)->unk10 = 1;
    text = _gldbstring_entrypoint_1(_gldbstring_entrypoint_0(0, ASSET_186D_DIALOG_JIGGYWIGGY_CHALLENGE_NAMES),
                                       (s16) JIGGYGAMENEW_DATA(param_0)->unk14);
    for (i = 0, k = 0; text[k - 1] != 0 && i < 3; i++, k++) {
        line = ((JiggyGamenewMem *) actor_getAdditionalMem(param_0, 0))->text[i];
        for (j = 0; text[k] != 0 && text[k] != 10; k++, j++) {
            line[j] = text[k];
        }
        line[j + 1] = 0;
    }
    for (; i < 3; i++) {
        ((JiggyGamenewMem *) actor_getAdditionalMem(param_0, 0))->text[i][0] = 0;
    }
    _gldbstring_free(ASSET_186D_DIALOG_JIGGYWIGGY_CHALLENGE_NAMES);
}

// func_80802030_chjiggygamenew
void chJiggyGameNew_boardUpdate(Actor *param_0)
{
    f32 dt = time_getDelta();
    s32 now;
    s32 start;
    s32 elapsed;

    if (param_0->unk90 != 0) {
        func_80801CE8_chjiggygamenew(param_0);
    }
    param_0->unk58 += dt;
    switch (JIGGYGAMENEW_DATA(param_0)->unk10) {
        case 1:
            if (param_0->unk58 > 0.1f) {
                comusic_playTrack(0x31);

                if (comusic_isTrackQueued(0x2E)) {
                    func_800FCAE0(0x2E, 0, 0x1D3);
                    func_800FCA90(0x2E);
                }

                JIGGYGAMENEW_DATA(param_0)->unk10 = 2;
                JIGGYGAMENEW_DATA(param_0)->unk0 = 2.0f;
                func_80800834_chjiggygamenew(param_0);
            }
            break;
        case 2:
            if (timer_reachedZero_dupe(&JIGGYGAMENEW_DATA(param_0)->unk0)) {
                func_80800AF8_chjiggygamenew(param_0);
                func_800FC74C(0x31);
                comusic_playTrack(0x83);
                func_800FCA90(0x83);

                if (_sujiggy_entrypoint_21()) {
                    if (!flag_getValue(FLAG5_D49_TEMPCOPY_ATTEMPTED_JIGGYWIGGY_PUZZLE)) {
                        func_800C082C(0);
                        _subaddiedialog_entrypoint_11(param_0->unk0, ASSET_155F_DIALOG_JIGGYWIGGY_SUPER_SPECIAL_CHALLENGE_INSTRUCTIONS, 0x4C7, 0, ZOOMBOX_SPRITE_97_JIGGYWIGGY);
                        func_800C082C(1);
                        JIGGYGAMENEW_DATA(param_0)->unk10 = 3;
                    } else if (_sujiggy_entrypoint_24()) {
                        func_800C082C(0);
                        _subaddiedialog_entrypoint_11(param_0->unk0, ASSET_1560_DIALOG_JIGGYWIGGY_SUPER_SPECIAL_CHALLENGE_TIME_TO_BEAT, 0x4C7, 0, ZOOMBOX_SPRITE_97_JIGGYWIGGY);
                        func_800C082C(1);
                        JIGGYGAMENEW_DATA(param_0)->unk10 = 3;
                    } else {
                        __chJiggyGameNew_startPlay(param_0, 0);
                    }
                } else if (!flag_getValue(FLAG5_D49_TEMPCOPY_ATTEMPTED_JIGGYWIGGY_PUZZLE)) {
                    func_800C082C(0);
                    _subaddiedialog_entrypoint_11(param_0->unk0, ASSET_14F9_DIALOG_JIGGYWIGGY_CHALLENGE_INSTRUCTIONS, 0x4C7, 0, ZOOMBOX_SPRITE_97_JIGGYWIGGY);
                    func_800C082C(1);
                    JIGGYGAMENEW_DATA(param_0)->unk10 = 3;
                } else if (_sujiggy_entrypoint_18()) {
                    func_800C082C(0);
                    _subaddiedialog_entrypoint_11(param_0->unk0, ASSET_1554_DIALOG_JIGGYWIGGY_OFFER_REMOVE_TIMER, 0x4C7, 0, ZOOMBOX_SPRITE_97_JIGGYWIGGY);
                    func_800C082C(1);
                    JIGGYGAMENEW_DATA(param_0)->unk10 = 3;
                } else {
                    __chJiggyGameNew_startPlay(param_0, 0);
                }
            }
            break;
        case 4:
            func_800C082C(0);
            _subaddiedialog_entrypoint_11(param_0->unk0, ASSET_1555_DIALOG_JIGGYWIGGY_TIMER_REMOVED, 0x4C6, 0, ZOOMBOX_SPRITE_97_JIGGYWIGGY);
            func_800C082C(1);
            JIGGYGAMENEW_DATA(param_0)->unk10 = 3;
            break;
        case 5:
            if (func_80801C20_chjiggygamenew(param_0)) {
                __chJiggyGameNew_onSolved(param_0->unk0);
                func_80102424(actorList_getFromMarker(param_0->unk3C), 7);
            } else if (!param_0->unk64_20) {
                now = osGetCount();
                start = JIGGYGAMENEW_DATA(param_0)->unk4;
                if (now >= start) {
                    elapsed = now - start;
                } else {
                    elapsed = (0xFFFFFFFF - start) + now + 1;
                }
                JIGGYGAMENEW_DATA(param_0)->unk0 -= (elapsed * 0.021333333f) / 1000000.0f;
                JIGGYGAMENEW_DATA(param_0)->unk4 = osGetCount();
                if (param_0->unk58 > 2.0f) {
                    func_800FCD14(0x83, (s32) ((131538.0f * JIGGYGAMENEW_DATA(param_0)->unk0) / (&JIGGYGAMENEW_DATA(param_0)->unk18)[0] + 330000.0f));
                }
                if (JIGGYGAMENEW_DATA(param_0)->unk0 < -0.1f) {
                    __chJiggyGameNew_onTimeUp(param_0->unk0, 0xD4B, ASSET_14FB_DIALOG_JIGGYWIGGY_CHALLENGE_TIME_UP);
                } else {
                    func_800CE980(4, JIGGYGAMENEW_DATA(param_0)->unk0, 0);
                }
            }
            break;
        case 7:
        case 8:
            if (func_80801C20_chjiggygamenew(param_0) && !gcdialog_hasCurrentTextId()) {
                if (JIGGYGAMENEW_DATA(param_0)->unk10 == 7) {
                    _sujiggy_entrypoint_11(JIGGYGAMENEW_DATA(param_0)->unk14);
                } else {
                    _sujiggy_entrypoint_10();
                }
                JIGGYGAMENEW_DATA(param_0)->unk10 = 6;
            }
    }
    func_80800CC0_chjiggygamenew(param_0);
}

void func_8080245C_chjiggygamenew(Actor *arg0) 
{
}
f32 func_80802464_chjiggygamenew(GraphicsBuffers *param_0)
{
    viewport_backupState();
    viewport_setNearAndFar(50.0f, 2000.0f);
    viewport_setPosition_vec3f(D_80803D10_chjiggygamenew);
    viewport_setRotation_vec3f(D_80803D1C_chjiggygamenew);
    viewport_update();
    viewport_setRenderPerspectiveMatrix(param_0);
    return D_80803D28_chjiggygamenew;
}

void func_808024C8_chjiggygamenew(GraphicsBuffers *arg0)
{
    viewport_restoreState();
    viewport_setRenderPerspectiveMatrix(arg0);
}
// Matching: the line breaks in this function are needed for the match.
void func_808024F0_chjiggygamenew(Actor *board, GraphicsBuffers *gfx)
{
    f32 scale;
    f32 pos[3];
    f32 rot[3];
    void *offscreen_buf;
    ModelBin *model;

    offscreen_buf = pictureBuffer_get();
    if ((offscreen_buf != 0) && (demo_getState() == DEMO_1_JIGGYWIGGY)) {
        scale = func_80802464_chjiggygamenew(gfx);
        ml_vec3f_assign_value(pos, 0, 0, 0);
        ml_vec3f_assign_value(rot, 0, 0, 0);
        modelRender_setDepthMode(1);
        model = asset_load(ASSET_866_MODEL_JIGGYWIGGY_TEMPLE_PUZZLE_WALL);
        modelRender_draw(gfx, pos, 0, 1.0f, rot, model);
        model = asset_load(ASSET_865_MODEL_JIGGYWIGGY_CHALLENGE_UNKNOWN);
        modelRender_draw(gfx, pos, 0, 1.0f, rot, model);
        {
            Gfx *_g = gfx->gfx++;
            _g->words.w1 = 0;
            _g->words.w0 = 0xE3001201;
            _g = gfx->gfx++;
            _g->words.w0 = 0xE3001801; _g->words.w1 = 0xC0;
        }
        if (JIGGYGAMENEW_DATA(board)->unk1C != NULL) {
            func_80803928_chjiggygamenew(JIGGYGAMENEW_DATA(board)->unk1C, gfx);
        }
        depthbuffer_clear(&gfx->gfx);
        gfx_setColorImageToTarget(&gfx->gfx);
        gSPSegment(gfx->gfx++, 0x04, osVirtualToPhysical(offscreen_buf));
        func_80102FDC(board, scale);
        actor_draw(board, gfx);
        {
            Gfx *_g = gfx->gfx++;
            _g->words.w1 = 0x2000;
            _g->words.w0 = 0xE3001201;
            _g = gfx->gfx++;
            _g->words.w1 = 0;
            _g->words.w0 = 0xE3001801;
        }
        {
            intptr_t alpha;
            s32 j;
            s32 count;
            s32 start_x;
            func_80803668_chjiggygamenew(board->unk3C, gfx);
            JIGGYGAMENEW_DATA(board)->unk8 = func_808019E0_chjiggygamenew(board);
            func_808024C8_chjiggygamenew(gfx);
            switch (JIGGYGAMENEW_DATA(board)->unk10) {
                case 1:
                case 2:
                    _fxkern_entrypoint_2();
                    break;
                default:
                    return;
            }
            if (JIGGYGAMENEW_DATA(board)->unk10 == 1) {
                alpha = 0xFF;
            } else {
                alpha = (s32) ml_map_f(JIGGYGAMENEW_DATA(board)->unk0, 2.0f, 0.0f, 255.0f, 0.0f);
            }
            graphics_setTextAlpha(alpha);
            graphics_setTextPattern(0xC26);
            _fxkern_entrypoint_3(1.1f);

            count = 0;
            for (j = 0; j < 3; j++) {
                if (((JiggyGamenewMem *) actor_getAdditionalMem(board, 0))->text[j][0] != 0) {
                    count++;
                }
            }

            j = 0;
            if (((JiggyGamenewMem *) actor_getAdditionalMem(board, 0))->text[j][0] != 0) {
                start_x = 0x78 - (count / 2) * 25;

                do {
                    alpha = (intptr_t) func_800E71B8(((JiggyGamenewMem *) actor_getAdditionalMem(board, 0))->text[j]);
                    _fxkern_entrypoint_1(gfx, (u32) start_x + j * 0x19, (char *) alpha);
                    j++;
                    if (((JiggyGamenewMem *) actor_getAdditionalMem(board, 0))->text[j][0] == 0) {
                        return;
                    }
                } while (j != 3);
            }
        }
    }
}

// 0x2E: a dialog's answer starts, retries or leaves the challenge. 0x30: returns the number a dialog shows.
// func_80802858_chjiggygamenew
s32 chJiggyGameNew_boardHandleEvent(Actor *actor, s32 event, s32 data)
{
    JiggyGameDialogEvent *dialog = (JiggyGameDialogEvent *) &data;

    switch (event) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            switch (dialog->local_1[0]) {
                case 0x14F9:
                case 0x155F:
                case 0x1560:
                    __chJiggyGameNew_startPlay(actor, 0);
                    break;
                case 0x1554:
                    if (dialog->local_1[1] == 1) {
                        if (!flag_getValue(FLAG5_D74_TEMPCOPY_DIALOG_JIGGYWIGGY_TIMER_REMOVED)) {
                            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1555_DIALOG_JIGGYWIGGY_TIMER_REMOVED, 0x4C7, 0, ZOOMBOX_SPRITE_97_JIGGYWIGGY);
                            flag_setValueTrue(FLAG5_D74_TEMPCOPY_DIALOG_JIGGYWIGGY_TIMER_REMOVED);
                        } else {
                            __chJiggyGameNew_startPlay(actor, 1);
                        }
                    } else {
                        __chJiggyGameNew_startPlay(actor, 0);
                    }
                    break;
                case 0x1555:
                    __chJiggyGameNew_startPlay(actor, 1);
                    break;
                case 0x14FA:
                    _sujiggy_entrypoint_9();
                    func_80800B88_chjiggygamenew(actor);
                case 0x150B:
                case 0x14FB:
                    if (dialog->local_1[1] == 1) {
                        JIGGYGAMENEW_DATA(actor)->unk10 = 7;
                    } else {
                        JIGGYGAMENEW_DATA(actor)->unk10 = 8;
                    }
                    break;
                case 0x155E:
                case 0x1561:
                case 0x1562:
                case 0x1563:
                case 0x1564:
                    func_80800B88_chjiggygamenew(actor);
                    _sujiggy_entrypoint_25(actor->unk6C_0);
                    if (dialog->local_1[1] == 1) {
                        JIGGYGAMENEW_DATA(actor)->unk10 = 7;
                    } else {
                        JIGGYGAMENEW_DATA(actor)->unk10 = 8;
                    }
            }
            break;
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            switch (dialog->local_1[0]) {
                case 0x14FA:
                case 0x14FB:
                case 0x14FC:
                    return JIGGYGAMENEW_DATA(actor)->unk14 + 1;
                case 0x1554:
                    return _sujiggy_entrypoint_19();
                case 0x14F9:
                    return _sujiggy_entrypoint_24();
                case 0x1561:
                case 0x1564:
                    if (dialog->local_1[1] != 0) {
                        return _sujiggy_entrypoint_24();
                    }
                    return actor->unk6C_0;
                case 0x1563:
                    return _sujiggy_entrypoint_24();
                case 0x1560:
                case 0x1562:
                    return _sujiggy_entrypoint_24();
            }
            break;
        default:
            return 0;
    }
    return 1;
}

// Spawns the board (0x1DF), the cursor (0x1E2) and the piece highlights (0x1DE).
void chjiggygamenew_entrypoint_1(void)
{
    Actor *board;
    Actor *highlight;
    Actor *cursor;

    (D_80803DCC_chjiggygamenew[2]) = 0.0f;
    (D_80803DCC_chjiggygamenew[1]) =
        D_80803DCC_chjiggygamenew[2];
    (D_80803DCC_chjiggygamenew[0]) =
        D_80803DCC_chjiggygamenew[2];
    board = actor_spawnWithYaw_f32(PROP_1DF_JIGGYWIGGY_CHALLENGE_BOARD, D_80803DCC_chjiggygamenew, 0);
    cursor = func_80108528(PROP_1E2_JIGGYWIGGY_CHALLENGE_CURSOR, D_80803DD8_chjiggygamenew, 0, &board);
    board->unk3C = cursor->unk0;
    cursor->unk3C = board->unk0;
    highlight = func_80108528(PROP_1DE_JIGGYWIGGY_CHALLENGE_PIECE_HIGHLIGHT, board->position, 0, &board);
    JIGGYGAMENEW_DATA(board)->unk1C = highlight->unk0;
    highlight->unk3C = board->unk0;
    board->unk0->unk12_1 = 1;
    cursor->unk0->unk12_1 = 1;
    highlight->unk0->unk12_1 = 1;
    func_800EC828();
    func_800EC828();
    func_800EC828();
}

void chjiggygamenew_entrypoint_2(void)
    {
        u16 *fb;
        s32 i;
        s32 pixel_a;
        s32 pixel_b;

        fb = framebuffer_getCurrent();
        if (_settings_isWideScreenEnabled()) {
            for (i = 0; i < 7; i++) {
                pixel_b = D_80803DF8_chjiggygamenew[i * 2] +
                          D_80803DF8_chjiggygamenew[i * 2 + 1] * 0x130;
                fb[pixel_b] = fb[pixel_b - 1];
            }
        } else {
            for (i = 0; i < 10; i++) {
                pixel_a = D_80803DE4_chjiggygamenew[i * 2] +
                          D_80803DE4_chjiggygamenew[i * 2 + 1] * 0x130;
                fb[pixel_a] = fb[pixel_a - 1];
            }
        }
    }

ActorData* chjiggygamenew_entrypoint_3(void)
{
    return &D_80803E50_chjiggygamenew;
}
// Sets up the cursor actor and its render state.
void func_80802E80_chjiggygamenew(Actor *actor)
{
    OSContPad *input;
    JiggyCursorMem *data;
    input = joy_getInputsPrimary();
    data = actor_getAdditionalMem(actor, 0);
    ml_vec3f_copy(data->origin, actor->position);
    actor->scale = 0.18f;
    actor->rotation[0] = 59.0f;
    actor->rotation[2] = 63.0f;
    actor->rotation[1] = -6.0f;
    data->accelerationX = 1.0f;
    data->accelerationY = 1.0f;
    data->selected = -1;
    data->hovered = -1;
    data->previousButtons = (s32) input->button;
    data->previousX = 0.0f;
    data->previousY = 0.0f;
    _subaddiefade_entrypoint_1(actor, 0xB9);
}

// Handles the cursor: stick movement, piece select, rotate and drop.
void func_80802F3C_chjiggygamenew(Actor *actor)
{
    OSContPad *pad;
    f32 delta_time;
    f32 axis_x;
    f32 axis_y;
    JiggyCursorMem *cursor;
    s32 result;
    s32 value;
    // Matching: z, lim and k are extra temporaries that shape the code.
    s32 z;
    s32 lim;
    s32 k = 0;
    s8 sx;

    pad = joy_getInputsPrimary();
    delta_time = func_800D9004();
    cursor = actor_getAdditionalMem(actor, 0);

    if (actor->unk70_10 == 7 || actor->unk70_10 == 8) {
        return;
    }
    if (func_808007BC_chjiggygamenew(actor->unk3C)) {
        z = pad->button + k;
        lim = 7 + k;
        k = 2;
        if (actor->unk70_10 != 6) {
            sx = pad->stick_x;
            axis_x = controller_clampAndNormaliseJoyAxis(sx, lim, 0x3B);
            axis_y = controller_clampAndNormaliseJoyAxis(pad->stick_y, 7, 0x3D);
            if (axis_x == 0 || cursor->previousX * axis_x < 0.0f) {
                cursor->accelerationX = 1;
            } else {
                cursor->accelerationX *= 1 + mlAbsF(axis_x * 0.1f);
            }
            if (axis_y == 0 || cursor->previousY * axis_y < 0.0f) {
                cursor->accelerationY = 1;
            } else {
                cursor->accelerationY *= 1 + mlAbsF(axis_y * 0.1f);
            }
            cursor->previousX = axis_x;
            cursor->previousY = axis_y;
            JIGGYGAMENEW2_DATA(actor)->unk0[1] +=
                axis_y * delta_time * 150.0f * cursor->accelerationY;
            JIGGYGAMENEW2_DATA(actor)->unk0[2] +=
                axis_x * delta_time * 150.0f * cursor->accelerationX;
            JIGGYGAMENEW2_DATA(actor)->unk0[1] =
                MIN(JIGGYGAMENEW2_DATA(actor)->unk0[1], 110.0f) < -100.0f
                    ? -100.0f
                    : MIN(JIGGYGAMENEW2_DATA(actor)->unk0[1], 110.0f);
            JIGGYGAMENEW2_DATA(actor)->unk0[2] =
                MIN(JIGGYGAMENEW2_DATA(actor)->unk0[2], 154.0f) < -135.0f
                    ? -135.0f
                    : MIN(JIGGYGAMENEW2_DATA(actor)->unk0[2], 154.0f);
            ml_vec3f_sum(actor->position, cursor->origin, JIGGYGAMENEW2_DATA(actor)->unk0);
        }
        if ((s32) actor->unk70_10 >= 2 && (s32) actor->unk70_10 < 5 &&
            _sujiggy_entrypoint_21()) {
            if ((pad->button & 2) && !(cursor->previousButtons & 2)) {
                func_800C3F14(SFX_487_CAMERA_ZOOM_CLOSEST, 0.9f);
                func_80102424(actor, 3);
                func_80800368_chjiggygamenew(actor->unk3C);
            }
            if ((pad->button & 1) && !(cursor->previousButtons & 1)) {
                func_800C3F14(SFX_487_CAMERA_ZOOM_CLOSEST, 1.0f);
                func_80102424(actor, 4);
                func_80800424_chjiggygamenew(actor->unk3C);
            }
        }
        cursor->hovered = func_8080000C_chjiggygamenew(actor->unk3C);
        switch (actor->unk70_10) {
            case 1:
                if (cursor->hovered > 0 && cursor->hovered < 41 &&
                    (pad->button & 0x8000) && !(cursor->previousButtons & 0x8000)) {
                    result =
                        func_80800030_chjiggygamenew(actor->unk3C, cursor->hovered - 1);
                    if (result != 0) {
                        cursor->selected = cursor->hovered - 1;

                        if (result == 1) {
                            func_800FC660(0x2F);
                        } else {
                            sfxsource_playHighPriority(SFX_47F_TINKER_ATTENTION);
                        }
                        func_80102424(actor, 2);
                        func_80800030_chjiggygamenew(actor->unk3C, cursor->hovered - 1);
                    }
                }
                break;
            case 2:
                if ((pad->button & 0x4000) && !(cursor->previousButtons & 0x4000)) {
                    func_80102424(actor, 5);
                    func_80800158_chjiggygamenew(actor->unk3C);
                    func_800FC660(0x30);
                    cursor->selected = -1;
                } else if (cursor->hovered >= 21 && cursor->hovered < 41 && (pad->button & 0x8000) &&
                           !(cursor->previousButtons & 0x8000)) {
                    result = func_8080020C_chjiggygamenew(actor->unk3C, cursor->hovered - 21);
                    if (result == 1) {
                        value = 0xE;
                        cursor->selected = -1;
                        func_80102424(actor, 6);
                    } else if (result == 0) {
                        value = 0xF;
                        cursor->selected = -1;
                        func_80102424(actor, 1);
                    } else {
                        value = 0xF;
                    }
                    timedFunc_set_2(0.25f, coMusicPlayer_playMusic, value, 0x6590);
                }
                break;
            case 3:
            case 4:
                if (func_80101DDC(actor)) {
                    func_80102424(actor, 2);
                }
                break;
            case 5:
                func_80102424(actor, 1);
                break;
            case 6:
                _subaddieaudioquick_entrypoint_3(actor, NULL, D_80803E98_chjiggygamenew, 0.5f);
                if (func_80101DDC(actor)) {
                    func_80102424(actor, 1);
                }
                break;
            case 8:
            default:
                break;
        }
        cursor->previousButtons = pad->button;
    }
}

void func_80803564_chjiggygamenew(Actor *arg0) 
{
}
void func_8080356C_chjiggygamenew(Unk80132ED0 *handle)
    {
        Actor *actor = actorList_getFromMarker(handle);

        func_80102424(actor, 8);
    }

void func_80803598_chjiggygamenew(Unk80132ED0 *handle)
    {
        Actor *actor = actorList_getFromMarker(handle);
        func_80102424(actor, 7);
    }

void func_808035C4_chjiggygamenew(Unk80132ED0 *handle, f32 *out)
{
        ml_vec3f_copy(out, ((JiggyCursorMem *) actor_getAdditionalMem(actorList_getFromMarker(handle), 0))->unkC);
    }

void func_808035FC_chjiggygamenew(Unk80132ED0 *handle, f32 *out)
    {
        Actor *actor;
        JiggyCursorMem *data;
        actor = actorList_getFromMarker(handle);
        data = actor_getAdditionalMem(actor, 0);
        out[0] = data->unk18[0];
        out[1] = data->unk18[1];
    }

int func_8080363C_chjiggygamenew(Unk80132ED0 *handle)
    {
        Actor *actor = actorList_getFromMarker(handle);
        return actor->unk70_10 == 1;
    }

void func_80803668_chjiggygamenew(Unk80132ED0 *handle, GraphicsBuffers *gfx)
{
        Actor *actor;
        f32 size;
        JiggyCursorMem *data;

        actor = actorList_getFromMarker(handle);
        data = actor_getAdditionalMem(actor, 0);
        func_800E4140(actor->position, data->unk20);
        size = actor->scale * 650.0f;
        depthbuffer_clearRegion(&gfx->gfx, (s32) (data->unk20[0] - size / 2),
                      (s32) (data->unk20[1] - size / 2), (s32) size,
                      (s32) size);
        actor_draw(actor, gfx);
        if (actor->unk70_10 == 1) {
            ml_vec3f_copy(data->unkC, D_80803EA4_chjiggygamenew);
        } else {
            ml_vec3f_copy(data->unkC, D_80803EB0_chjiggygamenew);
        }
        ml_vec3f_add(data->unkC, actor->position);
        func_800E4140(data->unkC, data->unk18);
    }

ActorData* chjiggygamenew_entrypoint_4(void)
{
    return &D_80803EBC_chjiggygamenew;
}
void func_8080377C_chjiggygamenew(Actor *actor)
    {
        JiggyGamenewMem2 *states;
        u8 *state;
        s32 i;
        s32 hovered_piece;
        u8 prev;
        void *piece;
        states = actor_getAdditionalMem(actor, 0);
        if (actor->unk7C_12 && actor->unk90) {
            if (!actor->unk64_20) {
                for (i = 0; i < 20; i++) {
                    func_800EDE54(func_8010649C(actor, i + 0x190),
                                  D_80803F14_chjiggygamenew, D_80803F04_chjiggygamenew, 0.0f);
                }
                actor->unk64_20 = 1;
            }
            hovered_piece = func_8080000C_chjiggygamenew(actor->unk3C) - 0x15;
            for (i = 0, state = states->unk0; i < 20; i++, state++) {
                prev = *state;
                if (i == hovered_piece)
                    *state = 1;
                else
                    *state = 0;
                if (*state != prev) {
                    piece = func_8010649C(actor, i + 0x190);
                    switch (*state) {
                        case 1:
                            func_800EDE54(piece, D_80803F04_chjiggygamenew,
                                          D_80803F14_chjiggygamenew, 0.05f);
                            break;
                        case 0:
                            func_800EDE54(piece, D_80803F14_chjiggygamenew,
                                          D_80803F04_chjiggygamenew, 0.2f);
                    }
                }
            }
        }
    }

void func_80803928_chjiggygamenew(Unk80132ED0 *handle, GraphicsBuffers *gfx)
    {
        u16 *offscreen_buf;
        Gfx *cmd;
        if ((offscreen_buf = pictureBuffer_get()) != 0) {
            cmd = gfx->gfx;
            gfx->gfx =
                gfx->gfx + 1;
            gSPSegment(cmd, 0x04, osVirtualToPhysical(offscreen_buf));
            actor_draw(actorList_getFromMarker(handle), gfx);
        }
    }
