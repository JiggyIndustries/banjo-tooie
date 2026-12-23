#ifndef __CORE2_CHARACTER_H__
#define __CORE2_CHARACTER_H__

#include "maps.h"
#include "core2/pitch.h"
#include "pl/camera.h"
#include "ba/model.h"
#include "core2/climb.h"
#include "ba/playerstate.h"
#include "player.h"
#include "vector.h"
#include "ba/yaw.h"
#include "transformations.h"
#include "core2/1E82660.h"
#include "core2/playerutils.h"
#include "ba/stepfx.h"
#include "core2/health.h"
#include "core2/time.h"
#include "ba/playerapi.h"
#include "ba/activeplayer.h"
#include "core2/ml.h"
#include "core2/bs/player_spawn.h"
#include "ba/stepfx.h"
#include "core2/actorevent.h"
#include "ba/groundprobe.h"
#include "ba/playerposition.h"
#include "ba/interrupt.h"
#include "ba/bounds.h"
#include "ba/marker.h"
#include "core2/bs/statemachine.h"
#include "ba/iFrame.h"
#include "core2/bs/storedState.h"
#include "core2/bs/list.h"
#include "core2/gameloop.h"
#include "ba/enablemask.h"
#include "ba/hitbox.h"
#include "core2/transformation.h"
#include "ba/motor.h"
#include "ba/shoes.h"
#include "ba/anim.h"
#include "ba/key.h"
#include "ba/stick.h"
#include "ba/drone.h"
#include "ba/cough.h"
#include "ba/invisible.h"
#include "ba/hold.h"
#include "bs/babykaz.h"
#include "ba/snowball.h"
#include "pl/su.h"
#include "ba/data.h"

#include "su/restart.h"
#include "gl/cutDll.h"

#include <ultra64.h>

#include "core2/bs/player_spawn.h"

struct CollisionTri;

struct Unk8010FB34;

typedef enum
{
	ALLOW_TREXLARGE = 1 << (TRANSFORM_13_T_REX_LARGE - 1),
	ALLOW_TREXSMALL = 1 << (TRANSFORM_12_T_REX_SMALL - 1),
	ALLOW_CLOCKWORK = 1 << (TRANSFORM_11_CLOCKWORK - 1),
	ALLOW_VAN = 1 << (TRANSFORM_10_VAN - 1),
	ALLOW_DETONATOR = 1 << (TRANSFORM_F_DETONATOR - 1),
	ALLOW_GOLDENGOLIATH = 1 << (TRANSFORM_E_GOLDEN_GOLIATH - 1),
	ALLOW_MUMBO = 1 << (TRANSFORM_D_MUMBO - 1),
	ALLOW_SUB = 1 << (TRANSFORM_C_SUB - 1),
	ALLOW_KAZOOIE = 1 << (TRANSFORM_B_KAZOOIE - 1),
	ALLOW_BANJO = 1 << (TRANSFORM_A_BANJO - 1),
	ALLOW_FIRSTPERSON = 1 << (TRANSFORM_9_FIRST_PERSON - 1),
	ALLOW_STONY = 1 << (TRANSFORM_8_STONY - 1),
	ALLOW_WASHINGMACHINE = 1 << (TRANSFORM_7_WASHING_MACHINE - 1),
	ALLOW_BEE = 1 << (TRANSFORM_6_BEE - 1),
	ALLOW_SNOWBALL = 1 << (TRANSFORM_2_SNOWBALL - 1),
	ALLOW_BK = 1 << (TRANSFORM_1_BK - 1)
}AllowedTransformation;
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 pad3;
    f32 unk4[3];
    f32 unk10[3];
    u8 unk1C;
    u8 unk1D;
    u8 pad1E[2];
    u8 unk20;
    u8 unk21;
    s16 unk22;
    f32 unk24[3];
    f32 unk30[3];
} unkStruct800F88A0;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[0x3A];
} UnkStruct800F8AA4;
typedef struct {
    u8 unk0;
    u8 pad1[0x21];
    s16 unk22;
    u8 pad24[0x18];
} unkStruct800F8F3C;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
} unkStructD_80135520;

typedef enum
{
    SPLIT_STATE_INVALID = 0,
    SPLIT_STATE_NOTSPLIT = 1,
    SPLIT_STATE_SPLIT = 2,
    SPLIT_STATE_TALON_TORPEDO = 3
}SPLITUP_STATUS;

typedef struct {
    u8 splitStatus;
    u8 unk1;
    u8 unk2;
    u8 pad3;
    u8 unk4;
    u8 unk5;
    f32 unk8[3];
    f32 unk14;
    f32 unk18[3];
    s32 unk24;
} unkStructD_801354F8;

typedef struct {
    PlayerState* unk0[8];
    u8 unk20[8];
    PlayerState* unk28[2];
    u8 pad30[0x48 - 0x30];
    u8 unk48;
    u8 unk49;
    u8 unk4A;
    u32 unk4C;
    s16 unk50;
    s16 unk52;
} Unk80135490;

void func_800F48BC(s32, f32*);
void func_800F4950(s32, Unk80132ED0 *, void (*)(Unk80132ED0 *, s32, u32, s32));
void func_800F497C(s32);
void func_800F49A8(s32, s32);
void func_800F49D4(s32 arg0, s32 (*arg1)(), Unk80132ED0 *arg2);
void func_800F4A00(s32, s32);
void func_800F4A2C(s32, f32*);
void func_800F4A58(s32,void *,f32);
void func_800F4A8C(s32, f32*, f32);
void func_800F4AC0(s32, f32*, f32);
void func_800F4AF4(s32, s32);
void func_800F4B20(s32);
s32 func_800F4B4C(s32);
s32 func_800F4B8C(u32, u32, s32);
s32 func_800F4BB8(u32, u32, s32);
s32 func_800F4BE4(s32);
s32 func_800F4C24(s32);
void func_800F4CC0(s32);
void func_800F4CEC(s32, u32);
s32 func_800F4D18(s32 arg0, f32 *arg1, f32 *arg2);
void character_affectCurrentHealth(s32, s32);
void func_800F4D74(s32, f32 *, f32, f32, f32);
s32 func_800F4E5C(s32, f32*, f32*, f32 *, f32 *);
s32 func_800F4EC8(s32, f32*, f32, f32, f32);
s32 func_800F4F34(s32, f32*, f32, f32);
void func_800F4F98(s32, Unk80132ED0 *);
void func_800F4FC4(void);
void character_drawAll(GraphicsBuffers *);
void func_800F50D0(GraphicsBuffers *);
void func_800F5184(void);
void func_800F51A8(void);
void func_800F51CC(void);
void func_800F51F0(s32, f32 *, f32 *);
void func_800F521C(s32, s32);
s32 func_800F52B8(s32, Unk80132ED0 *);
s32 func_800F52E4(s32, Unk80132ED0 *);
AnimCtrl* func_800F5378(s32);
PlayerState* character_getPlayerState(s32 arg0);
PlayerState* character_getPlayerStateBounded(s32 arg0);
TransformationId character_getTransform(s32);
s32 character_getTransformBit(s32);
void character_getPoleBottom(s32, f32*);
f32 character_statetimer_get(s32, s32);
void func_800F551C(s32, f32 *, f32 *, f32 *);
//Get the character control index
u32 character_getActiveIndex(void);
s32 character_getControllerIndex(s32);
f32 character_getModelScale(s32);
s32 character_getCurrentHealth(s32);
s32 character_getMaxHealth(s32);
Unk80132ED0* character_getFloorMarker(s32);
s32 character_getFloorProperties(s32);
f32 character_getGroundHeight(s32);
void func_800F5680(s32, f32[3]);
s32 func_800F56AC(s32);
Unk80132ED0* character_getHeldMarker(s32 arg0);
u32 character_getHeldProp(s32);
f32 func_800F5794(s32, f32*, s32);
s32 func_800F57C0(s32);
f32 func_800F57F0(s32, f32*);
s32 func_800F581C(s32);
void func_800F586C(s32, f32*, f32*);
void func_800F58A0(s32);
s32 character_getMaxCharacters(void);
void character_getCoords(s32, f32[3]);
void func_800F5A2C(s32, s32, f32[3]);
void character_getCoords3s(s32, s32[3]);
f32 func_800F5AE0(s32);
s32 func_800F5B0C(s32);
void character_getRotation(s32, f32*);
f32 func_800F5BC4(s32, f32*);
f32 func_800F5BF0(s32, f32*);
f32 func_800F5C44(s32);
s32 func_800F5C94(s32);
f32 character_bastickGetAngle(s32);
f32 character_bastickGetDistance(s32);
void func_800F5D44(s32, f32*);
void character_get_velocity_vec3f(s32, f32*);
void func_800F5D9C(s32, f32*);
void character_getIdealRotation(s32, Vec3f*);
struct CollisionTri *func_800F5E50(s32);
f32 func_800F5E7C(s32);
s32 func_800F5ECC(s32);
struct Unk8010FB34 *character_getCamera(s32);
f32 character_getYaw(u32);
f32 character_getYawIdeal(s32);
f32 character_getCoordVertical(s32);
s32 func_800F5FA8(s32);
s32 func_800F5FE0(s32);
void func_800F6018(s32);
void func_800F608C(s32, s32);
s32 character_createNew(s32);
void character_incrementInventByProp(s32, PropId);
void func_800F63B4(s32, PropId);
void character_showInventByProp(s32, u32);
s32 character_getInventByProp(s32, u32);
s32 func_800F6438(u32);
s32 func_800F6478(s32);
s32 character_includedInTransformMask(s32 characterIndex, AllowedTransformation transformationType);
s32 func_800F64DC(s32);
s32 func_800F651C(u32);
s32 character_inClimbingState(s32);
s32 func_800F66BC(s32, f32*, f32);
s32 func_800F65D0(s32);
s32 func_800F6634(s32);
int func_800F6640(s32);
s32 func_800F66F0(u32);
int func_800F6720(s32);
int func_800F6774(u32);
s32 func_800F67EC(s32);
s32 func_800F682C(s32);
//Does the character match the given transformation type
s32 func_800F68B8(s32);
s32 func_800F690C(s32);
s32 func_800F693C(s32);
int func_800F6968(s32);
int func_800F69E8(s32);
s32 func_800F6A38(s32);
int func_800F6AA4(s32);
u8 func_800F6B34(void);
s32 func_800F6B40(s32);
int func_800F6B94(s32);
s32 character_existsAtIndex(s32);
s32 func_800F6C1C(s32 arg0);
s32 character_isStable(s32);
s32 character_inLedgeState(s32);
s32 func_800F6CC8(u32);
s32 func_800F6D24(s32);
s32 character_inBanSackState(s32);
s32 func_800F6DE0(f32*);
s32 func_800F6E00(s32);
s32 character_inBanShackState(s32);
u8 func_800F6E80(s32);
s32 func_800F6F00(s32);
s32 character_inStiltState(s32);
s32 func_800F7058(s32);
s32 character_inTaxiState(u32);
s32 func_800F70EC(s32);
s32 func_800F7150(s32);
s32 func_800F7180(s32);
s32 func_800F71D4(u32);
s32 func_800F7200(s32 arg0, f32 *arg1, f32 arg2, PropId arg3, Actor **arg4);
int func_800F72DC(u32);
void func_800F732C(void);
void func_800F7364(s32);
void func_800F739C(s32, s32);
void func_800F73C4(s32);
void func_800F759C(s32);
void func_800F7620(s32, f32, f32, f32);
void func_800F7664(u32, s32, s32);
s32 func_800F76B0(s32, s32, Unk80132ED0*);
s32 func_800F7700(u32, s32, f32*);
s32 func_800F7750(s32, f32[3], f32, f32, s32);
void func_800F77E8(u32, f32[3]);
void func_800F7814(s32, f32[3]);
s32 func_800F7844(s32, f32 *, f32, f32);
s32 func_800F7874(s32, Unk80132ED0*, f32[3]);
void func_800F78C8(s32, s32);
//The moving object is moved towards/away from the target
s32 func_800F78EC(s32 moving, f32* target, f32 verticalSpeed, f32 horizontalSpeed);
void func_800F796C(s32, s32);
s32 func_800F798C(s32 arg0, s32 arg1, s32 arg2);
s32 func_800F79DC(s32, s32, Unk80132ED0*);
s32 func_800F7A2C(s32, s32, f32*);
s32 func_800F7A7C(s32, s32, s32, s32, f32*);
s32 func_800F7B1C(s32, f32*, f32, f32);
s32 func_800F7B9C(s32, u32);
s32 func_800F7BC8(s32, s32, Unk80132ED0*);
s32 func_800F7C0C(s32, s32, f32);
s32 func_800F7C58(s32 arg0, s32 arg1, s32 arg2);
void func_800F7C9C(u32, s32, s32, s32);
s32 func_800F7CF4(s32, s32, f32*);
s32 func_800F7D38(s32, s32, f32*, f32);
s32 func_800F7D90(s32, s32, f32*, s32);
s32 func_800F7DE8(s32, Unk80132ED0 *, s32);
s32 func_800F7E3C(s32, s32);
void func_800F7E64(s32, TransformationId);
void func_800F7E9C(s32, s32);
void character_statetimer_set(s32, s32, f32);
void character_startLadderClimb(s32, f32*, f32*, f32, s32, s32, f32);
void character_startPoleClimb(u32, f32*, f32*, f32, s32, s32);
void func_800F7F98(u32, s32);
int func_800F8004(s32);
int func_800F8088(s32);
void func_800F80D8(u32);
void func_800F80E4(s32, u32);
void func_800F8128(s32);
void func_800F8150(s32, s32);
void func_800F817C(s32, s32);
void func_800F81A8(s32, s32);
void func_800F8200(s32, s32);
void func_800F822C(s32, f32, f32);
void func_800F8268(s32, s32, s32);
void func_800F8294(s32, f32*);
void func_800F82C0(s32);
void func_800F82D4(s32, s32);
void func_800F8300(s32, s32, f32*);
void character_setRotation(s32, f32*);
void func_800F83B8(s32, f32 *);
void func_800F8418(s32, f32*);
void character_setIdealRotation(s32, f32*);
void func_800F84FC(void);
void func_800F86C4(s32, TransformationId);
s32 func_800F8730(s32, s32);
s32 func_800F87A4(s32);
void func_800F8804(s32, f32*);
void func_800F8850(void);
u8 func_800F8874(s32);
unkStruct800F88A0* transform_getMultiChar(s32);
s32 bs_multiCharSetData(unkStruct800F88A0*, s32);
s32 func_800F8B64(void);
u8 func_800F8B70(void);
u8 func_800F8B7C(void);
SPLITUP_STATUS bs_getSplitStatus(void);
void func_800F8B94(void);
s32 func_800F89BC(void);
s32 bs_getSoloSpawnPos(s32, f32*);
f32 func_800F8A50(void);
MapId transform_multiCharGetMap(s32);
u8 func_800F8A80(s32);
u8 func_800F8AA4(void);
void func_800F8D50(s32, s32);
void func_800F8D80(s32, unkStruct800F88A0*);
s32 func_800F8DA8(s32);
void func_800F8DD8(void);
void bs_multiCharSetup(void);
void bs_multiCharErase(s32);
void func_800F8EBC(s32);
void bs_multiCharCreate(s32);
void func_800F8F3C(void);
void func_800F9070(s32, s32);
void bs_setSoloSpawnPos(s32, f32*);
void func_800F90EC(f32);
void func_800F90F8(s32);
void func_800F9104(s32);
void func_800F9110(s32);
void bs_setSplitStatus(s32);
void func_800F9178(void);
s32 func_800F9184(void);
// Might take in a PlayerState *
void func_800F9198(void);
s32 func_800F9214(s32);
TransformationId func_800F929C(void);
void bs_getActiveCharAndTransform(s32*, enum transform_e *);
void func_800F9488(s32);
s32 func_800F99E8(void);
s32 func_800F99FC(void);
void func_800F9A24(void);
void func_800F9A44(void);
void func_800F9A6C(void);
void func_800F9ADC(void);
void func_800F9AFC(void);
void func_800F9B54(void);
void func_800F9BA4(void);
void func_800F9BC4(void);
void func_800F9C38(void);
void func_800F9C6C(void);

#endif // __CORE2_CHARACTER_H__
