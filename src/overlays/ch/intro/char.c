#include "common.h"
#include "an/seq.h"
#include "ch/anim.h"
#include "ch/bad/shad.h"
#include "core1/handle.h"
#include "ba/activeplayer.h"
#include "core2/anim/anim_defrag.h"
#include "core2/fx/weather_snow.h"
#include "core2/sfx/source.h"
#include "core2/collision/dispatch.h"
#include "core2/vtx/gclights.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/vec3farray.h"
#include "core2/model/modelRender.h"
#include "core2/anim/boneoverride.h"
#include "core2/viewport.h"
#include "core2/string.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actoranctrl.h"
#include "core2/actorspline.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorlayer.h"
#include "core2/sfxchannel.h"
#include "core2/nc/camera_nodemanager.h"
#include "fx/step.h"
#include "gl/dbstring.h"
#include "gl/id.h"
#include "su/baddieDll.h"
#include "su/baddiefade.h"
#include "su/expression.h"
#include "ch/blink.h"

// One per variant of the actor (Actor.unk74_7), from 50.
typedef struct {
    /* 0x00 */ u16 modelId;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u32 unk8;
    /* 0x0C */ u32 unkC;
    /* 0x10 */ u32 unk10; // 2: in front of the camera, 4: turned with it, 0x1000: text lines, 0x8000: on screen
    /* 0x14 */ u8 unk14[4];
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
} IntroCharEntry;

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 yaw;
} IntroCharPose;

typedef struct {
    /* 0x00 */ f32 unk0[2];
} IntroCharDrawPair;

typedef struct {
    /* 0x000 */ char unk0[0x40];
    /* 0x040 */ char unk40[0x40];
    /* 0x080 */ char unk80[0x40];
    /* 0x0C0 */ s16 unkC0;
    /* 0x0C2 */ s16 unkC2;
    /* 0x0C4 */ s16 unkC4;
    /* 0x0C6 */ s16 unkC6;
    /* 0x0C8 */ s32 unkC8;
    /* 0x0CC */ s32 unkCC;
    /* 0x0D0 */ f32 unkD0[2];
    /* 0x0D8 */ f32 unkD8[2];
    /* 0x0E0 */ s16 unkE0[2];
    /* 0x0E4 */ IntroCharPose unkE4[2];
    /* 0x104 */ ActorMarker *unk104[2];
} IntroCharMem;

extern void _suexpression_entrypoint_3(s16, s32 *, s32 *, s32 *);
extern void _suexpression_entrypoint_6(ExpressionState *, s16, s32, s32, s32);
extern void _suexpression_entrypoint_5(ExpressionState *, s32);
extern void _chanim_entrypoint_6(Actor *);
extern void graphics_drawStringHorizCentered(GraphicsBuffers *, s32, char *);
extern void _chintrochar_entrypoint_1(s32, Vtx *, Vtx *, s32, ActorMarker *);
void func_80803E98_chintrochar(Actor *actor);
void func_80803F24_chintrochar(Actor *owner, Actor *out, s32 index);
void func_80803F7C_chintrochar(Actor *actor);
void func_80804238_chintrochar(Actor *actor);
void func_80804054_chintrochar(Actor *param_0, s32 param_1, f32 param_2, f32 *param_3);

void chIntroChar_update(Actor *actor);
void chIntroChar_draw(Actor *actor, GraphicsBuffers *gfx);
void func_80800648_chintrochar(Actor *actor);
void chIntroChar_init(Actor *actor);
s32 chintrochar_eventHandler(Actor *actor, s32 cmd, s32 arg);

// D_80804790_chintrochar
IntroCharEntry sIntroCharEntries[87] = {
    {ASSET_631_MODEL_N_CUBE, 0, 1, 0, 0x48, 0, 0x6, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8A4_MODEL_N_CUBE_GLOW, 0, 2, 0, 0x1048, 0, 0x6, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_632_MODEL_RAREWARE_LOGO, 0, 4, 0, 0x48, 0, 0x6, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8A8_MODEL_BANJO_TOOIE_SIGN, 0, 0, 0, 0x400400, 0, 0x9006, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8A8_MODEL_BANJO_TOOIE_SIGN, 0, 0, 0, 0x400400, 0, 0x800E, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8A7_MODEL_CS_UNKNOWN, 0, 0, 0, 0x1000, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_9AE_MODEL_CS_INTRO_UNKNOWN, 0, 0, 0, 0x1000, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8A6_MODEL_RAREWARE_LOGO_GLOW, 0, 4, 0, 0x1048, 0, 0xE, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8A5_MODEL_CS_UNKNOWN, 0, 3, 0, 0x1000, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_707_MODEL_KLUNGO, 0, 0, 127, 0x20000528, 0, 0xA40, {0, 0, 0, 0}, 2.0f, 0.0f},
    {ASSET_8A9_MODEL_CS_UNKNOWN, 0, 18, 0, 0x20000448, 0, 0x200, {0, 0, 0, 0}, 2.0f, 0.0f},
    {ASSET_8AB_MODEL_CS_RAIN, 0, 0, 0, 0x21400, 0, 0xE, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8AC_MODEL_DOLBY_SURROUND_SIGN, 0, 0, 124, 0x400400, 0, 0x9006, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8AC_MODEL_DOLBY_SURROUND_SIGN, 0, 5, 0, 0x400, 0, 0x6, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8AD_MODEL_CS_UNKNOWN, 0, 6, 0, 0x400, 0, 0x200, {0, 0, 0, 0}, 2.0f, 0.0f},
    {ASSET_8AE_MODEL_CS_MUMBO, 0, 7, 121, 0x20000128, 0, 0x80040, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8B0_MODEL_CS_BANJO_KAZOOIE_2, 0, 12, 122, 0x20000128, 0, 0x2C41, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8B5_MODEL_CS_BOTTLES, 0, 13, 124, 0x20000168, 0, 0xA40, {0, 0, 0, 0}, 8.0f, 0.0f},
    {ASSET_8AF_MODEL_CS_BANJO_FIRST_PERSON, 0, 7, 0, 0, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8AD_MODEL_CS_UNKNOWN, 0, 8, 0, 0x400, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8B1_MODEL_CS_BANJOS_CURTAINS, 0, 9, 0, 0x20000400, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8B2_MODEL_CS_POKER_TABLE, 0, 15, 0, 0x20000400, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8B3_MODEL_CS_BREAKABLE_DIRT, 0, 14, 0, 0x30000448, 0x80010010, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8B4_MODEL_CS_DIGGER_DRILL, 0, 11, 0, 0x400, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8AD_MODEL_CS_UNKNOWN, 0, 10, 0, 0x400, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8B7_MODEL_CS_CUCKOO_CLOCK, 0, 0, 0, 0x20000000, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8B8_MODEL_CS_UNKNOWN, 0, 0, 0, 0, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8BA_MODEL_CS_DIGGER, 0, 16, 0, 0x1868, 0, 0x30000, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8BB_MODEL_CS_MINGELLA, 0, 17, 125, 0x168, 0, 0x9C0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8BD_MODEL_CS_BLOBBELDA, 0, 0, 126, 0x128, 0, 0x4840, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8A9_MODEL_CS_UNKNOWN, 0, 19, 0, 0x440, 0x80800000, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8BE_MODEL_CS_GRUNTY, 0, 23, 128, 0x568, 0, 0x840, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8AD_MODEL_CS_UNKNOWN, 0, 20, 0, 0x400, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_65E_MODEL_GRUNTYDACTYL, 0, 0, 0, 0x408, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_671_MODEL_DIGGER_GROUND, 0, 0, 0, 0x408, 0, 0x800, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8BF_MODEL_CS_UNKNOWN, 0, 21, 0, 0x440, 0, 0x200, {0, 0, 0, 0}, 7.5f, 0.0f},
    {ASSET_8BF_MODEL_CS_UNKNOWN, 0, 22, 0, 0x440, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8C2_MODEL_CS_GRUNTYS_EYE, 0, 24, 0, 0x440, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8C3_MODEL_CS_CHARRED_BOTTLES, 0, 13, 124, 0x168, 0, 0x840, {0, 0, 0, 0}, 0.0f, 1.6f},
    {ASSET_8BF_MODEL_CS_UNKNOWN, 0, 25, 0, 0x440, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_707_MODEL_KLUNGO, 0, 0, 127, 0x128, 0x80000010, 0x40, {0xAA, 0xAA, 0xAA, 0}, 0.0f, 0.0f},
    {ASSET_8C5_MODEL_POKER_COIN_STACK, 0, 12, 122, 0x20000128, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8BA_MODEL_CS_DIGGER, 0, 16, 0, 0x30000C48, 0x80010000, 0x30000, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8C6_MODEL_CS_UNKNOWN, 0, 21, 0, 0x1440, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8C7_MODEL_CS_UNKNOWN, 0, 21, 0, 0x1440, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_897_MODEL_ZOMBIE_JINGALING, 0, 0, 0, 0x540, 0, 0, {0, 0, 0, 0}, 0.0f, 4.0f},
    {ASSET_898_MODEL_JINGALING_COUCH, 0, 21, 0, 0x540, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8C8_MODEL_BOB_CONTROL, 0, 26, 0, 0x20001400, 0, 0, {0, 0, 0, 0}, 0.0f, 3.0f},
    {ASSET_8B0_MODEL_CS_BANJO_KAZOOIE_2, 0, 12, 122, 0x20000128, 0, 0x82D41, {0, 0, 0, 0}, 0.0f, 1.0f},
    {ASSET_8C9_MODEL_CS_UNKNOWN, 0, 21, 0, 0x1440, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8CA_MODEL_CS_UNKNOWN, 0, 21, 0, 0x21440, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_896_MODEL_KING_JINGALING, 0, 28, 174, 0x568, 0, 0x40, {0, 0, 0, 0}, 0.0f, 4.0f},
    {ASSET_90E_MODEL_ANGEL_BOTTLES, 0, 13, 0, 0x168, 0, 0x800, {0, 0, 0, 0}, 0.0f, 1.0f},
    {ASSET_90B_MODEL_MRS_BOTTLES, 0, 13, 175, 0x20000168, 0, 0x840, {0, 0, 0, 0}, 0.0f, 1.0f},
    {ASSET_90D_MODEL_KLUNGO_FIGHT_3, 0, 0, 127, 0x20000528, 0, 0xA40, {0, 0, 0, 0}, 2.0f, 2.0f},
    {ASSET_8BB_MODEL_CS_MINGELLA, 0, 17, 125, 0x20000168, 0, 0x9C0, {0, 0, 0, 0}, 0.0f, 1.0f},
    {ASSET_8BD_MODEL_CS_BLOBBELDA, 0, 0, 126, 0x20000128, 0, 0x4840, {0, 0, 0, 0}, 0.0f, 3.0f},
    {ASSET_8BE_MODEL_CS_GRUNTY, 0, 23, 128, 0x20000568, 0, 0x840, {0, 0, 0, 0}, 0.0f, 2.5f},
    {ASSET_939_MODEL_ELECTROMAGNET_SPARK, 0, 27, 0, 0x440, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_8BF_MODEL_CS_UNKNOWN, 0, 27, 0, 0x440, 0, 0x200, {0, 0, 0, 0}, 7.5f, 0.0f},
    {ASSET_93A_MODEL_CS_BOB_EXPLANATION_UNKNOWN, 0, 27, 0, 0x440, 0, 0, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_93B_MODEL_CS_BOTTLES_HOUSE_UNKNOWN, 0, 0, 0, 0x140, 0, 0, {0, 0, 0, 0}, 0.0f, 1.0f},
    {ASSET_7D6_MODEL_JAMJARS, 0, 13, 111, 0x20000168, 0, 0x80840, {0, 0, 0, 0}, 0.0f, 1.0f},
    {ASSET_675_MODEL_WUMBA, 0, 29, 64, 0x20000168, 0, 0x80940, {0, 0, 0, 0}, 0.0f, 1.0f},
    {ASSET_9B5_MODEL_CS_GRUNTY_HEAD, 0, 0, 128, 0x20000568, 0x80800000, 0, {0, 0, 0, 0}, 50.0f, 0.0f},
    {ASSET_6DB_MODEL_BLUBBER, 0, 0, 124, 0x568, 0, 0xA00, {0, 0, 0, 0}, 50.0f, 0.0f},
    {ASSET_642_MODEL_THE_END_SIGN, 0, 0, 0, 0x20400, 0, 0x800E, {0, 0, 0, 0}, 0.0f, 0.0f},
    {ASSET_9B4_MODEL_CS_ENDING_KLUNGO, 0, 30, 127, 0x20000568, 0, 0xA00, {0, 0, 0, 0}, 8.0f, 2.0f},
    {ASSET_5FD_MODEL_BANJOS_DOOR, 0, 0, 0, 0x20000428, 0, 0x200, {0, 0, 0, 0}, 2.0f, 0.0f},
    {ASSET_8AE_MODEL_CS_MUMBO, 0, 7, 121, 0x20000128, 0, 0x80040, {0, 0, 0, 0}, 0.0f, 1.3f},
    {ASSET_8B0_MODEL_CS_BANJO_KAZOOIE_2, 0, 12, 122, 0x20000128, 0, 0x82C41, {0, 0, 0, 0}, 0.0f, 1.0f},
    {ASSET_690_MODEL_SAUCER_OF_PERIL, 0, 0, 124, 0x468, 0, 0x200, {0, 0, 0, 0}, 50.0f, 0.0f},
    {ASSET_9AF_MODEL_CS_ENERGY_GAINED_BOB_UNKNOWN, 0, 31, 0, 0x428, 0, 0x200, {0, 0, 0, 0}, 50.0f, 0.0f},
    {ASSET_9AD_MODEL_CS_GRUNTY_HEAD_PLAYING_UNKNOWN, 0, 32, 0, 0x460, 0, 0x206, {0, 0, 0, 0}, 50.0f, 0.0f},
    {ASSET_643_MODEL_JINJO, ASSET_C33_PALETTE_JINJO_YELLOW, 0, 17, 0x468, 0, 0x40240, {0, 0, 0, 0}, 50.0f, 0.8f},
    {ASSET_643_MODEL_JINJO, ASSET_C35_PALETTE_JINJO_GREEN, 0, 17, 0x468, 0, 0x40240, {0, 0, 0, 0}, 50.0f, 0.8f},
    {ASSET_643_MODEL_JINJO, ASSET_C37_PALETTE_JINJO_BLUE, 0, 17, 0x468, 0, 0x40240, {0, 0, 0, 0}, 50.0f, 0.8f},
    {ASSET_643_MODEL_JINJO, ASSET_C38_PALETTE_JINJO_PURPLE, 0, 17, 0x468, 0, 0x40240, {0, 0, 0, 0}, 50.0f, 0.8f},
    {ASSET_643_MODEL_JINJO, ASSET_C39_PALETTE_JINJO_BLACK, 0, 17, 0x468, 0, 0x40240, {0, 0, 0, 0}, 50.0f, 0.8f},
    {ASSET_643_MODEL_JINJO, ASSET_C32_PALETTE_JINJO_ORANGE, 0, 17, 0x468, 0, 0x40240, {0, 0, 0, 0}, 50.0f, 0.8f},
    {ASSET_643_MODEL_JINJO, ASSET_C31_PALETTE_JINJO_WHITE, 0, 17, 0x468, 0, 0x40240, {0, 0, 0, 0}, 50.0f, 0.8f},
    {ASSET_643_MODEL_JINJO, ASSET_C36_PALETTE_JINJO_RED, 0, 17, 0x468, 0, 0x40240, {0, 0, 0, 0}, 50.0f, 0.8f},
    {ASSET_643_MODEL_JINJO, ASSET_C34_PALETTE_JINJO_BROWN, 0, 17, 0x468, 0, 0x40240, {0, 0, 0, 0}, 50.0f, 0.8f},
    {ASSET_919_MODEL_SPECCY, 0, 0, 0, 0x468, 0, 0xA00, {0, 0, 0, 0}, 50.0f, 0.8f},
    {ASSET_9B3_MODEL_CS_COME_ON_UNKNOWN, 0, 33, 0, 0x20400, 0, 0x200, {0, 0, 0, 0}, 50.0f, 0.8f},
    {ASSET_61C_MODEL_KAZOOIE, 0, 12, 0, 0x500, 0, 0x200, {0, 0, 0, 0}, 50.0f, 0.8f},
    {ASSET_8B0_MODEL_CS_BANJO_KAZOOIE_2, 0, 34, 122, 0x20000128, 0, 0x2C41, {0, 0, 0, 0}, 0.0f, 0.0f},
};
f32 D_80805270_chintrochar[3] = {0.166f, 0.5f, 0.833f};
f32 D_8080527C_chintrochar[3] = {0.333f, 0.666f, 1.0f};
f32 D_80805288_chintrochar[7] = {0.2064f, 0.276f, 0.5012f, 0.6554f, 0.9045f, 0.9581f, 0.9987f};
f32 D_808052A4_chintrochar[2] = {0.02f, 0.5316f};
f32 D_808052AC_chintrochar[2] = {0.252f, 0.75f};
f32 D_808052B4_chintrochar[3] = {0.1147f, 0.1985f, 0.28f};
f32 D_808052C0_chintrochar[6] = {0.0522f, 0.0963f, 0.1513f, 0.5267f, 0.5678f, 0.6142f};
f32 D_808052D8_chintrochar[4] = {0.0f, 0.253f, 0.5065f, 0.7577f};
f32 D_808052E8_chintrochar[4] = {0.1247f, 0.385f, 0.6286f, 0.8795f};
s16 D_808052F8_chintrochar[8] = {33, 29, 30, 1, 1500, 3500, 0, 0};
s16 D_80805308_chintrochar[4] = {0x44, 0x45, 0x46, 0};
s16 D_80805310_chintrochar[4] = {0x47, 0x48, 0x49, 0};
IntroCharDrawPair D_80805318_chintrochar = {152.0f, 114.0f};
f32 D_80805320_chintrochar[3] = {0.0f, 0.0f, 0.0f};
ActorData D_8080532C_chintrochar = {MARKER_004_INTRO_CHAR, PROP_317_INTRO_CHAR, 0xFFFF, 2, NULL, NULL, chIntroChar_update, chIntroChar_draw,
    0, 0, 0.0f, 0, 0, {{0, 4}}, func_80800648_chintrochar, NULL, 0, 0, chIntroChar_init,
    actor_new, {{-32768, 2}}, chintrochar_eventHandler, NULL};
s32 D_80805374_chintrochar[2] = {0x9, 0xC};
f32 D_8080537C_chintrochar[3] = {-300.0f, 0.0f, -100.0f};
f32 D_80805388_chintrochar[6] = {300.0f, 0.0f, -100.0f, 0.0f, 0.0f, 0.0f};

void func_80800000_chintrochar(Actor *actor)
{
    IntroCharMem *expr_buf;
    s32 pad0;
    s32 flags;
    s32 unk_0;
    s32 unk_1;
    s32 unk_2;
    s32 total;
    ExpressionState *expression;
    s16 unk_3;

    expr_buf = actor_getAdditionalMem(actor, 2);
    unk_3 = sIntroCharEntries[(s32) actor->unk74_7 - 50].unk6;
    flags = sIntroCharEntries[(s32) actor->unk74_7 - 50].unk10;
    _suexpression_entrypoint_7(actor, 1, unk_3);
    if (flags & 0x40000)
        _suexpression_entrypoint_12(actor_getAdditionalMem(actor, 1), 160.0f, 120.0f);
    if (flags & 0x2000) {
        _suexpression_entrypoint_3(0x7B, &unk_0, &unk_1, &unk_2);
        total = unk_0 + unk_1 + unk_2;
        expr_buf->unkC6 = handle_alloc(0, total);
        expression = handle_getPointer(expr_buf->unkC6);
        _suexpression_entrypoint_6(expression, 0x7B, unk_2, unk_0, unk_1);
        _suexpression_entrypoint_5(expression, 2);
    }
}

void func_808000FC_chintrochar(Actor *actor)
{
    u32 flags_a;
    u32 flags_b;
    s32 fade_color[3];

    flags_a = sIntroCharEntries[(s32) actor->unk74_7 - 50].unk8 & 0x3FFFFFFF;
    flags_b = sIntroCharEntries[(s32) actor->unk74_7 - 50].unkC & 0x3FFFFFFF;
    if (flags_a & 0x400) {
        _subaddieDll_entrypoint_0(actor);
    }
    if (flags_b & 0x80800000) {
        actor->unk94_30 = 1;
    }
    if (flags_a & 0x800000) {
        actor->unk70_21 = 1;
    }
    if (flags_a & 8) {
        actor->unk70_24 = 1;
    }
    if (flags_b & 0x80000010) {
        actor->unk7A_1 = 1;
        fade_color[0] = sIntroCharEntries[actor->unk74_7 - 50].unk14[0];
        fade_color[1] = sIntroCharEntries[actor->unk74_7 - 50].unk14[1];
        fade_color[2] = sIntroCharEntries[actor->unk74_7 - 50].unk14[2];
        _subaddiefade_entrypoint_11(actor, fade_color);
    }
    if ((flags_a & 0x20000)) {
        func_8010A800(actor, 2);
    }
    if ((flags_a & 0x400000)) {
        func_8010A800(actor, 3);
    }
    if (flags_a & 0x100) {
        actor->unk74_0 = 1;
    }
    func_80108658(actor, flags_a, flags_b, 0);
    if ((flags_a & 0x20000)) {
        func_8010A800(actor, 2);
    } else if ((flags_a & 0x400000)) {
        func_8010A800(actor, 3);
    } else {
        func_8010A800(actor, 0);
    }
    if (flags_a & 0x800) {
        func_8010A63C(actor);
    }
}

void func_808002FC_chintrochar(Actor *actor)
{
    u32 flags;
    flags = sIntroCharEntries[actor->unk74_7 - 50].unk8 & 0x3FFFFFFF;
    if (flags & 0x40)
        actor->unk0->unk4 = func_800DBFF8();
    if (flags & 0x1000)
        func_80105DFC(actor);
    if (flags & 0x20)
        actor->unk0->unk10 = func_800AE020();
}

void func_80800398_chintrochar(Actor *actor)
{
    IntroCharMem *text_buf;
    u8 *text_bank;

    text_buf = actor_getAdditionalMem(actor, 2);
    text_bank = _gldbstring_entrypoint_0(0, ASSET_186C_DIALOG_TITLE_SCREEN_TEXT);
    switch (actor->unk74_7 - 0x32) {
        case 12:
            string_copy(text_buf->unk0, _gldbstring_entrypoint_1(text_bank, 0));
            string_copy(text_buf->unk40, _gldbstring_entrypoint_1(text_bank, 1));
            break;
        case 3:
            string_copy(text_buf->unk0, _gldbstring_entrypoint_1(text_bank, 2));
            string_copy(text_buf->unk40, _gldbstring_entrypoint_1(text_bank, 4));
            string_copy(text_buf->unk80, _gldbstring_entrypoint_1(text_bank, 5));
    }
    _gldbstring_free(ASSET_186C_DIALOG_TITLE_SCREEN_TEXT);
}

void func_80800484_chintrochar(Actor *actor)
{
    s32 flags;
    flags = sIntroCharEntries[actor->unk74_7 - 50].unk10;
    func_808000FC_chintrochar(actor);
    func_80103140(actor, sIntroCharEntries[(s32) actor->unk74_7 - 50].modelId,
                  sIntroCharEntries[(s32) actor->unk74_7 - 50].unk2);
    if (flags & 0x40) {
        func_80800000_chintrochar(actor);
    }
    if (flags & 0x1000) {
        func_80800398_chintrochar(actor);
    }
    if (flags & 0x10000) {
        func_80803E98_chintrochar(actor);
    }
    if (flags & 0x80000) {
        flag_setValueTrue(CS_SPECIFIC_FLAG_D_UNKNOWN);
    }
}

// func_80800540_chintrochar
void chIntroChar_init(Actor *actor)
{
    IntroCharMem *state;
    u32 flags;
    s32 subtype;

    actor->unk64_19 = 1;
    subtype = actor->unk74_7;
    flags = sIntroCharEntries[subtype - 50].unk10;
    _chanim_entrypoint_7(actor, sIntroCharEntries[subtype - 50].unk4);
    actor_reallocAdditionalMem(actor, 2, 0x10C);
    state = actor_getAdditionalMem(actor, 2);
    state->unkC0 = _anseq_entrypoint_6();
    state->unkC8 = 0;
    func_80800484_chintrochar(actor);
    func_80105BE0(actor, 1);
    state->unkC2 = flags & 1 ? _chblink_entrypoint_1(0) : 0;
    if (flags & 0x400) {
        state->unkC4 = _chblink_entrypoint_1(1);
    } else if (flags & 0x4000) {
        state->unkC4 = _chblink_entrypoint_1(2);
    } else {
        state->unkC4 = 0;
    }
    actor_queueSpawnCall(actor, 0);
}

void func_80800648_chintrochar(Actor *actor)
{
    IntroCharMem *state;
    u32 flags;

    state = actor_getAdditionalMem(actor, 2);
    flags = sIntroCharEntries[actor->unk74_7 - 50].unk8 & 0x3FFFFFFF;
    if ((flags & 0x20) && actor->unk0->unk10 != 0) {
        func_800ADFE0(actor->unk0->unk10);
        actor->unk0->unk10 = 0;
    }
    _chanim_entrypoint_6(actor);
    if (state->unkC0 != 0) {
        _anseq_entrypoint_5(state->unkC0);
    }
    if (state->unkC2 != 0) {
        _chblink_entrypoint_3(state->unkC2);
    }
    if (state->unkC4 != 0) {
        _chblink_entrypoint_3(state->unkC4);
    }
    if (state->unkC6 != 0) {
        handle_free(state->unkC6);
    }
}

// Attaches sound (drv_audio) and animation-table (antab) cues at normalised times per animation id.
void func_8080071C_chintrochar(Actor *actor, s32 anim_id)
{
    extern void _inantab_entrypoint_2(ActorMarker *, s32);
    extern void _indrv_audio_entrypoint_0(ActorMarker *, s32, s32);

    IntroCharMem *state;
    s16 *seq;
    ActorMarker *model;

    state = actor_getAdditionalMem(actor, 2);
    seq = _anseq_entrypoint_9(state->unkC0);
    model = actor->unk0;
    _anseq_entrypoint_0(seq);

    switch (anim_id) {
        case ASSET_39B_ANIM_UNKNOWN: {
            s32 i;
            for (i = 0; i < 3; i++) {
                _anseq_entrypoint_2(seq, D_80805270_chintrochar[i], _inantab_entrypoint_2,
                                    *(s32 *) &model, 0);
            }
        }
            {
                s32 i;
                for (i = 0; i < 3; i++) {
                    _anseq_entrypoint_2(seq, D_8080527C_chintrochar[i],
                                        _inantab_entrypoint_2, *(s32 *) &model, 1);
                }
            }
            return;

        case ASSET_39C_ANIM_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.294200003f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                6, -1);
            _anseq_entrypoint_3(seq, 0.905300021f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                7, -1);
            return;

        case ASSET_264_ANIM_KLUNGO_WALK:
            _anseq_entrypoint_2(seq, 0.0295000002f, _inantab_entrypoint_2, *(s32 *) &model,
                                0);
            _anseq_entrypoint_2(seq, 0.519900024f, _inantab_entrypoint_2, *(s32 *) &model, 1);
            return;

        case ASSET_44C_ANIM_CS_KLUNGO_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.542500019f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                10, -1);
            _anseq_entrypoint_3(seq, 0.625400007f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                10, -1);
            return;

        case ASSET_455_ANIM_CS_KLUNGO_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.107799999f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                11, -1);
            _anseq_entrypoint_3(seq, 0.264299989f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                12, -1);
            _anseq_entrypoint_3(seq, 0.294f, _indrv_audio_entrypoint_0, *(s32 *) &model, 13,
                                -1);
            return;

        case ASSET_4F2_ANIM_CS_KLUNGO_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.0957000032f, _indrv_audio_entrypoint_0,
                                *(s32 *) &model, 136, -1);
            _anseq_entrypoint_3(seq, 0.151299998f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                136, -1);
            _anseq_entrypoint_3(seq, 0.223399997f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                136, -1);
            _anseq_entrypoint_3(seq, 0.304800004f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                137, -1);
            _anseq_entrypoint_3(seq, 0.371499985f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                137, -1);
            return;

        case ASSET_4F4_ANIM_CS_ENDING_KLUNGO_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.126800001f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                138, -1);
            _anseq_entrypoint_3(seq, 0.855000019f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                139, -1);
            _anseq_entrypoint_3(seq, 0.917800009f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                140, -1);
            return;

        case ASSET_422_ANIM_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.805100024f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                119, -1);
            return;

        case ASSET_474_ANIM_UNKNOWN: {
            s32 i;
            for (i = 0; i < 7; i++) {
                _anseq_entrypoint_3(seq, D_80805288_chintrochar[i],
                                    _indrv_audio_entrypoint_0, *(s32 *) &model, 0x64, -1);
            }
        }
            return;

        case ASSET_40C_ANIM_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.531599998f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                14, -1);
            _anseq_entrypoint_3(seq, 0.0199999996f, _indrv_audio_entrypoint_0,
                                *(s32 *) &model, 15, -1);
            return;

        case ASSET_40D_ANIM_UNKNOWN: {
            s32 i;
            for (i = 0; i < 2; i++) {
                _anseq_entrypoint_3(seq, D_808052A4_chintrochar[i],
                                    _indrv_audio_entrypoint_0, *(s32 *) &model, 0xE, -1);
            }
        }
            {
                s32 i;
                for (i = 0; i < 2; i++) {
                    _anseq_entrypoint_3(seq, D_808052AC_chintrochar[i],
                                        _indrv_audio_entrypoint_0, *(s32 *) &model, 0xF, -1);
                }
            }
            _anseq_entrypoint_3(seq, 0.17f, _indrv_audio_entrypoint_0, *(s32 *) &model, 0x10,
                                -1);
            return;

        case ASSET_463_ANIM_CS_BANJO_KAZOOIE_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.570800006f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                17, -1);
            return;

        case ASSET_466_ANIM_CS_BANJO_KAZOOIE_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.100000001f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                19, -1);
            _anseq_entrypoint_3(seq, 0.536000013f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                176, -1);
            _anseq_entrypoint_3(seq, 0.572700024f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                177, -1);
            _anseq_entrypoint_3(seq, 0.609200001f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                178, -1);
            return;

        case ASSET_48C_ANIM_CS_BANJO_KAZOOIE_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.00999999978f, _indrv_audio_entrypoint_0,
                                *(s32 *) &model, 120, -1);
            _anseq_entrypoint_3(seq, 0.579999983f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                103, -2);
            _anseq_entrypoint_3(seq, 0.699999988f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                176, -2);
            _anseq_entrypoint_3(seq, 0.730000019f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                177, -2);
            _anseq_entrypoint_3(seq, 0.75999999f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                178, -2);
            return;

        case ASSET_521_ANIM_CS_BANJO_KAZOOIE_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.221799999f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                174, -1);
            _anseq_entrypoint_3(seq, 0.356400013f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                125, -1);
            _anseq_entrypoint_3(seq, 0.450700015f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                175, -1);
            _anseq_entrypoint_3(seq, 0.70539999f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                126, -1);
            return;

        case ASSET_536_ANIM_CS_BANJO_KAZOOIE_KICK_GRUNTY_HEAD:
            _anseq_entrypoint_3(seq, 0.0469000004f, _indrv_audio_entrypoint_0,
                                *(s32 *) &model, 159, -1);
            _anseq_entrypoint_3(seq, 0.103399999f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                160, -1);
            _anseq_entrypoint_3(seq, 0.1074f, _indrv_audio_entrypoint_0, *(s32 *) &model, 156,
                                -1);
            _anseq_entrypoint_3(seq, 0.203899994f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                160, -1);
            _anseq_entrypoint_3(seq, 0.207900003f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                157, -1);
            _anseq_entrypoint_3(seq, 0.3116f, _indrv_audio_entrypoint_0, *(s32 *) &model, 160,
                                -1);
            _anseq_entrypoint_3(seq, 0.315600008f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                158, -1);
            _anseq_entrypoint_3(seq, 0.441000015f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                161, -1);
            _anseq_entrypoint_3(seq, 0.444999993f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                156, -1);
            _anseq_entrypoint_3(seq, 0.609600008f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                161, -1);
            _anseq_entrypoint_3(seq, 0.613600016f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                157, -1);
            _anseq_entrypoint_3(seq, 0.760599971f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                161, -1);
            _anseq_entrypoint_3(seq, 0.764599979f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                158, -1);
            _anseq_entrypoint_3(seq, 0.905499995f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                162, -1);
            _anseq_entrypoint_3(seq, 0.909500003f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                131, -1);
            return;

        case ASSET_B4_ANIM_BSMUMMOVE_RUN:
            _anseq_entrypoint_2(seq, 0.226199999f, _inantab_entrypoint_2, *(s32 *) &model, 0);
            _anseq_entrypoint_2(seq, 0.716499984f, _inantab_entrypoint_2, *(s32 *) &model, 1);
            return;

        case ASSET_462_ANIM_CS_MUMBO_RUN:
            _anseq_entrypoint_2(seq, 0.226199999f, _inantab_entrypoint_2, *(s32 *) &model, 0);
            _anseq_entrypoint_2(seq, 0.716499984f, _inantab_entrypoint_2, *(s32 *) &model, 1);
            return;

        case ASSET_465_ANIM_CS_MUMBO_UNKNOWN: {
            s32 i;
            for (i = 0; i < 3; i++) {
                _anseq_entrypoint_3(seq, D_808052B4_chintrochar[i],
                                    _indrv_audio_entrypoint_0, *(s32 *) &model, 0x17, -1);
            }
        }
            return;

        case ASSET_467_ANIM_CS_MUMBO_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.0423000008f, _indrv_audio_entrypoint_0,
                                *(s32 *) &model, 24, -1);
            _anseq_entrypoint_3(seq, 0.173999995f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                25, -1);
            _anseq_entrypoint_3(seq, 0.229200006f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                25, -1);
            return;

        case ASSET_468_ANIM_CS_MUMBO_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.67869997f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                26, -1);
            _anseq_entrypoint_3(seq, 0.961199999f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                27, -1);
            _anseq_entrypoint_3(seq, 0.966799974f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                25, -1);
            _anseq_entrypoint_3(seq, 0.980000019f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                28, -1);
            return;

        case ASSET_46A_ANIM_CS_MUMBO_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.108999997f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                29, -1);
            _anseq_entrypoint_3(seq, 0.2597f, _indrv_audio_entrypoint_0, *(s32 *) &model, 25,
                                -1);
            _anseq_entrypoint_3(seq, 0.228060007f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                25, -1);
            return;

        case ASSET_470_ANIM_CS_MUMBO_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.459199995f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                30, -1);
            return;

        case ASSET_51F_ANIM_CS_MUMBO_KICK_GRUNTY_HEAD:
            _anseq_entrypoint_3(seq, 0.0588000007f, _indrv_audio_entrypoint_0,
                                *(s32 *) &model, 144, -1);
            _anseq_entrypoint_3(seq, 0.063000001f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                156, -1);
            _anseq_entrypoint_3(seq, 0.220699996f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                144, -1);
            _anseq_entrypoint_3(seq, 0.225999996f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                158, -1);
            _anseq_entrypoint_3(seq, 0.384799987f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                144, -1);
            _anseq_entrypoint_3(seq, 0.388999999f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                157, -1);
            _anseq_entrypoint_3(seq, 0.544499993f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                144, -1);
            _anseq_entrypoint_3(seq, 0.549499989f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                156, -1);
            _anseq_entrypoint_3(seq, 0.700699985f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                144, -1);
            _anseq_entrypoint_3(seq, 0.705900013f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                157, -1);
            _anseq_entrypoint_3(seq, 0.886699975f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                145, -1);
            _anseq_entrypoint_3(seq, 0.890699983f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                131, -1);
            return;

        case ASSET_46B_ANIM_CS_BOTTLES_UNKNOWN: {
            s32 i;
            for (i = 0; i < 6; i++) {
                _anseq_entrypoint_3(seq, D_808052C0_chintrochar[i],
                                    _indrv_audio_entrypoint_0, *(s32 *) &model, 0x1F, -1);
            }
        }
            return;

        case ASSET_46C_ANIM_CS_BOTTLES_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.0384000018f, _indrv_audio_entrypoint_0,
                                *(s32 *) &model, 32, -1);
            return;

        case ASSET_46E_ANIM_CS_BOTTLES_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.803799987f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                33, -1);
            return;

        case ASSET_513_ANIM_CS_BOTTLES_SLEEP:
            _anseq_entrypoint_3(seq, 0.214699998f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                147, -1);
            _anseq_entrypoint_3(seq, 0.843299985f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                148, -1);
            return;

        case ASSET_519_ANIM_CS_CHARRED_BOTTLES_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.699999988f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                166, -1);
            _anseq_entrypoint_3(seq, 0.915199995f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                151, -1);
            _anseq_entrypoint_3(seq, 0.915199995f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                170, -1);
            return;

        case ASSET_511_ANIM_CS_BOTTLES_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.668600023f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                152, -1);
            return;

        case ASSET_512_ANIM_CS_BOTTLES_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.816399992f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                153, -1);
            _anseq_entrypoint_3(seq, 0.905900002f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                153, -1);
            _anseq_entrypoint_3(seq, 0.997200012f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                153, -1);
            _anseq_entrypoint_3(seq, 0.148300007f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                153, -1);
            _anseq_entrypoint_3(seq, 0.254299998f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                153, -1);
            return;

        case ASSET_4B0_ANIM_SPECCY_WALK:
            _anseq_entrypoint_2(seq, 0.0555999987f, _inantab_entrypoint_2, *(s32 *) &model,
                                0);
            _anseq_entrypoint_2(seq, 0.559400022f, _inantab_entrypoint_2, *(s32 *) &model, 1);
            return;

        case ASSET_3AB_ANIM_CS_BREAKABLE_DIRT_BREAK:
            _anseq_entrypoint_3(seq, 0.131200001f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                34, -1);
            _anseq_entrypoint_3(seq, 0.1602f, _indrv_audio_entrypoint_0, *(s32 *) &model, 34,
                                -1);
            _anseq_entrypoint_3(seq, 0.217199996f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                34, -1);
            _anseq_entrypoint_3(seq, 0.230599999f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                91, -1);
            _anseq_entrypoint_3(seq, 0.251199991f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                34, -1);
            _anseq_entrypoint_3(seq, 0.257800013f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                34, -1);
            _anseq_entrypoint_3(seq, 0.272500008f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                91, -1);
            _anseq_entrypoint_3(seq, 0.282700002f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                34, -1);
            _anseq_entrypoint_3(seq, 0.291299999f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                34, -1);
            _anseq_entrypoint_3(seq, 0.294800013f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                34, -1);
            _anseq_entrypoint_3(seq, 0.310900003f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                91, -1);
            _anseq_entrypoint_3(seq, 0.317600012f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                34, -1);
            _anseq_entrypoint_3(seq, 0.343300015f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                34, -1);
            _anseq_entrypoint_3(seq, 0.353899986f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                34, -1);
            _anseq_entrypoint_3(seq, 0.377999991f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                91, -1);
            _anseq_entrypoint_3(seq, 0.400299996f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                34, -1);
            _anseq_entrypoint_3(seq, 0.415399998f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                34, -1);
            return;

        case ASSET_410_ANIM_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.2456f, _indrv_audio_entrypoint_0, *(s32 *) &model, 34,
                                -1);
            _anseq_entrypoint_3(seq, 0.261299998f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                34, -1);
            _anseq_entrypoint_3(seq, 0.266400009f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                34, -1);
            _anseq_entrypoint_3(seq, 0.277700007f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                91, -1);
            _anseq_entrypoint_3(seq, 0.288300008f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                34, -1);
            _anseq_entrypoint_3(seq, 0.296499997f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                34, -1);
            _anseq_entrypoint_3(seq, 0.314099997f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                91, -1);
            _anseq_entrypoint_3(seq, 0.34799999f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                34, -1);
            _anseq_entrypoint_3(seq, 0.36680001f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                91, -1);
            _anseq_entrypoint_3(seq, 0.390799999f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                34, -1);
            _anseq_entrypoint_3(seq, 0.405200005f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                34, -1);
            return;

        case ASSET_40F_ANIM_CS_DIGGER_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.633099973f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                39, -1);
            _anseq_entrypoint_3(seq, 0.681800008f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                39, -1);
            _anseq_entrypoint_3(seq, 0.721700013f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                39, -1);
            _anseq_entrypoint_3(seq, 0.721700013f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                39, -1);
            return;

        case ASSET_411_ANIM_CS_DIGGER_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.69630003f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                41, -1);
            _anseq_entrypoint_3(seq, 0.99000001f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                43, -1);
            return;

        case ASSET_447_ANIM_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.0f, _indrv_audio_entrypoint_0, *(s32 *) &model, 44,
                                -1);
            _anseq_entrypoint_3(seq, 0.349999994f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                45, -1);
            _anseq_entrypoint_3(seq, 0.436300009f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                46, -1);
            _anseq_entrypoint_3(seq, 0.791199982f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                48, -1);
            return;

        case ASSET_414_ANIM_CS_MINGELLA_WALK:
            _anseq_entrypoint_2(seq, 0.6171f, _inantab_entrypoint_2, *(s32 *) &model, 0);
            _anseq_entrypoint_2(seq, 0.0604000017f, _inantab_entrypoint_2, *(s32 *) &model,
                                1);
            return;

        case ASSET_415_ANIM_CS_MINGELLA_WALK_2:
            _anseq_entrypoint_2(seq, 0.6171f, _inantab_entrypoint_2, *(s32 *) &model, 0);
            _anseq_entrypoint_2(seq, 0.0604000017f, _inantab_entrypoint_2, *(s32 *) &model,
                                1);
            return;

        case ASSET_417_ANIM_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.236300007f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                53, -1);
            _anseq_entrypoint_3(seq, 0.236300007f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                92, -1);
            return;

        case ASSET_418_ANIM_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.734600008f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                54, -1);
            return;

        case ASSET_41C_ANIM_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.649999976f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                55, -1);
            return;

        case ASSET_421_ANIM_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.0f, _indrv_audio_entrypoint_0, *(s32 *) &model, 56,
                                -1);
            return;

        case ASSET_425_ANIM_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.0975999981f, _indrv_audio_entrypoint_0,
                                *(s32 *) &model, 57, -1);
            return;

        case ASSET_457_ANIM_CS_MINGELLA_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.551800013f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                58, -1);
            _anseq_entrypoint_3(seq, 0.628799975f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                58, -1);
            _anseq_entrypoint_3(seq, 0.708700001f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                58, -1);
            _anseq_entrypoint_3(seq, 0.914699972f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                60, -1);
            return;

        case ASSET_45A_ANIM_CS_MINGELLA_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.360700011f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                59, -1);
            _anseq_entrypoint_3(seq, 0.685299993f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                61, -1);
            _anseq_entrypoint_3(seq, 0.75029999f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                61, -1);
            _anseq_entrypoint_3(seq, 0.805000007f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                61, -1);
            return;

        case ASSET_45E_ANIM_CS_MINGELLA_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.360700011f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                59, -1);
            _anseq_entrypoint_3(seq, 0.685299993f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                61, -1);
            _anseq_entrypoint_3(seq, 0.75029999f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                61, -1);
            _anseq_entrypoint_3(seq, 0.805000007f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                61, -1);
            return;

        case ASSET_50E_ANIM_CS_MINGELLA_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.360700011f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                59, -1);
            _anseq_entrypoint_3(seq, 0.685299993f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                61, -1);
            _anseq_entrypoint_3(seq, 0.75029999f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                61, -1);
            _anseq_entrypoint_3(seq, 0.805000007f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                61, -1);
            return;

        case ASSET_4F1_ANIM_CS_MINGELLA_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.240400001f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                130, -1);
            return;

        case ASSET_41A_ANIM_UNKNOWN:
            _anseq_entrypoint_2(seq, 0.491699994f, _inantab_entrypoint_2, *(s32 *) &model, 0);
            _anseq_entrypoint_2(seq, 0.982299984f, _inantab_entrypoint_2, *(s32 *) &model, 1);
            return;

        case ASSET_41E_ANIM_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.0434999987f, _indrv_audio_entrypoint_0,
                                *(s32 *) &model, 64, -1);
            _anseq_entrypoint_3(seq, 0.374799997f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                65, -1);
            return;

        case ASSET_420_ANIM_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.111199997f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                66, -1);
            return;

        case ASSET_45B_ANIM_CS_BLOBBELDA_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.0f, _indrv_audio_entrypoint_0, *(s32 *) &model, 69,
                                -1);
            return;

        case ASSET_45C_ANIM_CS_BLOBBELDA_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.342299998f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                70, -1);
            _anseq_entrypoint_3(seq, 0.631600022f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                71, -1);
            _anseq_entrypoint_3(seq, 0.919499993f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                71, -1);
            return;

        case ASSET_501_ANIM_CS_BLOBBELDA_UNKNOWN:
            _anseq_entrypoint_7(seq, 1);
            _anseq_entrypoint_3(seq, 0.747300029f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                128, -1);
            return;

        case ASSET_446_ANIM_CS_GRUNTY_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.320100009f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                72, -1);
            _anseq_entrypoint_3(seq, 0.661000013f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                72, -1);
            return;

        case ASSET_44F_ANIM_CS_GRUNTY_WALK:
            _anseq_entrypoint_2(seq, 0.0f, _inantab_entrypoint_2, *(s32 *) &model, 0);
            _anseq_entrypoint_2(seq, 0.5f, _inantab_entrypoint_2, *(s32 *) &model, 1);
            return;

        case ASSET_450_ANIM_CS_GRUNTY_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.732400000f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                0x4C, -1);
            {
                s32 i;
                for (i = 0; i < 4; i++) {
                    _anseq_entrypoint_2(seq, D_808052D8_chintrochar[i],
                                        _inantab_entrypoint_2, *(s32 *) &model, 0);
                }
            }
            {
                s32 i;
                for (i = 0; i < 4; i++) {
                    _anseq_entrypoint_2(seq, D_808052E8_chintrochar[i],
                                        _inantab_entrypoint_2, *(s32 *) &model, 1);
                }
            }
            return;

        case ASSET_451_ANIM_CS_GRUNTY_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.0351999998f, _indrv_audio_entrypoint_0,
                                *(s32 *) &model, 77, -1);
            _anseq_entrypoint_3(seq, 0.0623000003f, _indrv_audio_entrypoint_0,
                                *(s32 *) &model, 78, -1);
            _anseq_entrypoint_3(seq, 0.0623000003f, _indrv_audio_entrypoint_0,
                                *(s32 *) &model, 79, -1);
            _anseq_entrypoint_3(seq, 0.440800011f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                82, -1);
            return;

        case ASSET_492_ANIM_CS_GRUNTY_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.620599985f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                83, -1);
            _anseq_entrypoint_3(seq, 0.686100006f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                83, -1);
            _anseq_entrypoint_3(seq, 0.763100028f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                83, -1);
            _anseq_entrypoint_3(seq, 0.932200015f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                85, -1);
            return;

        case ASSET_4FC_ANIM_CS_GRUNTY_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.306400001f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                121, -1);
            return;

        case ASSET_4FE_ANIM_CS_GRUNTY_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.231900007f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                122, -1);
            return;

        case ASSET_500_ANIM_CS_GRUNTY_LAUGH:
            _anseq_entrypoint_7(seq, 1);
            _anseq_entrypoint_3(seq, 0.345600009f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                123, -1);
            return;

        case ASSET_190_ANIM_GRUNTYDACTYL_FLY:
            _anseq_entrypoint_3(seq, 0.550000012f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                102, -1);
            return;

        case ASSET_1E6_ANIM_DIGGER_GROUND_WALK:
            _anseq_entrypoint_2(seq, 0.0f, _inantab_entrypoint_2, *(s32 *) &model, 0);
            _anseq_entrypoint_2(seq, 0.5f, _inantab_entrypoint_2, *(s32 *) &model, 1);
            return;

        case ASSET_1E9_ANIM_DIGGER_GROUND_ALERT:
            _anseq_entrypoint_3(seq, 0.100000001f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                101, -1);
            return;

        case ASSET_45F_ANIM_CS_CHARRED_BOTTLES_WALK:
            _anseq_entrypoint_2(seq, 0.400999993f, _inantab_entrypoint_2, *(s32 *) &model, 0);
            _anseq_entrypoint_2(seq, 0.897800028f, _inantab_entrypoint_2, *(s32 *) &model, 1);
            return;

        case ASSET_460_ANIM_CS_CHARRED_BOTTLES_IDLE:
            _anseq_entrypoint_3(seq, 0.783800006f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                89, -1);
            _anseq_entrypoint_3(seq, 0.862600029f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                90, -1);
            return;

        case ASSET_538_ANIM_CS_JAMJARS_KICK_GRUNTY_HEAD:
            _anseq_entrypoint_3(seq, 0.0566999987f, _indrv_audio_entrypoint_0,
                                *(s32 *) &model, 167, -1);
            _anseq_entrypoint_3(seq, 0.0566999987f, _indrv_audio_entrypoint_0,
                                *(s32 *) &model, 157, -1);
            _anseq_entrypoint_3(seq, 0.245800003f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                168, -1);
            _anseq_entrypoint_3(seq, 0.245800003f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                160, -1);
            _anseq_entrypoint_3(seq, 0.245800003f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                156, -1);
            _anseq_entrypoint_3(seq, 0.344599992f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                168, -1);
            _anseq_entrypoint_3(seq, 0.344599992f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                158, -1);
            _anseq_entrypoint_3(seq, 0.344599992f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                160, -1);
            _anseq_entrypoint_3(seq, 0.46540001f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                168, -1);
            _anseq_entrypoint_3(seq, 0.46540001f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                156, -1);
            _anseq_entrypoint_3(seq, 0.46540001f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                160, -1);
            _anseq_entrypoint_3(seq, 0.584800005f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                168, -1);
            _anseq_entrypoint_3(seq, 0.584800005f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                157, -1);
            _anseq_entrypoint_3(seq, 0.584800005f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                160, -1);
            _anseq_entrypoint_3(seq, 0.675800025f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                168, -1);
            _anseq_entrypoint_3(seq, 0.675800025f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                158, -1);
            _anseq_entrypoint_3(seq, 0.675800025f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                160, -1);
            _anseq_entrypoint_3(seq, 0.824400008f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                169, -1);
            _anseq_entrypoint_3(seq, 0.824400008f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                156, -1);
            _anseq_entrypoint_3(seq, 0.824400008f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                162, -1);
            return;

        case ASSET_523_ANIM_CS_BANJOS_DOOR_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.5449f, _indrv_audio_entrypoint_0, *(s32 *) &model, 120,
                                -1);
            return;

        case ASSET_4DC_ANIM_CS_GRUNTY_HEAD_KICKED:
            _anseq_entrypoint_3(seq, 0.00999999978f, _indrv_audio_entrypoint_0,
                                *(s32 *) &model, 162, -1);
            _anseq_entrypoint_3(seq, 0.310000002f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                131, -2);
            return;

        case ASSET_4EC_ANIM_CS_KING_JINGALING_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.0458999984f, _indrv_audio_entrypoint_0,
                                *(s32 *) &model, 132, -1);
            _anseq_entrypoint_3(seq, 0.81190002f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                133, -1);
            _anseq_entrypoint_3(seq, 0.866100013f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                133, -1);
            return;

        case ASSET_4ED_ANIM_CS_KING_JINGALING_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.711399972f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                134, -1);
            return;

        case ASSET_502_ANIM_CS_WUMBA_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.216900006f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                141, -1);
            _anseq_entrypoint_3(seq, 0.554799974f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                143, -1);
            return;

        case ASSET_533_ANIM_CS_WUMBA_KICK_GRUNTY_HEAD:
            _anseq_entrypoint_3(seq, 0.0621000007f, _indrv_audio_entrypoint_0,
                                *(s32 *) &model, 163, -1);
            _anseq_entrypoint_3(seq, 0.156900004f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                164, -1);
            _anseq_entrypoint_3(seq, 0.554700017f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                164, -1);
            _anseq_entrypoint_3(seq, 0.910000026f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                165, -4);
            _anseq_entrypoint_3(seq, 0.910000026f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                171, -4);
            return;

        case ASSET_535_ANIM_CS_WUMBA_KICK_GRUNTY_HEAD_2:
            _anseq_entrypoint_3(seq, 0.649999976f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                165, -1);
            _anseq_entrypoint_3(seq, 0.649999976f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                171, -1);
            return;

        case ASSET_50A_ANIM_CS_MRS_BOTTLES_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.104900002f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                155, -1);
            _anseq_entrypoint_3(seq, 0.276600003f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                155, -1);
            _anseq_entrypoint_3(seq, 0.449600011f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                155, -1);
            return;

        case ASSET_53B_ANIM_CS_BLUBBER_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.174400002f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                172, -1);
            _anseq_entrypoint_3(seq, 0.610700011f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                172, -1);
            return;

        case ASSET_540_ANIM_CS_ENERGY_GAINED_BOB_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.660000026f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                179, -1);
            return;

        case ASSET_541_ANIM_CS_GRUNTYS_EYE_UNKNOWN:
            _anseq_entrypoint_3(seq, 0.127299994f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                180, -1);
            _anseq_entrypoint_3(seq, 0.200800002f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                180, -1);
            _anseq_entrypoint_3(seq, 0.243799999f, _indrv_audio_entrypoint_0, *(s32 *) &model,
                                180, -1);

        case ASSET_B3_ANIM_BSMUMMOVE_WALK:

        case ASSET_1E7_ANIM_DIGGER_GROUND_IDLE:

        case ASSET_39D_ANIM_FLOWER_BADDY_IDLE:
        case ASSET_39E_ANIM_FLOWER_BADDY_ALERT:
        case ASSET_4A0_ANIM_GOBI_HFP_WATER_SPRAY:
        case ASSET_408_ANIM_UNKNOWN:
        case ASSET_445_ANIM_MRS_BOTTLES_IDLE:
        case ASSET_4DB_ANIM_CS_GRUNTY_HEAD_UNKNOWN:
            return;
    }
}

// Raycasts 100 units up and down from the actor and stores the hit result in the contact state.
void func_80803388_chintrochar(Actor *actor, IntroCharMem *contact_state)
{
    f32 top[3];
    f32 bottom[3];
    f32 hit_pos[3];
    ShadCollisionTri *contact;
    ml_vec3f_copy(bottom, actor->position);
    ml_vec3f_copy(top, actor->position);
    bottom[1] -= 100.0f;
    top[1] += 100.0f;
    contact = (ShadCollisionTri *) func_800C6A7C(top, bottom, hit_pos, actor->unk14);
    if (contact)
        contact_state->unkCC = func_800C84B0(contact->flags);
}

void func_80803418_chintrochar(Actor *actor, s32 mode)
{
    IntroCharMem *state;
    s32 unk_0;
    f32 unk_1;
    s32 unk_2;

    state = actor_getAdditionalMem(actor, 2);
    func_80803388_chintrochar(actor, state);
    if (_fxstep_entrypoint_15(state->unkCC, mode == 0 ? 0 : 1, &unk_0, &unk_2, &unk_1)) {
        func_800C4B64(unk_1);
        func_800C4B70(unk_2);
        func_800C4B7C(unk_0);
        func_8010D930(2, actor->unk70_0, actor->position,
                      D_808052F8_chintrochar);
    }
}

// func_808034C4_chintrochar
void chIntroChar_update(Actor *actor)
{
    IntroCharMem *state;
    s16 *seq;
    s32 flags;
    f32 shadow_size;
    s32 i;
    f32 cam_pos[3];
    f32 unk_0[3];
    s32 anim_id;
    state = actor_getAdditionalMem(actor, 2);
    seq = _anseq_entrypoint_9(state->unkC0);
    flags = sIntroCharEntries[actor->unk74_7 - 50].unk10;
    func_8010588C(actor);
    if (flags & 0x100) {
        actor->rotation[0] = 0.0f;
    }
    if (flags & 0x10000) {
        func_80803F7C_chintrochar(actor);
    }
    if (flags & 0x20000) {
        for (i = 0; i < 2; i++) {
            func_80803F24_chintrochar(actor, actorList_getFromMarker(state->unk104[i]),
                                      i);
        }
    }
    anim_id = func_801022E4(actor);
    if (anim_id != state->unkC8) {
        state->unkC8 = anim_id;
        func_8080071C_chintrochar(actor, anim_id);
    }
    _anseq_entrypoint_8(seq, func_80104248(actor));
    if (state->unkC2) {
        _chblink_entrypoint_2(state->unkC2);
    }
    if (state->unkC4) {
        _chblink_entrypoint_2(state->unkC4);
    }
    _chanim_entrypoint_9(actor);
    if (flags & 0x80000) {
        _chanim_entrypoint_1(actor->unk0, 0xD, flag_getValue(CS_SPECIFIC_FLAG_D_UNKNOWN));
    }
    if (flags & 0x40) {
        if (flags & 0x40000) {
            func_8010FFB0(func_8008FFE8(), cam_pos, unk_0);
            _suexpression_entrypoint_10(actor_getAdditionalMem(actor, 1), actor->unk0, cam_pos);
        } else {
            _suexpression_entrypoint_10(actor_getAdditionalMem(actor, 1), actor->unk0, 0);
        }
    }
    if (state->unkC6) {
        _suexpression_entrypoint_10(handle_getPointer(state->unkC6), actor->unk0, 0);
    }
    if (!_subaddiefade_entrypoint_0(actor)) {
        actor->unk64_16 = 0;
    } else {
        actor->unk64_16 = actor->unk64_19;
    }
    shadow_size = sIntroCharEntries[actor->unk74_7 - 50].unk1C;
    if (shadow_size > 0.0f) {
        _chbadshad_entrypoint_1(actor, actor->position, shadow_size);
    }
}

void func_8080374C_chintrochar(Actor *actor, s32 unused)
{
    Unkfunc_800E0960_1 *unk_0;
    IntroCharMem *state;
    s32 i;
    IntroCharMem *state2;

    state = actor_getAdditionalMem(actor, 2);
    if (state->unkC6) {
        _suexpression_entrypoint_19(handle_getPointer(state->unkC6), actor);
    }
    if (sIntroCharEntries[actor->unk74_7 - 50].unk10 & 0x10000) {
        unk_0 = func_8010262C(actor->unk0, 6);
        if (unk_0) {
            state2 = actor_getAdditionalMem(actor, 2);
            for (i = 0; i < 3; i++) {
                func_800E0AFC(unk_0, D_80805308_chintrochar[i], -1.0f, state2->unkD0[0], 0.0f,
                              0.0f);
            }
            for (i = 0; i < 3; i++) {
                func_800E0AFC(unk_0, D_80805310_chintrochar[i], -1.0f, state2->unkD0[1], 0.0f,
                              0.0f);
            }
        }
    }
}

// func_80803888_chintrochar
void __chIntroChar_onScreen(Actor *actor)
{
    IntroCharMem *state;
    s32 flags;
    s16 blink_a;
    s16 blink_b;
    s16 expression_id;

    state = actor_getAdditionalMem(actor, 2);
    flags = sIntroCharEntries[actor->unk74_7 - 50].unk10;
    func_80103D48(actor);
    _chanim_entrypoint_8(actor);
    blink_a = state->unkC2;
    if (blink_a != 0) {
        _chblink_entrypoint_4(blink_a);
    }
    blink_b = state->unkC4;
    if (blink_b != 0) {
        _chblink_entrypoint_4(blink_b);
    }
    actor_predrawMethod(actor);
    expression_id = state->unkC6;
    if (expression_id != 0) {
        _suexpression_entrypoint_11(handle_getPointer(expression_id), actor);
    }
    if (flags & 0x10) {
        modelRender_setDepthMode(2);
    } else if (flags & 8) {
        modelRender_setDepthMode(0);
    } else if (flags & 0x20) {
        modelRender_setDepthMode(3);
    }
    func_80103D70(actor);
}

// func_80803990_chintrochar
void __chIntroChar_drawText(Actor *actor, GraphicsBuffers *gfx)
{
    IntroCharMem *state;
    IntroCharMem *base;

    state = actor_getAdditionalMem(actor, 2);
    graphics_resetTextParams();
    graphics_setTextAlpha(_subaddiefade_entrypoint_0(actor));
    graphics_setTextFont(0);
    func_800B8CB0(1);
    func_800B7F14(gfx);
    switch (actor->unk74_7 - 50) {
        case 12:
            graphics_drawStringHorizCentered(gfx, 0xB6, (base = *(IntroCharMem **) &state)->unk0);
            graphics_drawStringHorizCentered(gfx, 0xC2, base->unk40);
            break;
        case 3:
            graphics_drawStringHorizCentered(gfx, 0xB6, (base = *(IntroCharMem **) &state)->unk0);
            graphics_drawStringHorizCentered(gfx, 0xC2, base->unk40);
            graphics_drawStringHorizCentered(gfx, 0xCE, base->unk80);
    }
    func_800B811C(gfx);
}

// func_80803A78_chintrochar
void chIntroChar_draw(Actor *actor, GraphicsBuffers *gfx)
{
    s32 flags;
    f32 rot[3];
    IntroCharDrawPair pair;
    f32 unk_0[3];
    f32 unk_1[3];
    f32 unk_2[3];
    s32 sub_id;
    flags = sIntroCharEntries[actor->unk74_7 - 50].unk10;
    if (flags & 2) {
        if (flags & 0x8000) {
            pair = D_80805318_chintrochar;
            sub_id = actor->unk74_7 - 0x32;
            if (sub_id == 3 || sub_id == 4) {
                pair.unk0[1] -= 20.0f;
            }
            if (!(flags & 4) && actor->rotation[1] != 0) {
                ml_vec3f_assign_value(rot, 0.0f, actor->rotation[1], 0.0f);
                func_800DF4CC(rot);
            }
            modelRender_setPreDrawCallback((void (*)(void *)) actor_sendPreDrawEvent, actor);
            modelRender_drawOnScreen(gfx, pair.unk0, 0.0f, actor->scale * 0.35f, 0, 1,
                          func_8010347C(actor->unk0));
        } else {
            viewport_getPositionAndRotation(unk_0, unk_1);
            func_800EF5A0(unk_2, unk_1, 0, 0, -1000.0f);
            ml_vec3f_add(unk_2, unk_0);
            modelRender_setPreDrawCallback((void (*)(void *)) actor_sendPreDrawEvent, actor);
            if (flags & 4) {
                func_800DE448(unk_2, unk_1, actor->scale, 0, actor_getModel(actor->unk0));
            } else {
                func_800DE448(unk_2, actor->rotation, actor->scale, 0,
                              actor_getModel(actor->unk0));
            }
        }
    } else {
        if (actor->unk94_30) {
            func_800DF440(0);
        } else {
            func_80101970(actor);
        }
        if (flags & 0x200) {
            func_800DF464(sIntroCharEntries[actor->unk74_7 - 50].unk18);
        }
        modelRender_setPreDrawCallback((void (*)(void *)) actor_sendPreDrawEvent, actor);
        func_800DE448(actor->position, actor->rotation, actor->scale, 0,
                      actor_getModel(actor->unk0));
    }
    if (flags & 0x1000) {
        __chIntroChar_drawText(actor, gfx);
    }
}

// func_80803D0C_chintrochar
s32 chintrochar_eventHandler(Actor *actor, s32 cmd, s32 arg)
{
    IntroCharMem *state;
    s32 i;
    Actor *spawned;
    s32 flags;
    switch (cmd) {
        case EVENT_29_MODEL_LOADED:
            func_808002FC_chintrochar(actor);
            break;
        case EVENT_9C_ACTOR_PRE_SKELETON:
            func_8080374C_chintrochar(actor, *(s32 *) &arg);
            break;
        case EVENT_1F_ACTOR_PRE_DRAW:
            __chIntroChar_onScreen(actor);
            break;
        case EVENT_5A_FOOTSTEP:
            if (arg == 0 || arg == 1)
                func_80803418_chintrochar(actor, arg);
            break;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            flags = sIntroCharEntries[actor->unk74_7 - 50].unk10;
            if (flags & 0x20000) {
                state = actor_getAdditionalMem(actor, 2);
                for (i = 0; i != 2; i++) {
                    spawned = func_80108528(PROP_50A_LIGHT_HALO, actor->position, 10, &actor);
                    state->unk104[i] = spawned->unk0;
                    func_80103110(spawned, 1);
                    func_80102FDC(spawned, 1.5f);
                }
            }
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chintrochar_entrypoint_0(void)
{
    return &D_8080532C_chintrochar;
}
void func_80803E98_chintrochar(Actor *actor)
{
    IntroCharMem *state;
    s32 i;

    state = actor_getAdditionalMem(actor, 2);
    for (i = 0; i < 2; i++) {
        state->unkD0[i] = 0.0f;
    }
    ml_vec3f_copy(state->unkE4[1].position, actor->position);
    ml_vec3f_copy(state->unkE4[0].position, actor->position);
    state->unkE4[1].yaw = actor->rotation[1];
    state->unkE4[0].yaw = actor->rotation[1];
}

void func_80803F24_chintrochar(Actor *owner, Actor *out, s32 index)
{
    if (owner->unk7C_12) {
        func_800DBEFC(owner->unk0->unk4, D_80805374_chintrochar[index], out->position);
    }

    func_80103014(out);
}

void func_80803F7C_chintrochar(Actor *actor)
{
    IntroCharMem *pose;
    f32 unk_0[3];
    pose = actor_getAdditionalMem(actor, 2);

    if (actor->unk7C_12) {
        func_800DBEFC(actor->unk0->unk4, 7, pose->unkE4[0].position);
        func_800DBEFC(actor->unk0->unk4, 8, unk_0);
        pose->unkE4[0].yaw = func_800F1DF4(unk_0, pose->unkE4[1].position);
    }

    func_80804054_chintrochar(actor, 0, -1.0f, D_80805388_chintrochar);
    func_80804054_chintrochar(actor, 1, 1.0f, D_8080537C_chintrochar);
    func_80804238_chintrochar(actor);
    ml_vec3f_copy(pose->unkE4[1].position, pose->unkE4[0].position);
    pose->unkE4[1].yaw = pose->unkE4[0].yaw;
}

void func_80804054_chintrochar(Actor *actor, s32 index, f32 direction, f32 *axis)
{
    IntroCharMem *scroll;
    f32 dt;
    f32 vec_a[3];
    f32 vec_b[3];
    f32 dist;
    f32 sign;
    f32 unk_0;
    f32 unk_1;
    s32 pos_int;

    scroll = actor_getAdditionalMem(actor, 2);
    dt = time_getDelta();
    ml_vec3f_yaw_rotate_copy(vec_a, axis, scroll->unkE4[0].yaw);
    ml_vec3f_add(vec_a, scroll->unkE4[0].position);
    ml_vec3f_yaw_rotate_copy(vec_b, axis, scroll->unkE4[1].yaw);
    ml_vec3f_add(vec_b, scroll->unkE4[1].position);
    dist = ml_vec3f_distance(vec_a, vec_b);

    if (ml_vec3f_is_equal(actor->position, scroll->unkE4[1].position)) {
        sign = (mlDiffDegF(scroll->unkE4[1].yaw, scroll->unkE4[0].yaw) <= 0.0f ? 1.0f : -1.0f) * direction;
    } else {
        sign = 1.0f;
    }
    scroll->unkD8[index] += dist * 12.0f * sign * 64.0f * dt;
    pos_int = scroll->unkD8[index];
    if (pos_int >= 8192) {
        scroll->unkD8[index] -= 8192.0f;
    } else if (pos_int < 0) {
        scroll->unkD8[index] += 8192.0f;
    }
    scroll->unkE0[index] = (s32) scroll->unkD8[index];
    scroll->unkD0[index] += dist * 0.01333333366f * sign * 57.29578018f;
}

void func_80804238_chintrochar(Actor *actor)
{
    GlIdMake *model;

    model = func_801065A4(actor);
    if (model) {
        _glid_entrypoint_0(model, 1, (GlIdRunFunc) _chintrochar_entrypoint_1, actor->unk0);
        _glid_entrypoint_0(model, 2, (GlIdRunFunc) _chintrochar_entrypoint_1, actor->unk0);
    }
}

void chintrochar_entrypoint_1(s32 which, Vtx *src, Vtx *dst, s32 count, ActorMarker *owner)
{
    IntroCharMem *state;
    s32 offset;
    Vtx *end;

    state = actor_getAdditionalMem(actorList_getFromMarker(owner), 2);
    switch (which) {
        case 1:
            offset = state->unkE0[0];
            end = src + count;
            for (; src < end; src++, dst++) {
                dst->v.tc[1] = src->v.tc[1] + offset;
            }
            break;
        case 2:
            offset = state->unkE0[1];
            end = src + count;
            for (; src < end; src++, dst++) {
                dst->v.tc[1] = src->v.tc[1] + offset;
            }
    }
}
