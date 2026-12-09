#include "common.h"
#include "core1/heap.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/musicplayer.h"
#include "core2/actorlist.h"
#include "core2/rand.h"
#include "gc/statusDll.h"
#include "su/expression.h"
#include "su/quiz.h"
#include "ca/dbfunc.h"
#include "ca/pod.h"
#include "ch/bad/shad.h"
#include "ch/introtext.h"
#include "ch/light/fader.h"
#include "core1/joy.h"
#include "core1/bamotor.h"
#include "ba/activeplayer.h"
#include "core2/bs/storedState.h"
#include "core2/nc/cameranodelist.h"
#include "core2/1E82660.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/vtx/gclights.h"
#include "core2/huditem.h"
#include "core2/gamestate.h"
#include "core2/model/modelRender.h"
#include "core2/nc/camera_motor2.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorspawn.h"
#include "core2/actorlayer.h"
#include "core2/actorplayer.h"
#include "core2/nc/camera_nodemanager.h"
#include "gc/goto.h"
#include "gc/newoption.h"
#include "gl/dbstring.h"
#include "gl/globalsettings.h"
#include "nc/pod.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefind.h"
#include "su/baddieskeleton.h"
#include "ch/blink.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ u8 pad8[0x14];
    /* 0x1C */ s32 unk1C;
} QuizData;

#define QUIZ_DATA(a) ((QuizData *) (a)->actorData)

// The punishment prop's data.
typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ u32 unkC;
    /* 0x10 */ f32 unk10[3];
} QuizData2;

#define QUIZ2_DATA(a) ((QuizData2 *) (a)->actorData)

// A contestant's data.
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 unk10[2];
} QuizData3;

#define QUIZ3_DATA(a) ((QuizData3 *) (a)->actorData)

// A podium's data.
typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s32 unkC;
} QuizData4;

#define QUIZ4_DATA(a) ((QuizData4 *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 rotation[3];
    /* 0x18 */ u8 pad18[4];
    /* 0x1C */ f32 targetPosition[3];
    /* 0x28 */ f32 targetRotation[3];
    /* 0x34 */ u8 pad34[4];
    /* 0x38 */ f32 cameraPosition[3];
    /* 0x44 */ f32 cameraRotation[3];
    /* 0x50 */ s16 camera;
    /* 0x52 */ s16 pad52;
    /* 0x54 */ f32 elapsed;
    /* 0x58 */ f32 duration;
    /* 0x5C */ u8 moving;
    /* 0x5D */ u8 pad5D[3];
    /* 0x60 */ s8 unk60[3];
    /* 0x63 */ u8 pad63;
    /* 0x64 */ s32 unk64[7];
    /* 0x80 */ s32 unk80;
    /* 0x84 */ f32 unk84;
    /* 0x88 */ f32 unk88;
    /* 0x8C */ f32 unk8C;
    /* 0x90 */ u8 unk90;
    /* 0x91 */ u8 pad91[3];
    /* 0x94 */ NewOptionMenu *unk94;
    /* 0x98 */ u8 unk98;
    /* 0x99 */ u8 unk99;
    /* 0x9A */ u8 pad9A[2];
    /* 0x9C */ u8 unk9C[30];
    /* 0xBA */ u8 unkBA[18];
    /* 0xCC */ s32 unkCC;
    /* 0xD0 */ s32 unkD0;
} QuizMem;

// A contestant's memory.
typedef struct {
    /* 0x00 */ s16 unk0[2];
} QuizMem2;

typedef struct { s32 local_0; f32 unk4; s32 unk8; f32 unkC; ActorAnimation *unk10; f32 unk14; } QuizRecord1351;
typedef struct { s32 values[3]; } QuizOptions32;
typedef struct { s8 b0; s8 b1; s8 b2; s8 pad; f32 w4; } QuizEnt;
extern void _gcnewoption_entrypoint_46(NewOptionMenu *, s32);
extern void _gcnewoption_entrypoint_25(NewOptionMenu *, s32);
extern void _gcnewoption_entrypoint_26(NewOptionMenu *, s32);
extern void _gcnewoption_entrypoint_44(NewOptionMenu *, s32);
extern s32 _gcnewoption_entrypoint_43(NewOptionMenu *, s32, s32);
extern s32 _suquiz_entrypoint_6(void);
extern int _suquiz_entrypoint_10(s32);
extern s32 _suquiz_entrypoint_12(void);
extern f32 _ncpod_entrypoint_10(NcPod *);
extern void _ncpod_entrypoint_15(NcPod *, s32, s32);
extern void func_800F16AC(f32 *, f32 *, f32 *, f32);
extern void _suquiz_entrypoint_21(s32, u32);
#ifdef AVOID_UB
#define func_801015D0_raw actor_predrawMethod
#else
// actor_predrawMethod, declared void for this file's calls.
void func_801015D0_raw(Actor *);
#endif
typedef struct { f32 w[4]; } S16;
typedef struct { f32 w[6]; } S24;
int func_80800B90_chquiz(s32 question);
void func_80800BD4_chquiz(Actor *actor, int value);
void func_80800C24_chquiz(Actor *actor);
void func_80800DA8_chquiz(Actor *actor, QuizMem *quiz);
int func_80800E38_chquiz(QuizMem *quiz, s32 slot);
int func_80800E44_chquiz(QuizMem *quiz);
int func_80801784_chquiz(QuizMem *, s32);
void func_808005C0_chquiz(Actor *actor, s32 answer, u32 event);
s32 func_80801170_chquiz(Actor *unk_0, QuizMem *state);
void func_80804170_chquiz(Actor *actor, s32 state);
s32 func_80800000_chquiz(s32 param_0);
f32 func_80800070_chquiz(s32 param_0);
int func_8080008C_chquiz(s32 param_0);
float func_808000A8_chquiz(s32 param_0);
ActorAnimation *func_808000C4_chquiz(s32 param_0);
float func_808000E0_chquiz(s32 param_0);
NewOptionMenu *func_808000FC_chquiz(Actor *param_0, s32 param_1);
void func_80800218_chquiz(NewOptionMenu *param_0, QuizMem *param_1);
void func_80800298_chquiz(Actor *param_0);
void func_808002F0_chquiz(Actor *param_0, GraphicsBuffers *param_1);
void func_8080034C_chquiz(Actor *param_0, s32 param_1);
void func_80800728_chquiz(Actor *param_0, s32 param_1);
void func_8080085C_chquiz(Actor *param_0);
void func_808008B0_chquiz(Actor *param_0);
void func_808008D4_chquiz(Actor *param_0);
s32 func_80800944_chquiz(Actor *param_0, s32 param_1);
void func_808009D8_chquiz(Actor *param_0, s32 param_1);
s32 func_80800A70_chquiz(Actor *param_0);
s32 func_80800B6C_chquiz(Actor *param_0);
s32 func_80800C00_chquiz(Actor *actor);
s16 func_80800C8C_chquiz(u8 *param_0, s32 *param_1);
void func_80800CE8_chquiz(Actor *param_0, s32 *param_1, s32 *param_2);
void func_80800EF4_chquiz(s16 param_0, f32 *param_1, f32 *param_2);
void func_80800F34_chquiz(Actor *param_0, QuizMem *param_1);
void func_80800FBC_chquiz(Actor *arg);
void func_8080100C_chquiz(Actor *param_0, QuizMem *param_1, u8 param_2);
void func_80801058_chquiz(Actor *param_0, QuizMem *param_1, f32 param_2, s8 param_3, s8 param_4, s8 param_5);
s32 func_808013E0_chquiz(Actor *param_0, QuizMem *param_1);
void func_80801408_chquiz(Actor *param_0, QuizMem *param_1, s32 param_2, u32 param_3);
void func_80801470_chquiz(Actor *param_0, QuizMem *param_1);
void func_808014F8_chquiz(s32 param_0, s32 param_1);
s32 func_80801544_chquiz(s32 param_0);
int func_8080154C_chquiz(QuizMem *param_0);
s32 func_80801600_chquiz(QuizMem *param_0);
void func_808016F8_chquiz(QuizMem *param_0, s32 param_1, f32 param_2);
void func_80801710_chquiz(QuizMem *param_0);
void func_80801724_chquiz(QuizMem *param_0);
void func_80801758_chquiz(QuizMem *param_0, s32 param_1);
void func_80801760_chquiz(QuizMem *param_0, s32 param_1, s32 param_2);
void func_80801794_chquiz(QuizMem *param_0);
int func_80801930_chquiz(QuizMem *param_0, s32 *param_1);
s32 func_80801A54_chquiz(QuizMem *param_0, s32 *param_1);
s32 func_80801B7C_chquiz(QuizMem *param_0);
s32 func_80801C08_chquiz(QuizMem *param_0, s32 param_1);
Unk80132ED0 *func_80801C7C_chquiz(s32 param_0);
void func_80801CC4_chquiz(Actor *param_0);
void func_80802004_chquiz(Actor *param_0);
void func_80802108_chquiz(Actor *param_0, s32 param_1);
void func_8080216C_chquiz(Actor *param_0);
void func_808021C8_chquiz(Actor *param_0, s32 param_1, f32 *param_2);
void func_80802250_chquiz(Actor *param_0);
void func_80802434_chquiz(Actor *param_0, s32 param_1);
void func_80802628_chquiz(Actor *param_0);
void func_80802664_chquiz(Actor *param_0);
void func_808029A4_chquiz(Actor *param_0);
s32 func_80802A2C_chquiz(Actor *param_0, s32 param_1, s32 param_2);
void func_80803320_chquiz(s32 param_0, Unk80132ED0 *param_1);
void func_80803368_chquiz(s32 param_0, s32 param_1);
s32 func_80803588_chquiz(Actor *param_0, s32 param_1, s32 param_2);
void func_80803954_chquiz(Actor *param_0);
s32 func_808039D4_chquiz(Actor *param_0, s32 param_1, s32 param_2);
int func_80803B54_chquiz(Actor *param_0, s32 param_1, s32 param_2);
void func_80803B88_chquiz(f32 *param_0);
void func_80803BFC_chquiz(Actor *param_0);
void func_808040D4_chquiz(Actor *param_0);
void func_80804110_chquiz(Actor *param_0);
s32 func_8080414C_chquiz(Actor *param_0);
s32 func_808058F0_chquiz(Actor *param_0, s32 param_1, s32 param_2);

void func_80803470_chquiz(Actor *actor);
void func_80803910_chquiz(Actor *actor);
void func_80805404_chquiz(Actor *actor);
void func_808064F4_chquiz(Actor *actor, GraphicsBuffers *gfx);
void func_80805878_chquiz(Actor *actor);
void func_808053BC_chquiz(Actor *actor);

ActorAnimation D_80806D00_chquiz[16] = {
    {0.0f, 0, 0},         {6.0f, ASSET_3B7_ANIM_QUIZ_BLOBBELDA_IDLE, 0x09}, {1.0f, ASSET_3B8_ANIM_QUIZ_BLOBBELDA_HAPPY, 0x4A}, {6.0f, ASSET_3B7_ANIM_QUIZ_BLOBBELDA_IDLE, 0x09},
    {6.0f, ASSET_3B7_ANIM_QUIZ_BLOBBELDA_IDLE, 0x09},  {0.9f, ASSET_3B5_ANIM_QUIZ_BLOBBELDA_BUZZ, 0x4A}, {6.0f, ASSET_3B7_ANIM_QUIZ_BLOBBELDA_IDLE, 0x09}, {6.0f, ASSET_3B7_ANIM_QUIZ_BLOBBELDA_IDLE, 0x09},
    {6.0f, ASSET_3B7_ANIM_QUIZ_BLOBBELDA_IDLE, 0x09},  {1.3f, ASSET_3B9_ANIM_QUIZ_BLOBBELDA_SAD, 0x4A}, {6.0f, ASSET_3B7_ANIM_QUIZ_BLOBBELDA_IDLE, 0x09}, {1.0f, ASSET_3B8_ANIM_QUIZ_BLOBBELDA_HAPPY, 0x4A},
    {0.5f, ASSET_3BA_ANIM_QUIZ_BLOBBELDA_LOSE, 0x4A},  {0.1f, ASSET_3BB_ANIM_QUIZ_BLOBBELDA_PUNISHED, 0x49}, {1.0f, ASSET_3B8_ANIM_QUIZ_BLOBBELDA_HAPPY, 0x4A}, {6.0f, ASSET_3B7_ANIM_QUIZ_BLOBBELDA_IDLE, 0x09},
};
ActorAnimation D_80806D80_chquiz[16] = {
    {0.0f, 0, 0},         {7.29f, ASSET_4BA_ANIM_QUIZ_MINGELLA_IDLE, 0x09}, {1.67f, ASSET_4BC_ANIM_QUIZ_MINGELLA_UNKNOWN, 0x4A}, {7.29f, ASSET_4BA_ANIM_QUIZ_MINGELLA_IDLE, 0x09},
    {7.29f, ASSET_4BA_ANIM_QUIZ_MINGELLA_IDLE, 0x09}, {0.95f, ASSET_4BB_ANIM_QUIZ_MINGELLA_BUZZ, 0x4A}, {7.29f, ASSET_4BA_ANIM_QUIZ_MINGELLA_IDLE, 0x09}, {7.29f, ASSET_4BA_ANIM_QUIZ_MINGELLA_IDLE, 0x09},
    {7.29f, ASSET_4BA_ANIM_QUIZ_MINGELLA_IDLE, 0x09}, {3.52f, ASSET_4BD_ANIM_QUIZ_MINGELLA_ANSWER_WRONG, 0x4A}, {7.29f, ASSET_4BA_ANIM_QUIZ_MINGELLA_IDLE, 0x09}, {1.67f, ASSET_4BC_ANIM_QUIZ_MINGELLA_UNKNOWN, 0x4A},
    {2.48f, ASSET_4BE_ANIM_QUIZ_MINGELLA_LOSE, 0x4A}, {0.5f, ASSET_4BF_ANIM_QUIZ_MINGELLA_PUNISHED, 0x49},  {1.67f, ASSET_4BC_ANIM_QUIZ_MINGELLA_UNKNOWN, 0x4A}, {7.29f, ASSET_4BA_ANIM_QUIZ_MINGELLA_IDLE, 0x09},
};
ActorAnimation D_80806E00_chquiz[16] = {
    {0.0f, 0, 0},         {9.0f, ASSET_3B0_ANIM_QUIZ_BANJO_IDLE, 0x09}, {1.1f, ASSET_3B1_ANIM_QUIZ_BANJO_HAPPY, 0x4A}, {9.0f, ASSET_3B0_ANIM_QUIZ_BANJO_IDLE, 0x09},
    {9.0f, ASSET_3B0_ANIM_QUIZ_BANJO_IDLE, 0x09},  {1.0f, ASSET_3AE_ANIM_QUIZ_BANJO_BUZZ, 0x4A}, {9.0f, ASSET_3B0_ANIM_QUIZ_BANJO_IDLE, 0x09}, {9.0f, ASSET_3B0_ANIM_QUIZ_BANJO_IDLE, 0x09},
    {9.0f, ASSET_3B0_ANIM_QUIZ_BANJO_IDLE, 0x09},  {1.4f, ASSET_3B2_ANIM_QUIZ_BANJO_SAD, 0x4A}, {9.0f, ASSET_3B0_ANIM_QUIZ_BANJO_IDLE, 0x09}, {1.1f, ASSET_3B1_ANIM_QUIZ_BANJO_HAPPY, 0x4A},
    {0.4f, ASSET_3B3_ANIM_QUIZ_BANJO_LOSE, 0x4A},  {0.1f, ASSET_3B4_ANIM_QUIZ_BANJO_PUNISHED, 0x49}, {1.1f, ASSET_3B1_ANIM_QUIZ_BANJO_HAPPY, 0x4A}, {9.0f, ASSET_3B0_ANIM_QUIZ_BANJO_IDLE, 0x09},
};
ActorAnimation D_80806E80_chquiz[16] = {
    {0.0f, 0, 0},         {8.0f, ASSET_3BE_ANIM_QUIZ_JAMJARS_IDLE, 0x09}, {1.0f, ASSET_3BF_ANIM_QUIZ_JAMJARS_HAPPY, 0x4A}, {8.0f, ASSET_3BE_ANIM_QUIZ_JAMJARS_IDLE, 0x09},
    {8.0f, ASSET_3BE_ANIM_QUIZ_JAMJARS_IDLE, 0x09},  {0.9f, ASSET_3BC_ANIM_QUIZ_JAMJARS_BUZZ, 0x4A}, {8.0f, ASSET_3BE_ANIM_QUIZ_JAMJARS_IDLE, 0x09}, {8.0f, ASSET_3BE_ANIM_QUIZ_JAMJARS_IDLE, 0x09},
    {8.0f, ASSET_3BE_ANIM_QUIZ_JAMJARS_IDLE, 0x09},  {1.3f, ASSET_3C0_ANIM_QUIZ_JAMJARS_SAD, 0x4A}, {8.0f, ASSET_3BE_ANIM_QUIZ_JAMJARS_IDLE, 0x09}, {1.0f, ASSET_3BF_ANIM_QUIZ_JAMJARS_HAPPY, 0x4A},
    {0.4f, ASSET_3C1_ANIM_QUIZ_JAMJARS_LOSE, 0x4A},  {0.1f, ASSET_3C2_ANIM_QUIZ_JAMJARS_PUNISHED, 0x49}, {1.0f, ASSET_3BF_ANIM_QUIZ_JAMJARS_HAPPY, 0x4A}, {8.0f, ASSET_3BE_ANIM_QUIZ_JAMJARS_IDLE, 0x09},
};
ActorAnimation D_80806F00_chquiz[16] = {
    {0.0f, 0, 0},         {8.0f, ASSET_3C3_ANIM_QUIZ_MUMBO_IDLE, 0x09}, {1.0f, ASSET_3C6_ANIM_QUIZ_MUMBO_HAPPY, 0x4A}, {8.0f, ASSET_3C3_ANIM_QUIZ_MUMBO_IDLE, 0x09},
    {8.0f, ASSET_3C3_ANIM_QUIZ_MUMBO_IDLE, 0x09},  {0.9f, ASSET_3C4_ANIM_QUIZ_MUMBO_BUZZ, 0x4A}, {8.0f, ASSET_3C3_ANIM_QUIZ_MUMBO_IDLE, 0x09}, {8.0f, ASSET_3C3_ANIM_QUIZ_MUMBO_IDLE, 0x09},
    {8.0f, ASSET_3C3_ANIM_QUIZ_MUMBO_IDLE, 0x09},  {1.3f, ASSET_3C5_ANIM_QUIZ_MUMBO_SAD, 0x4A}, {8.0f, ASSET_3C3_ANIM_QUIZ_MUMBO_IDLE, 0x09}, {1.0f, ASSET_3C6_ANIM_QUIZ_MUMBO_HAPPY, 0x4A},
    {0.4f, ASSET_3C7_ANIM_QUIZ_MUMBO_LOSE, 0x4A},  {0.1f, ASSET_3C8_ANIM_QUIZ_MUMBO_PUNISHED, 0x49}, {1.0f, ASSET_3C6_ANIM_QUIZ_MUMBO_HAPPY, 0x4A}, {8.0f, ASSET_3C3_ANIM_QUIZ_MUMBO_IDLE, 0x09},
};
ActorAnimation D_80806F80_chquiz[16] = {
    {0.0f, 0, 0},         {8.0f, ASSET_20D_ANIM_WUMBA_QUIZ_IDLE, 0x09}, {1.0f, ASSET_210_ANIM_WUMBA_QUIZ_UNKNOWN, 0x4A}, {8.0f, ASSET_20D_ANIM_WUMBA_QUIZ_IDLE, 0x09},
    {8.0f, ASSET_20D_ANIM_WUMBA_QUIZ_IDLE, 0x09},  {0.9f, ASSET_20E_ANIM_WUMBA_QUIZ_BUZZ, 0x4A}, {8.0f, ASSET_20D_ANIM_WUMBA_QUIZ_IDLE, 0x09}, {8.0f, ASSET_20D_ANIM_WUMBA_QUIZ_IDLE, 0x09},
    {8.0f, ASSET_20D_ANIM_WUMBA_QUIZ_IDLE, 0x09},  {1.3f, ASSET_20F_ANIM_WUMBA_QUIZ_UNKNOWN, 0x4A}, {8.0f, ASSET_20D_ANIM_WUMBA_QUIZ_IDLE, 0x09}, {1.0f, ASSET_210_ANIM_WUMBA_QUIZ_UNKNOWN, 0x4A},
    {0.4f, ASSET_211_ANIM_WUMBA_QUIZ_LOSE, 0x4A},  {0.1f, ASSET_215_ANIM_WUMBA_QUIZ_PUNISHED, 0x49}, {1.0f, ASSET_210_ANIM_WUMBA_QUIZ_UNKNOWN, 0x4A}, {8.0f, ASSET_20D_ANIM_WUMBA_QUIZ_IDLE, 0x09},
};
QuizRecord1351 D_80807000_chquiz[7] = {
        ASSET_8BB_MODEL_CS_MINGELLA, 0.3f,   ASSET_91B_MODEL_TOWER_OF_TRAGEDY_BUZZER_MINGELLA, 0.31f, D_80806D80_chquiz, 0.3f,
        ASSET_8BD_MODEL_CS_BLOBBELDA, 1.0f,   ASSET_91D_MODEL_TOWER_OF_TRAGEDY_BUZZER, 1.2f,  D_80806D00_chquiz, 0.3f,
        ASSET_62A_MODEL_BANJO_KAZOOIE_HIGH_POLY, 1.0f,   ASSET_91D_MODEL_TOWER_OF_TRAGEDY_BUZZER, 1.0f,  D_80806E00_chquiz, 0.3f,
        ASSET_665_MODEL_MUMBO, 0.5f,   ASSET_933_MODEL_TOWER_OF_TRAGEDY_BUZZER_MUMBO, 0.5f,  D_80806F00_chquiz, 0.3f,
        ASSET_7D6_MODEL_JAMJARS, 0.575f, ASSET_91E_MODEL_TOWER_OF_TRAGEDY_BUZZER_JAMJARS, 1.15f, D_80806E80_chquiz, 0.3f,
        ASSET_62B_MODEL_BANJO_KAZOOIE_LOW_POLY, 1.0f,   ASSET_91D_MODEL_TOWER_OF_TRAGEDY_BUZZER, 1.0f,  D_80806E00_chquiz, 0.3f,
        ASSET_675_MODEL_WUMBA, 0.08f,  ASSET_934_MODEL_TOWER_OF_TRAGEDY_BUZZER_WUMBA, 0.08f, D_80806F80_chquiz, 0.3f};
s16 D_808070A8_chquiz[4] = {157, 159, 77, -1};
s16 D_808070B0_chquiz[4] = {60, 60, 60, 0};
QuizOptions32 D_808070B8_chquiz = {0x0, 0x0, 0x0};
s8 D_808070C4_chquiz[32] = {0x7, 0x8, 0x6, 0x5, 0x6, 0x7,  0x8, 0x3, 0x0, 0x4, 0x7,
                                0x8, 0x5, 0x5, 0x6, 0x7, 0x8,  0x3, 0x1, 0x4, 0x7, 0x8,
                                0x5, 0x5, 0x6, 0x7, 0x8, 0x20, 0x2, 0x4, 0x0, 0x0};
QuizEnt D_808070E4_chquiz[38] = {
        0x0, 0x1, 0x0, 0x0, 2.0f, 0x1, 0x2, 0x0, 0x0, 2.0f, 0x2,  0x0,  0x0, 0x0, 1.0f,
        0x8, 0x0, 0x1, 0x0, 1.0f, 0x8, 0x0, 0x1, 0x0, 1.0f, 0x8,  0x1,  0x0, 0x0, 1.0f,
        0x8, 0x0, 0x1, 0x0, 1.0f, 0x9, 0x1, 0x1, 0x0, 1.5f, 0x7,  0x1,  0x1, 0x0, 1.5f,
        0x9, 0x0, 0x2, 0x0, 1.0f, 0x9, 0x0, 0x2, 0x0, 1.0f, 0x9,  0x1,  0x2, 0x0, 3.0f,
        0x9, 0x1, 0x2, 0x0, 1.0f, 0x8, 0x0, 0x1, 0x0, 1.0f, 0x8,  0x0,  0x1, 0x0, 1.0f,
        0x8, 0x0, 0x0, 0x0, 1.0f, 0x8, 0x0, 0x0, 0x0, 1.0f, 0x8,  0x1,  0x1, 0x0, 1.0f,
        0x8, 0x0, 0x1, 0x0, 2.0f, 0x9, 0x1, 0x2, 0x0, 2.0f, 0x8,  0x1,  0x1, 0x0, 2.0f,
        0x2, 0x0, 0x1, 0x0, 1.0f, 0x8, 0x0, 0x1, 0x0, 1.0f, 0x2,  0x0,  0x1, 0x0, 1.0f,
        0x8, 0x0, 0x1, 0x0, 1.0f, 0x8, 0x1, 0x2, 0x0, 1.5f, 0x8,  0x0,  0x1, 0x0, 1.0f,
        0x8, 0x0, 0x1, 0x0, 1.0f, 0x3, 0x1, 0x0, 0x0, 1.5f, 0x4,  0x1,  0x0, 0x0, 1.5f,
        0x5, 0x1, 0x0, 0x0, 1.5f, 0x6, 0x1, 0x0, 0x0, 1.5f, 0x8,  0x1,  0x1, 0x0, 1.5f,
        0x8, 0x0, 0x1, 0x0, 1.5f, 0x8, 0x0, 0x1, 0x0, 1.5f, 0x8,  0x0,  0x1, 0x0, 1.5f,
        0x8, 0x0, 0x1, 0x0, 1.5f, 0x8, 0x0, 0x1, 0x0, 1.5f};
// Points, from index 0x63.
s8 D_80807214_chquiz[8] = {-2, -1, 2, 1, -2, -1, 0, 0};
ActorAnimation D_8080721C_chquiz[4] = {
    {0.0f, 0, 0}, {2.0f, ASSET_596_ANIM_TOWER_OF_TRAGEDY_PUNISHMENT_PROP_IDLE, 0x09}, {0.8f, ASSET_597_ANIM_TOWER_OF_TRAGEDY_PUNISHMENT_PROP_FALL, 0x4A}, {0.8f, ASSET_597_ANIM_TOWER_OF_TRAGEDY_PUNISHMENT_PROP_FALL, 0x84},
};
s16 D_8080723C_chquiz[28] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 716, 870, 21, 0, 153, 34, 384, 512, 1152, 1536, 25, 0, 7, 45, 50, 100, 32, -22617,
    -22592, 11, 150, 150, 5, -5, 0
};
s16 D_80807274_chquiz[36] = {
    29, ASSET_679_MODEL_KICKBALL_PIECE, 27, -800, -700, 46, 0, 0, 700, 60, 359, 800, 11, 100, 200, 5, -5, 22, 1024, 39, 300,
    300, 600, 600, 34, 128, 128, 128, 128, 21, 0, 230, 43, 512, 768, 0
};
s16 D_808072BC_chquiz[8] = {19, SFX_685_TOWER_OF_TRAGEDY_PUNISHMENT_PROP_FALL_LOOP, 10, 281, 22, 32000, 0, 0};
ActorData D_808072CC_chquiz = {MARKER_158_GENERIC, PROP_52C_TOWER_OF_TRAGEDY_PUNISHMENT_PROP, ASSET_99A_MODEL_TOWER_OF_TRAGEDY_PUNISHMENT_PROP, 1, D_8080721C_chquiz, func_80801CC4_chquiz, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{8320, 0}}, NULL, func_80108ED0, 0, 0, NULL, actor_new,
    {{-32768, 17538}}, NULL, NULL};
f32 D_80807314_chquiz[2] = {120.0f, 200.0f};
s32 D_8080731C_chquiz[3] = {255, 255, 255};
f32 D_80807328_chquiz[3] = {1320.0f, 113.0f, 88.0f};
ActorData D_80807334_chquiz = {MARKER_158_GENERIC, PROP_529_TOWER_OF_TRAGEDY_CONTESTANT, 0, 1, NULL, func_80802664_chquiz, func_80105834, actor_drawWithPreDrawEvent, 0, 0,
    0.0f, 0, 0, {{0, 360}}, func_808029A4_chquiz, func_80108ED0, 4, 0, func_80802628_chquiz,
    actor_new, {{-32764, 1026}}, func_80802A2C_chquiz, NULL};
ActorAnimation D_8080737C_chquiz[5] = {
    {0.0f, 0, 0}, {0.95f, ASSET_3AF_ANIM_QUIZ_PODIUM_BUZZ, 0x44}, {0.95f, ASSET_3AF_ANIM_QUIZ_PODIUM_BUZZ, 0x4A}, {0.95f, ASSET_3AF_ANIM_QUIZ_PODIUM_BUZZ, 0x44}, {0.95f, ASSET_3AF_ANIM_QUIZ_PODIUM_BUZZ, 0x44},
};
ActorAnimation D_808073A4_chquiz[5] = {
    {0.0f, 0, 0}, {0.95f, ASSET_4C0_ANIM_TOWER_OF_TRAGEDY_BUZZER_MINGELLA_BUZZ, 0x44}, {0.95f, ASSET_4C0_ANIM_TOWER_OF_TRAGEDY_BUZZER_MINGELLA_BUZZ, 0x4A}, {0.95f, ASSET_4C0_ANIM_TOWER_OF_TRAGEDY_BUZZER_MINGELLA_BUZZ, 0x44}, {0.95f, ASSET_4C0_ANIM_TOWER_OF_TRAGEDY_BUZZER_MINGELLA_BUZZ, 0x44},
};
ActorAnimation D_808073CC_chquiz[10] = {
    {0.0f, 0, 0}, {0.95f, ASSET_3AF_ANIM_QUIZ_PODIUM_BUZZ, 0x44}, {0.95f, ASSET_3AF_ANIM_QUIZ_PODIUM_BUZZ, 0x4A}, {0.95f, ASSET_3AF_ANIM_QUIZ_PODIUM_BUZZ, 0x44}, {0.95f, ASSET_3AF_ANIM_QUIZ_PODIUM_BUZZ, 0x44},
    {0.0f, 0, 0}, {0.95f, ASSET_3AF_ANIM_QUIZ_PODIUM_BUZZ, 0x44}, {0.95f, ASSET_3AF_ANIM_QUIZ_PODIUM_BUZZ, 0x4A}, {0.95f, ASSET_3AF_ANIM_QUIZ_PODIUM_BUZZ, 0x44}, {0.95f, ASSET_3AF_ANIM_QUIZ_PODIUM_BUZZ, 0x44},
};
ActorAnimation D_8080741C_chquiz[5] = {
    {0.0f, 0, 0}, {0.95f, ASSET_3AF_ANIM_QUIZ_PODIUM_BUZZ, 0x44}, {0.95f, ASSET_3AF_ANIM_QUIZ_PODIUM_BUZZ, 0x4A}, {0.95f, ASSET_3AF_ANIM_QUIZ_PODIUM_BUZZ, 0x44}, {0.95f, ASSET_3AF_ANIM_QUIZ_PODIUM_BUZZ, 0x44},
};
ActorAnimation D_80807444_chquiz[5] = {
    {0.0f, 0, 0}, {0.95f, ASSET_216_ANIM_TOWER_OF_TRAGEDY_BUZZER_WUMBA_BUZZ, 0x44}, {0.95f, ASSET_216_ANIM_TOWER_OF_TRAGEDY_BUZZER_WUMBA_BUZZ, 0x4A}, {0.95f, ASSET_216_ANIM_TOWER_OF_TRAGEDY_BUZZER_WUMBA_BUZZ, 0x44}, {0.95f, ASSET_216_ANIM_TOWER_OF_TRAGEDY_BUZZER_WUMBA_BUZZ, 0x44},
};
f32 D_8080746C_chquiz[2] = {100.0f, 250.0f};
s32 D_80807474_chquiz[3] = {255, 200, 0};
ActorData D_80807480_chquiz = {MARKER_158_GENERIC, PROP_52B_TOWER_OF_TRAGEDY_PODIUM, 0, 1, NULL, func_80803470_chquiz, func_80105834, actor_drawWithPreDrawEvent, 0, 0,
    0.0f, 0, 0, {{8320, 64}}, func_80803910_chquiz, func_80108ED0, 0, 0, NULL, actor_new,
    {{-32764, 1026}}, func_80803588_chquiz, NULL};
f32 D_808074C8_chquiz[2] = {120.0f, 250.0f};
s32 D_808074D0_chquiz[3] = {255, 200, 150};
ActorData D_808074DC_chquiz = {MARKER_158_GENERIC, PROP_52E_TOWER_OF_TRAGEDY_APPLAUSE_SIGN, ASSET_9A2_MODEL_APPLAUSE_SIGN, 1, NULL, func_80803954_chquiz, func_80105834, actor_drawWithPreDrawEvent, 0,
    0, 0.0f, 0, 0, {{0, 0}}, NULL, func_80108ED0, 0, 0, NULL, actor_new, {{-32768,
    1026}}, func_808039D4_chquiz, NULL};
ActorAnimation D_80807524_chquiz[7] = {
    {0.0f, 0, 0},        {8.0f, ASSET_4C2_ANIM_TOWER_OF_TRAGEDY_GRUNTY_IDLE, 0x09}, {1.6f, ASSET_4C4_ANIM_TOWER_OF_TRAGEDY_GRUNTY_ANSWER_WRONG, 0x4A}, {1.6f, ASSET_4C3_ANIM_TOWER_OF_TRAGEDY_GRUNTY_ANSWER_CORRECT, 0x4A},
    {9.5f, ASSET_4C5_ANIM_TOWER_OF_TRAGEDY_GRUNTY_UNKNOWN, 0x4A}, {1.3f, ASSET_4C6_ANIM_TOWER_OF_TRAGEDY_GRUNTY_UNKNOWN, 0x09}, {6.5f, ASSET_4C7_ANIM_TOWER_OF_TRAGEDY_GRUNTY_UNKNOWN, 0x0A},
};
f32 D_8080755C_chquiz[2] = {500.0f, 750.0f};
s32 D_80807564_chquiz[3] = {0xFF, 0xC8, 0x0};
S16 D_80807570_chquiz = {{0.43f, 0.49f, 0.58f, -1.0f}};
S24 D_80807580_chquiz = {{0.58f, 0.68f, 0.78f, 0.84f, 0.88f, -1.0f}};
S24 D_80807598_chquiz = {{0.56f, 0.66f, 0.76f, 0.82f, 0.86f, -1.0f}};
s16 D_808075B0_chquiz[8] = {19, SFX_564_UNKNOWN, 10, 256, 22, 32767, 0, 0};
s16 D_808075C0_chquiz[22] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 25, 0, 14, 27, 200, 300, -25342, 34, 51, 51, 512, 1024, 21, 0, 76, 43, 384, 640, 0, 0
};
s16 D_808075EC_chquiz[28] = {
    29, ASSET_9CE_SPRITE_FIRE, 24, 0, 0, 3072, 3840, 11, 10, 30, -20, -30, 33, 0, 0, 180, 34, 256, 256, 409, 460, 21,
    76, 192, 43, 25, 51, 0
};
s16 D_80807624_chquiz[14] = {19, SFX_4DC_SIZZLING_NOISE, 12, 0, 768, 204, 307, 22, 32767, 21, 256, 896, 384, 0};
s16 D_80807640_chquiz[14] = {19, SFX_4A9_UNKNOWN, 12, 0, 768, 179, 281, 22, 32767, 21, 256, 1024, 256, 0};
s16 D_8080765C_chquiz[14] = {19, SFX_606_UNKNOWN, 12, 0, 768, 179, 307, 22, 32767, 21, 128, 256, 128, 0};
f32 D_80807678_chquiz[3] = {-1220.0f, 0.0f, 0.0f};
ActorData D_80807684_chquiz = {MARKER_158_GENERIC, PROP_528_TOWER_OF_TRAGEDY_GRUNTY, ASSET_936_MODEL_TOWER_OF_TRAGEDY_GRUNTY, 1, D_80807524_chquiz, func_80805404_chquiz, func_80105834, func_808064F4_chquiz,
    0, 0, 0.0f, FLAG_441_CK_TOWER_OF_TRAGEDY_WON, 0, {{8192, 1320}}, func_80805878_chquiz, func_80108ED0, 0xD4,
    0, func_808053BC_chquiz, actor_new, {{-32768, 1026}}, func_808058F0_chquiz,
    NULL};

// Quiz-master controller: answer menu, question text, camera, timer and score HUD, round states.
s32 func_80800000_chquiz(s32 idx)
{
    if (idx == 2) {
        return bs_getDragonKazooieState() ? ASSET_838_MODEL_BANJO_KAZOOIE_DRAGON_HIGH_POLY : D_80807000_chquiz[idx].local_0;
    }
    return D_80807000_chquiz[idx].local_0;
}

f32 func_80800070_chquiz(s32 idx)
{
    return D_80807000_chquiz[idx].unk4;
}

int func_8080008C_chquiz(s32 idx)
{
    return D_80807000_chquiz[idx].unk8;
}

float func_808000A8_chquiz(s32 idx)
{
    return D_80807000_chquiz[idx].unkC;
}

ActorAnimation *func_808000C4_chquiz(s32 idx)
{
    return D_80807000_chquiz[idx].unk10;
}

float func_808000E0_chquiz(s32 idx)
{
    return D_80807000_chquiz[idx].unk14;
}

// Creates the answer menu for a question and stores it in the quiz data.
NewOptionMenu *func_808000FC_chquiz(Actor *actor, s32 question)
{
    NewOptionMenu *menu;
    menu = heap_alloc(_gcnewoption_entrypoint_2());
    bzero(menu, _gcnewoption_entrypoint_2());
    _gcnewoption_entrypoint_5(menu, _gcnewoption_entrypoint_35, 0, question, actor->unk0);
    ((QuizMem *) actor_getAdditionalMem(actor, 0))->unk94 = menu;
    _gcnewoption_entrypoint_40(menu, 0x41, 0x22, 0x20, 0.8f, 1.0f);
    _gcnewoption_entrypoint_8(menu, 3);
    _gcnewoption_entrypoint_9(menu, 3);
    _gcnewoption_entrypoint_10(menu, 2);
    _gcnewoption_entrypoint_32(menu, ZOOMBOX_SPRITE_4D_GRUNTY_QUIZ);
    _gcnewoption_entrypoint_14(menu, 0, 0, 0, 0.0f);
    _gcnewoption_entrypoint_28(menu);
    _gcnewoption_entrypoint_25(menu, 0);
    _gcnewoption_entrypoint_26(menu, 0);
    _gcnewoption_entrypoint_11(menu);
    return menu;
}

void func_80800218_chquiz(NewOptionMenu *menu, QuizMem *quiz)
{
    s32 i;
    _gcnewoption_entrypoint_30(menu, D_808070A8_chquiz);
    for (i = 0; i < 3; i++) {
        _gcnewoption_entrypoint_12(menu, i,
        (s16)(func_80800E38_chquiz(quiz, i) + 0xA));
    }
}

void func_80800298_chquiz(Actor *actor)
{
    NewOptionMenu *menu = ((QuizMem *) actor_getAdditionalMem(actor, 0))->unk94;
    if (menu != NULL && ((QuizMem *) actor_getAdditionalMem(actor, 0))->unk99 != 0) {
        _gcnewoption_entrypoint_0(menu);
    }
}

void func_808002F0_chquiz(Actor *actor, GraphicsBuffers *unk_0)
{
    NewOptionMenu *menu = ((QuizMem *) actor_getAdditionalMem(actor, 0))->unk94;
    if (menu != NULL && ((QuizMem *) actor_getAdditionalMem(actor, 0))->unk99 != 0) {
        _gcnewoption_entrypoint_1(menu, unk_0);
    }
}

void func_8080034C_chquiz(Actor *actor, s32 mode)
{
    NewOptionMenu *menu;

    menu = ((QuizMem *) actor_getAdditionalMem(actor, 0))->unk94;
    if (!((QuizMem *) actor_getAdditionalMem(actor, 0))->unk98) {
        if (mode == 0) {
            return;
        }
        menu = func_808000FC_chquiz(actor, func_80800B6C_chquiz(actor));
    }
    switch (mode) {
        case 0:
            if (menu) {
                _gcnewoption_entrypoint_37(((QuizMem *) actor_getAdditionalMem(actor, 0))->unk94, 1);
            }
            ((QuizMem *) actor_getAdditionalMem(actor, 0))->unk99 = 0;
            break;
        case 1:
            ((QuizMem *) actor_getAdditionalMem(actor, 0))->unk99 = 1;
            _gcnewoption_entrypoint_46(menu, -1);
            break;
        case 2:
            _gcnewoption_entrypoint_25(menu, 1);
            _gcnewoption_entrypoint_26(menu, 1);
            _gcnewoption_entrypoint_29(menu, 1);
            _gcnewoption_entrypoint_46(menu, _suquiz_entrypoint_10(_suquiz_entrypoint_6()));
            _gcnewoption_entrypoint_44(menu, 1);
            _gcnewoption_entrypoint_41(menu, 0);
            ((QuizMem *) actor_getAdditionalMem(actor, 0))->unk99 = 1;
            break;
        case 3:
            _gcnewoption_entrypoint_25(menu, 1);
            _gcnewoption_entrypoint_26(menu, 0);
            _gcnewoption_entrypoint_29(menu, 0);
            _gcnewoption_entrypoint_46(menu, -1);
            _gcnewoption_entrypoint_44(menu, 0);
            if (func_80800C00_chquiz(actor) != -1) {
                _gcnewoption_entrypoint_43(menu, func_80800C00_chquiz(actor), 0);
                _gcnewoption_entrypoint_13(menu, func_80800C00_chquiz(actor),
                                           D_808070B0_chquiz);
            }
            ((QuizMem *) actor_getAdditionalMem(actor, 0))->unk99 = 1;
            break;
        case 4:
            _gcnewoption_entrypoint_26(menu, 1);
            _gcnewoption_entrypoint_29(menu, 1);
            _gcnewoption_entrypoint_41(menu, !func_80800C00_chquiz(actor) ? 1 : 0);
            _gcnewoption_entrypoint_46(menu, _suquiz_entrypoint_10(_suquiz_entrypoint_6()));
            ((QuizMem *) actor_getAdditionalMem(actor, 0))->unk99 = 1;
            break;
    }
    ((QuizMem *) actor_getAdditionalMem(actor, 0))->unk98 = mode;
}

void func_808005C0_chquiz(Actor *actor, s32 answer, u32 event)
{
    NewOptionMenu *menu;

    menu = ((QuizMem *) actor_getAdditionalMem(actor, 0))->unk94;
    switch (event) {
        case 4:
            if (func_8080414C_chquiz(actor)) {
                if (func_80800C00_chquiz(actor) == answer) {
                    gcsfx_playWithPitch(SFX_42B_POOP_NOISE, 1.0f, 32000);
                    return;
                }
                if (func_80800E44_chquiz(actor_getAdditionalMem(actor, 0)) == answer) {
                    func_808040D4_chquiz(actor);
                    return;
                }
                func_80804110_chquiz(actor);
                func_80800BD4_chquiz(actor, answer);
                return;
            }
            break;
        case 0:
            func_80800218_chquiz(menu, actor_getAdditionalMem(actor, 0));
            break;
        case 9:
            func_80801710_chquiz(actor_getAdditionalMem(actor, 0));
            if (_suquiz_entrypoint_4() != 2) {
                _gcnewoption_entrypoint_25(menu, 1);
                if (((QuizMem *) actor_getAdditionalMem(actor, 0))->unk98 == 1) {
                    _suquiz_entrypoint_19(3);
                    return;
                }
            }
            break;
        case 2:
        case 3:
            func_808008D4_chquiz(actor);
            break;
    }
}

void func_80800728_chquiz(Actor *actor, s32 unk_0)
{
    NewOptionMenu *menu;
    s32 correct;
    QuizOptions32 options;
    s32 pick;

    menu = ((QuizMem *) actor_getAdditionalMem(actor, 0))->unk94;
    correct = func_80800E44_chquiz(actor_getAdditionalMem(actor, 0));
    options = D_808070B8_chquiz;
    if (!_suquiz_entrypoint_15(unk_0)) {
        pick = rand_iBounded(0, 3);
        options.values[correct] = -1;
        if (func_80800C00_chquiz(actor) != -1) {
            options.values[func_80800C00_chquiz(actor)] = -1;
        }
        while (options.values[pick]) {
            pick = rand_iBounded(0, 3);
        }
        _gcnewoption_entrypoint_41(menu, pick);
    } else {
        _gcnewoption_entrypoint_41(menu, correct);
    }
    _gcnewoption_entrypoint_26(menu, 1);
}

void func_8080085C_chquiz(Actor *actor)
{
    if (((QuizMem *) actor_getAdditionalMem(actor, 0))->unk98 != 0) {
        func_808005C0_chquiz(
            actor,
            _gcnewoption_entrypoint_45(((QuizMem *) actor_getAdditionalMem(actor, 0))->unk94),
            4);
    }
}

void func_808008B0_chquiz(Actor *actor)
{
    QuizMem *data = actor_getAdditionalMem(actor, 0);
    data->unk99 = 0;
}

void func_808008D4_chquiz(Actor *actor)
{
    NewOptionMenu *menu;

    menu = ((QuizMem *) actor_getAdditionalMem(actor, 0))->unk94;
    if (menu != NULL) {
        _gcnewoption_entrypoint_7(menu);
        heap_free(menu);
        ((QuizMem *) actor_getAdditionalMem(actor, 0))->unk94 = NULL;
        ((QuizMem *) actor_getAdditionalMem(actor, 0))->unk98 = 0;
        ((QuizMem *) actor_getAdditionalMem(actor, 0))->unk99 = 0;
    }
}

// Tests the question's flag bit.
s32 func_80800944_chquiz(Actor *actor, s32 flag_id)
{
    QuizMem *view;
    s32 bit_idx;
    s32 byte;

    view = actor_getAdditionalMem(actor, 0);
    switch (func_80800B90_chquiz(flag_id)) {
        case 0:
            bit_idx = flag_id - 0x1910;
            byte = view->unk9C[bit_idx >> 3];
            return (1 << (bit_idx & 7)) & byte;
        case 1:
            bit_idx = flag_id - 0x1A00;
            byte = view->unkBA[bit_idx >> 3];
            return (1 << (bit_idx & 7)) & byte;
    }
    return 0;
}

// Sets the question's flag bit.
void func_808009D8_chquiz(Actor *actor, s32 flag_id)
{
    QuizMem *view;
    s32 bit_idx;
    s32 byte;

    view = actor_getAdditionalMem(actor, 0);
    switch (func_80800B90_chquiz(flag_id)) {
        case 0:
            bit_idx = flag_id - 0x1910;
            byte = view->unk9C[bit_idx >> 3];
            byte = (1 << (bit_idx & 7)) | byte;
            view->unk9C[bit_idx >> 3] = byte;
            break;
        case 1:
            bit_idx = flag_id - 0x1A00;
            byte = view->unkBA[bit_idx >> 3];
            byte = (1 << (bit_idx & 7)) | byte;
            view->unkBA[bit_idx >> 3] = byte;
            break;
    }
}

// Picks a random unused question and marks it as used.
s32 func_80800A70_chquiz(Actor *actor)
{
    QuizMem *data;
    s32 question;
    s32 remaining;
    s32 range_start;
    s32 range_end;

    data = actor_getAdditionalMem(actor, 0);
    func_80800DA8_chquiz(actor, data);
    if (_suquiz_entrypoint_12()) {
        range_start = 0x1A00;
        range_end = 0x1A88;
    } else {
        range_start = 0x1910;
        range_end = 0x19FF;
    }
    remaining = range_end - range_start;
    while (func_80800944_chquiz(actor, question = rand_iBounded(range_start, range_end + 1))) {
        remaining--;
        if (!remaining) {
            func_80800C24_chquiz(actor);
        }
    }
    func_808009D8_chquiz(actor, question);
    func_80800BD4_chquiz(actor, -1);
    data->unkCC = question;
    return question;
}

s32 func_80800B6C_chquiz(Actor *actor)
{
    return ((QuizMem *) actor_getAdditionalMem(actor, 0))->unkCC;
}

int func_80800B90_chquiz(s32 question)
{
    if (question >= 0x1910 && question < 0x1A00) {
        return 0;
    }
    if (question >= 0x1A00 && question < 0x1A89) {
        return 1;
    }
    return 2;
}

void func_80800BD4_chquiz(Actor *actor, int value)
{
    ((QuizMem *) actor_getAdditionalMem(actor, 0))->unkD0 = value;
}

s32 func_80800C00_chquiz(Actor *actor)
{
    return ((QuizMem *) actor_getAdditionalMem(actor, 0))->unkD0;
}

// Clears the used-question flags.
void func_80800C24_chquiz(Actor *actor)
{
    QuizMem *data;
    s32 i;

    data = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < 30; i++) {
        data->unk9C[i] = 0;
    }
    for (i = 0; i < 17; i++) {
        data->unkBA[i] = 0;
    }
}

// Parses a decimal number from text at *pos, up to ',' or the end.
s16 func_80800C8C_chquiz(u8 *text, s32 *pos)
{
    s32 value;
    u8 ch;

    value = *pos * 0; // Matching: the "* 0" is needed for the match.
    ch = text[*pos];
    do {
        value = ch + value * 10 - '0';
        ch = text[++*pos];
    } while (ch != ',' && ch != 0);
    return value;
}

// Reads two comma-separated numbers from the question text.
void func_80800CE8_chquiz(Actor *actor, s32 *out_a, s32 *out_b)
{
    u8 *text;
    s32 pos;
    s32 question;

    question = func_80800B6C_chquiz(actor);
    text = _gldbstring_entrypoint_0(0, question);
    pos = 3;
    while (text[pos] != 0x8E) {
        pos += text[pos + 1] + 2;
    }
    pos += 3;
    *out_a = func_80800C8C_chquiz(text, &pos);
    pos++;
    *out_b = func_80800C8C_chquiz(text, &pos);
    _gldbstring_free(question);
}

// Shuffles the answer order.
void func_80800DA8_chquiz(Actor *actor, QuizMem *quiz)
{
    s32 i;
    s32 j;
    s8 tmp;
    for (i = 0; i < 3; i++)
        quiz->unk60[i] = i;
    for (i = 0; i < 3; i++) {
        j = rand_iBounded(0, 3);
        tmp = quiz->unk60[i];
        quiz->unk60[i] = quiz->unk60[j];
        quiz->unk60[j] = tmp;
    }
}

int func_80800E38_chquiz(QuizMem *quiz, s32 slot)
{
    return quiz->unk60[slot];
}

// Returns the slot of the correct answer.
int func_80800E44_chquiz(QuizMem *quiz)
{
    u8 *text;
    s32 pos;
    s32 answer;
    s32 i;
    text = _gldbstring_entrypoint_0(0, quiz->unkCC);
    pos = 3;
    while (text[pos] != 0x8D) {
        pos += text[pos + 1] + 2;
    }
    answer = text[pos + 2] - 0x31;
    _gldbstring_free(quiz->unkCC);
    for (i = 0; i < 3; i++) {
        if (answer == quiz->unk60[i])
            return i;
    }
    return i;
}

void func_80800EF4_chquiz(s16 camera_id, f32 *pos, f32 *rot)
{
    func_800A5800(camera_id);
    _cadbfunc_entrypoint_0(pos);
    _cadbfunc_entrypoint_2(rot);
}

void func_80800F34_chquiz(Actor *actor, QuizMem *state)
{
    Unk8010FB34 *pod;
    pod = character_getCamera(func_800A9478(func_800A89F8()));
    state->moving = 3;
    state->camera = 0;
    _ncpod_entrypoint_16(pod, actor->unk0, 0x2C, 0x804);
    _ncpod_entrypoint_12(func_80110024(pod), 0);
    func_80801170_chquiz(actor, state);
    func_8010FD88(pod);
}

void func_80800FBC_chquiz(Actor *arg)
{
    Unk8010FB34 *pod;
    pod = character_getCamera(func_800A9478(func_800A89F8()));
    if (_ncpod_entrypoint_18(pod) == 0x2C) {
        _ncpod_entrypoint_17(pod, 0);
    }
}

void func_8080100C_chquiz(Actor *unk_0, QuizMem *cam, u8 preset)
{
    QuizEnt *entry = &D_808070E4_chquiz[preset];
    func_80801058_chquiz(unk_0, cam, entry->w4, entry->b2, entry->b0, entry->b1);
}

void func_80801058_chquiz(Actor *unk_0, QuizMem *cam, f32 duration, s8 group, s8 shot,
                          s8 moving)
{
    s16 camera_id;
    Unk8010FB34 *pod;
    NcPod *pod_cam;

    f32 *rot;
    f32 time;
    camera_id = D_808070C4_chquiz[group * 10 + shot];
    pod = character_getCamera(func_800A9478(func_800A89F8()));
    pod_cam = func_80110024(pod);
    if (_ncpod_entrypoint_13(pod_cam)) {
        func_8010FFB0(pod, cam->cameraPosition, cam->cameraRotation);
        _ncpod_entrypoint_12(pod_cam, 0);
    }
    if (camera_id != cam->camera) {
        rot = cam->cameraRotation;
        func_80800EF4_chquiz(camera_id, cam->targetPosition, cam->targetRotation);
        ml_vec3f_copy(cam->position, cam->cameraPosition);
        ml_vec3f_copy(cam->rotation, rot);
        if (moving == 0)
            time = 0.0f;
        else
            time = duration;
        cam->duration = time;
        cam->elapsed = time;
        cam->moving = moving;
        cam->camera = camera_id;
    }
}

s32 func_80801170_chquiz(Actor *unk_0, QuizMem *state)
{
    f32 pos[3];
    f32 rot[3];
    s32 done;
    f32 t;
    f32 fov;
    NcPod *pod;
    s32 pod_state;

    done = timer_reachedZero_dupe(&state->elapsed);
    t = func_800F12D4(state->elapsed, state->duration, 0.0f, 0.0f, 1.0f);
    pod_state = func_800A9478(func_800A89F8());
    pod = func_80110024(character_getCamera(pod_state));
    if (state->moving != 4) {
        fov = _ncpod_entrypoint_10(pod);
        if (fov != 40.0f)
            _ncpod_entrypoint_9(pod, func_800F15F8(fov, 40.0f, 0.5f));
    }
    switch (state->moving) {
        case 0:
            ml_vec3f_copy(state->cameraPosition, state->targetPosition);
            ml_vec3f_copy(state->cameraRotation, state->targetRotation);
            _ncpod_entrypoint_8(pod, state->targetPosition, state->targetRotation);
            break;
        case 1:
            ml_vec3f_interpolate(pos, state->position, state->targetPosition, t);
            func_800F16AC(rot, state->rotation, state->targetRotation, t);
            ml_vec3f_copy(state->cameraPosition, pos);
            ml_vec3f_copy(state->cameraRotation, rot);
            _ncpod_entrypoint_8(pod, pos, rot);
            break;
        case 2:
            ml_vec3f_interpolate(pos, state->position, state->targetPosition, 0.5f);
            ml_getdiff_vec3f(rot, state->position, pos);
            ml_vec3f_yaw_rotate_copy(rot, rot, 180.0f * t);
            ml_vec3f_add(pos, rot);
            pos[1] = ml_mapNormal_f(t, state->position[1], state->targetPosition[1]);
            func_800F16AC(rot, state->rotation, state->targetRotation, t);
            ml_vec3f_copy(state->cameraPosition, pos);
            ml_vec3f_copy(state->cameraRotation, rot);
            _ncpod_entrypoint_8(pod, pos, rot);
            break;
        case 3:
        case 4:
            break;
    }
    if (done && state->moving != 3 && state->moving != 4) {
        state->moving = 3;
        ml_vec3f_copy(state->position, state->targetPosition);
        ml_vec3f_copy(state->rotation, state->targetRotation);
    }
    return done;
}

s32 func_808013E0_chquiz(Actor *unk_0, QuizMem *state)
{
    s32 finished;
    int is_manual;
    finished = (state->moving == 3) || (is_manual = state->moving == 4); // Matching: needed for the match.
#ifdef AVOID_UB
    return finished;
#endif
}

void func_80801408_chquiz(Actor *actor, QuizMem *state, s32 unk_0, u32 flags)
{
    _ncpod_entrypoint_20(character_getCamera(func_800A9478(func_800A89F8())), actor->unk0, unk_0,
                         flags | 0x20);
    state->moving = 4;
}

void func_80801470_chquiz(Actor *unk_0, QuizMem *state)
{
    if (state->moving == 4) {
        func_8010FFB0(character_getCamera(character_getActiveIndex()), state->cameraPosition, state->cameraRotation);
        state->moving = 3;
        _ncpod_entrypoint_12(func_80110024(character_getCamera(func_800A9478(func_800A89F8()))), 0);

    }
}

void func_808014F8_chquiz(s32 unk_0, s32 unk_1) {
    _ncpod_entrypoint_15(func_80110024(character_getCamera(func_800A9478(func_800A89F8()))), unk_0, unk_1);
}

s32 func_80801544_chquiz(s32 value)
{
    return value;
}

int func_8080154C_chquiz(QuizMem *scores)
{
    s32 target;
    s32 reached;
    s32 i;
    if (game_isMultiplayer()) {
        if (_gcstatusDll_entrypoint_17()) {
            return _suquiz_entrypoint_16();
        }
        target = _gcstatusDll_entrypoint_18();
        reached = 0;
        for (i = 3; i < 7; i++) {
            reached |= func_80801784_chquiz(scores, i) >= target;
        }

        return reached;
    }
    return _suquiz_entrypoint_16();
}

// Counts the round timer down with tick sounds; returns 1 when time is up.
s32 func_80801600_chquiz(QuizMem *actor)
{
    s32 expired;

    if (actor->unk90) {
        actor->unk88 = actor->unk84;
        actor->unk84 -= func_800D9004();
        expired = actor->unk84 <= 0.0f;

        if (!expired) {
            if (ml_remainder_f(actor->unk88, 1.0f) < ml_remainder_f(actor->unk84, 1.0f)) {
                gcsfx_playWithPitch(SFX_3E9_UNKNOWN, 1.2f, 32000);
            }
        } else {

            gcsfx_playWithPitch(SFX_4D5_UNKNOWN, 1.0f, 10000);
        }
        func_800D2498(0x116, (s32) actor->unk84, 0);
        return expired;
    }
    return 0;
}

void func_808016F8_chquiz(QuizMem *data, s32 active, f32 duration)
{
    data->unk90 = active;
    data->unk8C = duration;
    data->unk88 = duration;
    data->unk84 = duration;
}

void func_80801710_chquiz(QuizMem *data)
{
    data->unk90 = 1;
}

s32 func_8080171C_chquiz(QuizMem *data)
{
    return data->unk90;
}

// Clears all player scores.
void func_80801724_chquiz(QuizMem *data)
{
    s32 i;

    for (i = 0; i < 7; i++) {
        data->unk64[i] = 0;
    }
    data->unk80 = -1;
}

void func_80801758_chquiz(QuizMem *data, s32 value)
{
    data->unk80 = value;
}

// Adds the points for the given index to a player's score.
void func_80801760_chquiz(QuizMem *scores, s32 index, s32 player)
{
    scores->unk64[player] += D_80807214_chquiz[index - 0x63];
}

// Returns a player's score.
int func_80801784_chquiz(QuizMem *scores, s32 player)
{
    return scores->unk64[player];
}

// Updates the score HUD items.
void func_80801794_chquiz(QuizMem *data)
{
    s32 selected;

    if (game_isMultiplayer() != 0) {
        selected = data->unk80 >= 0;
        switch (selected) {
            case 3:
                func_800D28A0(0x112);
                break;
            case 4:
                func_800D28A0(0x114);
                break;
            case 5:
                func_800D28A0(0x115);
                break;
            case 6:
                func_800D28A0(0x113);
        }
        func_800D2498(0x112, func_80801784_chquiz(data, 3), 0);
        func_800D2498(0x114, func_80801784_chquiz(data, 4), 0);
        func_800D2498(0x115, func_80801784_chquiz(data, 5), 0);
        func_800D2498(0x113, func_80801784_chquiz(data, 6), 0);
        return;
    }
    if (flag_getValue(FLAG_582_CK_TOWER_OF_TRAGEDY_BLOBBELDA_OUT) == 0) {
        func_800D2498(0x10F, func_80801784_chquiz(data, 1), 0);
    }
    if (flag_getValue(FLAG_583_CK_TOWER_OF_TRAGEDY_MINGELLA_OUT) == 0) {
        func_800D2498(0x110, func_80801784_chquiz(data, 0), 0);
    }
    func_800D2498(0x111, func_80801784_chquiz(data, 2), 0);
    if (_suquiz_entrypoint_4() == 2) {
        func_800D2498(0x118, 0xF, 0);
    }
}

// Collects the contestants with the lowest score into out; returns the count.
int func_80801930_chquiz(QuizMem *scores, s32 *out)
{
    int one;
    s32 min_score = 0x186A0;
    s32 count = 1;
    s32 i;
    s32 j;
    s32 score;
    out[2] = -1;
    out[1] = -1;
    out[0] = -1;
    i = 0;
    do {
        one = 1; // Matching: needed for the match.
        if (_suquiz_entrypoint_9(i) == 0) {
            score = func_80801784_chquiz(scores, i);

            if (score < min_score) {
                min_score = score;
                out[0] = i;
            }
        }
        i += one;
    } while (i < 3);
    j = out[0] + 1;
    if (j < 3) {
        do {
            if (((((_suquiz_entrypoint_9(j) == 0) && (func_80801784_chquiz(scores, j) == min_score)) &&
                  (j != out[0])) &&
                 (j != out[1])) &&
                (j != out[2])) {
                out[count] = j;
                count += 1;
            }

            j += 1;
        } while (j != 3);
    }
    return count;
}

// Collects the players with the highest score into out; returns the count.
s32 func_80801A54_chquiz(QuizMem *scores, s32 *out)
{
    s32 i;
    s32 best;
    s32 count;
    s32 score;
    s32 k;

    best = -100000;
    count = 1;
    out[0] = -1;
    out[1] = -1;
    out[2] = -1;
    out[3] = -1;
    for (i = 3; i < 7; i++) {
        score = func_80801784_chquiz(scores, i);
        if (score > best) {
            best = score;
            out[0] = i;
        }
    }
    for (i = 3; i < 7; i++) {
        if (func_80801784_chquiz(scores, i) == best && i != out[0] &&
            i != out[1] && i != out[2]) {
            for (k = 1; out[k] != -1; k++) {
            }
            out[k] = i;
            count++;
        }
    }
    return count;
}

// Returns the lowest score among the contestants.
s32 func_80801B7C_chquiz(QuizMem *scores)
{
    s32 min_score;
    s32 i;
    s32 score;

    min_score = 0x186A0;
    for (i = 0; i < 3; i++) {
        score = func_80801784_chquiz(scores, i);
        if ((score < min_score) && (_suquiz_entrypoint_9(i) == 0)) {
            min_score = score;
        }
    }
    return min_score;
}

// Returns the first player whose score reaches the threshold, or -1.
s32 func_80801C08_chquiz(QuizMem *scores, s32 threshold)
{
    s32 player;
    s32 unk_0;

    player = 3;
    for (unk_0 = 3; player < 7; player++) {
        if (func_80801784_chquiz(scores, player) >= threshold) {
            return player;
        }
    }
    return -1;
}

// Punishment prop: falls onto a losing contestant with shadow, particles, rumble and shake.
Unk80132ED0 *func_80801C7C_chquiz(s32 index)
{
    Actor *found;
    found = _subaddiefind_entrypoint_11(PROP_52C_TOWER_OF_TRAGEDY_PUNISHMENT_PROP, index);
    func_80102424(found, 2);
    found->unk64_16 = 1;
    return found->unk0;
}

void func_80801CC4_chquiz(Actor *actor)
{
    f32 target[3];
    f32 scale;
    f32 progress;
    f32 offset[3];
    f32 drop;

    progress = func_80101F24(actor);
    ml_vec3f_copy(target, QUIZ2_DATA(actor)->unk10);
    switch (D_8080721C_chquiz[actor->unk70_10].anim_index) {
        case ASSET_596_ANIM_TOWER_OF_TRAGEDY_PUNISHMENT_PROP_IDLE:
            ml_vec3f_getVecFromYaw(offset, actor->rotation[1] - 90.0f,
                          ml_cos_deg(ml_map_f(progress, 0.0f, 1.0f, 0.0f, 360.0f)) * 30.0f);
            ml_vec3f_add(target, offset);
            scale = 2.0f;
            ml_vec3f_assign_value(actor->position, QUIZ2_DATA(actor)->unk10[0],
                          QUIZ2_DATA(actor)->unk10[1] + -80.0f,
                          QUIZ2_DATA(actor)->unk10[2]);
            break;
        case ASSET_597_ANIM_TOWER_OF_TRAGEDY_PUNISHMENT_PROP_FALL:
            if (progress < 0.65f) {
                scale = ml_map_f(progress, 0.0f, 0.65f, 2.0f, 3.0f);
                drop = ml_map_f(progress, 0.0f, 0.65f, 0.0f, 0.0f);
            } else {
                scale = 3.0f;
                drop = 0.0f;
            }
            ml_vec3f_assign_value(actor->position, QUIZ2_DATA(actor)->unk10[0],
                          QUIZ2_DATA(actor)->unk10[1] + drop + -80.0f,
                          QUIZ2_DATA(actor)->unk10[2]);
    }
    _chbadshad_entrypoint_1(actor, target, scale);
    switch (actor->unk70_10) {
        case 1:
            break;
        case 2:
            if (func_80101E14(actor, 0.1f)) {
                event_sendToActorsOfType(PROP_528_TOWER_OF_TRAGEDY_GRUNTY, EVENT_6C_QUIZ_PUNISHMENT_STARTED, 0);
            } else if (func_80101E14(actor, 0.65f)) {
                func_800BBCB8(QUIZ2_DATA(actor)->unk10, QUIZ2_DATA(actor)->unk10, 1.0f,
                              4, D_8080723C_chquiz);
                func_800BBCB8(QUIZ2_DATA(actor)->unk10, QUIZ2_DATA(actor)->unk10, 1.0f,
                              20, D_80807274_chquiz);
                func_800C3F48(0x7FFB5800 + SFX_684_UNKNOWN);
                func_800187B4(0, 1.0f, 0.2f, 0.3f);
                QUIZ2_DATA(actor)->unkC = func_800E15CC(0, 10.0f, 0.6f);
                _subaddieaudioloop_entrypoint_2(actor);
            } else if (func_80101DDC(actor)) {
                event_sendToAllActors(EVENT_88_QUIZ_PUNISHMENT_ENDED, 0);
                func_80102424(actor, 3);
                if (QUIZ2_DATA(actor)->unkC) {
                    func_800E1720(QUIZ2_DATA(actor)->unkC - 1);
                }
            }
            if (func_80101F24(actor) < 0.65f) {
                _subaddieaudioloop_entrypoint_4(actor, actor->position, 1, D_808072BC_chquiz);
            }
            break;
        case 3:
            func_8010C908(actor, actor->position);
    }
}

ActorData* chquiz_entrypoint_0(void)
{
    return &D_808072CC_chquiz;
}
// Contestant actor: setup per index, blink and expression, buzz, answer, right, wrong, lose states.
void func_80802004_chquiz(Actor *actor)
{
    f32 pos[3];
    f32 offset[3];
    s32 i;

    ml_vec3f_copy(pos, actor->position);
    ml_vec3f_getVecFromYaw(offset, actor->rotation[1], 50.0f);
    ml_vec3f_add(pos, offset);
    for (i = 0; i < 2; i++) {
        actor->actorData[i + 4] = light_createNew();
        func_800C8F64(actor->actorData[i + 4], 0xF);
        light_setColors(actor->actorData[i + 4], D_8080731C_chquiz);
        func_800C8D4C(actor->actorData[i + 4], D_80807314_chquiz);
        light_setPosition(actor->actorData[i + 4], pos);
        func_800C8FE0(actor->actorData[i + 4], 1);
        pos[1] += func_80103EF4(actor);
    }
}

void func_80802108_chquiz(Actor *data, s32 state)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (QUIZ3_DATA(data)->unk10[i]) {
            func_800C8FE0(QUIZ3_DATA(data)->unk10[i], state);
        }
    }
}

void func_8080216C_chquiz(Actor *data)
{
    s32 i;
    for (i = 0; i < 2; i++) {
        if (QUIZ3_DATA(data)->unk10[i] != 0) {
            func_800C8B84(QUIZ3_DATA(data)->unk10[i]);
            QUIZ3_DATA(data)->unk10[i] = 0;
        }
    }
}

void func_808021C8_chquiz(Actor *actor, s32 player, f32 *pos)
{
    f32 rot[3];
    if (player < _gcstatusDll_entrypoint_11()) {
        if (func_800F6438(player)) {
            func_800F8294(player, pos);
            ml_vec3f_assign_value(rot, 0.0f, actor->rotation[1], 0.0f);
            character_setRotation(player, rot);
            func_800F4CEC(player, 0);
        }
    }
}

void func_80802250_chquiz(Actor *actor)
{
    QuizMem2 *data;

    data = actor_getAdditionalMem(actor, 0);
    if (_suquiz_entrypoint_9(actor->unk74_7)) {
        actor_mark_delete(actor);
        return;
    }
    switch (actor->unk74_7) {
        case 2:
            if (flag_getValue(FLAG_441_CK_TOWER_OF_TRAGEDY_WON)) {
                actor_mark_delete(actor);
                return;
            }
            data->unk0[0] = _chblink_entrypoint_1(0);
            data->unk0[1] = _chblink_entrypoint_1(1);
            func_808021C8_chquiz(actor, 0, D_80807328_chquiz);
            break;
        case 1:
            data->unk0[0] = _chblink_entrypoint_1(2);
            data->unk0[1] = 0;
            actor->unk64_24 = 1;
            break;
        case 0:
            actor->unk64_24 = 1;
            break;
        case 3:
            func_808021C8_chquiz(actor, 0, actor->position);
            break;
        case 4:
            func_808021C8_chquiz(actor, 1, actor->position);
            break;
        case 5:
            data->unk0[0] = _chblink_entrypoint_1(3);
            data->unk0[1] = _chblink_entrypoint_1(1);
            func_808021C8_chquiz(actor, 2, actor->position);
            break;
        case 6:
            func_808021C8_chquiz(actor, 3, actor->position);
            break;
        default:
            data->unk0[0] = 0;
            data->unk0[1] = 0;
    }
    func_80103140(actor, func_80800000_chquiz(actor->unk74_7),
                  actor->unk0->unk16);
    func_80102FDC(actor, func_80800070_chquiz(actor->unk74_7));
    func_80802004_chquiz(actor);
    func_80102424(actor, actor->unk70_10);
}

// Switches a contestant to a new state and runs the entry actions.
void func_80802434_chquiz(Actor *actor, s32 state)
{
    Unk80132ED0 *prop;

    switch (state) {
        case 1:
            func_80802108_chquiz(actor, 1);
            break;
        case 3:
            func_80802108_chquiz(actor, 1);
            break;
        case 4:
            func_80802108_chquiz(actor, 1);
            break;
        case 5:
            func_80803368_chquiz(actor->unk74_7, 1);
            break;
        case 7:
            func_80802108_chquiz(actor, 0);
            break;
        case 8:
            func_80802108_chquiz(actor, 1);
            break;
        case 11:
            func_80802108_chquiz(actor, 1);
            break;
        case 10:
            func_80802108_chquiz(actor, 0);
            break;
        case 12:
            func_8080216C_chquiz(actor);
            break;
        case 13:
            prop =
                func_80801C7C_chquiz(actor->unk74_7);
            actor->unk3C = prop;
            func_80803320_chquiz(actor->unk74_7,
                                 prop);
            break;
        case 14:
            func_80802108_chquiz(actor, 1);
            break;
        case 15:
            actor_mark_delete(_subaddiefind_entrypoint_11(
                PROP_52B_TOWER_OF_TRAGEDY_PODIUM, actor->unk74_7));
            actor_mark_delete(actor);
            if ((actor->unk74_7 == 2) &&
                (game_isReplayMinigame() == 0)) {
                func_800F4CC0(character_getActiveIndex());
                func_800F4CEC(character_getActiveIndex(), 0x20);
                func_800F7B9C(character_getActiveIndex(), 0x91);
            }
            break;
        case 16:
            func_800F4CC0(character_getActiveIndex());
            actor_mark_delete(actor);
    }
    func_80102424(actor, state);
}

void func_80802628_chquiz(Actor *actor)
{
    actor->unk74_7 = actor->unk74_7 - 0x32;
    actor_queueSpawnCall(actor, 0);
}

void func_80802664_chquiz(Actor *actor)
{
    ExpressionState *expression;

    switch (actor->unk70_10) {
        case 1:
            break;
        case 3:
        case 4:
            if (_suquiz_entrypoint_6() == actor->unk74_7) {
                func_80802434_chquiz(actor, 5);
            }
            break;
        case 5:
            if (func_80101E14(actor, func_808000E0_chquiz(actor->unk74_7))) {
                event_sendToActorsOfType(PROP_529_TOWER_OF_TRAGEDY_CONTESTANT, EVENT_83_QUIZ_BUZZED, actor->unk74_7);
                if (event_sendToActorsOfType(PROP_528_TOWER_OF_TRAGEDY_GRUNTY, EVENT_83_QUIZ_BUZZED, actor->unk74_7)) {
                    func_80802434_chquiz(actor, 8);
                } else {
                    func_80802434_chquiz(actor, 7);
                }
            } else if (func_80101DDC(actor)) {
                func_80802434_chquiz(actor, 6);
            }
            break;
        case 2:
        case 14:
            if (func_80101DDC(actor)) {
                func_80802434_chquiz(actor, 1);
            } else if (func_80101E14(actor, 0.3f)) {
                _suquiz_entrypoint_28(1, actor->unk74_7, actor->position);
            }
            break;
        case 11:
            if (func_80101DDC(actor)) {
                func_80802434_chquiz(actor, 1);
            } else if (func_80101E14(actor, 0.3f)) {
                _suquiz_entrypoint_28(1, actor->unk74_7, actor->position);
            }
            break;
        case 9:
            if (func_80101DDC(actor)) {
                func_80802434_chquiz(actor, 10);
            } else if (func_80101E14(actor, 0.3f)) {
                _suquiz_entrypoint_28(2, actor->unk74_7, actor->position);
            }
            break;
        case 12:
            if (func_80101DDC(actor)) {
                func_80802434_chquiz(actor, 13);
            }
            break;
        case 13:
            if (func_80101E14(actorList_getFromMarker(actor->unk3C), 0.85f)) {
                _suquiz_entrypoint_28(3, actor->unk74_7, actor->position);
                _suquiz_entrypoint_28(3, actor->unk74_7, actor->position);
            } else if (func_80101E14(actorList_getFromMarker(actor->unk3C), 0.9f) &&
                       actor->unk74_7 == 1) {
                func_800C3F48(0x7FFFF800 + SFX_670_BLOBBELDA_OW_1);
            }
    }
    if (actor->unk74_7 == 3 || actor->unk74_7 == 4 || actor->unk74_7 == 5 ||
        actor->unk74_7 == 6) {
        actor_getModel(actor->unk0);
    }
    expression = actor_getAdditionalMem(actor, 1);
    if (actor->unk70_3 && expression) {
        _suexpression_entrypoint_10(expression, actor->unk0, 0);
    }
}

void func_808029A4_chquiz(Actor *actor)
{
    s16 *blink_ids;
    s32 i;

    blink_ids = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < 2; i++) {
        if (blink_ids[i] != 0) {
            _chblink_entrypoint_3(blink_ids[i]);
        }
    }
    if (actor_getAdditionalMem(actor, 1) != 0) {
        _suexpression_entrypoint_8(actor, 1);
    }
    func_8080216C_chquiz(actor);
}

// Message handler of the contestants (0x529).
s32 func_80802A2C_chquiz(Actor *actor, s32 msg, s32 arg)
{
    switch (msg) {
        case EVENT_3D_SPAWN_QUEUE_CALL: {
            Actor *child;
            s32 removed;
            child = _subaddiefind_entrypoint_11(PROP_52C_TOWER_OF_TRAGEDY_PUNISHMENT_PROP, actor->unk74_7);

            if (child == 0) {
                child =
                    func_80108528(PROP_52C_TOWER_OF_TRAGEDY_PUNISHMENT_PROP, actor->position,
                                  (s32) actor->rotation[1], &actor);

                ml_vec3f_assign_value(QUIZ2_DATA(child)->unk10, actor->position[0],
                                      actor->position[1], actor->position[2]);

                ml_vec3f_assign_value(child->position, actor->position[0],
                                      actor->position[1] + -80.0f, actor->position[2]);

                func_8010A800(child, 1);

                child->unk74_7 = actor->unk74_7;
            }

            if (game_isMultiplayer()) {
                removed = 0;
            } else if (!game_isReplayMinigame() && flag_getValue(FLAG_441_CK_TOWER_OF_TRAGEDY_WON)) {
                removed = 1;
            } else {
                removed = _suquiz_entrypoint_9(actor->unk74_7);
            }

            if (removed != 0) {
                func_80102424(child, 3);
                actor_mark_delete(actor);
                return 1;
            }

            child = func_80108528(PROP_52B_TOWER_OF_TRAGEDY_PODIUM, actor->position,
                                  (s32) actor->rotation[1], &actor);

            child->unk74_7 = actor->unk74_7;

            return 1;
        }
        case EVENT_99_GET_ANIMATIONS:
            event_setPointer(func_808000C4_chquiz(actor->unk74_7));
            return 1;

        case EVENT_95_ACTOR_SPAWNED:
            func_80802250_chquiz(actor);
            return 1;

        case EVENT_82_QUIZ_BUZZERS_ON:
            func_80802434_chquiz(actor, 3);
            return 1;

        case EVENT_83_QUIZ_BUZZED:
            if (arg != actor->unk74_7) {
                func_80802434_chquiz(actor, 7);
            }
            return 1;

        case EVENT_84_QUIZ_ANSWER_RIGHT:
            if (arg == actor->unk74_7) {
                func_80802434_chquiz(actor, 0xB);
            }
            return 1;

        case EVENT_85_QUIZ_ANSWER_WRONG:
            if (arg == actor->unk74_7) {
                func_80802434_chquiz(actor, 9);
            }
            return 1;

        case EVENT_86_QUIZ_BUZZERS_ON_AGAIN:
            if (actor->unk70_10 != 0xA && actor->unk70_10 != 9) {
                func_80802434_chquiz(actor, 4);
            }
            return 1;

        case EVENT_87_QUIZ_ROUND_RESULT:
            if (game_isMultiplayer()) {
                if (arg == actor->unk74_7) {
                    func_80802434_chquiz(actor, 0xE);
                } else {
                    func_80802434_chquiz(actor, 0xC);
                }
            } else {
                if (arg == actor->unk74_7) {
                    func_80802434_chquiz(actor, 0xC);
                } else {
                    func_80802434_chquiz(actor, 0xE);
                }
            }
            return 1;

        case EVENT_88_QUIZ_PUNISHMENT_ENDED:
            if (actor->unk70_10 == 0xD) {
                func_80802434_chquiz(actor, 0xF);
            }
            return 1;

        case EVENT_89_QUIZ_RESTORE_BUZZED:
            if (_suquiz_entrypoint_6() == actor->unk74_7) {
                func_80802434_chquiz(actor, 6);
                func_80803368_chquiz(actor->unk74_7, 0);
            } else {
                func_80802434_chquiz(actor, 7);
            }
            return 1;

        case EVENT_8A_QUIZ_WON:
            if (arg == actor->unk74_7) {
                func_80802434_chquiz(actor, 0x10);
            }
            return 1;

        case EVENT_8B_QUIZ_CONTESTANT_HAPPY:
            if (arg == actor->unk74_7) {
                func_80802434_chquiz(actor, 2);
            }
            return 1;

        case EVENT_3B_QUIZ_CONTESTANT_IDLE:
            func_80802434_chquiz(actor, 1);
            return 1;

        case EVENT_01_EVIL_SPIRIT_POSSESS:
            if (_suquiz_entrypoint_11(actor->unk74_7)) {
                return 0;
            }

            _suquiz_entrypoint_21(actor->unk74_7, 1);
            return 1;

        case EVENT_02_EVIL_SPIRIT_RELEASE:
            if ((s32) actor->unk74_7 != 2) {
                _suquiz_entrypoint_21(actor->unk74_7, -1);
            }
            return 1;

        case EVENT_97_EVIL_SPIRIT_ATTACH_POINT: {
            f32 vec[3];

            ml_vec3f_assign_value(vec, 0.0f, (1.0f / actor->scale) * 400.0f, 0.0f);
            event_setVec3(vec);
            return 1;
        }

        case EVENT_1F_ACTOR_PRE_DRAW: {
            s16 *blink_ids;
            s32 i;
            Actor *prop;
            f32 progress;

            blink_ids = actor_getAdditionalMem(actor, 0);

            actor_predrawMethod(actor);

            switch (actor->unk74_7) {
                case 2:
                    modelRender_setAppendageVisibility(3, 1);
                    modelRender_setAppendageVisibility(4, 1);
                    modelRender_setAppendageVisibility(9, 1);
                    modelRender_setAppendageVisibility(0xF, 1);
                    break;

                case 0:
                    modelRender_setAppendageVisibility(3, 0);
                    break;

                case 3:
                    modelRender_setAppendageVisibility(4, 0);
                    modelRender_setAppendageVisibility(5, 0);
                    break;

                case 4:
                    modelRender_setAppendageVisibility(3, 0);
                    modelRender_setAppendageVisibility(4, 0);
                    modelRender_setAppendageVisibility(5, 1);
                    modelRender_setAppendageVisibility(6, 1);
                    modelRender_setAppendageVisibility(7, 0);
                    modelRender_setAppendageVisibility(8, 0);
                    break;

                case 5:
                    modelRender_setAppendageVisibility(7, 1);
                    modelRender_setAppendageVisibility(0xF, 1);
                    modelRender_setAppendageVisibility(0x12, 1);
                    break;

                case 6:
                    modelRender_setAppendageVisibility(3, 0);
                    modelRender_setAppendageVisibility(5, 0);
            }

            for (i = 0; i < 2; i++) {
                if (blink_ids[i] != 0) {
                    _chblink_entrypoint_2(blink_ids[i]);
                    _chblink_entrypoint_4(blink_ids[i]);
                }
            }

            if (actor->unk70_10 == 0xD) {
                prop = actorList_getFromMarker(actor->unk3C);

                if (prop) {
                    progress = func_80101F24(prop);
                } else {
                    return 1;
                }

                if (progress > 0.5f) {
                    if (progress < 0.65f) {
                        progress = ml_map_f(progress, 0.5f, 0.65f, 1.0f, 0.01f);
                    } else {
                        progress = 0.01f;
                    }

                    func_800DF500(1.0f, progress, 1.0f);
                }
            }

            return 1;
        }
        case EVENT_29_MODEL_LOADED:
            switch (actor->unk74_7) {
                case 0:
                    _suexpression_entrypoint_7(actor, 1, 0x7D);
                    _suexpression_entrypoint_12(actor_getAdditionalMem(actor, 1), 60.0f, 15.0f);
                    return 1;

                case 1:
                    _suexpression_entrypoint_7(actor, 1, 0x7E);
                    _suexpression_entrypoint_12(actor_getAdditionalMem(actor, 1), 60.0f, 15.0f);
                    return 1;

                case 3:
                    _suexpression_entrypoint_7(actor, 1, 0x10);
                    _suexpression_entrypoint_12(actor_getAdditionalMem(actor, 1), 60.0f, 15.0f);
                    return 1;

                case 4:
                    _suexpression_entrypoint_7(actor, 1, 0x6F);
                    _suexpression_entrypoint_12(actor_getAdditionalMem(actor, 1), 60.0f, 15.0f);
                    return 1;

                case 6:
                    _suexpression_entrypoint_7(actor, 1, 0x40);
                    _suexpression_entrypoint_12(actor_getAdditionalMem(actor, 1), 60.0f, 15.0f);
                    return 1;

                default:
                    return 0;
            }

        case EVENT_2A_MODEL_UNLOADED:
            switch (actor->unk74_7) {
                case 0:
                case 1:
                case 3:
                case 4:
                case 6:
                    _suexpression_entrypoint_8(actor, 1);
                    return 1;

                default:
                    return 0;
            }

        default:
            return 0;
    }
}

ActorData* chquiz_entrypoint_1(void)
{
    return &D_80807334_chquiz;
}
void func_80803320_chquiz(s32 index, Unk80132ED0 *prop)
    {
        Actor *podium;
        // Matching: `index | index` is needed for the match.
        podium = _subaddiefind_entrypoint_11(PROP_52B_TOWER_OF_TRAGEDY_PODIUM, index | index);
        func_80102424(podium, 4);
        podium->unk3C = prop;
    }

// Podium and buzzer actor: buzz animation with point light and particles, lighting per index.
void func_80803368_chquiz(s32 index, s32 flag)
{
    Actor *podium;
    f32 pos[3];

    podium = _subaddiefind_entrypoint_11(PROP_52B_TOWER_OF_TRAGEDY_PODIUM, index);
    if (flag) {
        podium->unk64_20 = 1;
    } else {
        podium->unk64_20 = 0;
    }
    func_80102424(podium, 2);
    if (!_subaddieskeleton_entrypoint_2(podium->unk0, 4, pos)) {
        ml_vec3f_assign_value(pos, podium->position[0],
                      podium->position[1] + func_80103EF4(podium) * 0.5f,
                      podium->position[2]);
    }
    QUIZ4_DATA(podium)->unkC = light_createNew();
    func_800C8F64(QUIZ4_DATA(podium)->unkC, 0xF);
    light_setColors(QUIZ4_DATA(podium)->unkC, D_80807474_chquiz);
    func_800C8D4C(QUIZ4_DATA(podium)->unkC, D_8080746C_chquiz);
    light_setPosition(QUIZ4_DATA(podium)->unkC, pos);
    func_800C8FE0(QUIZ4_DATA(podium)->unkC, 0);
}

void func_80803470_chquiz(Actor *actor)
{
        switch (actor->unk70_10) {
            case 1:
                break;
            case 2:
                if (func_80101DDC(actor)) {
                    actor->unk58 = 1.0f;
                    func_80102424(actor, 3);
                    return;
                }
                if (func_80101E14(actor, func_808000E0_chquiz(actor->unk74_7))) {
                    if (actor->unk64_20)
                        _suquiz_entrypoint_28(0, actor->unk74_7, actor->position);
                    if (QUIZ4_DATA(actor)->unkC)
                        func_800C8FE0(QUIZ4_DATA(actor)->unkC, 1);
                }
                break;
            case 3:
                if (timer_reachedZero_dupe(&actor->unk58)) {
                    if (QUIZ4_DATA(actor)->unkC) {
                        func_800C8B84(QUIZ4_DATA(actor)->unkC);
                        QUIZ4_DATA(actor)->unkC = 0;
                    }
                    func_80102424(actor, 1);
                }
        }
    }

s32 func_80803588_chquiz(Actor *actor, s32 msg, s32 arg)
    {
        Actor *prop;
        f32 prop_progress;
        s32 pad_2C;
        s32 pad_28;
        f32 anim_progress;

        switch (msg) {
            case EVENT_95_ACTOR_SPAWNED:
                func_80103140(actor,
                              (u16) func_8080008C_chquiz(actor->unk74_7),
                              actor->unk0->unk16);
                func_80102FDC(actor, func_808000A8_chquiz(actor->unk74_7));
                func_80102424(actor, actor->unk70_10);
                return 1;
            case EVENT_99_GET_ANIMATIONS:
                switch (actor->unk74_7) {
                    case 1:
                        event_setPointer(D_8080737C_chquiz);
                        return 1;
                    case 0:
                        event_setPointer(D_808073A4_chquiz);
                        return 1;
                    case 2:
                        event_setPointer(D_808073CC_chquiz);
                        return 1;
                    case 3:
                        event_setPointer(D_808073CC_chquiz);
                        return 1;
                    case 4:
                        event_setPointer(D_8080741C_chquiz);
                        return 1;
                    case 5:
                        event_setPointer(D_808073CC_chquiz);
                        return 1;
                    case 6:
                        event_setPointer(D_80807444_chquiz);
                        return 1;
                    default:
                        return 0;
                }
            case EVENT_1F_ACTOR_PRE_DRAW:
                actor_predrawMethod(actor);
                switch (actor->unk74_7) {
                    case 1:
                        modelRender_setAppendageVisibility(1, 2);
                        break;
                    case 0:
                        modelRender_setAppendageVisibility(1, 1);
                        break;
                    case 2:
                        modelRender_setAppendageVisibility(1, 3);
                        break;
                    case 3:
                        modelRender_setAppendageVisibility(1, 1);
                        break;
                    case 4:
                        modelRender_setAppendageVisibility(1, 2);
                        break;
                    case 5:
                        modelRender_setAppendageVisibility(1, 3);
                        break;
                    case 6:
                        modelRender_setAppendageVisibility(1, 4);
                }
                switch (actor->unk70_10) {
                    case 1:
                        modelRender_setAppendageVisibility(2, 1);
                        return 1;
                    case 2:
                        anim_progress = func_80101F24(actor);
                        modelRender_setAppendageVisibility(
                            2, func_808000E0_chquiz(actor->unk74_7) < anim_progress
                                   ? 2
                                   : 1);
                        return 1;
                    case 3:
                        modelRender_setAppendageVisibility(2, 2);
                        return 1;
                    case 4:
                        prop = actorList_getFromMarker(actor->unk3C);
                        modelRender_setAppendageVisibility(2, 1);
                        if (prop != 0) {
                            prop_progress = func_80101F24(prop);
                        } else {
                            return 1;
                        }
                        if (prop_progress > 0.5f) {
                            if (prop_progress < 0.65f) {
                                prop_progress = ml_map_f(prop_progress, 0.5f, 0.65f, 1.0f, 0.01f);
                            } else {
                                prop_progress = 0.01f;
                            }
                            func_800DF500(1.0f, prop_progress, 1.0f);
                        }
                    default:
                        return 1;
                }
            default:
                return 0;
        }
    }

void func_80803910_chquiz(Actor *actor)
{
        if (QUIZ4_DATA(actor)->unkC != 0) {
            func_800C8B84(QUIZ4_DATA(actor)->unkC);
            QUIZ4_DATA(actor)->unkC = 0;
        }
    }

ActorData* chquiz_entrypoint_2(void)
{
    return &D_80807480_chquiz;
}
// Podium light actor: flashes a point light on right or wrong answers, switches light groups.
void func_80803954_chquiz(Actor *actor)
{
    switch (actor->unk70_10) {
        case 1:
            func_80103110(actor, 0);
            break;
        case 2:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                func_800C8B84(actor->actorData[7]);
                actor->actorData[7] = 0;
                func_80101FDC(actor, 1);
            }
    }
}

// Message handler of the podium lights (0x52E).
s32 func_808039D4_chquiz(Actor *actor, s32 msg, s32 arg)
{
    f32 pos[3];
    switch (msg) {
        case EVENT_8C_QUIZ_APPLAUSE:
            if (arg != 2) {
                ml_vec3f_copy(pos, actor->position);
                ml_translateAngleDist(pos, actor->rotation[1], 10.0f);
                actor->actorData[7] = light_createNew();
                func_800C8F64(actor->actorData[7], 0xF);
                light_setColors(actor->actorData[7], D_808074D0_chquiz);
                func_800C8D4C(actor->actorData[7], D_808074C8_chquiz);
                light_setPosition(actor->actorData[7], pos);
                func_800C8FE0(actor->actorData[7], 1);
                if (actor->unk74_7 == 0x33)
                    func_800C3F48(0x7FFFF800 + SFX_53B_CROWD_CHEER);
                actor->unk58 = 1.5f;
                func_80103110(actor, 1);
                func_80101FDC(actor, 2);
            } else
                func_800C3F48(0x7FFFF800 + SFX_53A_CROWD_BOO);
            return 1;
        case EVENT_1F_ACTOR_PRE_DRAW:
            func_801015D0_raw(actor);
            switch (actor->unk70_10) {
                case 1:
                    modelRender_setAppendageVisibility(1, 1);
                    modelRender_setAppendageVisibility(2, 0);
                    return 1;
                case 2:
                    modelRender_setAppendageVisibility(1, 0);
                    modelRender_setAppendageVisibility(2, 1);
                default:
                    return 1;
            }
        default:
            return 0;
    }
}

ActorData* chquiz_entrypoint_3(void)
{
    return &D_808074DC_chquiz;
}
int func_80803B54_chquiz(Actor *actor, s32 text_id, s32 unk_2)
    {
        Unk80132ED0 *speaker;
        speaker = actor->unk0;
        return _subaddiedialog_entrypoint_11(speaker, text_id, unk_2, actor->position, ZOOMBOX_SPRITE_4D_GRUNTY_QUIZ);
    }

void func_80803B88_chquiz(f32 *pos)
    {
        s32 effect;
        effect = light_createNew();
        light_setPosition(effect, pos);
        func_800C8F64(effect, 0xF);
        func_800C8D4C(effect, D_8080755C_chquiz);
        light_setColors(effect, D_80807564_chquiz);
        _chlightfader_entrypoint_1(effect, 2.0f, 1);
    }

void func_80803BFC_chquiz(Actor *actor)
    {
        S16 unk_0;
        S24 unk_1;
        S24 unk_2;
        f32 bone_pos[3];
        f32 progress;
        s32 i;
        s32 count;
        f32 particle_pos[3];
        if (actor->unk64_16) {
            switch (D_80807524_chquiz[(actor)->unk70_10].anim_index) {
                case ASSET_4C4_ANIM_TOWER_OF_TRAGEDY_GRUNTY_ANSWER_WRONG:
                    if (func_80101DDC(actor) != 0) {
                        func_80102424(actor, 1);
                    }
                    break;

                case ASSET_4C5_ANIM_TOWER_OF_TRAGEDY_GRUNTY_UNKNOWN:
                    unk_0 = *&D_80807570_chquiz;
                    _subaddieaudioquick_entrypoint_4(actor, actor->position, D_808075B0_chquiz,
                                                     unk_0.w);
                    if (func_80101DDC(actor) != 0) {
                        func_80102424(actor, 5);
                    }
                    break;

                case ASSET_4C7_ANIM_TOWER_OF_TRAGEDY_GRUNTY_UNKNOWN:
                    unk_1 = *&D_80807580_chquiz;
                    unk_2 = *&D_80807598_chquiz;
                    progress = func_80101F24(actor);
                    _subaddieskeleton_entrypoint_0(actor, 0x44, bone_pos);
                    _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80807640_chquiz,
                                                     0.33f);
                    _subaddieaudioquick_entrypoint_3(actor, actor->position, D_8080765C_chquiz,
                                                     0.88f);
                    _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80807624_chquiz,
                                                     0.09f);
                    if (func_80101E14(actor, 0.09f) != 0) {
                        func_800C3F48(0x7FFFF800 + SFX_687_TOWER_OF_TRAGEDY_GRUNTY_UNKNOWN_1);
                    } else if (func_80101E14(actor, 0.2f) != 0) {
                        func_800C3F48(0x7FFFF800 + SFX_688_TOWER_OF_TRAGEDY_GRUNTY_UNKNOWN_2);
                    } else if (func_80101E14(actor, 0.33f) != 0) {
                        func_800C3F48(0x7FFFF800 + SFX_689_TOWER_OF_TRAGEDY_GRUNTY_UNKNOWN_3);
                    }
                    if ((progress > 0.09f) && (rand_percentChance(ml_mapNormal_f(progress, 0.5f, 1.0f)) != 0)) {
                        count = 0;
                        if (progress < 0.33f) {
                            count = rand_percentChance(0.75f);
                        } else if (progress < 0.58f) {
                            count = 2;
                        } else if (progress < 0.88f) {
                            count = 3;
                        }
                        for (i = 0; i < count; i++) {
                            ml_vec3f_getVecFromYaw(particle_pos, (rand_f()) * 360.0f,
                                          func_80103EAC(actor) * 0.7f);
                            ml_vec3f_add(particle_pos, bone_pos);
                            func_800BBCB8(particle_pos, particle_pos, 1.0f, 1, D_808075C0_chquiz);
                        }
                    }
                    if (((((progress > 0.575f) && (progress < 0.62f)) ||
                          ((progress > 0.69f) && (progress < 0.79f))) ||
                         ((progress > 0.82f) && (progress < 0.86f))) ||
                        ((progress > 0.9f) && (progress < 0.99f))) {
                        func_800BBCB8(bone_pos, bone_pos, 2.5f, 8, D_808075EC_chquiz);
                    }
                    if (func_80101E4C(actor, unk_1.w) != 0) {
                        func_80803B88_chquiz(bone_pos);
                    }
                    if (func_80101DDC(actor) != 0) {
                        if (game_isReplayMinigame() != 0) {
                            func_80804170_chquiz(actor, 0x2C);

                        } else {
                            func_80804170_chquiz(actor, 0x21);
                        }
                        func_80102424(actor, 1);
                    }

                case ASSET_4C2_ANIM_TOWER_OF_TRAGEDY_GRUNTY_IDLE:

                case ASSET_4C3_ANIM_TOWER_OF_TRAGEDY_GRUNTY_ANSWER_CORRECT:

                    break;
            }
        }
    }

void func_808040D4_chquiz(Actor *actor)
    {
        func_80804170_chquiz(actor, QUIZ_DATA(actor)->unk1C == 15 ? 23 : 24);
    }

void func_80804110_chquiz(Actor *actor)
    {
        func_80804170_chquiz(actor, QUIZ_DATA(actor)->unk1C == 15 ? 17 : 18);
    }

s32 func_8080414C_chquiz(Actor *actor)
{
    s32 mode;
    s32 result;
    mode = QUIZ_DATA(actor)->unk1C;
    result = mode == 0xF;
    // Matching: the `* 0` comparison is needed for the match.
    if (result == ((mode == 0xF) * 0)) {
        result = mode == 0x10;
        return result;
    }
#ifdef AVOID_UB
    return result;
#endif
}

// Enters a quiz state: runs its entry actions, then stores it in the actor.
void func_80804170_chquiz(Actor *actor, s32 state)
{
    QuizMem *unk_0;

    unk_0 = actor_getAdditionalMem(actor, 0);
    switch (state) {
        case 1:
            func_80801408_chquiz(actor, unk_0, 9, 0);
            func_80102424(actor, 1);
            func_808014F8_chquiz(1, 1);
            break;

        case 2:
            func_80803B54_chquiz(actor, ASSET_1460_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_INTRO, 4);
            break;

        case 3:
            func_80803B54_chquiz(actor, ASSET_1461_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_RULES, 4);
            break;

        case 4:
            func_80803B54_chquiz(actor, ASSET_1463_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_INTRODUCE_MINGELLA, 4);
            func_8080100C_chquiz(actor, unk_0, 0);
            break;

        case 5:
            func_80803B54_chquiz(actor, ASSET_1465_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_INTRODUCE_BLOBBELDA, 4);
            func_8080100C_chquiz(actor, unk_0, 1);
            break;

        case 6:
            func_80803B54_chquiz(actor, ASSET_1464_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_INTRODUCE_BANJO, 4);
            func_8080100C_chquiz(actor, unk_0, 2);
            break;

        case 7:
            if (flag_getValue(FLAG_584_DIALOG_CK_TOWER_OF_TRAGEDY_ROUND_1)) {
                func_80803B54_chquiz(actor, ASSET_146A_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_1_RETRY, 0x46);
            } else {
                flag_setValueTrue(FLAG_584_DIALOG_CK_TOWER_OF_TRAGEDY_ROUND_1);
                func_80803B54_chquiz(actor, ASSET_1466_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_1, 4);
            }

            func_80801724_chquiz(unk_0);
            func_8080100C_chquiz(actor, unk_0, 3);
            func_80102424(actor, 1);
            _suquiz_entrypoint_18(1);
            _chintrotext_entrypoint_1(ASSET_1A89_DIALOG_TOWER_OF_TRAGEDY_TITLE_TEXT, 0, 0, 2);
            break;

        case 8:
            if (flag_getValue(FLAG_585_DIALOG_CK_TOWER_OF_TRAGEDY_ROUND_2)) {
                func_80803B54_chquiz(actor, ASSET_146B_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_2_RETRY, 0x46);
            } else {
                flag_setValueTrue(FLAG_585_DIALOG_CK_TOWER_OF_TRAGEDY_ROUND_2);
                func_80803B54_chquiz(actor, ASSET_1467_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_2, 4);
            }

            func_80801724_chquiz(unk_0);
            func_80102424(actor, 1);
            func_8080100C_chquiz(actor, unk_0, 4);
            _suquiz_entrypoint_18(2);
            _chintrotext_entrypoint_1(ASSET_1A89_DIALOG_TOWER_OF_TRAGEDY_TITLE_TEXT, 1, 0, 2);
            break;

        case 9:
            func_80102424(actor, 1);
            func_80803B54_chquiz(actor, ASSET_1462_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_RULES, 4);
            func_8080100C_chquiz(actor, unk_0, 6);
            _suquiz_entrypoint_18(3);
            break;

        case 10:
            if (flag_getValue(FLAG_586_DIALOG_CK_TOWER_OF_TRAGEDY_FINAL_ROUND)) {
                func_80803B54_chquiz(actor, ASSET_146C_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_RETRY, 0x46);
            } else {
                flag_setValueTrue(FLAG_586_DIALOG_CK_TOWER_OF_TRAGEDY_FINAL_ROUND);
                func_80803B54_chquiz(actor, ASSET_1468_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND, 4);
            }

            func_80801724_chquiz(unk_0);
            func_80102424(actor, 1);

            func_8080100C_chquiz(actor, unk_0,
                                 QUIZ_DATA(actor)->unk1C == 9 ? 5 : 6);
            _suquiz_entrypoint_18(3);
            _chintrotext_entrypoint_1(ASSET_1A89_DIALOG_TOWER_OF_TRAGEDY_TITLE_TEXT, 2, 0, 2);
            break;

        case 11:
            if (func_8080154C_chquiz(unk_0)) {
                if (game_isMultiplayer()) {
                    func_80804170_chquiz(actor, 0x35);
                    return;
                } else {
                    func_80804170_chquiz(actor, 0x1A);
                    return;
                }
            }
            func_808008D4_chquiz(actor);
            func_80800A70_chquiz(actor);
            func_80102424(actor, 1);
            switch (func_80800B90_chquiz(func_80800B6C_chquiz(actor))) {
                case 0:
                    func_80804170_chquiz(actor, 0xD);
                    return;
                case 1:
                    func_8080100C_chquiz(actor, unk_0, 8);
                    func_80803B54_chquiz(actor, rand_iBounded(ASSET_14A1_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SCENE_QUESTION_1, ASSET_14A3_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SCENE_QUESTION_3 + 1), 0x46);
            }
            break;

        case 13: {
            s32 unk_1;

            if (actor->unk70_10 != 0xC) {
                unk_1 = 2;
            } else {
                unk_1 = 1;
            }

            func_8080100C_chquiz(actor, unk_0, 9);
            func_8080034C_chquiz(actor, 1);
            _suquiz_entrypoint_19(unk_1);
            func_808016F8_chquiz(unk_0, 0, _suquiz_entrypoint_8(unk_1));
            event_sendToActorsOfType(PROP_529_TOWER_OF_TRAGEDY_CONTESTANT, EVENT_82_QUIZ_BUZZERS_ON, 0);
            break;
        }

        case 15: {
            s32 unk_1;

            unk_1 = _suquiz_entrypoint_6();
            func_8080034C_chquiz(actor, 2);
            func_80801058_chquiz(actor, unk_0, 0.5f, 0, func_80801544_chquiz(unk_1), 1);

            if (!_suquiz_entrypoint_11(unk_1)) {
                QUIZ_DATA(actor)->unk0 = rand_fBounded(1.0f, 2.0f);
                actor->unk64_20 = 0;
                QUIZ_DATA(actor)->unk4 = 1.0f;
            }

            _suquiz_entrypoint_19(3);
            func_808016F8_chquiz(unk_0, 1, _suquiz_entrypoint_8(3));
            break;
        }

        case 17:
            func_80102424(actor, 2);
            func_800FC660(0xF);
            func_8080100C_chquiz(actor, unk_0, 0xD);

            if (_suquiz_entrypoint_4() == 2) {
                func_80803B54_chquiz(actor, rand_iBounded(ASSET_1485_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_ANSWER_WRONG_1, ASSET_148A_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_ANSWER_WRONG_6 + 1), 0x46);
                func_8080034C_chquiz(actor, 0);
            } else {
                func_80803B54_chquiz(actor, rand_iBounded(ASSET_1479_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ANSWER_WRONG_1, ASSET_147E_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ANSWER_WRONG_6 + 1), 0x46);
            }

            func_808008B0_chquiz(actor);
            func_80801760_chquiz(unk_0, 0x63, _suquiz_entrypoint_6());
            break;

        case 19:
            func_8080100C_chquiz(actor, unk_0, 0xB);

            if (_suquiz_entrypoint_4() == 2) {
                func_80803B54_chquiz(actor, rand_iBounded(ASSET_14B0_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_NO_ANSWER_1, ASSET_14B5_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_NO_ANSWER_6 + 1), 0x46);
            } else {
                func_80803B54_chquiz(actor, rand_iBounded(ASSET_14AA_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_NO_ANSWER_1, ASSET_14AF_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_NO_ANSWER_6 + 1), 0x46);
            }
            func_808008B0_chquiz(actor);
            func_80801760_chquiz(unk_0, 0x67, _suquiz_entrypoint_6());
            break;

        case 14:
            func_8080100C_chquiz(actor, unk_0, 0xA);
            event_sendToActorsOfType(PROP_529_TOWER_OF_TRAGEDY_CONTESTANT, EVENT_85_QUIZ_ANSWER_WRONG, _suquiz_entrypoint_6());
            _suquiz_entrypoint_19(4);
            event_sendToActorsOfType(PROP_529_TOWER_OF_TRAGEDY_CONTESTANT, EVENT_86_QUIZ_BUZZERS_ON_AGAIN, 0);
            func_8080034C_chquiz(actor, 3);
            func_808016F8_chquiz(
                unk_0,
                _gcnewoption_entrypoint_47(((QuizMem *) actor_getAdditionalMem(actor, 0))->unk94),
                _suquiz_entrypoint_8(4));
            break;

        case 16: {
            s32 unk_1;

            unk_1 = _suquiz_entrypoint_6();
            func_8080034C_chquiz(actor, 4);
            func_80801058_chquiz(actor, unk_0, 0.5f, 0, func_80801544_chquiz(unk_1), 1);

            if (!_suquiz_entrypoint_11(unk_1)) {
                QUIZ_DATA(actor)->unk0 = rand_fBounded(1.0f, 2.0f);
                actor->unk64_20 = 0;
                QUIZ_DATA(actor)->unk4 = 2.0f;
            }

            _suquiz_entrypoint_19(5);
            func_808016F8_chquiz(unk_0, 1, _suquiz_entrypoint_8(5));
            break;
        }

        case 18:
            func_80102424(actor, 2);
            func_8080100C_chquiz(actor, unk_0, 0xA);
            func_800FC660(0xF);

            if (_suquiz_entrypoint_4() == 2) {
                func_80803B54_chquiz(actor, rand_iBounded(ASSET_14B6_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_SECOND_GUESS_WRONG_1, ASSET_14BB_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_SECOND_GUESS_WRONG_6 + 1), 0x46);
            } else {
                func_80803B54_chquiz(actor, rand_iBounded(ASSET_147F_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_WRONG_1, ASSET_1484_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_WRONG_6 + 1), 0x46);
            }

            func_808008B0_chquiz(actor);
            func_8080034C_chquiz(actor, 0);
            func_80801760_chquiz(unk_0, 0x64, _suquiz_entrypoint_6());
            break;

        case 20:
            func_8080100C_chquiz(actor, unk_0, 0xB);
            func_80803B54_chquiz(actor, rand_iBounded(ASSET_14DA_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_NO_ANSWER_1, ASSET_14DF_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_NO_ANSWER_6 + 1), 0x46);
            func_808008B0_chquiz(actor);
            func_80801760_chquiz(unk_0, 0x68, _suquiz_entrypoint_6());
            func_8080034C_chquiz(actor, 0);
            break;

        case 22:
            func_8080100C_chquiz(actor, unk_0, 0xC);

            if (_suquiz_entrypoint_4() == 2) {
                func_80803B54_chquiz(actor, rand_iBounded(ASSET_14BC_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_NO_BUZZ_1, ASSET_14C1_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_NO_BUZZ_6 + 1), 0x46);
            } else {
                func_80803B54_chquiz(actor, rand_iBounded(ASSET_146D_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_NO_BUZZ_1, ASSET_1472_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_NO_BUZZ_6 + 1), 0x46);
            }
            func_8080034C_chquiz(actor, 0);
            break;

        case 21:
            func_8080100C_chquiz(actor, unk_0, 0x11);
            func_80803B54_chquiz(actor, rand_iBounded(ASSET_149A_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_PASS_1, ASSET_149F_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_PASS_6 + 1), 0x46);
            func_8080034C_chquiz(actor, 0);
            break;

        case 23:
            func_80102424(actor, 3);
            func_800FC660(0xE);
            func_808008B0_chquiz(actor);
            func_8080100C_chquiz(actor, unk_0, 0xF);
            func_80803B54_chquiz(actor, rand_iBounded(ASSET_1473_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ANSWER_CORRECT_1, ASSET_1478_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ANSWER_CORRECT_6 + 1), 0x46);
            func_8080034C_chquiz(actor, 0);
            func_80801760_chquiz(unk_0, 0x65, _suquiz_entrypoint_6());
            break;

        case 24:
            func_80102424(actor, 3);
            func_800FC660(0xE);
            func_808008B0_chquiz(actor);
            func_8080100C_chquiz(actor, unk_0, 0x10);
            func_80803B54_chquiz(actor, rand_iBounded(ASSET_14A4_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_CORRECT_1, ASSET_14A9_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_CORRECT_6 + 1), 0x46);
            func_8080034C_chquiz(actor, 0);
            func_80801760_chquiz(unk_0, 0x66, _suquiz_entrypoint_6());
            break;

        case 25:
            func_80102424(actor, 1);

            event_sendToActorsOfType(PROP_529_TOWER_OF_TRAGEDY_CONTESTANT, EVENT_84_QUIZ_ANSWER_RIGHT, _suquiz_entrypoint_6());

            event_sendToActorsOfType(PROP_52E_TOWER_OF_TRAGEDY_APPLAUSE_SIGN, EVENT_8C_QUIZ_APPLAUSE, _suquiz_entrypoint_6());

            func_80801058_chquiz(actor, unk_0, 1.0f, 0,
                                 func_80801544_chquiz(_suquiz_entrypoint_6()), 0);

            QUIZ_DATA(actor)->unk0 = 2.0f;
            break;

        case 26: {
            s32 text_id = 0;
            s32 candidates[3];
            s32 candidate_count;

            event_sendToActorsOfType(PROP_529_TOWER_OF_TRAGEDY_CONTESTANT, EVENT_3B_QUIZ_CONTESTANT_IDLE, 0);
            func_8080100C_chquiz(actor, unk_0, 0x12);
            if (_suquiz_entrypoint_4() == 2) {
                func_80804170_chquiz(actor, 0x1F);
                if (func_80801784_chquiz(unk_0, 2) < 0xF) {
                    text_id = ASSET_1491_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_LOSE;
                } else {
                    func_808014F8_chquiz(1, 1);
                    text_id = ASSET_1492_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_WIN;
                }
                func_80803B54_chquiz(actor, text_id, 0x4E);
                actor->unk6C_0 = 2;
                return;
            }
            candidate_count = func_80801930_chquiz(unk_0, candidates);
            if (candidate_count == 1) {
                actor->unk6C_0 = candidates[0];
                switch (actor->unk6C_0) {
                    case 1:
                        text_id = _suquiz_entrypoint_4() == 0 ? ASSET_148D_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_1_END_BLOBBELDA_OUT : ASSET_1490_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_2_END_BLOBBELDA_OUT;
                        break;
                    case 0:
                        text_id = _suquiz_entrypoint_4() == 0 ? ASSET_148B_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_1_END_MINGELLA_OUT : ASSET_148E_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_2_END_MINGELLA_OUT;
                        break;
                    case 2:
                        text_id = _suquiz_entrypoint_4() == 0 ? ASSET_148C_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_1_END_BANJO_OUT : ASSET_148F_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_2_END_BANJO_OUT;
                }
            } else {
                text_id = _suquiz_entrypoint_4() == 0 ? ASSET_14C7_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_1_END_DRAW : ASSET_14C8_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_2_END_DRAW;
                actor->unk6C_0 = candidates[rand_iBounded(0, candidate_count)];
            }
            func_80803B54_chquiz(actor, text_id, 0x46);
            break;
        }

        case 27:
            func_8080100C_chquiz(actor, unk_0, 0x13);
            break;

        case 28:
            event_sendToActorsOfType(PROP_529_TOWER_OF_TRAGEDY_CONTESTANT, EVENT_87_QUIZ_ROUND_RESULT, actor->unk6C_0);
            _suquiz_entrypoint_20(actor->unk6C_0);
            break;

        case 29:
            QUIZ_DATA(actor)->unk0 = 2.0f;
            break;

        case 30:
            func_8080100C_chquiz(actor, unk_0, 0x14);
            func_80102424(actor, 4);
            break;

        case 32:
            func_80102424(actor, 6);
            func_8080100C_chquiz(actor, unk_0, 0x19);
            break;

        case 33:
            _suquiz_entrypoint_18(4);
            _suquiz_entrypoint_2();
            event_sendToActorsOfType(PROP_4CD_QUIZ_EXIT_DOOR, EVENT_07_ACTIVATE, 0);

            func_80801408_chquiz(actor, actor_getAdditionalMem(actor, 0), 0x13, 0x10);

            actor->unk64_16 = 0;
            break;

        case 34:
            event_sendToActorsOfType(PROP_529_TOWER_OF_TRAGEDY_CONTESTANT, EVENT_8A_QUIZ_WON, 2);

            func_80801058_chquiz(actor, unk_0, 1.5f, 0, 9, 1);

            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_14A0_DIALOG_BANJO_CK_TOWER_OF_TRAGEDY_WON, 0xC,
                                          actor->position, ZOOMBOX_SPRITE_0C_BANJO);
            break;

        case 35:
            func_8008F8B0();
            func_8008F8D8(1);
            func_8008F990(D_80807678_chquiz, 500.0f);
            func_8008F904(actor_sendGotoDone, actor->unk0);

            func_80801408_chquiz(actor, unk_0, 0x15, 0x40);

            QUIZ_DATA(actor)->unk0 = 0.3f;
            break;

        case 36:
            func_80801058_chquiz(actor, unk_0, 2.5f,
                                 _settings_isWideScreenEnabled() ? 2 : 0, 7, 1);
            func_808014F8_chquiz(0, 1);
            break;

        case 37:
            _gcgoto_entrypoint_2(MAP_19C_CS_CREDITS, 0, 0);
            break;

        case 38:
            _suquiz_entrypoint_18(1);
            func_8080100C_chquiz(actor, unk_0, 0x21);
            func_80803B54_chquiz(actor, ASSET_14CC_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_REPLAY_ROUND_1_INTRO, 0x46);
            break;

        case 39:
            _suquiz_entrypoint_18(2);
            func_8080100C_chquiz(actor, unk_0, 0x22);
            func_80803B54_chquiz(actor, ASSET_14CD_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_REPLAY_ROUND_2_INTRO, 0x46);
            break;

        case 40:
            _suquiz_entrypoint_18(3);
            func_8080100C_chquiz(actor, unk_0, 0x23);
            func_80803B54_chquiz(actor, ASSET_14CE_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_REPLAY_FINAL_ROUND_INTRO, 0x46);
            break;

        case 41:
            func_80801724_chquiz(unk_0);
            func_8080100C_chquiz(actor, unk_0, 3);
            func_80803B54_chquiz(actor, ASSET_14D3_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_REPLAY_ROUND_1_START, 0x46);
            break;

        case 42:
            func_80801724_chquiz(unk_0);
            func_8080100C_chquiz(actor, unk_0, 3);
            func_80803B54_chquiz(actor, ASSET_14D4_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_REPLAY_ROUND_2_START, 0x46);
            break;

        case 43:
            func_80801724_chquiz(unk_0);
            func_8080100C_chquiz(actor, unk_0, 3);
            func_80803B54_chquiz(actor, ASSET_14D5_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_REPLAY_FINAL_ROUND_START, 0x46);
            break;

        case 44:
            func_8080100C_chquiz(actor, unk_0, 0x24);
            func_80803B54_chquiz(actor, ASSET_14CF_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_REPLAY_WIN, 0x46);
            break;

        case 45:
            func_8080100C_chquiz(actor, unk_0, 0x25);
            func_80803B54_chquiz(actor, ASSET_14D0_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_REPLAY_LOSE, 0x46);
            break;

        case 46:
            func_8080100C_chquiz(actor, unk_0, 0x1A);
            func_80803B54_chquiz(actor, ASSET_1469_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_INTRO, 0x46);
            break;

        case 47:
            func_8080100C_chquiz(actor, unk_0, 0x1B);
            func_80803B54_chquiz(actor, ASSET_14D6_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_RULES, 0x46);
            break;

        case 48:
            func_8080100C_chquiz(actor, unk_0, 0x1C);
            func_80803B54_chquiz(actor, ASSET_14C2_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_INTRODUCE_MUMBO, 0x46);
            break;

        case 49:
            func_8080100C_chquiz(actor, unk_0, 0x1D);
            func_80803B54_chquiz(actor, ASSET_14C3_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_INTRODUCE_JAMJARS, 0x46);
            break;

        case 50:
            func_8080100C_chquiz(actor, unk_0, 0x1E);
            func_80803B54_chquiz(actor, ASSET_14C4_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_INTRODUCE_BANJO, 0x46);
            break;

        case 51:
            func_8080100C_chquiz(actor, unk_0, 0x1F);
            func_80803B54_chquiz(actor, ASSET_14C5_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_INTRODUCE_HUMBA, 0x46);
            break;

        case 52:
            func_8080100C_chquiz(actor, unk_0, 0x1B);
            func_80803B54_chquiz(
                actor, (f32) _gcstatusDll_entrypoint_17() == 0.0f ? ASSET_14C6_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_SCORE_GOAL : ASSET_14D9_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_TIME_GOAL, 0x46);
            break;

        case 53: {
            s32 text_id;
            s32 candidates[4];
            s32 candidate_count;

            func_8080100C_chquiz(actor, unk_0, 0x1A);
            if ((f32) _gcstatusDll_entrypoint_17() != 0.0f) {
                candidate_count = func_80801A54_chquiz(unk_0, candidates);
                if (candidate_count == 1) {
                    actor->unk6C_0 = candidates[0];
                    text_id = ASSET_1493_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_TIME_UP_WINNER;
                } else {
                    text_id = ASSET_1495_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_TIME_UP_DRAW;
                    actor->unk6C_0 = candidates[rand_iBounded(0, candidate_count)];
                }
            } else {
                actor->unk6C_0 = func_80801C08_chquiz(unk_0, _gcstatusDll_entrypoint_18());
                text_id = ASSET_1494_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_SCORE_REACHED;
            }
            func_80801758_chquiz(unk_0, actor->unk6C_0);
            func_80803B54_chquiz(actor, text_id, 0x46);
            func_800FC660(0x10);
            break;
        }

        case 54:
            func_8080100C_chquiz(actor, unk_0, 0x13);
            break;

        case 55:
            event_sendToActorsOfType(PROP_529_TOWER_OF_TRAGEDY_CONTESTANT, EVENT_87_QUIZ_ROUND_RESULT, actor->unk6C_0);
    }

    QUIZ_DATA(actor)->unk1C = state;
}

void func_808053BC_chquiz(Actor *actor)
{
    QuizMem *unk_0;

    unk_0 = actor_getAdditionalMem(actor, 0);
    func_8010A828(actor, 9);
    unk_0->unk98 = 0;
    _suquiz_entrypoint_0();
    func_80800C24_chquiz(actor);
}

void func_80805404_chquiz(Actor *actor)
{
    QuizMem *unk_0;
    s32 unk_1;
    s32 unk_2;

    unk_0 = actor_getAdditionalMem(actor, 0);
    switch (QUIZ_DATA(actor)->unk1C) {
        case 1:
            if (_capod_entrypoint_17(0.095f)) {
                func_80804170_chquiz(actor, 2);
            }
            break;
        case 0xB:
            func_80801794_chquiz(unk_0);
            break;
        case 0xC:
            if (func_808013E0_chquiz(actor, unk_0)) {
                func_80800CE8_chquiz(actor, &unk_2, &unk_1);
                _suquiz_entrypoint_19(0);
                _suquiz_entrypoint_22(&unk_0->cameraPosition[0], unk_0->cameraRotation);
                _suquiz_entrypoint_24(unk_2, unk_1);
            }
            func_80801794_chquiz(unk_0);
            break;
        case 0xD:
            if (_suquiz_entrypoint_4() == 2 && func_80016B54(0, 0) &&
                func_8080171C_chquiz(unk_0)) {
                func_80804170_chquiz(actor, 0x15);
            }
            if (func_80801600_chquiz(unk_0)) {
                func_80804170_chquiz(actor, 0x16);
            }
            func_80801794_chquiz(unk_0);
            break;
        case 0xE:
            if (func_80801600_chquiz(unk_0)) {
                func_80804170_chquiz(actor, 0x16);
            }
            func_80801794_chquiz(unk_0);
            break;
        case 0xF:
        case 0x10:
            if (_suquiz_entrypoint_4() == 2) {
                if (func_80016B54(0, 0)) {
                    func_80804170_chquiz(actor, 0x15);
                }
            } else if (!_suquiz_entrypoint_11(_suquiz_entrypoint_6()) &&
                       timer_reachedZero_dupe(&QUIZ_DATA(actor)->unk0)) {
                if (!actor->unk64_20) {
                    func_80800728_chquiz(actor, _suquiz_entrypoint_6());
                    actor->unk64_20 = 1;
                } else if (timer_reachedZero_dupe(&QUIZ_DATA(actor)->unk4)) {
                    func_8080085C_chquiz(actor);
                }
            }
            if (func_80801600_chquiz(unk_0)) {
                func_80804170_chquiz(actor, QUIZ_DATA(actor)->unk1C == 0x10 ? 0x14 : 0x13);
            }
            func_80801794_chquiz(unk_0);
            break;
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
            func_80801794_chquiz(unk_0);
            break;
        case 0x17:
        case 0x18:
            if (func_80101DDC(actor)) {
                func_80804170_chquiz(actor, 0x19);
            }
            func_80801794_chquiz(unk_0);
            break;
        case 0x19:
            func_80801794_chquiz(unk_0);
            break;
        case 0x1A:
            func_80801794_chquiz(unk_0);
            break;
        case 0x1B:
            if (func_808013E0_chquiz(actor, unk_0)) {
                func_80804170_chquiz(actor, 0x1C);
                func_80801794_chquiz(unk_0);
            }
            break;
        case 0x1D:
            if (actor->unk6C_0 != 2 && timer_reachedZero_dupe(&QUIZ_DATA(actor)->unk0)) {
                if (game_isReplayMinigame()) {
                    func_80804170_chquiz(actor, 0x2C);
                } else {
                    switch (_suquiz_entrypoint_4()) {
                        case 2:
                            break;
                        case 0:
                            func_80804170_chquiz(actor, 8);
                            break;
                        case 1:
                            func_80804170_chquiz(actor, flag_getValue(FLAG_586_DIALOG_CK_TOWER_OF_TRAGEDY_FINAL_ROUND) ? 0xA : 9);
                    }
                }
            }
            break;
        case 0x1E:
            if (func_80101DDC(actor)) {
                func_80804170_chquiz(actor, 0x1F);
            }
            break;
        case 0x23:
            if (timer_reachedZero_dupe(&QUIZ_DATA(actor)->unk0)) {
                func_80801C7C_chquiz(2);
                QUIZ_DATA(actor)->unk0 = 10000.0f;
            }
            break;
        case 0x24:
            if (func_808013E0_chquiz(actor, unk_0)) {
                func_80804170_chquiz(actor, 0x25);
            }
            break;
        case 0x36:
            if (func_808013E0_chquiz(actor, unk_0)) {
                func_80804170_chquiz(actor, 0x37);
            }
        case 0x37:
            break;
    }
    if (game_isMultiplayer()) {
        actor_getModel(actor->unk0);
    }
    _suquiz_entrypoint_1();
    func_80801170_chquiz(actor, unk_0);
    func_80800298_chquiz(actor);
    func_80803BFC_chquiz(actor);
    if (actor->unk70_3) {
        _suexpression_entrypoint_10(actor_getAdditionalMem(actor, 1), actor->unk0, 0);
    }
}

void func_80805878_chquiz(Actor *actor)
{
        if (actor->unk74_21) {
            func_80800FBC_chquiz(actor);
            func_808008D4_chquiz(actor);
            if (actor_getAdditionalMem(actor, 1))
                _suexpression_entrypoint_8(actor, 1);
            if (!_suquiz_entrypoint_17())
                _suquiz_entrypoint_2();
        }
    }

// Message handler of the quiz master actor.
s32 func_808058F0_chquiz(Actor *actor, s32 msg, s32 msg_arg)
{
    typedef struct {
        u16 local_0;
    } QuizCharacterEntry;

    QuizMem *quiz;
    s32 dialog_id;
    s32 i;
    s16 *arg_halves;

    quiz = actor_getAdditionalMem(actor, 0);
    // msg_arg carries two packed s16 values.
    arg_halves = (s16 *) &msg_arg;

    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            func_80800F34_chquiz(actor, quiz);

            switch (_suquiz_entrypoint_3()) {
                case 5:
                    if (_suquiz_entrypoint_5()) {
                        if (_suquiz_entrypoint_6() == 8) {
                            func_80804170_chquiz(actor, 0x15);
                            return 1;
                        }

                        event_sendToActorsOfType(PROP_529_TOWER_OF_TRAGEDY_CONTESTANT, EVENT_89_QUIZ_RESTORE_BUZZED, 0);

                        func_808016F8_chquiz(quiz, 1, _suquiz_entrypoint_8(1));

                        func_80804170_chquiz(actor, 0xF);
                    } else {
                        func_80804170_chquiz(actor, 0xD);
                        _suquiz_entrypoint_19(1);
                    }

                    return 1;
                case 0:
                    if (game_isReplayMinigame()) {
                        switch (gameState_getReplayId()) {
                            case 0x74:
                                func_80804170_chquiz(actor, 0x26);
                                break;
                            case 0x75:
                                func_80804170_chquiz(actor, 0x27);
                                break;
                            case 0x76:
                                func_80804170_chquiz(actor, 0x28);
                        }
                        return 1;
                    }

                    if (game_isMultiplayer()) {
                        func_80804170_chquiz(actor, 0x2E);
                    } else {
                        func_80804170_chquiz(actor, 1);
                    }
                    return 1;

                case 1:
                    func_80804170_chquiz(actor, 7);
                    return 1;

                case 2:
                    func_80804170_chquiz(actor, 8);
                    return 1;

                case 3:
                    func_80804170_chquiz(actor, 0xA);
            }
            return 1;

        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            switch (arg_halves[0]) {
                case ASSET_148B_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_1_END_MINGELLA_OUT:
                case ASSET_148C_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_1_END_BANJO_OUT:
                case ASSET_148D_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_1_END_BLOBBELDA_OUT:
                    return func_80801B7C_chquiz(quiz);

                case ASSET_14C6_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_SCORE_GOAL:
                    return _gcstatusDll_entrypoint_18();

                case ASSET_14D9_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_TIME_GOAL:
                    return _gcstatusDll_entrypoint_17();
                case ASSET_1493_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_TIME_UP_WINNER:
                    if (((s16 *) &msg_arg)[1] != 0) {
                        return func_80801784_chquiz(quiz, actor->unk6C_0);
                    }

                    return _gcstatusDll_entrypoint_17();

                case ASSET_1494_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_SCORE_REACHED:
                    return _gcstatusDll_entrypoint_18();
            }
            return 0;

        case EVENT_2F_ACTOR_DIALOG_EVENT:
            switch (arg_halves[1]) {
                case 1:
                    func_80804170_chquiz(actor, 0x1E);
                    return 1;

                case 2:
                    func_8080100C_chquiz(actor, quiz, 0x15);
                    return 1;

                case 3:
                    func_8080100C_chquiz(actor, quiz, 0x16);
                    return 1;

                case 4:
                    func_8080100C_chquiz(actor, quiz, 0x17);
                    return 1;

                case 5:
                    func_8080100C_chquiz(actor, quiz, 0x18);
                    return 1;

                case 6:
                    func_80804170_chquiz(actor, 0x20);
                    return 1;

                case 7:
                    event_sendToActorsOfType(PROP_52E_TOWER_OF_TRAGEDY_APPLAUSE_SIGN, EVENT_8C_QUIZ_APPLAUSE, 1);
                    event_sendToActorsOfType(PROP_529_TOWER_OF_TRAGEDY_CONTESTANT, EVENT_8B_QUIZ_CONTESTANT_HAPPY, 0);
                    return 1;

                case 8:
                    event_sendToActorsOfType(PROP_52E_TOWER_OF_TRAGEDY_APPLAUSE_SIGN, EVENT_8C_QUIZ_APPLAUSE, 2);
                    event_sendToActorsOfType(PROP_529_TOWER_OF_TRAGEDY_CONTESTANT, EVENT_8B_QUIZ_CONTESTANT_HAPPY, 2);
                    return 1;

                case 9:
                    event_sendToActorsOfType(PROP_52E_TOWER_OF_TRAGEDY_APPLAUSE_SIGN, EVENT_8C_QUIZ_APPLAUSE, 1);
                    event_sendToActorsOfType(PROP_529_TOWER_OF_TRAGEDY_CONTESTANT, EVENT_8B_QUIZ_CONTESTANT_HAPPY, 1);
                    return 1;

                case 10:
                    event_sendToActorsOfType(PROP_52E_TOWER_OF_TRAGEDY_APPLAUSE_SIGN, EVENT_8C_QUIZ_APPLAUSE, 3);
                    event_sendToActorsOfType(PROP_529_TOWER_OF_TRAGEDY_CONTESTANT, EVENT_8B_QUIZ_CONTESTANT_HAPPY, 3);
                    return 1;

                case 11:
                    event_sendToActorsOfType(PROP_52E_TOWER_OF_TRAGEDY_APPLAUSE_SIGN, EVENT_8C_QUIZ_APPLAUSE, 4);
                    event_sendToActorsOfType(PROP_529_TOWER_OF_TRAGEDY_CONTESTANT, EVENT_8B_QUIZ_CONTESTANT_HAPPY, 4);
                    return 1;

                case 12:
                    event_sendToActorsOfType(PROP_52E_TOWER_OF_TRAGEDY_APPLAUSE_SIGN, EVENT_8C_QUIZ_APPLAUSE, 5);
                    event_sendToActorsOfType(PROP_529_TOWER_OF_TRAGEDY_CONTESTANT, EVENT_8B_QUIZ_CONTESTANT_HAPPY, 5);
                    return 1;

                case 13:
                    event_sendToActorsOfType(PROP_52E_TOWER_OF_TRAGEDY_APPLAUSE_SIGN, EVENT_8C_QUIZ_APPLAUSE, 6);
                    event_sendToActorsOfType(PROP_529_TOWER_OF_TRAGEDY_CONTESTANT, EVENT_8B_QUIZ_CONTESTANT_HAPPY, 6);
                    return 1;
            }

            return 0;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            switch (arg_halves[0]) {
                case ASSET_1461_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_RULES:
                    func_80801470_chquiz(actor, quiz);
                case ASSET_1460_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_INTRO:
                case ASSET_1463_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_INTRODUCE_MINGELLA:
                case ASSET_1465_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_INTRODUCE_BLOBBELDA:
                    func_80804170_chquiz(actor, QUIZ_DATA(actor)->unk1C + 1);
                    return 1;

                case ASSET_1464_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_INTRODUCE_BANJO:
                    func_808014F8_chquiz(0, 1);
                    func_80804170_chquiz(actor, 7);
                    return 1;

                case ASSET_1466_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_1:
                case ASSET_146A_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_1_RETRY:
                    _suquiz_entrypoint_23();
                    func_80804170_chquiz(actor, 0xB);
                    return 1;

                case ASSET_1467_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_2:
                case ASSET_146B_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_2_RETRY:
                    _suquiz_entrypoint_23();
                    func_80804170_chquiz(actor, 0xB);
                    return 1;

                case ASSET_1468_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND:
                case ASSET_146C_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_RETRY:
                    _suquiz_entrypoint_23();
                    func_80804170_chquiz(actor, 0xB);
                    return 1;

                case ASSET_1479_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ANSWER_WRONG_1:
                case ASSET_147A_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ANSWER_WRONG_2:
                case ASSET_147B_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ANSWER_WRONG_3:
                case ASSET_147C_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ANSWER_WRONG_4:
                case ASSET_147D_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ANSWER_WRONG_5:
                case ASSET_147E_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ANSWER_WRONG_6:
                    func_80804170_chquiz(actor, 0xE);
                    return 1;

                case ASSET_147F_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_WRONG_1:
                case ASSET_1480_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_WRONG_2:
                case ASSET_1481_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_WRONG_3:
                case ASSET_1482_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_WRONG_4:
                case ASSET_1483_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_WRONG_5:
                case ASSET_1484_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_WRONG_6:
                    func_80804170_chquiz(actor, 0xB);
                    return 1;

                case ASSET_1473_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ANSWER_CORRECT_1:
                case ASSET_1474_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ANSWER_CORRECT_2:
                case ASSET_1475_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ANSWER_CORRECT_3:
                case ASSET_1476_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ANSWER_CORRECT_4:
                case ASSET_1477_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ANSWER_CORRECT_5:
                case ASSET_1478_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ANSWER_CORRECT_6:
                    func_80804170_chquiz(actor, 0xB);
                    return 1;

                case ASSET_14A4_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_CORRECT_1:
                case ASSET_14A5_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_CORRECT_2:
                case ASSET_14A6_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_CORRECT_3:
                case ASSET_14A7_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_CORRECT_4:
                case ASSET_14A8_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_CORRECT_5:
                case ASSET_14A9_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_CORRECT_6:
                    func_80804170_chquiz(actor, 0xB);
                    return 1;

                case ASSET_146D_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_NO_BUZZ_1:
                case ASSET_146E_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_NO_BUZZ_2:
                case ASSET_146F_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_NO_BUZZ_3:
                case ASSET_1470_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_NO_BUZZ_4:
                case ASSET_1471_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_NO_BUZZ_5:
                case ASSET_1472_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_NO_BUZZ_6:
                    func_80804170_chquiz(actor, 0xB);
                    return 1;

                case ASSET_14BC_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_NO_BUZZ_1:
                case ASSET_14BD_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_NO_BUZZ_2:
                case ASSET_14BE_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_NO_BUZZ_3:
                case ASSET_14BF_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_NO_BUZZ_4:
                case ASSET_14C0_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_NO_BUZZ_5:
                case ASSET_14C1_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_NO_BUZZ_6:
                    func_80804170_chquiz(actor, 0xB);
                    return 1;

                case ASSET_14A1_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SCENE_QUESTION_1:
                case ASSET_14A2_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SCENE_QUESTION_2:
                case ASSET_14A3_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SCENE_QUESTION_3:
                    func_80804170_chquiz(actor, 0xC);
                    return 1;

                case ASSET_14AA_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_NO_ANSWER_1:
                case ASSET_14AB_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_NO_ANSWER_2:
                case ASSET_14AC_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_NO_ANSWER_3:
                case ASSET_14AD_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_NO_ANSWER_4:
                case ASSET_14AE_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_NO_ANSWER_5:
                case ASSET_14AF_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_NO_ANSWER_6:
                    func_80804170_chquiz(actor, 0xE);
                    return 1;

                case ASSET_14DA_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_NO_ANSWER_1:
                case ASSET_14DB_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_NO_ANSWER_2:
                case ASSET_14DC_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_NO_ANSWER_3:
                case ASSET_14DD_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_NO_ANSWER_4:
                case ASSET_14DE_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_NO_ANSWER_5:
                case ASSET_14DF_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_SECOND_GUESS_NO_ANSWER_6:
                    func_80804170_chquiz(actor, 0xB);
                    return 1;

                case ASSET_14B0_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_NO_ANSWER_1:
                case ASSET_14B1_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_NO_ANSWER_2:
                case ASSET_14B2_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_NO_ANSWER_3:
                case ASSET_14B3_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_NO_ANSWER_4:
                case ASSET_14B4_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_NO_ANSWER_5:
                case ASSET_14B5_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_NO_ANSWER_6:
                    func_80804170_chquiz(actor, 0xB);
                    return 1;

                case ASSET_148B_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_1_END_MINGELLA_OUT:
                case ASSET_148C_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_1_END_BANJO_OUT:
                case ASSET_148D_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_1_END_BLOBBELDA_OUT:
                case ASSET_148E_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_2_END_MINGELLA_OUT:
                case ASSET_148F_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_2_END_BANJO_OUT:
                case ASSET_1490_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_2_END_BLOBBELDA_OUT:
                case ASSET_1491_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_LOSE:
                    func_80804170_chquiz(actor, 0x1B);
                    return 1;

                case ASSET_1462_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_RULES:
                    func_80804170_chquiz(actor, 0xA);
                    return 1;

                case ASSET_149A_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_PASS_1:
                case ASSET_149B_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_PASS_2:
                case ASSET_149C_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_PASS_3:
                case ASSET_149D_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_PASS_4:
                case ASSET_149E_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_PASS_5:
                case ASSET_149F_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_PASS_6:
                    func_80804170_chquiz(actor, 0xB);
                    return 1;

                case ASSET_1485_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_ANSWER_WRONG_1:
                case ASSET_1486_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_ANSWER_WRONG_2:
                case ASSET_1487_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_ANSWER_WRONG_3:
                case ASSET_1488_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_ANSWER_WRONG_4:
                case ASSET_1489_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_ANSWER_WRONG_5:
                case ASSET_148A_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_FINAL_ROUND_ANSWER_WRONG_6:
                    func_80804170_chquiz(actor, 0xB);
                    return 1;

                case ASSET_14C7_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_1_END_DRAW:
                case ASSET_14C8_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_ROUND_2_END_DRAW:
                    switch (actor->unk6C_0) {
                        case 0:
                            func_80803B54_chquiz(actor, ASSET_14C9_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_DRAW_LOSER_MINGELLA, 0x46);
                            break;
                        case 1:
                            func_80803B54_chquiz(actor, ASSET_14CA_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_DRAW_LOSER_BLOBBELDA, 0x46);
                            break;
                        case 2:
                            func_80803B54_chquiz(actor, ASSET_14CB_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_DRAW_LOSER_BANJO, 0x46);
                    }
                    return 1;

                case ASSET_14C9_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_DRAW_LOSER_MINGELLA:
                case ASSET_14CA_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_DRAW_LOSER_BLOBBELDA:
                case ASSET_14CB_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_DRAW_LOSER_BANJO:
                    func_80804170_chquiz(actor, 0x1B);
                    return 1;

                case ASSET_14CC_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_REPLAY_ROUND_1_INTRO:
                    if (arg_halves[1] != 0) {
                        func_80804170_chquiz(actor, 3);
                    } else {
                        func_80804170_chquiz(actor, 0x29);
                    }
                    return 1;

                case ASSET_14CD_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_REPLAY_ROUND_2_INTRO:
                    if (arg_halves[1] != 0) {
                        func_80803B54_chquiz(actor, ASSET_14D1_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_REPLAY_ROUND_2_RULES, 0x46);
                    } else {
                        func_80804170_chquiz(actor, 0x2A);
                    }
                    return 1;

                case ASSET_14CE_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_REPLAY_FINAL_ROUND_INTRO:
                    if (arg_halves[1] != 0) {
                        func_80803B54_chquiz(actor, ASSET_14D2_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_REPLAY_FINAL_ROUND_RULES, 0x46);
                    } else {
                        func_80804170_chquiz(actor, 0x2B);
                    }
                    return 1;

                case ASSET_14D1_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_REPLAY_ROUND_2_RULES:
                    func_80804170_chquiz(actor, 0x2A);
                    return 1;

                case ASSET_14D2_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_REPLAY_FINAL_ROUND_RULES:
                    func_80804170_chquiz(actor, 0x2B);
                    return 1;

                case ASSET_14D3_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_REPLAY_ROUND_1_START:
                case ASSET_14D4_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_REPLAY_ROUND_2_START:
                case ASSET_14D5_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_REPLAY_FINAL_ROUND_START:
                    _suquiz_entrypoint_23();
                    func_80804170_chquiz(actor, 0xB);
                    return 1;
                case ASSET_14CF_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_REPLAY_WIN:
                case ASSET_14D0_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_REPLAY_LOSE:
                    if (arg_halves[1] != 0) {
                        _gcfrontend_entrypoint_11();
                    } else {
                        _gcfrontend_entrypoint_10();
                    }
                    return 1;

                case ASSET_1469_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_INTRO:
                    if (arg_halves[1] != 0) {
                        func_80804170_chquiz(actor, 0x2F);
                    } else {
                        func_80804170_chquiz(actor, 0x34);
                    }
                    return 1;

                case ASSET_14C2_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_INTRODUCE_MUMBO:
                case ASSET_14C3_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_INTRODUCE_JAMJARS:
                case ASSET_14C4_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_INTRODUCE_BANJO:
                case ASSET_14C5_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_INTRODUCE_HUMBA:
                case ASSET_14D6_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_RULES:
                    func_80804170_chquiz(actor, QUIZ_DATA(actor)->unk1C + 1);
                    return 1;

                case ASSET_14C6_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_SCORE_GOAL:
                case ASSET_14D9_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_TIME_GOAL:
                    _suquiz_entrypoint_23();
                    func_80804170_chquiz(actor, 0xB);
                    return 1;

                case ASSET_1496_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_WINNER_BANJO:
                case ASSET_1497_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_WINNER_JAMJARS:
                case ASSET_1498_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_WINNER_MUMBO:
                case ASSET_1499_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_WINNER_WUMBA:
                    func_80804170_chquiz(actor, 0x36);
                    return 1;

                case ASSET_1493_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_TIME_UP_WINNER:
                case ASSET_1494_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_SCORE_REACHED:
                case ASSET_1495_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_TIME_UP_DRAW:
                    switch (actor->unk6C_0) {
                        case 3:
                            dialog_id = ASSET_1498_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_WINNER_MUMBO;
                            break;
                        case 4:
                            dialog_id = ASSET_1497_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_WINNER_JAMJARS;
                            break;
                        case 5:
                            dialog_id = ASSET_1496_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_WINNER_BANJO;
                            break;
                        case 6:
                            dialog_id = ASSET_1499_DIALOG_GRUNTY_TOWER_OF_TRAGEDY_MULTIPLAYER_WINNER_WUMBA;
                            break;
                    }
                    func_80803B54_chquiz(actor, dialog_id, 0x46);
                    return 1;

                case ASSET_14A0_DIALOG_BANJO_CK_TOWER_OF_TRAGEDY_WON:
                    func_80804170_chquiz(actor, 0x23);
                    return 1;
            }
            return 1;

        case EVENT_0B_CAMERA_PATH_ENDED:
            func_80801470_chquiz(actor, quiz);

            if (msg_arg == 0x13) {
                func_80804170_chquiz(actor, 0x22);
            } else if (msg_arg == 0x15) {
                func_80804170_chquiz(actor, 0x24);
            }

            return 4;

        case EVENT_20_OPTION_MENU_CALLBACK:
            func_808005C0_chquiz(actor, arg_halves[0], arg_halves[1]);
            return 1;

        case EVENT_83_QUIZ_BUZZED:
            if (QUIZ_DATA(actor)->unk1C == 0xD ||
                QUIZ_DATA(actor)->unk1C == 0xE) {
                func_80804170_chquiz(actor,
                                     QUIZ_DATA(actor)->unk1C == 0xD ? 0xF : 0x10);
                return 1;
            }

            return 0;

        case EVENT_88_QUIZ_PUNISHMENT_ENDED:
            if (game_isReplayMinigame() && (actor->unk6C_0 == 2)) {
                func_80804170_chquiz(actor, 0x2D);
                return 1;
            }

            if (game_isMultiplayer()) {
                if (QUIZ_DATA(actor)->unk1C != 0x38) {

                    for (i = 3; i < 7; i++) {
                        func_800AA20C(i - 3, func_80801784_chquiz(quiz, i));

                    }

                    _gcfrontend_entrypoint_10();
                    QUIZ_DATA(actor)->unk1C = 0x38;
                }

            } else {
                func_80804170_chquiz(actor, 0x1D);
            }
            return 1;

        case EVENT_6C_QUIZ_PUNISHMENT_STARTED:
            if (!game_isMultiplayer() && flag_getValue(FLAG2_6B6_TOWER_OF_TRAGEDY_QUIZ_ACTIVE)) {
                func_80801058_chquiz(actor, quiz, 0.5f, 0,
                                     func_80801544_chquiz(actor->unk6C_0), 1);
            }

            return 1;

        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(actor);

            switch (D_80807524_chquiz[actor->unk70_10].anim_index) {
                case ASSET_4C2_ANIM_TOWER_OF_TRAGEDY_GRUNTY_IDLE:
                case ASSET_4C3_ANIM_TOWER_OF_TRAGEDY_GRUNTY_ANSWER_CORRECT:
                case ASSET_4C4_ANIM_TOWER_OF_TRAGEDY_GRUNTY_ANSWER_WRONG:
                    modelRender_setAppendageVisibility(3, 1);
                    break;

                case ASSET_4C5_ANIM_TOWER_OF_TRAGEDY_GRUNTY_UNKNOWN:
                case ASSET_4C6_ANIM_TOWER_OF_TRAGEDY_GRUNTY_UNKNOWN:
                case ASSET_4C7_ANIM_TOWER_OF_TRAGEDY_GRUNTY_UNKNOWN:
                    modelRender_setAppendageVisibility(3, 0);
            }

            return 1;

        case EVENT_29_MODEL_LOADED:
            _suexpression_entrypoint_7(actor, 1, 0x4D);
            return 1;

        case EVENT_2A_MODEL_UNLOADED:
            _suexpression_entrypoint_8(actor, 1);
            return 1;

        case EVENT_32_PLAYER_GOTO_DONE:
            func_800F82D4(character_getActiveIndex(), 2);
            return 1;
    }

    return 0;
}

void func_808064F4_chquiz(Actor *actor, GraphicsBuffers *gfx)
{
        if (func_800EB854() == 0) {
            actor_drawWithPreDrawEvent(actor, gfx);
        } else {
            func_808002F0_chquiz(actor, gfx);
        }
    }

ActorData* chquiz_entrypoint_4(void)
{
    return &D_80807684_chquiz;
}
