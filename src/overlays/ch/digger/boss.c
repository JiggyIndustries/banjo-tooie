#include "ch/digger/boss.h"
#include "su/coaster.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
} DiggerBossData_;

#define DIGGERBOSS_DATA(a) ((DiggerBossData_ *) (a)->actorData)

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u8 pad6[0x2];
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
} DiggerBossSpellAttack;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u8 pad6[0x2];
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
} DiggerBossShellAttack;

typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ f32 unk4;
} DiggerBossDefeatStep;

typedef struct {
    /* 0x000 */ s16 unk0;
    /* 0x002 */ u8 unk2;
    /* 0x003 */ u8 unk3;
    /* 0x004 */ u8 unk4;
    /* 0x005 */ u8 unk5;
    /* 0x006 */ u8 unk6;
    /* 0x007 */ u8 unk7;
    /* 0x008 */ s16 unk8;
    /* 0x00A */ s16 unkA;
    /* 0x00C */ f32 unkC;
    /* 0x010 */ f32 unk10;
    /* 0x014 */ f32 unk14;
    /* 0x018 */ f32 unk18;
    /* 0x01C */ f32 unk1C;
    /* 0x020 */ f32 unk20;
    /* 0x024 */ u8 unk24;
    /* 0x025 */ u8 unk25;
    /* 0x026 */ u8 unk26;
    /* 0x027 */ u8 unk27;
    /* 0x028 */ s16 unk28;
    /* 0x02A */ s16 unk2A;
    /* 0x02C */ f32 unk2C;
    /* 0x030 */ f32 unk30;
    /* 0x034 */ f32 unk34;
    /* 0x038 */ f32 unk38;
    /* 0x03C */ f32 unk3C;
    /* 0x040 */ u8 unk40;
    /* 0x041 */ u8 unk41;
    /* 0x042 */ u8 unk42;
    /* 0x043 */ u8 unk43;
    /* 0x044 */ u16 unk44;
    /* 0x046 */ s16 unk46;
    /* 0x048 */ u8 unk48;
    /* 0x049 */ u8 unk49;
    /* 0x04A */ u8 unk4A;
    /* 0x04B */ u8 unk4B;
    /* 0x04C */ f32 unk4C;
    /* 0x050 */ u8 unk50;
    /* 0x051 */ u8 unk51;
    /* 0x052 */ u8 unk52;
    /* 0x053 */ u8 unk53;
    /* 0x054 */ u8 unk54;
    /* 0x055 */ u8 unk55;
    /* 0x056 */ u8 unk56;
    /* 0x057 */ u8 unk57;
    /* 0x058 */ u8 unk58;
    /* 0x059 */ u8 unk59;
    /* 0x05A */ u8 unk5A;
    /* 0x05B */ u8 unk5B;
    /* 0x05C */ u8 unk5C;
    /* 0x05D */ u8 unk5D;
    /* 0x05E */ u8 unk5E;
    /* 0x05F */ u8 unk5F;
    /* 0x060 */ f32 unk60;
    /* 0x064 */ ActorMarker *unk64;
    /* 0x068 */ DiggerBossSpellAttack unk68;
    /* 0x078 */ u8 unk78;
    /* 0x079 */ u8 unk79;
    /* 0x07A */ u8 unk7A;
    /* 0x07B */ u8 unk7B;
    /* 0x07C */ s16 unk7C;
    /* 0x07E */ s16 unk7E;
    /* 0x080 */ s16 unk80;
    /* 0x082 */ s16 unk82;
    /* 0x084 */ f32 unk84;
    /* 0x088 */ DiggerBossShellAttack unk88;
    /* 0x098 */ f32 unk98;
    /* 0x09C */ f32 unk9C;
    /* 0x0A0 */ s16 unkA0;
    /* 0x0A2 */ u8 unkA2;
    /* 0x0A3 */ u8 unkA3;
    /* 0x0A4 */ u8 unkA4;
    /* 0x0A5 */ u8 unkA5;
    /* 0x0A6 */ u8 unkA6;
    /* 0x0A7 */ u8 unkA7;
    /* 0x0A8 */ f32 unkA8[3];
    /* 0x0B4 */ f32 unkB4[3];
    /* 0x0C0 */ f32 unkC0;
    /* 0x0C4 */ f32 unkC4;
    /* 0x0C8 */ ActorMarker *unkC8;
    /* 0x0CC */ u8 unkCC;
    /* 0x0CD */ u8 unkCD;
    /* 0x0CE */ u8 unkCE;
    /* 0x0CF */ u8 unkCF;
    /* 0x0D0 */ f32 unkD0;
    /* 0x0D4 */ ActorMarker* unkD4;
    /* 0x0D8 */ u8 unkD8;
    /* 0x0D9 */ u8 unkD9;
    /* 0x0DA */ u8 unkDA;
    /* 0x0DB */ u8 unkDB;
    /* 0x0DC */ s32 unkDC;
    /* 0x0E0 */ f32 unkE0;
    /* 0x0E4 */ ActorMarker* unkE4;
    /* 0x0E8 */ Emitter *unkE8;
    /* 0x0EC */ Emitter *unkEC;
    /* 0x0F0 */ Emitter *unkF0;
    /* 0x0F4 */ Emitter *unkF4;
    /* 0x0F8 */ f32 unkF8;
    /* 0x0FC */ u8 unkFC[16];
    /* 0x10C */ NewOptionMenu unk10C;
} DiggerBossAdditionalMem0;//Size 0x10C + the option state I guess

struct unk30Struct {
	s32 unk0;
	s16 unk4;
	s16 unk6;
	f32 unk8;
	f32 unkC[3];
	u8 unk18;
	u8 unk19;
	u8 unk1A;
	u8 unk1B;
};

typedef struct {
	ActorMarker *unk0;
	u8 unk4;
	u8 unk5;
	u8 unk6;
	u8 unk7;
	u8 unk8;
	u8 unk9;
	u8 unkA;
	u8 unkB;
	u8 unkC;
	u8 unkD;
	u8 unkE;
	u8 unkF;
	f32 unk10;
	f32 unk14;
	s16 unk18;
	u8 unk1A;
	u8 unk1B;
	f32 unk1C;
	f32 unk20; //Theres an array with elements of size 0x1C in here somewhere
	u8 unk24;
	u8 unk25;
	u8 unk26;
	u8 unk27;
	f32 unk28;
	f32 unk2C;
	struct unk30Struct unk30[4];
	u8 unkA0;
	u8 unkA1;
	u8 unkA2;
	u8 unkA3;
	s16 unkA4;
	u8 unkA6;
	u8 unkA7;
	ActorMarker *unkA8;
	s32 unkAC;
	ActorMarker* unkB0[4];
	f32 unkC0[2];
	f32 unkC8[2];
	s16 unkD0[2];
	f32 unkD4[3];
	f32 unkE0;
	u8 unkE4[4];
	s32 unkE8;
}Hag1AdditionalMem0;//Size 0xEC

void func_80800180_chdiggerboss(Actor*, s32);
void func_808008C0_chdiggerboss(Actor*, s32, s32);
void func_8080041C_chdiggerboss(Actor*, s32);
void func_80801DE0_chdiggerboss(Actor*);
s32 func_80802158_chdiggerboss(Actor*, s32);
s32 func_80802170_chdiggerboss(Actor*, s32);
s32 func_808021E8_chdiggerboss(Actor*, s32);
Actor* func_80802228_chdiggerboss(Actor*);
s32 func_80802248_chdiggerboss(Actor*);
s32 func_80802288_chdiggerboss(Actor*);
void func_80802298_chdiggerboss(Actor*, f32*);
s32 func_80802314_chdiggerboss(void);
Actor* func_808026F8_chdiggerboss(Actor*);
s32 func_80802718_chdiggerboss(Actor*, s32, u32);
s32 func_808027F4_chdiggerboss(Actor*);
void func_80802878_chdiggerboss(Actor*, s32, s32);
void func_8080290C_chdiggerboss(Actor*, s32, s32);
void func_80802938_chdiggerboss(Actor*, ActorMarker*, s32, s32);
void func_808029C8_chdiggerboss(Actor*);
s32 func_80802AB8_chdiggerboss(Actor*, s32);
void func_80802BE0_chdiggerboss(Actor*, f32);
void func_80802C40_chdiggerboss(Actor*);
void func_80802CDC_chdiggerboss(Actor*);
s32 func_80802D00_chdiggerboss(Actor*);
void func_80802EF8_chdiggerboss(Actor*);
void func_80802F00_chdiggerboss(Actor*, s32);
void func_80802FEC_chdiggerboss(Actor*, s32, s32);
void func_80803224_chdiggerboss(Actor*);
u8* func_808033A0_chdiggerboss(Actor*, s32, s32*);
s32 func_80803424_chdiggerboss(Actor*, s32);
s32 func_80803524_chdiggerboss(u8*, s32);
void func_80803558_chdiggerboss(u8*, s32, s32);
void func_80803660_chdiggerboss(Actor*, s32, s32);
void func_80803694_chdiggerboss(Actor*, s32, s32);
void func_808039C0_chdiggerboss(Actor*, s32, s32);
void func_80803BE8_chdiggerboss(Actor*, s32, s32);
void func_80803DC8_chdiggerboss(Actor*, s32, s32);
void func_80803E10_chdiggerboss(Actor*);
void func_80803E84_chdiggerboss(Actor*);
void func_808040D8_chdiggerboss(Actor*);
void func_80804140_chdiggerboss(Actor*);
void func_808041E4_chdiggerboss(Actor*, s32);
void func_808042FC_chdiggerboss(Actor*, Unkfunc_800E0960_1*, ModelBin *);
void func_808043D8_chdiggerboss(Actor*, f32, u8*);
void func_80804450_chdiggerboss(Actor*);
s32 func_80804644_chdiggerboss(f32, f32, f32);
void func_80804680_chdiggerboss(Actor*);
void func_80804784_chdiggerboss(Actor*);
void func_808047A8_chdiggerboss(Actor*);
void func_808049A8_chdiggerboss(Actor*);
void func_808049DC_chdiggerboss(Actor*);
void func_80804A50_chdiggerboss(Actor*, s32);
void func_80804A7C_chdiggerboss(Actor*, Unkfunc_800E0960_1*, ModelBin *);
void func_80804AC8_chdiggerboss(Actor*, s32);
void func_80804C28_chdiggerboss(Actor*);
void func_80804EFC_chdiggerboss(Actor*, GraphicsBuffers*);
void func_808053BC_chdiggerboss(Actor*);
void func_808056B8_chdiggerboss(Actor*);
void func_808057D0_chdiggerboss(Actor*);
void func_808059A4_chdiggerboss(Actor*);
void func_808059CC_chdiggerboss(Actor*);
void func_80805A00_chdiggerboss(Actor*, s32);
s32 func_80805A64_chdiggerboss(Actor*);
void func_80805D64_chdiggerboss(Actor*, s32);
s32 func_80805DF4_chdiggerboss(Actor*);
void func_808062B8_chdiggerboss(Actor*);
s32 func_80806300_chdiggerboss(Actor*);
s32 func_808063C8_chdiggerboss(Actor*, s32, f32);
void func_808064CC_chdiggerboss(Actor*, s32);
void func_80806648_chdiggerboss(Actor*);
void func_8080666C_chdiggerboss(Actor*);
void func_80806A78_chdiggerboss(Actor*, s32, DiggerBossSpellAttack*);
void func_80806B38_chdiggerboss(Actor*);
void func_80806CA4_chdiggerboss(Actor*, s32);
void func_80806CF8_chdiggerboss(Actor*, s32);
void func_80806EE4_chdiggerboss(Actor*, s32);
void func_80807280_chdiggerboss(Actor*, s32, DiggerBossShellAttack*);
void func_80807640_chdiggerboss(Actor*);
void func_80807664_chdiggerboss(Actor*);
void func_80807698_chdiggerboss(Actor*, s32);
void func_80807754_chdiggerboss(Actor*, s32, f32);
void func_80807B18_chdiggerboss(Actor*);
void func_80807B4C_chdiggerboss(Actor*);
void func_80807DC0_chdiggerboss(Actor*, s32);
void func_80807DF4_chdiggerboss(Actor*);
void func_80807FD8_chdiggerboss(Actor*);
void func_80808000_chdiggerboss(Actor*);
void func_80808034_chdiggerboss(Actor*);
void func_808080C0_chdiggerboss(Actor*, s32);
void func_808081AC_chdiggerboss(Actor*);
void func_8080843C_chdiggerboss(Actor*);
void func_80808470_chdiggerboss(Actor*, s32);
void func_80808560_chdiggerboss(Actor*);
void func_808085E0_chdiggerboss(Actor*, s32);
Actor* func_808086A8_chdiggerboss(Actor*);
void func_808087F0_chdiggerboss(Actor*);
void func_808088AC_chdiggerboss(Actor*);
void func_808088CC_chdiggerboss(Actor*);
void func_80808948_chdiggerboss(Actor*);
void func_80808B40_chdiggerboss(Actor*, s32);
void func_80808BE4_chdiggerboss(Actor*, Actor*, s32);
void func_80808C64_chdiggerboss(Actor*);
void func_80808CD0_chdiggerboss(Actor*);
void func_80808F44_chdiggerboss(Actor*);
void func_80809150_chdiggerboss(Actor*);
s32 func_808091E4_chdiggerboss(Actor*);
s32 func_80809234_chdiggerboss(Actor*);
void func_80809310_chdiggerboss(Actor*);

extern void _chdiggerboss_entrypoint_2(s32, ActorMarker *);
extern void event_setFloat(f32);
void func_80807304_chdiggerboss(Actor *actor, s32 side);
void func_80807E3C_chdiggerboss(Actor *actor, s32 event);
void func_808089BC_chdiggerboss(Actor *actor, s32 event);
s32 func_80801A04_chdiggerboss(Actor *param_0, s32 param_1, s32 param_2);
s32 func_808025D4_chdiggerboss(Actor *param_0, s32 param_1, s32 param_2);
void func_80803078_chdiggerboss(Actor *actor, NewOptionMenu *menu, s32 correct_index, u32 event);
void func_80803338_chdiggerboss(NewOptionMenu *arg0);
void func_80803610_chdiggerboss(Actor *arg0);
void func_80805C1C_chdiggerboss(Actor *param_0, s32 param_1, f32 *param_2, f32 param_3);
void func_808058B0_chdiggerboss(Actor *arg0, ActorMarker *arg1);
void func_80806DC4_chdiggerboss(Actor *param_0, ActorMarker *param_1);
u8 func_80806F10_chdiggerboss(Actor *arg0, u8 arg1);
void func_80806F8C_chdiggerboss(Actor *param_0);
s16 func_8080761C_chdiggerboss(Actor *arg0);
void func_8080815C_chdiggerboss(Actor *arg0, s32 arg1);
void func_808086E8_chdiggerboss(Actor *param_0, ActorMarker *param_1);
void chdiggerboss_entrypoint_3(s32 param_0, Vtx *param_1, Vtx *param_2,
                               s32 param_3, ActorMarker *param_4);

void func_80804D44_chdiggerboss(Actor *actor);
void func_80804FE4_chdiggerboss(Actor *actor, s32 lamp, GraphicsBuffers *param_2);
void func_80805448_chdiggerboss(Actor *actor, s32 lamp, s32 state);
void func_80805B8C_chdiggerboss(Actor *actor, f32 spin);
void func_80806528_chdiggerboss(Actor *actor, Unkfunc_800E0960_1 *bones, ModelBin *model);
s32 func_808066A0_chdiggerboss(Actor *actor);
s32 func_808070B0_chdiggerboss(Actor *actor);
s32 func_8080783C_chdiggerboss(Actor *actor, s32 state);
void func_80807B54_chdiggerboss(Actor *actor);
void func_80808258_chdiggerboss(Actor *actor);
void func_80808D54_chdiggerboss(Actor *actor, s32 index, f32 flip, f32 *offset);
void func_808093F8_chdiggerboss(Actor *actor);
void func_80809078_chdiggerboss(Actor *actor, Unkfunc_800E0960_1 *target, ModelBin *param_2);
void func_80800568_chdiggerboss(Actor* arg0, void* arg1);
void func_808005DC_chdiggerboss(Actor* arg0, ModelBin *arg1);
void func_80800618_chdiggerboss(Actor* arg0, s32 arg1, s32 arg2);
void func_80802CB4_chdiggerboss(Actor* arg0);
void func_808056F8_chdiggerboss(Actor* arg0);
void func_80805960_chdiggerboss(Actor* arg0, s32 arg1, s32 arg2);
void func_80806C08_chdiggerboss(Actor* arg0);
Actor* func_80806D84_chdiggerboss(Actor* arg0);
void func_80800A4C_chdiggerboss(Actor* arg0);
void func_80800508_chdiggerboss(Actor* arg0, GraphicsBuffers* arg1);
void func_808019A8_chdiggerboss(Actor* arg0);
void func_808008F8_chdiggerboss(Actor* arg0);
void func_808023D8_chdiggerboss(Actor* arg0);
void func_80800650_chdiggerboss(Actor* arg0, GraphicsBuffers* arg1);
void func_80802550_chdiggerboss(Actor* arg0);
void func_8080233C_chdiggerboss(Actor* arg0);

// TU-NOTE: .bss is defined here in C, ahead of its first use: IDO places .bss objects used before their definition
// first, the rest in definition order.
f32 B_8080A300_chdiggerboss[3];
DiggerBossSpellAttack D_80809C60_chdiggerboss = {2, 90, 1000, 1500, {0}, 1.5f, 3.0f};
DiggerBossSpellAttack D_80809C70_chdiggerboss = {2, 80, 1200, 1800, {0}, 1.25f, 2.5f};
DiggerBossSpellAttack D_80809C80_chdiggerboss = {2, 70, 1400, 2100, {0}, 1.0f, 2.0f};
DiggerBossSpellAttack D_80809C90_chdiggerboss = {3, 60, 1600, 2400, {0}, 0.9f, 1.8f};
DiggerBossSpellAttack D_80809CA0_chdiggerboss = {3, 50, 1800, 2700, {0}, 0.8f, 1.6f};
DiggerBossSpellAttack D_80809CB0_chdiggerboss = {3, 40, 2000, 3000, {0}, 0.7f, 1.4f};
DiggerBossSpellAttack D_80809CC0_chdiggerboss = {4, 30, 2000, 3000, {0}, 0.6f, 1.2f};
DiggerBossSpellAttack D_80809CD0_chdiggerboss = {4, 15, 2000, 3000, {0}, 0.5f, 1.0f};
DiggerBossSpellAttack D_80809CE0_chdiggerboss = {4, 1, 2000, 3000, {0}, 0.5f, 1.0f};
DiggerBossShellAttack D_80809CF0_chdiggerboss = {4, 100, 400, {0}, 2.0f, 1000, 1500};
DiggerBossShellAttack D_80809D00_chdiggerboss = {6, 100, 200, {0}, 1.5f, 1000, 1500};
ActorAnimation D_80809D10_chdiggerboss[21] = {
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {0.64f, ASSET_435_ANIM_GRUNTY_HAG_1_UNKNOWN, 2},
    {1.45f, ASSET_43B_ANIM_GRUNTY_HAG_1_UNKNOWN, 2},
    {5.88f, ASSET_436_ANIM_GRUNTY_HAG_1_QUIZ_START, 2},
    {8.58f, ASSET_437_ANIM_GRUNTY_HAG_1_QUIZ, 1},
    {1.0f, ASSET_438_ANIM_GRUNTY_HAG_1_QUIZ_EXIT, 2},
    {1.21f, ASSET_439_ANIM_GRUNTY_HAG_1_ATTACK, 2},
    {6.67f, ASSET_43F_ANIM_GRUNTY_HAG_1_IDLE, 1},
    {1.05f, ASSET_43A_ANIM_GRUNTY_HAG_1_OW, 2},
    {3.17f, ASSET_43C_ANIM_GRUNTY_HAG_1_SPELL_START, 2},
    {4.17f, ASSET_43D_ANIM_GRUNTY_HAG_1_SPELL_HOLD, 1},
    {1.13f, ASSET_43E_ANIM_GRUNTY_HAG_1_SPELL_THROW, 2},
    {4.2f, ASSET_440_ANIM_GRUNTY_HAG_1_DROP_SPELL, 2},
    {1.33f, ASSET_429_ANIM_HAG_1_MORTAR_OUT, 2},
    {0.47f, ASSET_42A_ANIM_HAG_1_MORTAR_FIRE, 66},
    {1.33f, ASSET_42B_ANIM_HAG_1_MORTAR_2_OUT, 2},
    {0.47f, ASSET_42C_ANIM_HAG_1_MORTAR_FIRE_2, 66},
    {1.13f, ASSET_42D_ANIM_HAG_1_MORTAR_IN, 2},
    {1.13f, ASSET_42E_ANIM_HAG_1_EXHAUST_PORT_OPEN, 2},
    {0.63f, ASSET_42F_ANIM_HAG_1_MINIONS, 2},
};
s16 D_80809DB8_chdiggerboss[10] = {19, SFX_556_CAULDRON_SQUEAK_2, 13, 243, 268, 1, 1200, 8000, 0, 0};
s16 D_80809DCC_chdiggerboss[12] = {19, SFX_4A0_METAL_BREAK, 13, 243, 268, 22, 12000, 1, 1200, 8000, 0, 0};
s16 D_80809DE4_chdiggerboss[12] = {19, SFX_47A_GRUNTY_TALKING_3, 13, 243, 268, 22, 28000, 1, 1200, 8000, 0, 0};
s16 D_80809DFC_chdiggerboss[10] = {19, SFX_48A_GRUNTY_WEEEGH, 22, 28000, 1, 1200, 8000, 32, 0, 0};
s16 D_80809E10_chdiggerboss[10] = {19, SFX_487_CAMERA_ZOOM_CLOSEST, 22, 28000, 1, 1200, 8000, 32, 0, 0};
s16 D_80809E24_chdiggerboss[10] = {19, SFX_5B9_MACHINE_MOVE_LOOP, 12, 0, 153, 204, 281, 24, 32, 0};
s16 D_80809E38_chdiggerboss[6] = {19, SFX_4C7_HEAVYDOOR_SLAM, 24, 32, 0, 0};
ActorData D_80809E44_chdiggerboss = {MARKER_1A8_GRUNTY_BOSS, PROP_343_GRUNTY_BOSS, ASSET_901_MODEL_GRUNTY_BOSS, 1, D_80809D10_chdiggerboss, func_80800A4C_chdiggerboss, func_80102EC0,
    func_80800508_chdiggerboss, 0, 0, 0.0f, 0, 0, {{4104, 9512}}, func_808019A8_chdiggerboss,
    func_80108ED0, 0x10C, 0, func_808008F8_chdiggerboss, actor_new, {{-32736,
    0}}, func_80801A04_chdiggerboss, NULL};
ActorData D_80809E8C_chdiggerboss = {MARKER_03C_HAG_1_BOSS, PROP_203_HAG_1_BOSS, ASSET_8FE_MODEL_HAG_1_BOSS, 1, D_80809D10_chdiggerboss, func_808023D8_chdiggerboss, func_80102EC0,
    func_80800650_chdiggerboss, 0, 0, 0.0f, 0, 0, {{8192, 15460}}, func_80802550_chdiggerboss,
    func_80108ED0, 0xEC, 0, func_8080233C_chdiggerboss, actor_new, {{-32640,
    2}}, func_808025D4_chdiggerboss, NULL};  //Hag-1
s16 D_80809ED4_chdiggerboss[6] = {5, 6, 7, 8, 9, 10};
s16 D_80809EE0_chdiggerboss[2] = {5, 0};
u16 D_80809EE4_chdiggerboss[16] = {FLAG2_688_DIALOG_CK_GRUNTY_HAG_1_LASERS_1, FLAG2_689_DIALOG_CK_GRUNTY_HAG_1_QUIZ_INTRO, FLAG2_68A_DIALOG_CK_GRUNTY_HAG_1_SPELLS, FLAG2_68B_DIALOG_CK_GRUNTY_HAG_1_QUIZ_CORRECT, FLAG2_68C_DIALOG_CK_GRUNTY_HAG_1_QUIZ_WRONG, FLAG2_68D_DIALOG_CK_GRUNTY_HAG_1_LASERS_2, FLAG2_68E_DIALOG_CK_GRUNTY_HAG_1_MORTAR_CANNON_1, FLAG2_68F_DIALOG_CK_GRUNTY_HAG_1_MORTAR_CANNON_2, FLAG2_690_DIALOG_CK_GRUNTY_HAG_1_EXHAUST_PORT, 0, 0, FLAG2_691_CK_HAG_1_FIRST_BIG_FIREBALL, FLAG2_692_DIALOG_CK_GRUNTY_HAG_1_LOSING_POWER, FLAG2_693_DIALOG_CK_GRUNTY_HAG_1_MINIONS, FLAG2_694_DIALOG_CK_GRUNTY_HAG_1_TOXIC_GAS, 0};
s16 D_80809F04_chdiggerboss[6] = {19, SFX_4A9_UNKNOWN, 22, 32000, 2, 0};
f32 D_80809F10_chdiggerboss[3] = {-350.0f, -100.0f, -400.0f};
f32 D_80809F1C_chdiggerboss[3] = {350.0f, 800.0f, 350.0f};
u16 D_80809F28_chdiggerboss[3][2] = {{0x1C30, 0x1C44}, {0x1C44, 0x1C58}, {0x1C58, 0x1C6C}};
s16 D_80809F34_chdiggerboss[4] = {157, 159, -1, 0};
u8 D_80809F3C_chdiggerboss[4] = {0x3C, 0x32, 0x40, 0xFE};
u8 D_80809F40_chdiggerboss[4] = {0xE0, 0xFF, 0xE0, 0x80};
s16 D_80809F44_chdiggerboss[12] = {19, SFX_4B5_MOTOR_RUCKUS, 13, 217, 294, 22, 28000, 1, 1200, 8000, 0, 0};
s16 D_80809F5C_chdiggerboss[12] = {19, SFX_491_GRUNTY_SPELL_LANDING, 13, 307, 332, 22, 28000, 1, 1200, 8000, 0, 0};
s16 D_80809F74_chdiggerboss[10] = {19, SFX_607_UNKNOWN, 13, 243, 268, 24, 1, 1200, 8000, 0};
s16 D_80809F88_chdiggerboss[8] = {19, SFX_413_EXPLOSION_1, 22, 28000, 1, 1200, 8000, 0};
f32 D_80809F98_chdiggerboss[3][2] = {{0.0f, 0.0f}, {0.5f, 1.0f}, {1.0f, 0.0f}};
s16 D_80809FB0_chdiggerboss[8] = {19, SFX_5F0_UNKNOWN, 24, 1, 1200, 8000, 0, 0};
s16 D_80809FC0_chdiggerboss[8] = {19, SFX_527_UNKNOWN, 29, 30, 1, 1200, 8000, 0};
s16 D_80809FD0_chdiggerboss[8] = {19, SFX_5F0_UNKNOWN, 1, 1200, 8000, 24, 0, 0};
s16 D_80809FE0_chdiggerboss[36] = {
    29, ASSET_9DC_SPRITE_SMOKE_2, 50, 0, 22, 8704, 34, 128, 128, 512, 640, 39, -120, -120, 120, 120, 45, 500, 600, 27,
    40, 60, 21, 0, 153, 43, 256, 307, 14, 15, 30, 282, 48, 243, 0, 0
};
s16 D_8080A028_chdiggerboss[8] = {19, SFX_516_UNKNOWN, 29, 30, 1, 1200, 8000, 0};
f32 D_8080A038_chdiggerboss[2] = {150.0f, 300.0f};
s16 D_8080A040_chdiggerboss[12] = {19, SFX_4DF_UNKNOWN, 14, 204, 256, 128, 22, 6500, 1, 1200, 8000, 0};
s16 D_8080A058_chdiggerboss[4] = {4, 5, 6, 13};
s16 D_8080A060_chdiggerboss[4] = {4, 3, 1, 2};
u8 D_8080A068_chdiggerboss[4] = {0x8, 0x4, 0x1, 0x2};
s32 D_8080A06C_chdiggerboss[2][3] = {{255, 255, 255}, {32, 192, 255}};
f32 D_8080A084_chdiggerboss[3] = {-300.0f, 0.0f, 175.0f};
f32 D_8080A090_chdiggerboss[3] = {-300.0f, 0.0f, -375.0f};
f32 D_8080A09C_chdiggerboss[3] = {300.0f, 0.0f, 175.0f};
f32 D_8080A0A8_chdiggerboss[3] = {300.0f, 0.0f, -375.0f};
s16 D_8080A0B4_chdiggerboss[28] = {
    29, ASSET_9E2_SPRITE_GOLD_SPARKLE, 22, 512, 6, 0, 4, 153, 7, 3, 21, 0, 204, 43, 384, 512, 34, 76, 89, 38, 51, 14, 5, 10,
    27, -1600, -1200, 0
};
s16 D_8080A0EC_chdiggerboss[12] = {19, SFX_68A_HAG_1_BOSS_TURN_LOOP, 14, 243, 268, 25, 22, 28000, 1, 1200, 8000, 0};
s16 D_8080A104_chdiggerboss[12] = {0x306, 0x21,  0xD,    0xF3, 0x10C, 0x18,
                                   0x1,   0x4B0, 0x1F40, 0x11, 0x0,   0x0};
s16 D_8080A11C_chdiggerboss[2] = {SFX_48C_GRUNTY_OHW, SFX_48B_GRUNTY_YOW};
s16 D_8080A120_chdiggerboss[10] = {19, SFX_48A_GRUNTY_WEEEGH, 22, 28000, 1, 1200, 8000, 32, 0, 0};
f32 D_8080A134_chdiggerboss[3] = {100.0f, 7500.0f, 100.0f};
s16 D_8080A140_chdiggerboss[8] = {19, SFX_607_UNKNOWN, 24, 13, 243, 268, 0, 0};
u8 D_8080A150_chdiggerboss[4] = {110, 100, 80, 224};
s16 D_8080A154_chdiggerboss[6] = {19, SFX_4BE_DIGGER_GROUND_ALERT, 13, 243, 268, 0};
s16 D_8080A160_chdiggerboss[6] = {19, SFX_4DC_SIZZLING_NOISE, 24, 2, 32, 0};
s16 D_8080A16C_chdiggerboss[32] = {
    29, ASSET_9DC_SPRITE_SMOKE_2, 50, 0, 22, 512, 34, 128, 128, 512, 640, 32, -192, -8000, 39, -120, -120, 120, 120, 45,
    250, 350, 21, 25, 153, 43, 256, 358, 14, 15, 30, 0
};
f32 D_8080A1AC_chdiggerboss[4] = {37.5f, -37.5f, 166.0f, -166.0f};
f32 D_8080A1BC_chdiggerboss[4] = {47.5f, 47.5f, 15.5f, 15.5f};
f32 D_8080A1CC_chdiggerboss[4] = {525.0f, 525.0f, 525.0f, 525.0f};
f32 D_8080A1DC_chdiggerboss[3] = {-300.0f, 0.0f, -100.0f};
f32 D_8080A1E8_chdiggerboss[3] = {300.0f, 0.0f, -100.0f};
s16 D_8080A1F4_chdiggerboss[3] = {68, 69, 70};
s16 D_8080A1FC_chdiggerboss[3] = {71, 72, 73};
DiggerBossDefeatStep D_8080A204_chdiggerboss[5] = {
    {0x21, 0x9C, 0.75f}, {0x23, 0x9D, 0.65f}, {0x26, 0x9E, 0.55f}, {0x28, 0x9F, 0.45f}, {0x1E, 0xA0, 3.5f}};
s16 D_8080A22C_chdiggerboss[10] = {19, SFX_4C8_BREAK, 22, 28000, 2, 13, 204, 230, 0, 0};
s16 D_8080A240_chdiggerboss[8] = {1, 0x12, 0x18, 0x1A, 0xA, 0xC, -1, 0};
s16 D_8080A250_chdiggerboss[6] = {19, SFX_413_EXPLOSION_1, 24, 2, 0, 0};
s16 D_8080A25C_chdiggerboss[28] = {
    29, ASSET_78F_SPRITE_BOSS_EXPLOSION, 21, 25, 102, 22, 512, 50, 2, 30, 30, 30, 24, 0, 0, 3840, 3840, 34, 256, 256, 1024,
    1024, 43, 307, 307, 41, 0, 0
};
s16 D_8080A294_chdiggerboss[18] = {29, ASSET_953_MODEL_HAG_1_BOSS_SHOCKWAVE, 21, 0, 179, 22, 512, 34, 128, 128, 2048, 2048, 43, 358, 358, 41, 0, 0};
s16 D_8080A2B8_chdiggerboss[36] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 22, 512, 43, 384, 512, 34, 384, 512, 896, 1024, 21, 0, 153, 39, -100, -100, 100, 100,
    25, 0, 7, 45, 250, 350, 32, -16192, -16256, 282, 41, 0, 0, 0, 0, 0
};

//Grunty
void func_80800000_chdiggerboss(Actor* arg0)
{
    switch (func_801022E4(arg0))
    {
        case 0x435:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80809DB8_chdiggerboss, 0.3f);
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80809DCC_chdiggerboss, 0.8f);
            return;
        case 0x43B:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80809DB8_chdiggerboss, 0.5f);
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80809DCC_chdiggerboss, 0.85f);
            return;
        case 0x436:
            if (func_80101DDC(arg0) != 0)
            {
                func_80800180_chdiggerboss(arg0, 5);
                return;
            }
        default:
            return;
        case 0x437:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80809DE4_chdiggerboss, 0.6f);
            return;
        case 0x440:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80809DFC_chdiggerboss, 0.6f);
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80809E10_chdiggerboss, 0.85f);
            if (func_80101E14(arg0, 0.5f) != 0)
            {
                ((Hag1AdditionalMem0*)actor_getAdditionalMem(func_80802228_chdiggerboss(arg0), 0U))->unk7 = 1;
            }
            break;
    }
}

//Grunty
void func_80800180_chdiggerboss(Actor* arg0, s32 arg1)
{
    func_80102424(arg0, arg1);
    if (func_801022E4(arg0) != 0)
    {
        arg0->unk64_16 = 1;
    }
    else
    {
        arg0->unk64_16 = 0;
    }
    if (arg0->unk3C != NULL)
    {
        func_808008C0_chdiggerboss(func_80802228_chdiggerboss(arg0), 5, (arg0->unk64_16) == 0);
    }
}

//Hag-1
void func_80800200_chdiggerboss(Actor* arg0)
{
	Hag1AdditionalMem0* sp3C;
    s32 pad[2];
    sp3C = actor_getAdditionalMem(arg0, 0U);
    switch (func_801022E4(arg0))
    {
        case 0x42D:
            sp3C->unkA0 = _subaddieaudioloop_entrypoint_7(sp3C->unkA0, arg0->position, func_80102320(arg0, 0.2f, 0.9f), D_80809E24_chdiggerboss, arg0->unk70_0);
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80809E38_chdiggerboss, 0.85f);
            if (func_80101DDC(arg0) != 0) {
                func_808008C0_chdiggerboss(arg0, 1, 0);
                func_808008C0_chdiggerboss(arg0, 2, 0);
                func_8080041C_chdiggerboss(arg0, 0x13);
                return;
            }
        default:
            return;
        case 0x42E:
            if (func_80101DDC(arg0) != 0) {
                sp3C->unk6 = 1;
                func_8080041C_chdiggerboss(arg0, 1);
                func_808041E4_chdiggerboss(arg0, 1);
                return;
            }
            break;
        case 0x429:
        case 0x42B:
            sp3C->unkA0 = _subaddieaudioloop_entrypoint_7(sp3C->unkA0, arg0->position, func_80102320(arg0, 0.0f, 0.6f), D_80809E24_chdiggerboss, arg0->unk70_0);
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80809E38_chdiggerboss, 0.65f);
            return;
        case 0x42F:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80809DB8_chdiggerboss, 0.3f);
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80809DCC_chdiggerboss, 0.8f);
            if (func_80101DDC(arg0) != 0) {
                sp3C->unk5 = 1;
                func_8080041C_chdiggerboss(arg0, 1);
                func_80807DC0_chdiggerboss(func_808026F8_chdiggerboss(arg0), 1);
            }
            break;
    }
}

void func_8080041C_chdiggerboss(Actor* arg0, s32 arg1)
{
    s32 pad;
    DiggerBossAdditionalMem0* sp20;

    sp20 = actor_getAdditionalMem(func_808026F8_chdiggerboss(arg0), 0U);
    func_80102424(arg0, arg1);
    switch (func_801022E4(arg0))
    {
        case 0x429:
            func_808008C0_chdiggerboss(arg0, 3, 1);
            func_808008C0_chdiggerboss(arg0, 1, 1);
            return;
        case 0x42B:
            sp20->unk80 = 1;
            func_808008C0_chdiggerboss(arg0, 4, 1);
            func_808008C0_chdiggerboss(arg0, 2, 1);
            return;
        case 0x42D:
            sp20->unk80 = 0;
            return;
    }
}

ActorData* chdiggerboss_entrypoint_0(void) //Grunty
{
    return &D_80809E44_chdiggerboss;
}
//0xC 80800A4C
//0x14 80800508
//0x28 808019A8
//0x34 808008F8
//0x40 80801A04

ActorData* chdiggerboss_entrypoint_1(void) 
{
    return &D_80809E8C_chdiggerboss;
}
//0xC 808023D8
//0x14 80800650
//0x28 80802550
//0x34 8080233C
//0x40 808025D4

//Grunty Draw
void func_80800508_chdiggerboss(Actor* arg0, GraphicsBuffers* arg1)
{
    s32 temp_v0;

    temp_v0 = func_800EB854();
    if (temp_v0 != 0)
    {
        if (temp_v0 == 3)
        {
            _gcnewoption_entrypoint_1(&((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk10C, arg1);
        }
    }
    else
    {
        actor_drawWithPreDraw(arg0, actor_sendPreDrawEvent);
    }
}

void func_80800568_chdiggerboss(Actor* arg0, void* arg1)
{
    DiggerBossAdditionalMem0* temp_s2;
    s32 index;
    temp_s2 = actor_getAdditionalMem(arg0, 0U);
    actor_predrawMethod(arg0);
    for (index = 0; index < 1; index++)
    {
        modelRender_setAppendageVisibility(D_80809EE0_chdiggerboss[index], temp_s2->unkFC[index]);
    }
}

//Grunty
void func_808005DC_chdiggerboss(Actor* arg0, ModelBin *arg1)
{
    func_80806528_chdiggerboss(arg0, func_800AE6BC(func_801040A8(arg0)), arg1);
}

//Grunty
void func_80800618_chdiggerboss(Actor* arg0, s32 arg1, s32 arg2)
{
    ((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unkFC[arg1] = arg2;
}

//Hag-1 Draw
void func_80800650_chdiggerboss(Actor* arg0, GraphicsBuffers* arg1)
{
    switch (func_800EB854())
    {
        case 1:
            modelRender_setDepthMode(0);
            modelRender_setAlpha(0xC0);
            modelRender_draw(arg1, arg0->position, arg0->rotation, arg0->scale, NULL, asset_load(ASSET_959_MODEL_HAG_1_BOSS_XLU));
            return;
        case 0:
            actor_drawWithPreDraw(arg0, actor_sendPreDrawEvent);
            return;
        case 2:
            func_80804EFC_chdiggerboss(arg0, arg1);
            return;
    }
}

void func_808006F8_chdiggerboss(Actor* arg0, void* arg1) {
	Hag1AdditionalMem0* temp_s2;
    s32 index;
    temp_s2 = actor_getAdditionalMem(arg0, 0U);
    actor_predrawMethod(arg0);
    if (func_801022E4(arg0) == 0)
    {
        arg1 = modelbin_getSkeleton(arg1);
        func_800AE1E8(arg0->unk0->unk10, arg1, func_801040D0());
        func_800DF72C(func_801040A8(arg0));
    }
    for (index = 0; index < 6; index++)
    {
        modelRender_setAppendageVisibility(D_80809ED4_chdiggerboss[index], temp_s2->unkE4[index]);
    }
    modelRender_setAppendageVisibility(1, 0);
    modelRender_setAppendageVisibility(2, 0);
    modelRender_setAppendageVisibility(3, 0);
    modelRender_setAppendageVisibility(4, 0);
}

void func_808007E0_chdiggerboss(Actor* arg0, void* arg1)
{
	Hag1AdditionalMem0* sp2C;
    Unkfunc_800E0960_1* temp_v0;

    sp2C = actor_getAdditionalMem(arg0, 0U);
    temp_v0 = func_8010262C(arg0->unk0, 0xCU);
    func_808042FC_chdiggerboss(arg0, temp_v0, arg1);
    func_80804A7C_chdiggerboss(arg0, temp_v0, arg1);
    func_80809078_chdiggerboss(arg0, temp_v0, arg1);
    if (sp2C->unk5 != 0) {
        func_800E0AFC(temp_v0, 0x52U, 1.0f, -129.0f, 0.0f, 0.0f);
    }
    if (sp2C->unk6 != 0) {
        func_800E0C20(temp_v0, 0x50, 1.0f, 0, 0.5f, 0.0f);
    }
}

//Hag-1
void func_808008C0_chdiggerboss(Actor* arg0, s32 arg1, s32 arg2)
{
    ((Hag1AdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unkE4[arg1] = arg2;
}

//Grunty
void func_808008F8_chdiggerboss(Actor* arg0)
{
    GameFlag temp_v0;
    MapId temp_s0;
    s32 var_s0;
    DiggerBossAdditionalMem0* temp_s0_2;

    temp_s0 = map_getCurrent();
    if (flag_getValue(FLAG_043_CK_HAG_1_DEFEATED) != 0)
    {
        actor_mark_delete(arg0);
        return;
    }
    if ((temp_s0 == MAP_15D_CK_CAULDRON_KEEP) && (map_getCurrentExit() != 6))
    {
        actor_mark_delete(arg0);
        return;
    }
    for (var_s0 = 0; var_s0 < 0xF; var_s0++)
    {
        temp_v0 = func_80802158_chdiggerboss(arg0, var_s0);
        if ((temp_v0 != 0) && (flag_getValue(temp_v0) != 0))
        {
            func_80802170_chdiggerboss(arg0, var_s0);
        }
    }
    arg0->unk74_17 = 0;
    temp_s0_2 = actor_reallocAdditionalMem(arg0, 0U, _gcnewoption_entrypoint_2() + offsetof(DiggerBossAdditionalMem0, unk10C));
    func_80109FE8(arg0, 0);
    func_80109EEC(arg0, 0x40);
    func_80102FDC(arg0, 0.25f);
    temp_s0_2->unk2 = 0x64;
    func_8010A828(arg0, 1U);
    func_80803BE8_chdiggerboss(arg0, 1, 1);
    func_80802CDC_chdiggerboss(arg0);
    func_80802BE0_chdiggerboss(arg0, 1.0f);
    flag_setValueFalse(FLAG3_A4F_CK_HAG_1_BATTERY_1_DESTROYED);
    flag_setValueFalse(FLAG3_A50_CK_HAG_1_BATTERY_2_DESTROYED);
}

//Grunty Update
void func_80800A4C_chdiggerboss(Actor* arg0)
{
	DiggerBossAdditionalMem0* sp44;
	s32 pad[3];
	Actor* sp34;
	Actor* sp30;
	s32 sp2C;
	s32 pad2;
	Actor* sp24;
	s32 sp20;

	sp44 = actor_getAdditionalMem(arg0, 0U);
	func_80800000_chdiggerboss(arg0);
	func_80806300_chdiggerboss(arg0);
	func_80807B54_chdiggerboss(arg0);
	switch (sp44->unk0)
	{
		case 0x2:
			if (func_80101DDC(arg0) != 0)
			{
				func_80803660_chdiggerboss(arg0, ASSET_171E_DIALOG_GRUNTY_HAG_1_INTRO, 0x10E);
				func_80803BE8_chdiggerboss(arg0, 3, 8);
			}
			break;
		case 0x4:
			if (func_80101DDC(arg0) != 0)
			{
				if (func_80802170_chdiggerboss(arg0, 0) == 0)
				{
					func_80803BE8_chdiggerboss(arg0, 5, 1);
					func_8080290C_chdiggerboss(arg0, 0x2D, 0x20);
					func_80803660_chdiggerboss(arg0, ASSET_1720_DIALOG_GRUNTY_HAG_1_LASERS_1, 0x14C);
				}
				else
				{
					func_800FDC28(0x14U);
					func_80805A00_chdiggerboss(arg0, 6);
				}
			}
			break;
		case 0x6:
			if (func_80805A64_chdiggerboss(arg0) != 0)
			{
				func_80802F00_chdiggerboss(arg0, 7);
			}
			break;
		case 0x7:
			if (func_80101DDC(arg0) != 0)
			{
				if (func_80802170_chdiggerboss(arg0, 1) == 0)
				{
					func_80803BE8_chdiggerboss(arg0, 8, 5);
					func_80803660_chdiggerboss(arg0, ASSET_172E_DIALOG_GRUNTY_HAG_1_QUIZ_INTRO, 0x10E);
				}
				else {
					func_80802FEC_chdiggerboss(arg0, 9, 0);
				}
			}
			break;
		case 0x9:
			if (func_80802D00_chdiggerboss(arg0) != 0)
			{
				func_80806A78_chdiggerboss(arg0, 0xA, &D_80809C60_chdiggerboss);
			}
			break;
		case 0xA:
			switch (func_808066A0_chdiggerboss(arg0))
			{
			case 1:
				func_80802878_chdiggerboss(arg0, 3, 1);
				func_80803BE8_chdiggerboss(arg0, 0xB, 3);
				break;
			case 2:
				func_80803BE8_chdiggerboss(arg0, 8, 8);
				func_80802878_chdiggerboss(arg0, 3, 1);
				func_80803660_chdiggerboss(arg0, ASSET_1731_DIALOG_GRUNTY_HAG_1_FIRST_HIT, 0x10E);
				break;
			}
			break;
		case 0xB:
			if (func_80101DDC(arg0) != 0)
			{
				func_80805A00_chdiggerboss(arg0, 6);
			}
			break;
		case 0xC:
			if (func_80101DDC(arg0) != 0)
			{
				if (func_80802170_chdiggerboss(arg0, 5) == 0)
				{
					func_80803BE8_chdiggerboss(arg0, 0xD, 1);
					func_8080290C_chdiggerboss(arg0, 0x30, 0x20);
					func_80803660_chdiggerboss(arg0, ASSET_1721_DIALOG_GRUNTY_HAG_1_LASERS_2, 0x14C);
				}
				else
				{
					func_80805A00_chdiggerboss(arg0, 0xE);
				}
			}
			break;
		case 0xE:
			if (func_80805A64_chdiggerboss(arg0) != 0) {
				func_80802F00_chdiggerboss(arg0, 0xF);
			}
			break;
		case 0xF:
			if (func_80101DDC(arg0) != 0) {
				func_80802FEC_chdiggerboss(arg0, 0x11, 0);
			}
			break;
		case 0x11:
			if (func_80802D00_chdiggerboss(arg0) != 0) {
				func_80806A78_chdiggerboss(arg0, 0x12, &D_80809C70_chdiggerboss);
			}
			break;
		case 0x12:
			switch (func_808066A0_chdiggerboss(arg0))
			{
			case 1:
				func_80802878_chdiggerboss(arg0, 3, 1);
				func_80803BE8_chdiggerboss(arg0, 0x13, 3);
				break;
			case 2:
				func_80803BE8_chdiggerboss(arg0, 0x10, 8);
				func_80802878_chdiggerboss(arg0, 3, 1);
				func_80803660_chdiggerboss(arg0, ASSET_1732_DIALOG_GRUNTY_HAG_1_SECOND_HIT, 0x10E);
				break;
			}
			break;
		case 0x13:
			if (func_80101DDC(arg0) != 0) {
				func_80805A00_chdiggerboss(arg0, 0xE);
			}
			break;
		case 0x14:
			if (func_80101DDC(arg0) != 0) {
				if (func_80802170_chdiggerboss(arg0, 6) == 0) {
					func_80803BE8_chdiggerboss(arg0, 0x15, 1);
					func_8080290C_chdiggerboss(arg0, 0x33, 0x20);
					func_80803660_chdiggerboss(arg0, ASSET_1723_DIALOG_GRUNTY_HAG_1_MORTAR_CANNON_1, 0x14C);
				}
				else {
					func_8080041C_chdiggerboss(func_80802228_chdiggerboss(arg0), 0xE);
					func_80807280_chdiggerboss(arg0, 0x16, &D_80809CF0_chdiggerboss);
				}
			}
			break;
		case 0x16:
			if (func_808070B0_chdiggerboss(arg0) != 0) {
				func_80802F00_chdiggerboss(arg0, 0x17);
			}
			break;
		case 0x17:
			if (func_80101DDC(arg0) != 0) {
				func_80802FEC_chdiggerboss(arg0, 0x19, 1);
			}
			break;
		case 0x19:
			if (func_80802D00_chdiggerboss(arg0) != 0) {
				func_80806A78_chdiggerboss(arg0, 0x1A, &D_80809C80_chdiggerboss);
			}
			break;
		case 0x1A:
			switch (func_808066A0_chdiggerboss(arg0))
			{
			case 1:
				func_80802878_chdiggerboss(arg0, 3, 1);
				func_80803BE8_chdiggerboss(arg0, 0x1B, 3);
				break;
			case 2:
				func_80802878_chdiggerboss(arg0, 3, 1);
				func_80803BE8_chdiggerboss(arg0, 0x1C, 3);
				break;
			}
			break;
		case 0x1B:
			if (func_80101DDC(arg0) != 0) {
				func_80807280_chdiggerboss(arg0, 0x16, &D_80809CF0_chdiggerboss);
			}
			break;
		case 0x1C:
			if (func_80101DDC(arg0) != 0) {
				if (func_80802170_chdiggerboss(arg0, 7) == 0) {
					func_80803BE8_chdiggerboss(arg0, 0x1D, 1);
					func_8080290C_chdiggerboss(arg0, 0x37, 0x20);
					func_80803660_chdiggerboss(arg0, ASSET_1724_DIALOG_GRUNTY_HAG_1_MORTAR_CANNON_2, 0x14C);
					func_808008C0_chdiggerboss(func_80802228_chdiggerboss(arg0), 3, 1);
				}
				else {
					func_8080041C_chdiggerboss(func_80802228_chdiggerboss(arg0), 0x10);
					func_80807280_chdiggerboss(arg0, 0x1E, &D_80809D00_chdiggerboss);
				}
			}
			break;
		case 0x1E:
			if (func_808070B0_chdiggerboss(arg0) != 0) {
				func_80802F00_chdiggerboss(arg0, 0x1F);
			}
			break;
		case 0x1F:
			if (func_80101DDC(arg0) != 0) {
				func_80802FEC_chdiggerboss(arg0, 0x21, 1);
			}
			break;
		case 0x21:
			if (func_80802D00_chdiggerboss(arg0) != 0) {
				func_80806A78_chdiggerboss(arg0, 0x22, &D_80809C90_chdiggerboss);
			}
			break;
		case 0x22:
			switch (func_808066A0_chdiggerboss(arg0)) {
			case 1:
				func_80802878_chdiggerboss(arg0, 3, 1);
				func_80803BE8_chdiggerboss(arg0, 0x23, 3);
				break;
			case 2:
				func_80802878_chdiggerboss(arg0, 3, 1);
				func_80803BE8_chdiggerboss(arg0, 0x24, 3);
				break;
			}
			break;
		case 0x23:
			if (func_80101DDC(arg0) != 0) {
				func_80807280_chdiggerboss(arg0, 0x1E, &D_80809D00_chdiggerboss);
			}
			break;
		case 0x24:
			if (func_80101DDC(arg0) != 0) {
				if (func_80802170_chdiggerboss(arg0, 8) == 0) {
					func_80803BE8_chdiggerboss(arg0, 0x25, 1);
					func_8080290C_chdiggerboss(arg0, 0x36, 0x20);
					func_80803660_chdiggerboss(arg0, ASSET_1725_DIALOG_GRUNTY_HAG_1_EXHAUST_PORT, 0x14C);
				}
				else {
					func_8080041C_chdiggerboss(func_80802228_chdiggerboss(arg0), 0x12);
					func_80803BE8_chdiggerboss(arg0, 0x26, 1);
					func_808027F4_chdiggerboss(arg0);
				}
			}
			break;
		case 0x26:
			sp34 = func_80802228_chdiggerboss(arg0);
			if (func_801022E4(sp34) == 0) {
				func_80805448_chdiggerboss(sp34, 0, 1);
				func_80805448_chdiggerboss(sp34, 3, 1);
				func_80805D64_chdiggerboss(arg0, 0x27);
			}
			break;
		case 0x27:
			if (func_80805DF4_chdiggerboss(arg0) != 0) {
				if (sp44->unk2 != 0x32) {
					func_80802F00_chdiggerboss(arg0, 0x28);
				}
				else {
					func_80807754_chdiggerboss(arg0, 0x2D, 10.0f);
				}
			}
			break;
		case 0x28:
			if (func_80101DDC(arg0) != 0) {
				func_80802FEC_chdiggerboss(arg0, 0x2A, 2);
			}
			break;
		case 0x2A:
			if (func_80802D00_chdiggerboss(arg0) != 0) {
				func_80806A78_chdiggerboss(arg0, 0x2B, &D_80809CA0_chdiggerboss);
			}
			break;
		case 0x2B:
			if (func_808066A0_chdiggerboss(arg0) != 0) {
				func_80802878_chdiggerboss(arg0, 3, 1);
				func_80803BE8_chdiggerboss(arg0, 0x2C, 3);
			}
			break;
		case 0x2C:
			if (func_80101DDC(arg0) != 0) {
				func_80807754_chdiggerboss(arg0, 0x2D, 10.0f);
				if (func_80802170_chdiggerboss(arg0, 9) == 0) {
					func_80803660_chdiggerboss(arg0, ASSET_1727_DIALOG_GRUNTY_HAG_1_MACHINE_FAULT, 0x106);
				}
			}
			break;
		case 0x2D:
			func_8080783C_chdiggerboss(arg0, 0x27);
			break;
		case 0x2E:
			if (func_80101DDC(arg0) != 0) {
				func_800F82D4(character_getActiveIndex(), 0);
				func_80803660_chdiggerboss(arg0, ASSET_1733_DIALOG_GRUNTY_HAG_1_EXPLOSION, 0x10E);
				func_80803BE8_chdiggerboss(arg0, 0x30, 8);
			}
			break;
		case 0x2F:
			if (func_80101DDC(arg0) != 0) {
				func_80805D64_chdiggerboss(arg0, 0x31);
			}
			break;
		case 0x31:
			if (func_80805DF4_chdiggerboss(arg0) != 0) {
				if (sp44->unk2 != 0x28) {
					func_80802F00_chdiggerboss(arg0, 0x32);
				}
				else {
					func_80807754_chdiggerboss(arg0, 0x37, 8.0f);
				}
			}
			break;
		case 0x32:
			if (func_80101DDC(arg0) != 0) {
				func_80802FEC_chdiggerboss(arg0, 0x34, 2);
			}
			break;
		case 0x33:
			if (func_80802D00_chdiggerboss(arg0) != 0) {
				func_80806A78_chdiggerboss(arg0, 0x35, &D_80809CB0_chdiggerboss);
			}
			break;
		case 0x34:
			if (func_80802D00_chdiggerboss(arg0) != 0) {
				func_80806A78_chdiggerboss(arg0, 0x35, &D_80809CB0_chdiggerboss);
			}
			break;
		case 0x35:
			if (func_808066A0_chdiggerboss(arg0) != 0) {
				func_80802878_chdiggerboss(arg0, 3, 1);
				func_80803BE8_chdiggerboss(arg0, 0x36, 3);
			}
			break;
		case 0x36:
			if (func_80101DDC(arg0) != 0) {
				func_80807754_chdiggerboss(arg0, 0x37, 8.0f);
			}
			break;
		case 0x37:
			func_8080783C_chdiggerboss(arg0, 0x31);
			break;
		case 0x38:
			if (func_80101DDC(arg0) != 0) {
				func_800F82D4(character_getActiveIndex(), 0);
				if (func_80802170_chdiggerboss(arg0, 0xC) == 0) {
					func_8080290C_chdiggerboss(arg0, 0x3C, 0x20);
					func_80803660_chdiggerboss(arg0, ASSET_1734_DIALOG_GRUNTY_HAG_1_LOSING_POWER, 0x14C);
				}
				else {
					sp30 = func_80802228_chdiggerboss(arg0);
					func_80804A50_chdiggerboss(sp30, 0);
					for (sp2C = 0; sp2C < 4; sp2C++) {
						func_80805448_chdiggerboss(sp30, sp2C, 2);
					}
					func_808041E4_chdiggerboss(sp30, 4);
					func_80802878_chdiggerboss(arg0, 3, 1);
					func_80803660_chdiggerboss(arg0, ASSET_1729_DIALOG_GRUNTY_HAG_1_FIGHT_TO_THE_DEATH, 0x10E);
				}
				func_80803BE8_chdiggerboss(arg0, 0x39, 8);
			}
			break;
		case 0x3A:
			switch (func_808066A0_chdiggerboss(arg0))
			{
			case 1:
				func_80806A78_chdiggerboss(arg0, 0x3A, &D_80809CC0_chdiggerboss);
				break;
			case 2:
				func_80803BE8_chdiggerboss(arg0, 0x3B, 8);
				if (func_80802170_chdiggerboss(arg0, 0xD) == 0) {
					func_8080290C_chdiggerboss(arg0, 0x40, 0x20);
					func_80803660_chdiggerboss(arg0, ASSET_172A_DIALOG_GRUNTY_HAG_1_MINIONS, 0x14C);
				}
				else {
					func_8080041C_chdiggerboss(func_80802228_chdiggerboss(arg0), 0x14);
					func_80806A78_chdiggerboss(arg0, 0x3C, &D_80809CD0_chdiggerboss);
					func_80806EE4_chdiggerboss(arg0, 1);
				}
				break;
			}
			break;
		case 0x3C:
			switch (func_808066A0_chdiggerboss(arg0))
			{
			case 1:
				func_80806A78_chdiggerboss(arg0, 0x3C, &D_80809CD0_chdiggerboss);
				break;
			case 2:
				if (func_80802170_chdiggerboss(arg0, 0xE) == 0) {
					func_80803BE8_chdiggerboss(arg0, 0x3D, 8);
					func_8080290C_chdiggerboss(arg0, 0x44, 0x20);
					func_80803660_chdiggerboss(arg0, ASSET_172B_DIALOG_GRUNTY_HAG_1_TOXIC_GAS, 0x14C);
				}
				else {
					sp24 = func_80802228_chdiggerboss(arg0);
					func_80806A78_chdiggerboss(arg0, 0x3E, &D_80809CE0_chdiggerboss);
					func_80806EE4_chdiggerboss(arg0, 1);
					func_80807DC0_chdiggerboss(arg0, 2);
					func_808080C0_chdiggerboss(sp24, 2);
				}
				break;
			}
			break;
		case 0x3E:
			switch (func_808066A0_chdiggerboss(arg0))
			{
			case 1:
				func_80806A78_chdiggerboss(arg0, 0x3E, &D_80809CE0_chdiggerboss);
				break;
			case 2:
				func_808080C0_chdiggerboss(func_80802228_chdiggerboss(arg0), 0);
				func_80807DF4_chdiggerboss(arg0);
				if (func_808021E8_chdiggerboss(arg0, 0xB) == 0) {
					func_80803BE8_chdiggerboss(arg0, 0x3F, 8);
					func_80802BE0_chdiggerboss(arg0, 3.0f);
					func_80802878_chdiggerboss(arg0, 3, 1);
					func_80803660_chdiggerboss(arg0, ASSET_172C_DIALOG_GRUNTY_HAG_1_BIG_SPELL, 0x10E);
				}
				else
				{
					func_80802BE0_chdiggerboss(arg0, 1.0f);
					sp44->unkCD = 1;
					func_80808470_chdiggerboss(arg0, 0x40);
				}
				break;
			}
			break;
		case 0x40:
			func_80808258_chdiggerboss(arg0);
			break;
		case 0x41:
			if (func_80101DDC(arg0) != 0) {
				func_80803BE8_chdiggerboss(arg0, 0x42, 1);
			}
			break;
		case 0x43:
			if (func_808091E4_chdiggerboss(arg0) == 0) {
				func_80802878_chdiggerboss(arg0, 5, 1);
				func_80803BE8_chdiggerboss(arg0, 0x44, -1);
				sp44->unkF8 = 0.4f;
			}
			break;
		case 0x44:
			if (timer_reachedZero(&sp44->unkF8) != 0) {
				sp20 = func_80802248_chdiggerboss(arg0);
				func_800F7B9C(sp20, 0x63U);
				func_800F7C58(sp20, 0x61, 2);
				func_80803BE8_chdiggerboss(arg0, 0x45, -1);
				sp44->unkF8 = 1.0f;
			}
			break;
		case 0x45:
			if (timer_reachedZero(&sp44->unkF8) != 0)
			{
				if (game_isReplayMinigame() != 0)
				{
					func_800FDC28(0U);
					_gcfrontend_entrypoint_10();
				}
				else
				{
					func_80803660_chdiggerboss(arg0, ASSET_14D8_DIALOG_KAZOOIE_CK_HAG_1_DEFEATED, 0x10E);
					func_80803BE8_chdiggerboss(arg0, 0x46, -1);
				}
			}
			break;
		case 0x47:
			if (func_80101DDC(arg0) != 0)
			{
				func_80803BE8_chdiggerboss(arg0, 0x48, 8);
				if (game_isReplayMinigame() != 0)
				{
					func_80803660_chdiggerboss(arg0, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x144);
				}
			}
			break;
		case 0x48:
			break;
	}
	if (arg0->unk70_3)
	{
		_suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1U), arg0->unk0, 0U);
	}
}

//Grunty
void func_808019A8_chdiggerboss(Actor* arg0)
{
	func_808027F4_chdiggerboss(arg0);
	func_80802EF8_chdiggerboss(arg0);
	func_80807B4C_chdiggerboss(arg0);
	func_8080666C_chdiggerboss(arg0);
	func_808059CC_chdiggerboss(arg0);
	func_8080843C_chdiggerboss(arg0);
	_suexpression_entrypoint_8(arg0, 1U);
}

// Gruntilda message handler.
s32 func_80801A04_chdiggerboss(Actor *actor, s32 msg, s32 arg)
{
    Actor *partner;
    s32 unk_0;
    Actor *hag1;
    s32 i;
    f32 vec[3];

    switch (msg) {
        case EVENT_49_MAP_LOADED:
            partner = spawn_child_actor(PROP_203_HAG_1_BOSS, &actor);
            actor->unk3C = partner->unk0;
            partner->unk3C = actor->unk0;
            break;
        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return func_80802718_chdiggerboss(actor, arg & 0xFFFF, (arg & 0xFFFF0000) >> 16);
        case EVENT_20_OPTION_MENU_CALLBACK:
            func_80803078_chdiggerboss(actor, event_getPointer(), ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            return 1;
        case EVENT_95_ACTOR_SPAWNED:
            func_80801DE0_chdiggerboss(actor);
            return 1;
        case EVENT_0B_CAMERA_PATH_ENDED:
            return func_80802AB8_chdiggerboss(actor, arg);
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80803694_chdiggerboss(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            return 1;
        case EVENT_2F_ACTOR_DIALOG_EVENT:
            func_808039C0_chdiggerboss(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            return 1;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            func_808029C8_chdiggerboss(actor);
            return 1;
        case EVENT_1F_ACTOR_PRE_DRAW:
            func_80800568_chdiggerboss(actor, *(void **) &arg);
            return 1;
        case EVENT_9C_ACTOR_PRE_SKELETON:
            func_808005DC_chdiggerboss(actor, *(void **) &arg);
            return 1;
        case EVENT_40_ACTOR_KILLED:
            if (((DiggerBossAdditionalMem0 *) actor_getAdditionalMem(actor, 0))->unk3 != 0) {
                func_808086E8_chdiggerboss(actor, *(ActorMarker **) &arg);
            } else {
                func_80806DC4_chdiggerboss(actor, *(ActorMarker **) &arg);
            }
            return 1;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            switch (arg) {
                case 0:
                    func_80806CF8_chdiggerboss(actor, arg);
                    return 1;
                case 1:
                case 2:
                    func_80807304_chdiggerboss(actor, arg);
                    return 1;
                case 4:
                    func_80807E3C_chdiggerboss(actor, arg);
                    return 1;
                case 5:
                    func_808085E0_chdiggerboss(actor, arg);
            }
            break;
        case EVENT_96_PLAYER_RESPAWN:
            if (game_isReplayMinigame() == 0) {
                return 0;
            }
            func_80803660_chdiggerboss(actor, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x46);
            return 1;
        case EVENT_9F_PLAYER_DIED:
            hag1 = func_80802228_chdiggerboss(actor);
            for (i = 0; i < 4; i++) {
                func_80805448_chdiggerboss(hag1, i, 0);
            }
            func_800FDC28(0);
            func_80800618_chdiggerboss(actor, 0, 0);
            if (func_80802288_chdiggerboss(actor) != 0) {
                game_isReplayMinigame();
                func_80803BE8_chdiggerboss(actor, 0x48, 8);
            } else {
                func_80803BE8_chdiggerboss(actor, 0x47, 2);
            }
            return 1;
        case EVENT_29_MODEL_LOADED:
            _suexpression_entrypoint_7(actor, 1, 0x22);
            return 1;
        case EVENT_2A_MODEL_UNLOADED:
            _suexpression_entrypoint_8(actor, 1);
            return 1;
        case EVENT_A2_GET_TARGET_POINTS:
            if (!actor->unk7C_12 || func_80802288_chdiggerboss(actor) == 0) {
                return 0;
            }
            func_80802298_chdiggerboss(actor, B_8080A300_chdiggerboss);
            event_setPointer(B_8080A300_chdiggerboss);
            return 1;
        case EVENT_90_EXPLODER_CREATED:
            func_80809310_chdiggerboss(actor);
            return 1;
        case EVENT_8D_GET_EXPLOSION_CENTER:
            ml_vec3f_copy(vec, actor->position);
            vec[1] += 250.0f;
            event_setVec3(vec);
            return 1;
        case EVENT_B5_PLAYER_REMOVED:
            func_80806CA4_chdiggerboss(actor, arg);
            return 1;
        default:
            return 0;
    }
    return 1;
}

//Grunty Spawned
void func_80801DE0_chdiggerboss(Actor* arg0)
{
	DiggerBossAdditionalMem0* sp34;
	Actor* sp30;
	Hag1AdditionalMem0* sp2C;
	s32 sp28;
	s32 sp24;
	Actor* temp_v0_2;
	s16 temp_v1;

	sp34 = actor_getAdditionalMem(arg0, 0U);
	func_80109FE8(arg0, 0);
	func_80807B18_chdiggerboss(arg0);
	func_80806648_chdiggerboss(arg0);
	func_808059A4_chdiggerboss(arg0);
	if (sp34->unkA0 == 0)
	{
		switch (map_getCurrent())
		{
		case MAP_15D_CK_CAULDRON_KEEP:
			if (flag_getValue(FLAG_044_HAS_ENTERED_HAG_1_FIGHT) == 0)
			{
				func_8080290C_chdiggerboss(arg0, 0x1C, 0x20);
				func_80803660_chdiggerboss(arg0, ASSET_171C_DIALOG_HAG_1_ENTER_CAULDRON_KEEP, 0x144);
				func_800F82D4(character_getActiveIndex(), 1);
				character_setIdealRotation(character_getActiveIndex(), arg0->rotation);
				event_sendToActorsOfType(PROP_4F1_HAG_1_BOSS_DOOR, EVENT_07_ACTIVATE, 0);
				return;
			}
			actor_mark_delete(arg0);
			actor_mark_delete(func_80802228_chdiggerboss(arg0));
			return;
		case MAP_19A_CK_CAULDRON_KEEP_HAG_1:
			if (flag_getValue(FLAG_044_HAS_ENTERED_HAG_1_FIGHT) == 0)
			{
				func_800F82D4(character_getActiveIndex(), 1);
				character_setIdealRotation(character_getActiveIndex(), arg0->rotation);
				func_8080290C_chdiggerboss(arg0, 0xD, 0x2020);
				_chintrotext_entrypoint_1(ASSET_18B9_DIALOG_BOSS_NAMES, 0xF, 1, 0);
				func_800FDC28(1U);
				func_800C964C(0x14);
				return;
			}
			func_80802878_chdiggerboss(arg0, 3, 1);
			func_80800180_chdiggerboss(arg0, 8);
			func_80803660_chdiggerboss(arg0, ASSET_171F_DIALOG_GRUNTY_HAG_1_RETRY, 0x10E);
			func_800FDC28(1U);
			return;
		}
	}
	else
	{
		temp_v0_2 = func_80802228_chdiggerboss(arg0);
		sp30 = temp_v0_2;
		sp2C = actor_getAdditionalMem(temp_v0_2, 0U);
		temp_v1 = sp34->unk0;
		switch (temp_v1)
		{
		case 0x2D:
			sp28 = func_80802314_chdiggerboss() < 2;
			func_80804A50_chdiggerboss(sp30, 1);
			func_80807698_chdiggerboss(arg0, sp28);
			if (sp28 != 0)
			{
				sp34->unk2 = 0x32;
				func_80803BE8_chdiggerboss(arg0, 0x2E, 2);
				func_80802878_chdiggerboss(arg0, 3, 1);
				func_808041E4_chdiggerboss(sp30, 2);
				func_800F82D4(character_getActiveIndex(), 2);
				func_800F7C58(character_getActiveIndex(), 0x8A, 1);
			}
			else
			{
				func_808041E4_chdiggerboss(sp30, 3);
			}
			break;
		case 0x37:
			sp24 = func_80802314_chdiggerboss() == 0;
			func_808041E4_chdiggerboss(sp30, 2);
			func_80804A50_chdiggerboss(sp30, 1);
			func_80807698_chdiggerboss(arg0, sp24);
			if (sp24 != 0)
			{
				sp34->unk2 = 0x28;
				func_80803BE8_chdiggerboss(arg0, 0x38, 2);
				func_80802878_chdiggerboss(arg0, 3, 1);
				func_800F82D4(character_getActiveIndex(), 2);
				func_800F7C58(character_getActiveIndex(), 0x8A, 1);
			}
			else
			{
				func_808041E4_chdiggerboss(sp30, 3);
			}
			break;
		}
		sp34->unkA0 = 0;
		arg0->unk74_17 = 0;
		sp2C->unk6 = 1;
	}
}

//Grunty
s32 func_80802158_chdiggerboss(Actor* arg0, s32 arg1) {
    return D_80809EE4_chdiggerboss[arg1];
}

//Grunty
s32 func_80802170_chdiggerboss(Actor* arg0, s32 arg1)
{
	DiggerBossAdditionalMem0* sp1C;
	GameFlag temp_v0_2;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	if (sp1C->unkFC[arg1 + 1] == 0)
	{
		temp_v0_2 = func_80802158_chdiggerboss(arg0, arg1);
		if (temp_v0_2 != 0)
		{
			flag_setValueTrue(temp_v0_2);
		}
		sp1C->unkFC[arg1 + 1] = 1;
		return 0;
	}
	return 1;
}

//Grunty
s32 func_808021E8_chdiggerboss(Actor* arg0, s32 arg1)
{
	if (((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unkFC[arg1 + 1] == 0)
	{
		return 0;
	}
	return 1;
}

//Get the other actor Hag-1 for Grunty and Grunty for Hag-1
Actor* func_80802228_chdiggerboss(Actor* arg0) {
    return actorList_getFromMarker(arg0->unk3C);
}

//Grunty
s32 func_80802248_chdiggerboss(Actor* arg0)
{
	s32 temp_v0;
	s32 var_v1;

	temp_v0 = func_8010D290(0x10000);
	var_v1 = temp_v0;
	if (temp_v0 == -1)
	{
		var_v1 = character_getActiveIndex();
	}
	return var_v1;
}

//Grunty
s32 func_80802288_chdiggerboss(Actor* arg0)
{
	return arg0->unk64_16;
}

//Grunty
void func_80802298_chdiggerboss(Actor* arg0, f32* arg1)
{
	ml_vec3f_copy(arg1, arg0->position);
	ml_translateAngleDist(arg1, arg0->rotation[1], arg0->scale * 600.0f);
	arg1[1] += (arg0->scale * 2500.0f);
}

s32 func_80802314_chdiggerboss(void) {
    return 2 - flag_countTrue(FLAG3_A4F_CK_HAG_1_BATTERY_1_DESTROYED, 2);
}

//Hag-1
void func_8080233C_chdiggerboss(Actor* arg0)
{
	func_80102FDC(arg0, 0.25f);
	func_8010A828(arg0, 3U);
	func_80803DC8_chdiggerboss(arg0, 1, 1);
	func_808008C0_chdiggerboss(arg0, 5, 1);
	func_80803E10_chdiggerboss(arg0);
	func_80804784_chdiggerboss(arg0);
	func_80804C28_chdiggerboss(arg0);
	func_80807640_chdiggerboss(arg0);
	func_80807FD8_chdiggerboss(arg0);
	func_808088AC_chdiggerboss(arg0);
	func_80808C64_chdiggerboss(arg0);
	actor_queueSpawnCall(arg0, 7U);
}

//Hag-1 Update
void func_808023D8_chdiggerboss(Actor* arg0)
{
	Hag1AdditionalMem0* sp3C;
	Actor* temp_v0;
	Actor* temp_v0_2;
	ActorMarker* temp_a0;
	u32 var_s0;

	sp3C = actor_getAdditionalMem(arg0, 0U);
	func_80800200_chdiggerboss(arg0);
	func_80803E84_chdiggerboss(arg0);
	func_808047A8_chdiggerboss(arg0);
	func_80804D44_chdiggerboss(arg0);
	func_80808034_chdiggerboss(arg0);
	func_808088CC_chdiggerboss(arg0);
	func_80808CD0_chdiggerboss(arg0);
	_subaddieaudioloop_entrypoint_4(arg0, arg0->position, (u32)sp3C->unk7, D_80809F04_chdiggerboss);
	if (sp3C->unk7 != 0)
	{
		_subaddieDll_entrypoint_7(arg0, 8);
	}
	for (var_s0 = 0; var_s0 < 8; var_s0++)
	{
		if (func_800F6438(var_s0) != 0)
		{
			func_800F4E5C(var_s0, arg0->position, arg0->rotation, D_80809F10_chdiggerboss, D_80809F1C_chdiggerboss);
		}
	}
	if (arg0->unk3C != NULL)
	{
		temp_v0 = func_808026F8_chdiggerboss(arg0);
		ml_vec3f_copy(temp_v0->position, arg0->position);
		temp_v0->rotation[1] = arg0->rotation[1];
	}
	temp_a0 = sp3C->unk0;
	if (temp_a0 != NULL)
	{
		temp_v0_2 = actorList_getFromMarker(temp_a0);
		ml_vec3f_copy(temp_v0_2->position, arg0->position);
		temp_v0_2->position[1] += 300.0f;
	}
}

//Hag-1
void func_80802550_chdiggerboss(Actor* arg0)
{
	Hag1AdditionalMem0* sp24;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	func_808040D8_chdiggerboss(arg0);
	func_808049A8_chdiggerboss(arg0);
	func_808053BC_chdiggerboss(arg0);
	func_80807664_chdiggerboss(arg0);
	func_80808000_chdiggerboss(arg0);
	func_80808948_chdiggerboss(arg0);
	if (func_801069A4(sp24->unk0) != 0)
	{
		actorMarker_mark_delete(sp24->unk0);
		sp24->unk0 = NULL;
	}
}

//Hag-1 Event handler
s32 func_808025D4_chdiggerboss(Actor *actor, s32 msg, s32 msg_arg)
{
    Hag1AdditionalMem0 *data;
    s32 *unk_0;

    // Matching: taking the address of msg_arg is needed for the match.
    unk_0 = &msg_arg;
    switch (msg) {
        case EVENT_1F_ACTOR_PRE_DRAW:
            func_808006F8_chdiggerboss(actor, (void *) msg_arg);
            return 1;
        case EVENT_9C_ACTOR_PRE_SKELETON:
            func_808007E0_chdiggerboss(actor, (void *) msg_arg);
            return 1;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            switch (msg_arg) {
                case 3:
                    func_8080815C_chdiggerboss(actor, msg_arg);
                    return 1;
                case 6:
                    func_808089BC_chdiggerboss(actor, msg_arg);
                    return 1;
                case 7:
                    data = actor_getAdditionalMem(actor, 0);
                    data->unk0 = spawn_child_actor(PROP_4FF_HAG_1_BOSS_DEFLECT, &actor)->unk0;
            }

            break;
        case EVENT_3F_ACTOR_HIT:
            func_808058B0_chdiggerboss(actor, (ActorMarker *) msg_arg);
        case EVENT_95_ACTOR_SPAWNED:
            break;
        default:
            return 0;
    }
    return 1;
}

Actor* func_808026F8_chdiggerboss(Actor* arg0) {
    return actorList_getFromMarker(arg0->unk3C);
}

//Grunty
s32 func_80802718_chdiggerboss(Actor* arg0, s32 arg1, u32 arg2)
{
	if (_gcdialogcamera_entrypoint_0(arg1, arg2) != 0)
	{
		if (((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk8 != 2)
		{
			func_80802878_chdiggerboss(arg0, 2, 1);
		}
		return 2;
	}
	return 1;
}

void func_80802778_chdiggerboss(Actor* arg0, s32 arg1)
{
	DiggerBossAdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	_capod_entrypoint_2(arg0->unk0, 0x22U, arg1 | 0x80000);
	if (sp1C->unkA == 0)
	{
		func_800F7F98(func_80802248_chdiggerboss(arg0), 1);
		sp1C->unkA = 1;
	}
}

//Grunty
s32 func_808027F4_chdiggerboss(Actor* arg0)
{
	DiggerBossAdditionalMem0* temp_s0;
	s32 temp_v0;

	temp_s0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0 = func_80802248_chdiggerboss(arg0);
	if (temp_s0->unkA != 0)
	{
		func_800F7F98(temp_v0, 0);
		temp_s0->unkA = 0;
	}
	if (temp_s0->unk8 != 0)
	{
		_capod_entrypoint_3(0U);
		_plcamera_entrypoint_8(temp_v0);
		temp_s0->unk8 = 0;
		return 1;
	}
	return 0;
}
//Grunty
void func_80802878_chdiggerboss(Actor* arg0, s32 arg1, s32 arg2)
{
	DiggerBossAdditionalMem0* sp1C;
	s16 temp_v1;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	temp_v1 = sp1C->unk8;
	switch (temp_v1)
	{
	case 0:
		func_80802778_chdiggerboss(arg0, 0);
	case 1:
		_capod_entrypoint_8(1);
		sp1C->unk8 = 2;
	case 2:
		func_808029C8_chdiggerboss(arg0);
		_gcdialogcamera_entrypoint_8();
		_capod_entrypoint_7(arg1, arg2);
		return;
	}
}


//Grunty
void func_8080290C_chdiggerboss(Actor* arg0, s32 arg1, s32 arg2) {
    func_80802938_chdiggerboss(arg0, arg0->unk0, arg1, arg2);
}

void func_80802938_chdiggerboss(Actor* arg0, ActorMarker* arg1, s32 arg2, s32 arg3) {
	DiggerBossAdditionalMem0* sp1C;
	sp1C = actor_getAdditionalMem(arg0, 0U);
	switch (sp1C->unk8)
	{
	case 0:
		func_80802778_chdiggerboss(arg0, arg3);
	case 2:
		sp1C->unk8 = 1;
	case 1:
		_capod_entrypoint_6(arg1, arg2, arg3 | 0x80000);
		return;
	}
}


//Grunty
void func_808029C8_chdiggerboss(Actor* arg0) {
	f32 sp4C[3];
	f32 sp40[3];
	f32 sp30[4];
	f32 temp_f2;
	DiggerBossAdditionalMem0* sp28;

	sp28 = actor_getAdditionalMem(arg0, 0U);
	ml_vec3f_copy(sp4C, arg0->rotation);
	sp4C[1] += sp28->unk10;
	ml_vec3f_copy(sp40, arg0->position);
	ml_translateAngleDist(sp40, arg0->rotation[1], arg0->scale * 400.0f);
	temp_f2 = arg0->scale * sp28->unkC;
	sp30[0] = arg0->scale * 2700.0f;
	sp30[1] = 800.0f * temp_f2;
	sp30[2] = 500.0f * temp_f2;
	sp30[3] = arg0->scale * 2100.0f;
	_gcdialogcamera_entrypoint_3(sp30, 1.0f);
	_gcdialogcamera_entrypoint_4(sp40);
	_gcdialogcamera_entrypoint_5(sp4C);
}

//Grunty
s32 func_80802AB8_chdiggerboss(Actor* arg0, s32 arg1)
{
	switch (arg1)
	{
		case 0x1C:
			func_8080290C_chdiggerboss(arg0, 0x1F, 0x20);
			return 4;
		case 0x1F:
			func_800F82D4(character_getActiveIndex(), 0);
			_gcgoto_entrypoint_2(MAP_19A_CK_CAULDRON_KEEP_HAG_1, 1, 0);
			game_setMapTransitionWithStyle(1, 0x15);
		default:
			break;
		case 0xD:
			func_800F82D4(character_getActiveIndex(), 0);
			func_80803660_chdiggerboss(arg0, ASSET_171D_DIALOG_HAG_1_REVEAL, 0x14C);
			func_8080290C_chdiggerboss(arg0, 0x18, 0x20);
			return 4;
		case 0x18:
			flag_setValueTrue(FLAG_044_HAS_ENTERED_HAG_1_FIGHT);
			_gcfrontend_entrypoint_9(0x2C);
			func_80802878_chdiggerboss(arg0, 3, 1);
			func_80803BE8_chdiggerboss(arg0, 2, 2);
			return 4;
		case 0x3B:
			func_80805D64_chdiggerboss(arg0, 0x27);
			return 4;
	}
	return 3;
}

//Grunty
void func_80802BE0_chdiggerboss(Actor* arg0, f32 arg1) {
	((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unkC = arg1;
}

void func_80802C0C_chdiggerboss(Actor* arg0)
{
	func_800F4AF4(func_80802248_chdiggerboss(arg0), 0x14);
	func_80802C40_chdiggerboss(arg0);
}
void func_80802C40_chdiggerboss(Actor* arg0)
{
	f32 sp2C[3];
	s32 pad;
	s32 sp24;
	sp24 = func_80802248_chdiggerboss(arg0);
	ml_vec3f_copy(sp2C, arg0->position);
	sp2C[1] += 500.0f;
	_plcamera_entrypoint_9(sp24, sp2C, 0.0f);
	func_80116088(func_80110014(character_getCamera(sp24)), sp2C);
}

void func_80802CB4_chdiggerboss(Actor* arg0)
{
    func_800F4B20(func_80802248_chdiggerboss(arg0));
}

//Grunty
void func_80802CDC_chdiggerboss(Actor* arg0) {
	((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk42 = 0;
}

//Grunty
s32 func_80802D00_chdiggerboss(Actor* arg0)
{
	DiggerBossAdditionalMem0* temp_s1;
	NewOptionMenu* temp_a2;

	temp_s1 = actor_getAdditionalMem(arg0, 0U);
	temp_a2 = &((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk10C;
	switch (temp_s1->unk40)
	{
		case 1:
			func_80803224_chdiggerboss(arg0);
			break;
		case 2:
			_gcnewoption_entrypoint_0(temp_a2);
			break;
		case 3:
			_gcnewoption_entrypoint_0(temp_a2);
			if (timer_reachedZero(&temp_s1->unk4C) != 0)
			{
				_gcnewoption_entrypoint_37(temp_a2, 1U);
			}
			break;
		case 4:
			_gcnewoption_entrypoint_7(temp_a2);
			temp_s1->unk42 = 0;
			func_8010A828(arg0, 1U);
			if ((temp_s1->unk41 != 0) && (func_80802170_chdiggerboss(arg0, 3) == 0))
			{
				func_80802878_chdiggerboss(arg0, 5, 1);
				func_80803660_chdiggerboss(arg0, ASSET_172F_DIALOG_GRUNTY_HAG_1_QUIZ_CORRECT, 0x106);
				temp_s1->unk40 = 6U;
				temp_s1->unk46 = 1;
			}
			else if ((temp_s1->unk41 == 0) && (func_80802170_chdiggerboss(arg0, 4) == 0))
			{
				func_80802878_chdiggerboss(arg0, 5, 1);
				func_80803660_chdiggerboss(arg0, ASSET_1730_DIALOG_GRUNTY_HAG_1_QUIZ_WRONG, 0x106);
				temp_s1->unk40 = 6U;
				temp_s1->unk46 = 1;
			}
			else
			{
				func_80800180_chdiggerboss(arg0, 6);
				temp_s1->unk40 = 5U;
			}
			break;
		case 5:
			if (func_80101DDC(arg0) != 0)
			{
				func_800F82D4(character_getActiveIndex(), 0);
				func_80800618_chdiggerboss(arg0, 0, 0);
				func_80800180_chdiggerboss(arg0, 8);
				temp_s1->unk40 = 0U;
				return 1;
			}
			break;
		case 6:
			if (temp_s1->unk46 == 0)
			{
				func_80800180_chdiggerboss(arg0, 6);
				temp_s1->unk40 = 5U;
			}
			break;
		case 0:
			break;
	}
	return 0;
}
//Grunty
void func_80802EF8_chdiggerboss(Actor* arg0)
{
}

//Grunty
void func_80802F00_chdiggerboss(Actor* arg0, s32 arg1)
{
	u32 sp44;
	f32 sp38[3];
	f32 sp2C[3];

	func_80803BE8_chdiggerboss(arg0, arg1, 2);
	func_80802878_chdiggerboss(arg0, 3, 1);
	func_80800618_chdiggerboss(arg0, 0, 1);
	func_808056B8_chdiggerboss(func_80802228_chdiggerboss(arg0));
	sp44 = character_getActiveIndex();
	character_getCoords(sp44, sp38);
	if (ml_vec3f_horizontal_distance_zero_likely(sp38, arg0->position) < 550.0f) {
		ml_vec3f_getVecFromYaw(sp2C, func_800F1DF4(arg0->position, sp38), 550.0f);
		ml_vec3f_add(sp2C, arg0->position);
		sp2C[1] = sp38[1];
		func_800F8418(sp44, sp2C);
	}
	func_800F7F98(sp44, 1);
}
//Grunty
void func_80802FEC_chdiggerboss(Actor* arg0, s32 arg1, s32 arg2) {
	DiggerBossAdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unk40 = 1;
	temp_v0->unk43 = (s8)arg2;
	temp_v0->unk44 = func_80803424_chdiggerboss(arg0, arg2);
	func_800F7F98(character_getActiveIndex(), 0);
	func_800F8300(character_getActiveIndex(), 2, arg0->position);
	func_80803BE8_chdiggerboss(arg0, arg1, 4);
}

//Grunty
void func_80803078_chdiggerboss(Actor *actor, NewOptionMenu *menu, s32 correct_index, u32 event)
{
    DiggerBossAdditionalMem0 *data;
    u8 *unk_0;
    s32 is_correct;
    DiggerBossAdditionalMem0 *data_tmp;

    data_tmp = actor_getAdditionalMem(actor, 0);
    data = data_tmp;
    switch (event) {
        case 0:
            func_80803338_chdiggerboss(menu);
            return;
        case 2:
            func_80803610_chdiggerboss(actor);
            data->unk40 = 4;
            return;
        case 4:
            is_correct = _gcnewoption_entrypoint_3(menu) == correct_index;
            data->unk48 = 0;
            data->unk41 = is_correct;
            func_80803610_chdiggerboss(actor);

            if (is_correct != 0) {
                _gcnewoption_entrypoint_38(menu, 1);
                func_800FC660(0xE);
                return;
            }

            _gcnewoption_entrypoint_37(menu, 1);
            func_800FC660(0xF);
            return;
        case 5:
            data->unk41 = 0;
            data->unk48 = 0;
            func_80803610_chdiggerboss(actor);
            _gcnewoption_entrypoint_37(menu, 1);
            func_800FC660(0xF);
            return;
        case 3:
            func_80803610_chdiggerboss(actor);
            data->unk40 = 4;
            return;
        case 9:
            func_800CE8D8(8, 5.0f, 5);
            func_800CE928(8, _chdiggerboss_entrypoint_2, actor->unk0);
            func_800CEA38(8, 1);
            func_800CE88C(8, 1);
            return;

        case 10:
            if (data_tmp->unk48 == 0) {
                data_tmp->unk40 = 3;
                data_tmp->unk4C = 0.4f;
            }
    }
}

//Grunty
void func_80803224_chdiggerboss(Actor* arg0)
{
	NewOptionMenu* optionState;
	DiggerBossAdditionalMem0* temp_s1;

	temp_s1 = actor_getAdditionalMem(arg0, 0U);
	optionState = &((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk10C;
	bzero(optionState, _gcnewoption_entrypoint_2());
	_gcnewoption_entrypoint_5(optionState, _gcnewoption_entrypoint_35, 0U, temp_s1->unk44, arg0->unk0);
	_gcnewoption_entrypoint_8(optionState, 3U);
	_gcnewoption_entrypoint_9(optionState, 3U);
	_gcnewoption_entrypoint_10(optionState, 2U);
	_gcnewoption_entrypoint_14(optionState, 0U, 0U, 0U, 4.0f);
	_gcnewoption_entrypoint_32(optionState, ZOOMBOX_SPRITE_22_GRUNTY);
	_gcnewoption_entrypoint_30(optionState, D_80809F34_chdiggerboss);
	_gcnewoption_entrypoint_28(optionState);
	_gcnewoption_entrypoint_29(optionState, 1);
	_gcnewoption_entrypoint_11(optionState);
	temp_s1->unk40 = 2;
	temp_s1->unk42 = 1;
	temp_s1->unk48 = 1;
	func_8010A828(arg0, 9U);
}

void func_80803338_chdiggerboss(NewOptionMenu* arg0) {
	u32 var_s0;
	for (var_s0 = 0; var_s0 < 3; var_s0++)
	{
		_gcnewoption_entrypoint_12(arg0, var_s0, (var_s0 + 0xA));
		_gcnewoption_entrypoint_21(arg0, var_s0);
	}
}

//Grunty
u8* func_808033A0_chdiggerboss(Actor* arg0, s32 arg1, s32* arg2) {
	DiggerBossAdditionalMem0* temp_v1;

	temp_v1 = actor_getAdditionalMem(arg0, 0U);
	switch (arg1)
	{
		case 0:
			*arg2 = 0x14;
			return &temp_v1->unk50;
		case 1:
			*arg2 = 0x14;
			return &temp_v1->unk53;
		case 2:
			*arg2 = 0x14;
			return &temp_v1->unk56;
		default:
			return NULL;
	}
}

//Grunty
s32 func_80803424_chdiggerboss(Actor* arg0, s32 arg1)
{
	s32 sp34;
	u8* temp_s2;
	s32 var_s0;
	s32 var_s1;

	temp_s2 = func_808033A0_chdiggerboss(arg0, arg1, &sp34);
	var_s0 = rand_iBounded(0, sp34);
	for (var_s1 = 0; var_s1 < sp34; var_s1++)
	{
		if (func_80803524_chdiggerboss(temp_s2, var_s0) == 0)
		{
			func_80803558_chdiggerboss(temp_s2, var_s0, 1);
			return D_80809F28_chdiggerboss[arg1][0] + var_s0;
		}
		var_s0 += 1;
		if (var_s0 == sp34)
		{
			var_s0 = 0;
		}
	}
	bzero(temp_s2, (sp34 + 7) >> 3);
	var_s0 = rand_iBounded(0, sp34);
	func_80803558_chdiggerboss(temp_s2, var_s0, 1);
	return D_80809F28_chdiggerboss[arg1][0] + var_s0;
}

//Hag-1
s32 func_80803524_chdiggerboss(u8* arg0, s32 arg1)
{
	s32 tempV0;
	if (arg0[arg1 >> 3] & (1 << (arg1 & 7)))
	{
		tempV0 = 1;
	}
	else
		tempV0 = 0;
	return tempV0;
}

//Hag-1
void func_80803558_chdiggerboss(u8* arg0, s32 arg1, s32 arg2) {
	u8* temp_v0;
	u8* temp_v0_2;

	if (arg2 != 0) {
		temp_v0 = (arg1 >> 3) + arg0;
		*temp_v0 |= 1 << (arg1 & 7);
		return;
	}
	temp_v0_2 = (arg1 >> 3) + arg0;
	*temp_v0_2 &= ~(1 << (arg1 & 7));
}

void chdiggerboss_entrypoint_2(s32 arg0, ActorMarker* arg1)
{
	Actor* sp1C;
	DiggerBossAdditionalMem0* sp18;
	NewOptionMenu* optionState;

	sp1C = actorList_getFromMarker(arg1);
	sp18 = actor_getAdditionalMem(sp1C, 0U);
	optionState = &((DiggerBossAdditionalMem0*)actor_getAdditionalMem(sp1C, 0U))->unk10C;
	if (sp18->unk40 == 2) {
		_gcnewoption_entrypoint_37(optionState, 1U);
	}
}

void func_80803610_chdiggerboss(Actor* arg0)
{
	if (func_800CEAA8(8) != 0)
	{
		func_800CE928(8, 0, NULL);
		func_800CE88C(8, 0);
		func_800CEBD8(8, 0);
	}
}

//Grunty
void func_80803660_chdiggerboss(Actor* arg0, s32 arg1, s32 arg2)
{
	_subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, ZOOMBOX_SPRITE_22_GRUNTY);
}

//Grunty
void func_80803694_chdiggerboss(Actor* arg0, s32 arg1, s32 arg2)
{
	DiggerBossAdditionalMem0* sp24;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	switch (arg1)
	{
		case ASSET_171D_DIALOG_HAG_1_REVEAL:
			return;
		case ASSET_171E_DIALOG_GRUNTY_HAG_1_INTRO:
		case ASSET_171F_DIALOG_GRUNTY_HAG_1_RETRY:
			func_80803BE8_chdiggerboss(arg0, 4, 3);
			return;
		case ASSET_1720_DIALOG_GRUNTY_HAG_1_LASERS_1:
			func_800FDC28(0x14U);
			func_80805A00_chdiggerboss(arg0, 6);
			return;
		case ASSET_172E_DIALOG_GRUNTY_HAG_1_QUIZ_INTRO:
			func_80802FEC_chdiggerboss(arg0, 9, 0);
			return;
		case ASSET_172F_DIALOG_GRUNTY_HAG_1_QUIZ_CORRECT:
		case ASSET_1730_DIALOG_GRUNTY_HAG_1_QUIZ_WRONG:
			func_80802878_chdiggerboss(arg0, 3, 1);
			if (func_80802170_chdiggerboss(arg0, 2) == 0)
			{
				func_80803660_chdiggerboss(arg0, ASSET_1722_DIALOG_GRUNTY_HAG_1_SPELLS, 0x106);
				return;
			}
			func_800C0850();
			sp24->unk46 = 0;
			return;
		case ASSET_1722_DIALOG_GRUNTY_HAG_1_SPELLS:
			sp24->unk46 = 0;
			return;
		case ASSET_1721_DIALOG_GRUNTY_HAG_1_LASERS_2:
			func_80805A00_chdiggerboss(arg0, 0xE);
			return;
		case ASSET_1723_DIALOG_GRUNTY_HAG_1_MORTAR_CANNON_1:
			func_80807280_chdiggerboss(arg0, 0x16, &D_80809CF0_chdiggerboss);
			return;
		case ASSET_1724_DIALOG_GRUNTY_HAG_1_MORTAR_CANNON_2:
			func_80807280_chdiggerboss(arg0, 0x1E, &D_80809D00_chdiggerboss);
			return;
		case ASSET_1725_DIALOG_GRUNTY_HAG_1_EXHAUST_PORT:
			func_8080290C_chdiggerboss(arg0, 0x3B, 0);
			func_80803660_chdiggerboss(arg0, ASSET_1726_DIALOG_GRUNTY_HAG_1_DRILL, 0x14C);
			return;
		case ASSET_1731_DIALOG_GRUNTY_HAG_1_FIRST_HIT:
			func_80803BE8_chdiggerboss(arg0, 0xC, 3);
			return;
		case ASSET_1732_DIALOG_GRUNTY_HAG_1_SECOND_HIT:
			func_80803BE8_chdiggerboss(arg0, 0x14, 3);
			return;
		case ASSET_1733_DIALOG_GRUNTY_HAG_1_EXPLOSION:
			func_80803BE8_chdiggerboss(arg0, 0x2F, 3);
			return;
		case ASSET_1734_DIALOG_GRUNTY_HAG_1_LOSING_POWER:
			func_80802878_chdiggerboss(arg0, 3, 1);
			func_80803660_chdiggerboss(arg0, ASSET_1729_DIALOG_GRUNTY_HAG_1_FIGHT_TO_THE_DEATH, 0x10E);
			return;
		case ASSET_1729_DIALOG_GRUNTY_HAG_1_FIGHT_TO_THE_DEATH:
			func_80806A78_chdiggerboss(arg0, 0x3A, &D_80809CC0_chdiggerboss);
			func_80806EE4_chdiggerboss(arg0, 1);
			sp24->unk4 = 1;
			return;
		case ASSET_172A_DIALOG_GRUNTY_HAG_1_MINIONS:
			func_80806A78_chdiggerboss(arg0, 0x3C, &D_80809CD0_chdiggerboss);
			func_80806EE4_chdiggerboss(arg0, 1);
			return;
		case ASSET_172B_DIALOG_GRUNTY_HAG_1_TOXIC_GAS:
			func_80806A78_chdiggerboss(arg0, 0x3E, &D_80809CE0_chdiggerboss);
			func_80806EE4_chdiggerboss(arg0, 1);
			func_80807DC0_chdiggerboss(arg0, 2);
			func_808080C0_chdiggerboss(func_80802228_chdiggerboss(arg0), 2);
			return;
		case ASSET_172C_DIALOG_GRUNTY_HAG_1_BIG_SPELL:
			func_80808470_chdiggerboss(arg0, 0x40);
			return;
		case ASSET_172D_DIALOG_GRUNTY_HAG_1_WINKYBUNION:
			func_80802BE0_chdiggerboss(arg0, 1.0f);
			func_80808560_chdiggerboss(arg0);
			return;
		case ASSET_1735_DIALOG_GRUNTY_HAG_1_DROPPED_SPELL:
			func_80809150_chdiggerboss(arg0);
			return;
		case ASSET_14D8_DIALOG_KAZOOIE_CK_HAG_1_DEFEATED:
			func_800FDC28(0U);
			_gcgoto_entrypoint_1(0x191U, 1U);
			return;
		case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
			if (arg2 > 0) {
				_gcfrontend_entrypoint_11();
				return;
			}
			_gcfrontend_entrypoint_10();
			return;
	}
}
//Grunty
void func_808039C0_chdiggerboss(Actor* arg0, s32 arg1, s32 arg2)
{
	Actor* temp_s2;
	s32 var_s0;
	s32 var_s0_2;

	temp_s2 = func_80802228_chdiggerboss(arg0);
	switch (arg1)
	{
		case ASSET_1720_DIALOG_GRUNTY_HAG_1_LASERS_1:
			func_80805448_chdiggerboss(temp_s2, 0, 1);
			func_80805448_chdiggerboss(temp_s2, 2, 1);
			return;
		case ASSET_1721_DIALOG_GRUNTY_HAG_1_LASERS_2:
			for (var_s0 = 0; var_s0 < 4; var_s0++)
			{
				func_80805448_chdiggerboss(temp_s2, var_s0, 1);
			}
			return;
		case ASSET_1723_DIALOG_GRUNTY_HAG_1_MORTAR_CANNON_1:
			func_8080041C_chdiggerboss(temp_s2, 0xE);
			return;
		case ASSET_1724_DIALOG_GRUNTY_HAG_1_MORTAR_CANNON_2:
			func_8080041C_chdiggerboss(temp_s2, 0x10);
			return;
		case ASSET_1725_DIALOG_GRUNTY_HAG_1_EXHAUST_PORT:
			switch (arg2) 
			{
				case 1:
					func_8080041C_chdiggerboss(temp_s2, 0x12);
					return;
				case 2:
					func_80805448_chdiggerboss(temp_s2, 0, 1);
					func_80805448_chdiggerboss(temp_s2, 3, 1);
					return;
			}
			break;
		case ASSET_1726_DIALOG_GRUNTY_HAG_1_DRILL:
			if (arg2 == 1) 
			{
				func_80804A50_chdiggerboss(temp_s2, 2);
				return;
			}
		default:
			return;
		case ASSET_1734_DIALOG_GRUNTY_HAG_1_LOSING_POWER:
			switch (arg2) 
			{
				case 1:
					func_80804A50_chdiggerboss(temp_s2, 0);
					return;
				case 2:
					var_s0_2 = 0;
					do {
						func_80805448_chdiggerboss(temp_s2, var_s0_2, 2);
						var_s0_2 += 1;
					} while (var_s0_2 != 4);
					return;
				case 3:
					func_808041E4_chdiggerboss(temp_s2, 4);
					return;
			}
			break;
		case ASSET_172A_DIALOG_GRUNTY_HAG_1_MINIONS:
			switch (arg2) 
			{
				case 1:
					func_8080041C_chdiggerboss(temp_s2, 0x14);
					return;
				case 2:
					func_80807DC0_chdiggerboss(arg0, 1);
					return;
			}
			break;
		case ASSET_172B_DIALOG_GRUNTY_HAG_1_TOXIC_GAS:
			if (arg2 == 1)
			{
				func_808080C0_chdiggerboss(func_80802228_chdiggerboss(arg0), 1);
			}
			break;
	}
}

//Grunty
void func_80803BE8_chdiggerboss(Actor* arg0, s32 arg1, s32 arg2)
{
	s32 var_s0;
	DiggerBossAdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unk0 = (s16)arg1;
	if (arg2 != -1)
	{
		func_80800180_chdiggerboss(arg0, arg2);
	}
	switch (arg1)
	{
		case 6:
			func_80805448_chdiggerboss(func_80802228_chdiggerboss(arg0), 0, 1);
			func_80805448_chdiggerboss(func_80802228_chdiggerboss(arg0), 2, 1);
			temp_v0->unk20 = 40.0f;
			temp_v0->unk1C = 10.0f;
			return;
		case 14:
			for (var_s0 = 0; var_s0 < 4; var_s0++)
			{
				func_80805448_chdiggerboss(func_80802228_chdiggerboss(arg0), var_s0, 1);
			}
			temp_v0->unk1C = 10.0f;
			temp_v0->unk20 = -60.0f;
			return;
		case 39:
			func_80805448_chdiggerboss(func_80802228_chdiggerboss(arg0), 0, 1);
			func_80805448_chdiggerboss(func_80802228_chdiggerboss(arg0), 3, 1);
			temp_v0->unk30 = 5.0f;
			temp_v0->unk34 = 5.0f;
			temp_v0->unk3C = 40.0f;
			temp_v0->unk20 = 40.0f;
			temp_v0->unk38 = 250.0f;
			return;
		case 49:
			for (var_s0 = 0; var_s0 < 4; var_s0++)
			{
				func_80805448_chdiggerboss(func_80802228_chdiggerboss(arg0), var_s0, 1);
			}
			temp_v0->unk30 = 5.0f;
			temp_v0->unk34 = 5.0f;
			temp_v0->unk3C = 60.0f;
			temp_v0->unk38 = 350.0f;
			temp_v0->unk20 = -60.0f;
			return;
	}
}

//Hag-1
void func_80803DC8_chdiggerboss(Actor* arg0, s32 arg1, s32 arg2)
{
	((Hag1AdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk4 = arg1;
	if (arg2 != -1)
	{
		func_8080041C_chdiggerboss(arg0, arg2);
	}
}

//Hag-1
void func_80803E10_chdiggerboss(Actor* arg0)
{
	Hag1AdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	sp1C->unkB = 0;
	sp1C->unkC = 0;
	sp1C->unkD = 0;
	sp1C->unk14 = rand_fBounded(0.85f, 2.5f);
	sp1C->unkA = func_800E8B74(0U);
	func_800E8D5C(sp1C->unkA, D_80809F98_chdiggerboss, 3U);
}

//Hag-1
void func_80803E84_chdiggerboss(Actor* arg0)
{
	Hag1AdditionalMem0* temp_v0;
	f32 sp30;
	s32 sp2C;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	switch (temp_v0->unk8)
	{
		case 0:
			break;
		case 1:
			temp_v0->unkD = _subaddieaudioloop_entrypoint_7(temp_v0->unkD, arg0->position, 1, D_80809FB0_chdiggerboss, arg0->unk70_0);
			if (timer_reachedZero(&temp_v0->unk10) != 0) {
				func_808041E4_chdiggerboss(arg0, 2);
			}
			break;
		case 2:
			sp30 = ml_map_f(DIGGERBOSS_DATA(arg0)->unkC, 0.0f, 350.0f, 0.85f, 1.1f);
			sp2C = ml_map_f(DIGGERBOSS_DATA(arg0)->unkC, 0.0f, 350.0f, 25000.0f, 32000.0f);
			if (temp_v0->unkB == 0)
			{
				func_800C4B64(sp30);
				func_800C4B70(sp2C);
			}
			temp_v0->unkB = _subaddieaudioloop_entrypoint_7((s32)temp_v0->unkB, arg0->position, 1, D_80809FC0_chdiggerboss, arg0->unk70_0);
			if (temp_v0->unkB != 0) {
				sfxsource_setPitch(temp_v0->unkB, sp30);
				sfxsource_setVolume(temp_v0->unkB, sp2C);
			}
			if ((func_80802314_chdiggerboss() < 2) && (timer_reachedZero_dupe(&temp_v0->unk14) != 0)) {
				_subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80809F44_chdiggerboss);
				temp_v0->unk14 = rand_fBounded(0.85f, 2.5f);
				temp_v0->unk9 = 4U;
			}
			func_80804680_chdiggerboss(arg0);
			if (globalTimer_getTimeMasked(1) != 0) {
				if (temp_v0->unk9 != 0) {
					func_808043D8_chdiggerboss(arg0, 1.25f, D_80809F3C_chdiggerboss);
					temp_v0->unk9 = (u8)(temp_v0->unk9 - 1);
				}
				else {
					func_808043D8_chdiggerboss(arg0, 1.0f, D_80809F40_chdiggerboss);
				}
			}
			break;
		case 3:
			temp_v0->unkC = _subaddieaudioloop_entrypoint_7((s32)temp_v0->unkC, arg0->position, 1, D_80809FD0_chdiggerboss, arg0->unk70_0);
			break;
		case 4:
			func_80804450_chdiggerboss(arg0);
			break;
	}
	func_80804140_chdiggerboss(arg0);
}

//Hag-1
void func_808040D8_chdiggerboss(Actor* arg0) {
	Hag1AdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	if (temp_v0->unkA != 0) {
		func_800E8C08(temp_v0->unkA);
		temp_v0->unkA = 0U;
	}
	temp_v0->unkB = _subaddieaudioloop_entrypoint_3(temp_v0->unkB);
	temp_v0->unkC = _subaddieaudioloop_entrypoint_3(temp_v0->unkC);
	temp_v0->unkD = _subaddieaudioloop_entrypoint_3(temp_v0->unkD);
}

//Hag-1
void func_80804140_chdiggerboss(Actor* arg0)
{
	Hag1AdditionalMem0* sp2C;
	s32 sp28;
	f32 sp24;

	sp2C = actor_getAdditionalMem(arg0, 0U);
	sp28 = ml_map_f(DIGGERBOSS_DATA(arg0)->unkC, 0.0f, 350.0f, 15.0f, 25.0f);
	sp24 = ml_map_f(DIGGERBOSS_DATA(arg0)->unkC, 0.0f, 350.0f, 0.35f, 0.2f);
	func_800E8DB0(sp2C->unkA, sp28);
	func_800E8D28(sp2C->unkA, sp24);
}

//Hag-1
void func_808041E4_chdiggerboss(Actor* arg0, s32 arg1) {
	Hag1AdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unk8 = arg1;
	switch (arg1) {
		case 0:
			temp_v0->unkB = _subaddieaudioloop_entrypoint_3(temp_v0->unkB);
			temp_v0->unkC = _subaddieaudioloop_entrypoint_3(temp_v0->unkC);
			temp_v0->unkD = _subaddieaudioloop_entrypoint_3(temp_v0->unkD);
			return;
		case 1:
			temp_v0->unk10 = 1.4f;
			return;
		case 2:
			temp_v0->unkC = _subaddieaudioloop_entrypoint_3(temp_v0->unkC);
			temp_v0->unkD = _subaddieaudioloop_entrypoint_3(temp_v0->unkD);
			return;
		case 3:
			temp_v0->unkB = _subaddieaudioloop_entrypoint_3(temp_v0->unkB);
			temp_v0->unkD = _subaddieaudioloop_entrypoint_3(temp_v0->unkD);
			return;
		case 4:
			temp_v0->unkB = _subaddieaudioloop_entrypoint_3(temp_v0->unkB);
			temp_v0->unkC = _subaddieaudioloop_entrypoint_3(temp_v0->unkC);
			temp_v0->unkD = _subaddieaudioloop_entrypoint_3(temp_v0->unkD);
			temp_v0->unk10 = 0.0f;
		default:
			return;
	}
}
s32 func_808042D8_chdiggerboss(Actor* arg0) {
	return ((Hag1AdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk8;
}

void func_808042FC_chdiggerboss(Actor* arg0, Unkfunc_800E0960_1* arg1, ModelBin *arg2)
{
	Hag1AdditionalMem0* temp_v0;
	f32 sp30;
	f32 sp2C;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	if (temp_v0->unk8 != 0)
	{
		sp30 = func_800E8C58(temp_v0->unkA);
		sp2C = 1.0f / _dbskeleton_entrypoint_1(modelbin_getSkeleton(arg2));
		func_800E0C20(arg1, 3U, sp2C, 0.0f, sp30, 0.0f);
		func_800E0C20(arg1, 0xAU, sp2C, 0.0f, -sp30, 0.0f);
		func_800E0C20(arg1, 0x18U, sp2C, 0.0f, -sp30, 0.0f);
	}
}

void func_808043D8_chdiggerboss(Actor* arg0, f32 arg1, u8* arg2) {
	f32 sp24[3];
	Emitter *sp20;

	if (_subaddieskeleton_entrypoint_2(arg0->unk0, 7, sp24) != 0) {
		sp20 = func_800B53A4(1);
		func_800BAB80(sp20, arg2);
		func_800BABB8(sp20, sp24, arg0->position, arg1, D_80809FE0_chdiggerboss);
	}
}

void func_80804450_chdiggerboss(Actor* arg0)
{
	Hag1AdditionalMem0* sp2C;
	f32 sp28;
	s32 sp24;

	sp2C = actor_getAdditionalMem(arg0, 0U);
	sp28 = sp2C->unk10;
	sp24 = timer_reachedValueInc(&sp2C->unk10, 4.0f);
	if (func_80804644_chdiggerboss(sp2C->unk10, sp28, 0.1f) != 0) {
		_subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80809F44_chdiggerboss);
		func_808043D8_chdiggerboss(arg0, 1.0f, D_80809F3C_chdiggerboss);
	}
	if (func_80804644_chdiggerboss(sp2C->unk10, sp28, 0.4f) != 0) {
		_subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80809F44_chdiggerboss);
		func_808043D8_chdiggerboss(arg0, 1.0f, D_80809F3C_chdiggerboss);
	}
	if (func_80804644_chdiggerboss(sp2C->unk10, sp28, 1.2f) != 0) {
		_subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80809F74_chdiggerboss);
		func_808043D8_chdiggerboss(arg0, 1.25f, D_80809F3C_chdiggerboss);
	}
	if (func_80804644_chdiggerboss(sp2C->unk10, sp28, 2.0f) != 0) {
		_subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80809F44_chdiggerboss);
		func_808043D8_chdiggerboss(arg0, 1.0f, D_80809F3C_chdiggerboss);
	}
	if (func_80804644_chdiggerboss(sp2C->unk10, sp28, 2.4f) != 0) {
		_subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80809F5C_chdiggerboss);
		func_808043D8_chdiggerboss(arg0, 1.0f, D_80809F40_chdiggerboss);
	}
	if (func_80804644_chdiggerboss(sp2C->unk10, sp28, 3.4f) != 0) {
		_subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80809F88_chdiggerboss);
		func_808043D8_chdiggerboss(arg0, 1.5f, D_80809F3C_chdiggerboss);
	}
	if (sp24 != 0) {
		func_808041E4_chdiggerboss(arg0, 0);
	}
}

s32 func_80804644_chdiggerboss(f32 arg0, f32 arg1, f32 arg2)
{
	if ((arg2 < arg0) && (arg1 <= arg2))
	{
		return 1;
	}
	return 0;
}

void func_80804680_chdiggerboss(Actor* arg0)
{
	s32 sp5C;
	f32 sp50[3];
	f32 sp44[3];
	f32 sp38[3];
	f32 sp34;
	s32 pad;
	f32 sp24[3];

	if (_subaddieskeleton_entrypoint_2(arg0->unk0, 7, sp44) != 0)
	{
		ml_translateAngleDist(sp44, arg0->rotation[1], 150.0f);
		ml_vec3f_getVecFromYaw(sp38, arg0->rotation[1] - 180.0f, 1000.0f);
		sp5C = func_8010D490(sp44, sp38, 650.0f, 325.0f, -1);
		if (sp5C != -1)
		{
			character_getCoords(sp5C, sp50);
			sp34 = ml_map_f(ml_vec3f_horizontal_distance_zero_likely(sp44, sp50), 0.0f, 650.0f, 1400.0f, 100.0f);
			ml_vec3f_getVecFromYaw(sp24, func_800F1DF4(sp44, sp50), sp34);
			func_800F48BC(sp5C, sp24);
		}
	}
}

void func_80804784_chdiggerboss(Actor* arg0) {
	((Hag1AdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk1A = 0;
}

//Hag-1
void func_808047A8_chdiggerboss(Actor* arg0)
{
	Hag1AdditionalMem0* temp_v0;
	s32 sp30;
	f32 sp2C;
	s32 sp28;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	switch (temp_v0->unk18)
	{
	case 0:
		temp_v0->unk20 = func_800F15F8(temp_v0->unk20, 0.0f, time_getDelta() * 0.4f);
		func_80804AC8_chdiggerboss(arg0, 0);
		break;
	case 1:
		temp_v0->unk20 = func_800F15F8(temp_v0->unk20, 0.2f, time_getDelta() * 0.4f);
		func_80804AC8_chdiggerboss(arg0, 1);
		break;
	case 2:
		temp_v0->unk20 = func_800F15F8(temp_v0->unk20, 1.0f, time_getDelta() * 0.4f);
		func_80804AC8_chdiggerboss(arg0, 1);
		break;
	}
	sp30 = temp_v0->unk20 > 0.0f;
	func_808049DC_chdiggerboss(arg0);
	sp2C = ml_map_f(temp_v0->unk20, 0.0f, 1.0f, 0.7f, 1.1f);
	sp28 = ml_map_f(temp_v0->unk20, 0.0f, 1.0f, 22000.0f, 32000.0f);
	if (temp_v0->unk1A == 0)
	{
		func_800C4B64(sp2C);
		func_800C4B70(sp28);
	}
	temp_v0->unk1A = _subaddieaudioloop_entrypoint_7(temp_v0->unk1A, arg0->position, sp30, D_8080A028_chdiggerboss, arg0->unk70_0);
	if (temp_v0->unk1A != 0) {
		sfxsource_setPitch(temp_v0->unk1A, sp2C);
		sfxsource_setVolume(temp_v0->unk1A, sp28);
	}
}

void func_808049A8_chdiggerboss(Actor* arg0) {
	Hag1AdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	sp1C->unk1A = _subaddieaudioloop_entrypoint_3(sp1C->unk1A);
}

void func_808049DC_chdiggerboss(Actor* arg0) {
	Hag1AdditionalMem0* temp_v0;
	f32 sp28;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	sp28 = ml_map_f(temp_v0->unk20, 0.0f, 1.0f, 0.0f, 300.0f);
	temp_v0->unk1C += sp28 * time_getDelta();
	temp_v0->unk1C = ml_normalizeAngle_f(temp_v0->unk1C);
}

void func_80804A50_chdiggerboss(Actor* arg0, s32 arg1) {
	((Hag1AdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk18 = arg1;
}

void func_80804A7C_chdiggerboss(Actor* arg0, Unkfunc_800E0960_1* arg1, ModelBin *arg2)
{
	func_800E0AFC(arg1, 0x2AU, 1.0f, 0.0f, 0.0f, ((Hag1AdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk1C);
}

//Hag-1
void func_80804AC8_chdiggerboss(Actor* arg0, s32 arg1)
{
	f32 sp84[3];
	f32 sp78[3];
	f32 sp6C[3];
	u32 charIndex;
	f32 sp5C[3];

	if (arg1 != 0)
	{
		for (charIndex = 0; charIndex < 8; charIndex++)
		{
			if (!func_800F6438(charIndex))
				continue;
			if (func_800F6478(charIndex) && func_800F581C(charIndex) & 0x10000000)
			{
				ml_vec3f_copy(sp5C, arg0->position);
				ml_translateAngleDist(sp5C, arg0->rotation[1], 1300.0f);
				sp5C[1] += 275.0f;
				character_getCoords(charIndex, sp6C);
				ml_vec3f_copy(sp84, arg0->position);
				sp84[1] += 275.0f;
				func_800F018C(sp78, sp84, sp5C, sp6C);
				func_800F7A2C(charIndex, 6, sp78);
				func_808062B8_chdiggerboss(func_808026F8_chdiggerboss(arg0));
			}
		}
	}
}

//Hag-1
void func_80804C28_chdiggerboss(Actor* arg0)
{
	s32 var_s1;
	u8 temp_v0_2;
	s32 temp_v0_3;
	Hag1AdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0);
	temp_v0->unk24 = 0;
	for (var_s1 = 0; var_s1 < 4; var_s1++)
	{
		func_80805448_chdiggerboss(arg0, var_s1, 0);
		temp_v0_3 = light_createNew();
		temp_v0->unk30[var_s1].unk0 = temp_v0_3;
		func_800C8F64(temp_v0_3, 9);
		func_800C8D4C(temp_v0_3, D_8080A038_chdiggerboss);
		ml_vec3f_copy(temp_v0->unk30[var_s1].unkC, arg0->position);
		temp_v0_2 = func_800E8714(1);
		temp_v0->unk30[var_s1].unk18 = temp_v0_2;
		func_800E8830(temp_v0_2, arg0->position);
		func_800E8870(temp_v0_2, 20.0f);
	}
	func_808057D0_chdiggerboss(arg0);
	func_808056B8_chdiggerboss(arg0);
}

//Hag-1
void func_80804D44_chdiggerboss(Actor *actor)
{
        Hag1AdditionalMem0 *data;
        s32 active;
        s16 lamp_state;
        s32 variant;
        s32 i;
        s16 *bone_ids = D_8080A058_chdiggerboss;

        data = actor_getAdditionalMem(actor, 0);
        active = 0;
        timer_reachedZero(&data->unk28);
        for (i = 0; i != 4; i++) {
            lamp_state = data->unk30[i].unk4;
            switch (lamp_state) {
                case 0:
                    break;
                case 1:
                    active = 1;
                    func_80805960_chdiggerboss(actor, i, rand_iBounded(1, 5));
                    break;
                case 2:
                    if (rand_percentChance(0.5f)) {
                        variant = 0;
                    } else {
                        variant = rand_iBounded(1, 5);
                    }
                    active = 1;
                    func_80805960_chdiggerboss(actor, i, variant);
                    if (timer_reachedZero(&data->unk30[i].unk8)) {
                        func_80805448_chdiggerboss(actor, i, 0);
                    }
            }
            if (data->unk30[i].unk18) {
                _subaddieskeleton_entrypoint_2(actor->unk0, bone_ids[i],
                                               data->unk30[i].unkC);
                func_800E8830(data->unk30[i].unk18, data->unk30[i].unkC);
            }
        }
        func_808056F8_chdiggerboss(actor);
        func_808057D0_chdiggerboss(actor);
        data->unk24 = _subaddieaudioloop_entrypoint_7(data->unk24, actor->position, active,
                                                        D_8080A040_chdiggerboss,
                                                        actor->unk70_0);
    }

//Hag-1
void func_80804EFC_chdiggerboss(Actor* arg0, GraphicsBuffers* arg1)
{
	Hag1AdditionalMem0* temp_v0;
	s32 var_s2;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	for (var_s2 = 0; var_s2 < 4; var_s2++)
	{
		modelRender_setAppendageVisibility(D_8080A060_chdiggerboss[var_s2], temp_v0->unk30[var_s2].unk6);
	}
	modelRender_setDepthMode(1);
	modelRender_draw(arg1, arg0->position, arg0->rotation, arg0->scale, NULL, asset_load(ASSET_955_MODEL_HAG_1_BOSS_LAMPS));
	for (var_s2 = 0; var_s2 < 4; var_s2++)
	{
		if (temp_v0->unk30[var_s2].unk4 != 0)
		{
			func_80804FE4_chdiggerboss(arg0, var_s2, arg1);
		}
	}
}

void func_80804FE4_chdiggerboss(Actor *actor, s32 lamp, GraphicsBuffers *param_2)
{
        Hag1AdditionalMem0 *base;
        f32 screen_pos[2];
        s32 alpha_add;
        u32 probe;
        s32 result;
        f32 fade_x;
        f32 fade_y;
        f32 unk_0[3];

        base = actor_getAdditionalMem(actor, 0);
        probe = base->unk30[lamp].unk18;
        alpha_add = 0;
        result = func_800E8918(probe, func_800A89F8(), 0, screen_pos);
        switch (result) {
            case -1:
                if (base->unk30[lamp].unk1A != 0) {
                    fade_x = 1.0f;
                    fade_y = 1.0f;
                    if (screen_pos[0] < -30.0f || screen_pos[0] > 334.0f) {
                        fade_x = -1.0f;
                    } else if (screen_pos[0] <= 0.0f && screen_pos[0] >= -30.0f) {
                        fade_x = ml_map_f(screen_pos[0], 0.0f, -30.0f, 1.0f, 0.0f);
                    } else if (screen_pos[0] >= 304.0f && screen_pos[0] <= 334.0f) {
                        fade_x = ml_map_f(screen_pos[0], 304.0f, 334.0f, 1.0f, 0.0f);
                    }
                    if (screen_pos[1] < -30.0f || screen_pos[1] > 258.0f) {
                        fade_y = -1.0f;
                    } else if (screen_pos[1] <= 0.0f && screen_pos[1] >= -30.0f) {
                        fade_y = ml_map_f(screen_pos[1], 0.0f, -30.0f, 1.0f, 0.0f);
                    } else if (screen_pos[1] >= 228.0f && screen_pos[1] <= 258.0f) {
                        fade_y = ml_map_f(screen_pos[1], 228.0f, 258.0f, 1.0f, 0.0f);
                    }
                    // Matching: duplicated condition.
                    if (fade_y != -1.0f && fade_y != -1.0f) {
                        alpha_add = (s32) ((fade_x + fade_y) * 0.5f * 255.0f);
                        result = 1;
                        break;
                    }
                }
            case 0:
                alpha_add = (s32) ((f32) base->unk30[lamp].unk19 * 0.25f);
                if (alpha_add != 0) {
                    result = 1;
                }
                break;
            case 1:
                alpha_add = 0xFF;
        }
        base->unk30[lamp].unk19 = (base->unk30[lamp].unk19 + alpha_add) >> 1;
        if (result == 1) {
            viewport_getRotation_vec3f(unk_0);
            modelRender_setDepthMode(0);
            modelRender_setAppendageVisibility(1, base->unk30[lamp].unk6);
            modelRender_setAlpha(base->unk30[lamp].unk19);
            modelRender_draw(param_2, base->unk30[lamp].unkC, unk_0, actor->scale,
                          0, asset_load(ASSET_954_MODEL_HAG_1_BOSS_LAMP_GLOW));
            base->unk30[lamp].unk1A = 1;
            return;
        }
        base->unk30[lamp].unk1A = 0;
    }

//Hag-1
void func_808053BC_chdiggerboss(Actor* arg0)
{
	s32 index;
	Hag1AdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unk24 = _subaddieaudioloop_entrypoint_3(temp_v0->unk24);
	for (index = 0; index < 4; index++)
	{
		if (temp_v0->unk30[index].unk0 != 0)
		{
			func_800C8B84(temp_v0->unk30[index].unk0);
			temp_v0->unk30[index].unk0 = 0;
		}
		if (temp_v0->unk30[index].unk18 != 0)
		{
			func_800E87E0(temp_v0->unk30[index].unk18);
			temp_v0->unk30[index].unk18 = 0U;
		}
	}
}

//Hag-1
void func_80805448_chdiggerboss(Actor *actor, s32 lamp, s32 state)
{
        Hag1AdditionalMem0 *data;
        s32 i;
        s32 lit_count;

        data = actor_getAdditionalMem(actor, 0);
        lit_count = 0;
        data->unk30[lamp].unk4 = state;
        switch (state) {
            case 0:
                func_80805960_chdiggerboss(actor, lamp, 0);
                actor->unk0->unk18_1 =
                    D_8080A068_chdiggerboss[lamp] | (*(ActorMarker **) actor)->unk18_1;
                data->unk30[lamp].unk1A = 0;
                data->unk30[lamp].unk19 = 0;
                break;
            case 1:
                func_80805960_chdiggerboss(actor, lamp, rand_iBounded(1, 5));
                actor->unk0->unk18_1 =
                    (~D_8080A068_chdiggerboss[lamp]) & (*(ActorMarker **) actor)->unk18_1;
                break;
            case 2:
                func_80805960_chdiggerboss(actor, lamp, rand_iBounded(1, 5));
                actor->unk0->unk18_1 =
                    D_8080A068_chdiggerboss[lamp] | (*(ActorMarker **) actor)->unk18_1;
                data->unk30[lamp].unk8 = rand_fBounded(0.8f, 1.2f);
        }
        for (i = 0; i < 4; i++) {
            if (data->unk30[i].unk4 == 1) {
                lit_count++;
            }
        }
        data->unk25 = (lit_count > 0);
        func_808056F8_chdiggerboss(actor);
        if ((lit_count > 0)) {
            actor->unk0->unk28_1 = (s32) actor->unk0->unk28_1 | 4; // Matching: the (s32) cast is needed for the match.
        } else {
            actor->unk0->unk28_1 = actor->unk0->unk28_1 & 0xFFFB;
        }
    }

void func_808056B8_chdiggerboss(Actor* arg0) {
	Hag1AdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	actor_disableCollision(arg0);
	sp1C->unk2C = 1.0f;
}

void func_808056F8_chdiggerboss(Actor* arg0)
{
	Hag1AdditionalMem0* sp24;
	s32 sp20;
	s32 charIndex;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	sp20 = 0;
	if (sp24->unk25 != 0)
	{
		charIndex = func_80802248_chdiggerboss(func_808026F8_chdiggerboss(arg0));
		if ((func_800F6478(charIndex) != 0) && (func_800F8004(charIndex) == 0))
		{
			if (timer_reachedZero_dupe(&sp24->unk2C) != 0)
			{
				sp20 = 1;
			}
		}
		else
		{
			sp24->unk2C = 1.0f;
		}
	}
	actor_setCollision(arg0, sp20);
}

s32 func_80805798_chdiggerboss(Actor* arg0, s32 arg1) {
	return ((Hag1AdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk30[arg1].unk4;
}

void func_808057D0_chdiggerboss(Actor* arg0) {
	Hag1AdditionalMem0* var_s2;
	s32 var_s3;
	s32 var_s0;
	s32 temp_s1;

	var_s2 = actor_getAdditionalMem(arg0, 0U);
	for (var_s3 = 0; var_s3 < 4; var_s3++)
	{
		if (var_s2->unk30[var_s3].unk4 == 1)
		{
			var_s0 = 1;
		}
		else
		{
			var_s0 = 0;
		}
		temp_s1 = var_s2->unk30[var_s3].unk0;
		if (temp_s1 == 0)
		{
			continue;
		}
		func_800C8FE0(temp_s1, var_s0);
		if (var_s0 != 0)
		{
			light_setPosition(temp_s1, var_s2->unk30[var_s3].unkC);
			light_setColors(temp_s1, D_8080A06C_chdiggerboss[globalTimer_getTimeMasked(1)]);
		}
	}
}

void func_808058B0_chdiggerboss(Actor* arg0, ActorMarker* arg1)
{
	Hag1AdditionalMem0* sp24;
	f32 sp18[3];

	sp24 = actor_getAdditionalMem(arg0, 0U);
	func_800F79DC(arg1->unk18_5, 6, arg0->unk0);
	if (sp24->unk28 == 0.0f)
	{
		if (_subaddiecustomhits_entrypoint_4(arg0, sp18, 0) == 0) {
			func_800F5BF0(arg1->unk18_5, sp18);
		}
		_chelectricfence_entrypoint_1(arg0, sp18);
		sp24->unk28 = 0.6f;
	}
}

void func_80805960_chdiggerboss(Actor* arg0, s32 arg1, s32 arg2)
{
	((Hag1AdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk30[arg1].unk6 = (s16)arg2;
}

void func_808059A4_chdiggerboss(Actor* arg0) {
	DiggerBossAdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unk24 = 0;
	temp_v0->unk25 = 0;
}

void func_808059CC_chdiggerboss(Actor* arg0) {
	DiggerBossAdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	sp1C->unk24 = _subaddieaudioloop_entrypoint_3(sp1C->unk24);
}

//Grunty
void func_80805A00_chdiggerboss(Actor* arg0, s32 arg1)
{
	DiggerBossAdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	func_808027F4_chdiggerboss(arg0);
	func_80803BE8_chdiggerboss(arg0, arg1, 1);
	func_80802C0C_chdiggerboss(arg0);
	sp1C->unk25 = 1;
	sp1C->unk18 = 1.5f;
}

//Grunty
s32 func_80805A64_chdiggerboss(Actor* arg0) {
	Actor* temp_s2;
	s32 var_s0;
	s32 sp2C;
	DiggerBossAdditionalMem0* temp_s0;

	temp_s0 = actor_getAdditionalMem(arg0, 0U);
	temp_s2 = func_80802228_chdiggerboss(arg0);
	sp2C = 0;
	func_80802C40_chdiggerboss(arg0);
	if (func_800F6D24(character_getActiveIndex()) != 0)
	{
		return 0;
	}
	switch (temp_s0->unk25)
	{
	case 1:
		if (timer_reachedZero(&temp_s0->unk18) != 0)
		{
			temp_s0->unk25 = 2U;
		}
		break;
	case 2:
		sp2C = timer_reachedZero(&temp_s0->unk1C);
		temp_s2->rotation[1] += temp_s0->unk20 * time_getDelta();
		func_808064CC_chdiggerboss(arg0, !sp2C);
		func_80805B8C_chdiggerboss(arg0, temp_s0->unk20);
		if (sp2C != 0)
		{
			for (var_s0 = 0; var_s0 < 4; var_s0++)
			{
				func_80805448_chdiggerboss(temp_s2, var_s0, 0);
			}
			func_80802CB4_chdiggerboss(arg0);
		}
		break;
	}
	return sp2C;
}

void func_80805B8C_chdiggerboss(Actor *actor, f32 spin)
    {
        if (spin > 0.0f) {
            func_80805C1C_chdiggerboss(actor, 0, D_8080A084_chdiggerboss, -90.0f);
            func_80805C1C_chdiggerboss(actor, 2, D_8080A0A8_chdiggerboss, 90.0f);
        } else {
            func_80805C1C_chdiggerboss(actor, 0, D_8080A090_chdiggerboss, -90.0f);
            func_80805C1C_chdiggerboss(actor, 2, D_8080A09C_chdiggerboss, 90.0f);
        }
    }

void func_80805C1C_chdiggerboss(Actor *actor, s32 param_1, f32 *param_2, f32 angle_offset)
    {
        f32 rand_offset[3];
        f32 spawn_pos[3];
        Emitter *unk_0;
        Actor *other;
        if (rand_percentChance(0.2f)) {
            other = func_80802228_chdiggerboss(actor);
            ml_vec3f_assign_value(rand_offset, rand_fBounded(10.0f, 15.0f), other->rotation[1] + angle_offset,
                          0.0f);
            rand_offset[1] += rand_fBounded(-25.0f, 25.0f);
            ml_vec3f_yaw_rotate_copy(spawn_pos, param_2, other->rotation[1]);
            ml_vec3f_add(spawn_pos, other->position);
            unk_0 = func_800B53A4(1);
            func_800BABB8(unk_0, spawn_pos, NULL, 1.0f, D_8080A0B4_chdiggerboss);
            func_800BA994(unk_0, (s16) rand_offset[0], (s16) rand_offset[1], 250, (s16) rand_offset[0],
                          (s16) rand_offset[1], 400);
            func_800BA22C(unk_0, 1);
        }
    }

//Grunty
void func_80805D64_chdiggerboss(Actor* arg0, s32 arg1) {
	DiggerBossAdditionalMem0* sp24;
	Actor* temp_v0;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	temp_v0 = func_80802228_chdiggerboss(arg0);
	sp24->unk14 = 0.0f;
	sp24->unk18 = 1.5f;
	DIGGERBOSS_DATA(temp_v0)->unkC = 0.0f;
	sp24->unk28 = 1;
	func_808027F4_chdiggerboss(arg0);
	func_80802C0C_chdiggerboss(arg0);
	func_80803BE8_chdiggerboss(arg0, arg1, 1);
	func_80804A50_chdiggerboss(temp_v0, 2);
}

//Grunty
s32 func_80805DF4_chdiggerboss(Actor* arg0)
{
	DiggerBossAdditionalMem0* temp_s0;
	f32 temp_f0;
	s32 sp2C;
	s32 sp78;
	s32 sp74;
	s32 sp70;
	f32 sp6C;
	s32 sp68;
	f32 sp64;
	f32 sp58[3];
	f32 sp4C[3];
	f32 sp40[3];
	f32 sp3C;
	Actor* temp_s1;
	f32 sp34;
	s32 pad;

	temp_s0 = actor_getAdditionalMem(arg0, 0U);
	temp_s1 = func_80802228_chdiggerboss(arg0);
	sp78 = 0;
	sp74 = 0;
	func_80802C40_chdiggerboss(arg0);
	if (func_800F6D24(character_getActiveIndex()) != 0)
	{
		return 0;
	}
	sp2C = timer_reachedZero_dupe(&temp_s0->unk14) != 0 && func_808042D8_chdiggerboss(temp_s1) == 2;
	switch (temp_s0->unk28) {
	case 1:
		if (timer_reachedZero(&temp_s0->unk18) != 0) {
			temp_s0->unk28 = 2;
		}
		break;
	case 2:
		sp70 = timer_reachedZero(&temp_s0->unk34);
		if (sp2C != 0)
		{
			DIGGERBOSS_DATA(temp_s1)->unkC = func_800F15F8(DIGGERBOSS_DATA(temp_s1)->unkC, temp_s0->unk38, time_getDelta() * 300.0f);
			func_808063C8_chdiggerboss(arg0, 0, temp_s0->unk3C);
			func_8010B990(temp_s1, 5);
		}
		if (sp70 != 0)
		{
			temp_s0->unk28 = 3;
		}
		break;
	case 3:
		DIGGERBOSS_DATA(temp_s1)->unkC = func_800F15F8(DIGGERBOSS_DATA(temp_s1)->unkC, 0.0f, time_getDelta() * 300.0f);
		func_808063C8_chdiggerboss(arg0, 0, temp_s0->unk3C);
		func_8010B990(temp_s1, 5);
		if (DIGGERBOSS_DATA(temp_s1)->unkC == 0.0f) {
			temp_s0->unk28 = 4;
			temp_s0->unk2C = 360.0f;
		}
		break;
	case 4:
		sp6C = time_getDelta() * temp_s0->unk20;
		temp_s0->unk2C -= mlAbsF(sp6C);
		temp_s1->rotation[1] += sp6C;
		func_80805B8C_chdiggerboss(arg0, temp_s0->unk20);
		if (temp_s0->unk2C < 0.0f)
		{
			temp_s0->unk28 = 5;
			temp_s0->unk34 = temp_s0->unk30;
		}
		else
		{
			sp74 = 1;
		}
		break;
	case 5:
		sp68 = timer_reachedZero(&temp_s0->unk34);
		if (sp2C != 0)
		{
			DIGGERBOSS_DATA(temp_s1)->unkC = func_800F15F8(DIGGERBOSS_DATA(temp_s1)->unkC, temp_s0->unk38, time_getDelta() * 300.0f);
			func_808063C8_chdiggerboss(arg0, 0, temp_s0->unk3C);
			func_8010B990(temp_s1, 5);
		}
		if (sp68 != 0)
		{
			temp_s0->unk28 = 6;
		}
		break;
	case 6:
		DIGGERBOSS_DATA(temp_s1)->unkC = func_800F15F8(DIGGERBOSS_DATA(temp_s1)->unkC, 0.0f, time_getDelta() * 300.0f);
		func_808063C8_chdiggerboss(arg0, 0, temp_s0->unk3C);
		func_8010B990(temp_s1, 5);
		if (DIGGERBOSS_DATA(temp_s1)->unkC == 0.0f)
		{
			temp_s0->unk28 = 7;
			temp_s0->unk2C = 360.0f;
		}
		break;
	case 7:
		sp64 = time_getDelta() * temp_s0->unk20;
		temp_s0->unk2C -= mlAbsF(sp64);
		temp_s1->rotation[1] += sp64;
		func_80805B8C_chdiggerboss(arg0, temp_s0->unk20);
		if (temp_s0->unk2C < 0.0f)
		{
			temp_s0->unk28 = 0;
			func_80802CB4_chdiggerboss(arg0);
			DIGGERBOSS_DATA(temp_s1)->unkC = 0;
			func_80804A50_chdiggerboss(temp_s1, 1);
			sp78 = 1;
		}
		else
		{
			sp74 = 1;
		}
		break;
	}
	func_808064CC_chdiggerboss(arg0, sp74);
	ml_vec3f_clear(sp58);
	sp58[1] = temp_s1->position[1];
	ml_vec3f_getVecFromYaw(sp4C, temp_s1->rotation[1], 1.0f);
	ml_vec3f_getVecFromYaw(sp40, func_800F1DF4(sp58, temp_s1->position), 1.0f);
	temp_f0 = ml_vec3f_dot_product(sp4C, sp40);
	if (temp_f0 > 0.0f)
	{
		sp3C = 1800.0f - (temp_f0 * 650.0f);
	}
	else
	{
		sp3C = 1800.0f - (temp_f0 * 250.0f);
	}
	if ((sp3C * sp3C) < ml_vec3f_horizontal_distance_squared_zero_likely(sp58, temp_s1->position))
	{
		sp34 = temp_s1->position[1];
		ml_vec3f_getVecFromYaw(temp_s1->position, func_800F1DF4(sp58, temp_s1->position), sp3C);
		temp_s1->position[1] = sp34;
	}
	return sp78;
}

void func_808062B8_chdiggerboss(Actor* arg0) {
	DiggerBossAdditionalMem0* sp1C;
	Actor* hag1;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	hag1 = func_80802228_chdiggerboss(arg0);
	sp1C->unk14 = 2.0f;
	DIGGERBOSS_DATA(hag1)->unkC = 0;
}

//Grunty
s32 func_80806300_chdiggerboss(Actor* arg0)
{
	DiggerBossAdditionalMem0* sp2C;
	f32 sp28;
	f32 sp24;

	sp2C = actor_getAdditionalMem(arg0, 0U);
	sp24 = time_getDelta();
	if (sp2C->unk8 == 2)
	{
		return -1;
	}
	sp28 = ml_normalizeAngle_f(func_8010CD50(arg0, func_80802248_chdiggerboss(arg0)) - arg0->rotation[1]);
	sp2C->unk10 = func_800F1FF0(sp2C->unk10, sp28, 0.1f, sp24 * 4.0f, sp24 * 100.0f);
	return func_800F20BC(sp2C->unk10, sp28, 10.0f);
}

s32 func_808063C8_chdiggerboss(Actor* arg0, s32 arg1, f32 arg2) {
	f32 sp34;
	f32 sp30;
	f32 sp2C;
	f32 sp28;
	Actor* sp24;
	s32 sp20;
	sp28 = time_getDelta();
	sp24 = func_80802228_chdiggerboss(arg0);
	sp34 = func_8010CD50(arg0, func_80802248_chdiggerboss(arg0));
	sp30 = sp24->rotation[1];
	sp24->rotation[1] = func_800F1F38(sp30, sp34, sp28 * arg2);
	sp2C = mlDiffDegF(sp24->rotation[1], sp30);
	if (mlAbsF(mlDiffDegF(sp30, sp34)) > 20.0f)
	{
		func_80805B8C_chdiggerboss(arg0, sp2C);
	}
	sp20 = func_800F20BC(sp24->rotation[1], sp34, 10.0f);
	if (arg1 != 0)
	{
		func_808064CC_chdiggerboss(arg0, sp20 == 0);
	}
	return sp20;
}

void func_808064CC_chdiggerboss(Actor* arg0, s32 arg1)
{
	DiggerBossAdditionalMem0* sp24;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	sp24->unk24 = _subaddieaudioloop_entrypoint_7((s32)sp24->unk24, arg0->position, arg1, D_8080A0EC_chdiggerboss, arg0->unk70_0);
}

//Grunty
void func_80806528_chdiggerboss(Actor *actor, Unkfunc_800E0960_1 *bones, ModelBin *model)
{
        f32 zero;
        f32 scale;
        Hag1AdditionalMem0 *linked_data;
        DbSkeleton *skeleton;
        f32 offset;
        f32 inv_len;
        scale = ((DiggerBossAdditionalMem0 *) actor_getAdditionalMem(actor, 0))->unk10;
        zero = 0.0f;
        func_800E0AFC(bones, 3, 1.0f, zero, scale, zero);
        func_800E0AFC(bones, 0x5B, 1.0f, zero, scale, zero);
        if (actor->unk3C) {
            linked_data = actor_getAdditionalMem(func_80802228_chdiggerboss(actor), 0);
            if (linked_data->unk8) {
                offset = func_800E8C58(linked_data->unkA);
                skeleton = modelbin_getSkeleton(model);
                inv_len = 1.0f / _dbskeleton_entrypoint_1(skeleton);
                func_800E0C20(bones, 3, inv_len, zero, offset, zero);
                func_800E0C20(bones, 0x5B, inv_len, zero, offset, zero);
            }
        }
    }

void func_80806648_chdiggerboss(Actor* arg0) {
	((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk78 = 0;
}

void func_8080666C_chdiggerboss(Actor* arg0) {
	DiggerBossAdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	sp1C->unk78 = _subaddieaudioloop_entrypoint_3(sp1C->unk78);
}

//Grunty
s32 func_808066A0_chdiggerboss(Actor *actor)
{
    Actor *linked;
    Actor *proj;
    s16 unk_4;
    s16 target;
    s32 player_id;
    DiggerBossAdditionalMem0 *data;

    data = actor_getAdditionalMem(actor, 0);
    proj = func_80806D84_chdiggerboss(actor);

    func_800D2498(0x10A, data->unk2, 0);

    switch (data->unk5C) {
        case 2:
            func_80806B38_chdiggerboss(actor);
            linked = func_80802228_chdiggerboss(actor);
            func_808056B8_chdiggerboss(linked);
            break;
        case 3:
            linked = func_80802228_chdiggerboss(actor);
            func_808056B8_chdiggerboss(linked);
            if (timer_reachedZero(&data->unk60)) {
                func_80109FE8(actor, 1);
                data->unk5C = 4;
            }
            break;
        case 4:
            actor_queueSpawnCall(actor, 0);
            break;
        case 5:
            if (proj != 0) {
                if (_subaddieskeleton_entrypoint_0(actor, 0x1E, proj->position)) {
                    ml_translateAngleDist(proj->position,
                                          actor->rotation[1] +
                                              data->unk10,
                                          80.0f);
                }
            }
            if (func_80101E14(actor, 0.33f)) {
                if (data->unk41 != 0) {
                    unk_4 = data->unk68.unk2;
                } else {
                    unk_4 = data->unk68.unk4;
                }
                target = func_80802248_chdiggerboss(actor);
                event_sendToActor(proj, EVENT_0A_TRIGGER, (target << 16) | (u16) unk_4);
                data->unk64 = NULL;
            }
            if (func_80101DDC(actor)) {
                if (data->unk5E == 0) {
                    if (--data->unk5D == 0) {
                        data->unk5C = 8;
                        data->unk60 = 1.0f;
                        break;
                    }

                    func_80800180_chdiggerboss(actor, 8);
                    data->unk5C = 6;
                    data->unk5E = 3;
                    data->unk60 = data->unk68.unkC;
                } else {
                    func_80800180_chdiggerboss(actor, 8);
                    data->unk5C = 6;
                    data->unk60 = data->unk68.unk8;
                }
            }
            break;
        case 6:
            if (data->unk2 == data->unk68.unk1) {
                data->unk5C = 8;
                data->unk60 = 1.0f;
            } else if (timer_reachedZero(&data->unk60)) {
                data->unk5C = 4;
            }
            break;
        case 7:
            if (!func_80101DDC(actor)) {
                break;
            }
            if (data->unk2 == data->unk68.unk1) {
                data->unk5C = 8;
                data->unk60 = 1.0f;
            } else if (data->unk5E == 0) {
                if (data->unk5D == 0) {
                    data->unk5C = 8;
                    data->unk60 = 1.0f;
                } else {
                    data->unk5C = 4;
                }
            } else {
                data->unk5C = 4;
            }
            break;
        case 8:
            if (_subaddiefind_entrypoint_2(PROP_4F2_GRUNTY_FIREBALL, 0) != 0) {
                break;
            }
            if (!timer_reachedZero(&data->unk60)) {
                break;
            }
            func_80109FE8(actor, 0);
            if (data->unk5F != 0 && data->unk2 != data->unk68.unk1) {
                data->unk5C = 0;
                return 1;
            }
            player_id = _character_findCharOfTransform(TRANSFORM_11_CLOCKWORK);
            if (player_id != -1) {
                data->unk5C = 9;
                func_800F7B9C(player_id, 0x8E);
                break;
            } else {
                func_80806C08_chdiggerboss(actor);
                return 0;
            }
        case 10:
            linked = func_80802228_chdiggerboss(actor);
            func_808056B8_chdiggerboss(linked);
            func_80806C08_chdiggerboss(actor);
            break;
        case 11:
            linked = func_80802228_chdiggerboss(actor);
            func_808056B8_chdiggerboss(linked);
            if (!timer_reachedZero(&data->unk60)) {
                break;
            }
            data->unk5C = 0;
            if (data->unk2 == data->unk68.unk1) {
                func_80806F8C_chdiggerboss(actor);
                func_80806EE4_chdiggerboss(actor, 0);
                return 2;
            }
            return 1;
    }
    return 0;
}

//Grunty
void func_80806A78_chdiggerboss(Actor* arg0, s32 arg1, DiggerBossSpellAttack* arg2) {
	DiggerBossAdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	rare_memcpy(&temp_v0->unk68, arg2, sizeof(DiggerBossSpellAttack));
	temp_v0->unk5E = 3;
	temp_v0->unk60 = 1.75f;
	temp_v0->unk5D = arg2->unk0;
	func_80803BE8_chdiggerboss(arg0, arg1, 8);
	func_808027F4_chdiggerboss(arg0);
	if (character_getTransform(character_getActiveIndex()) == TRANSFORM_11_CLOCKWORK)
	{
		temp_v0->unk5C = 1;
		func_800F7B9C(character_getActiveIndex(), 0x8EU);
		return;
	}
	func_80806B38_chdiggerboss(arg0);
}

void func_80806B38_chdiggerboss(Actor* arg0) {
	DiggerBossAdditionalMem0* sp3C;
	f32 sp30[3];
	f32 sp24[3];
	s32 sp20;

	sp3C = actor_getAdditionalMem(arg0, 0U);
	if ((sp3C->unk5F != 0) || (sp3C->unk4 != 0))
	{
		sp3C->unk5C = 3;
		sp3C->unk60 = 0.15f;
		return;
	}
	sp20 = func_80802248_chdiggerboss(arg0);
	sp3C->unk5C = 3;
	sp3C->unk60 = 1.75f;
	character_getCoords(sp20, sp30);
	ml_vec3f_assign_value(sp24, 0.0f, func_800F1DF4(sp30, arg0->position), 0.0f);
	character_setIdealRotation(sp20, sp24);
	func_800F7C58(sp20, 0x61, 1);
}

void func_80806C08_chdiggerboss(Actor* arg0) {
	s32 pad;
	s32 temp_a0;
	DiggerBossAdditionalMem0* temp_s0;

	temp_s0 = actor_getAdditionalMem(arg0, 0U);
	temp_a0 = func_80802248_chdiggerboss(arg0);
	if (temp_s0->unk4 != 0) {
		temp_s0->unk5C = 0xB;
		temp_s0->unk60 = 0.15f;
		return;
	}
	func_800F7B9C(temp_a0, 0x63U);
	func_800F7C58(temp_a0, 0x61, 2);
	func_80802878_chdiggerboss(arg0, 5, 1);
	temp_s0->unk5C = 0xB;
	temp_s0->unk60 = 1.0f;
}

void func_80806CA4_chdiggerboss(Actor* arg0, s32 arg1)
{
	DiggerBossAdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	switch (temp_v0->unk5C)
	{
	case 1:
		temp_v0->unk5C = 2U;
		return;
	case 9:
		temp_v0->unk5C = 0xAU;
		return;
	}
}

//Grunty
void func_80806CF8_chdiggerboss(Actor* arg0, s32 arg1) {
	DiggerBossAdditionalMem0* sp1C;
	Actor* sp18;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	if (arg1 == 0)
	{
		sp18 = spawn_child_actor(PROP_4F2_GRUNTY_FIREBALL, &arg0);
		_subaddieskeleton_entrypoint_0(arg0, 0x1E, sp18->position);
		sp1C->unk64 = sp18->unk0;
		sp1C->unk5C = 5;
		if (sp1C->unk5E > 0)
		{
			sp1C->unk5E--;
		}
		func_80800180_chdiggerboss(arg0, 7);
	}
}

Actor* func_80806D84_chdiggerboss(Actor* arg0) {
	DiggerBossAdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	if (temp_v0->unk64 != NULL) {
		return actorList_getFromMarker(temp_v0->unk64);
	}
	return NULL;
}

//Grunty
void func_80806DC4_chdiggerboss(Actor *actor, ActorMarker *hit)
    {
        s32 damage;
        DiggerBossAdditionalMem0 *data;
        f32 pos[3];
        data = actor_getAdditionalMem(actor, 0);
        switch (hit->unk24_22) {
            case MARKER_26C_NORMAL_EGG:
                damage = 1;
                break;
            case MARKER_26D_FIRE_EGG:
            case MARKER_26E_ICE_EGG:
                damage = 2;
                break;
            case MARKER_26F_GRENADE_EGG:
                damage = 3;
                break;
            default:
                return;
        }
        data->unk2 = ml_max_i(data->unk2 - damage, data->unk68.unk1);
        data->unk78 = func_80806F10_chdiggerboss(actor, data->unk78);
        if (data->unk2 == data->unk68.unk1)
            func_80109FE8(actor, 0);
        func_80802298_chdiggerboss(actor, pos);
        func_8010963C(actor, pos, hit);
        switch (data->unk5C) {
            case 4:
            case 7:
                break;
            case 5:
                if (data->unk64)
                    break;
            default:
                func_80800180_chdiggerboss(actor, 9);
                data->unk5C = 7;
        }
    }

void func_80806EE4_chdiggerboss(Actor* arg0, s32 arg1) {
	((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk5F = (s8)arg1;
}

u8 func_80806F10_chdiggerboss(Actor* arg0, u8 arg1)
{

	if (arg1 == 0)
	{
		arg1 = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
	}
	func_800C4B7C(D_8080A11C_chdiggerboss[rand_iBounded(0, 2)]);
	sfxsource_runCommandList(arg1, arg0->position, D_8080A104_chdiggerboss);
	return arg1;
}

void func_80806F8C_chdiggerboss(Actor *actor)
    {
        f32 pos[3];
        f32 zero;
        f32 spawn_yaw;
        f32 angle;
        Actor *linked;

        zero = 0.0f;
        linked = func_80802228_chdiggerboss(actor);
        func_80802298_chdiggerboss(actor, pos);
        if (!func_800F1E6C(pos, D_8080A134_chdiggerboss, &angle)) {
            angle = 0.0f;
        }
        if (func_800F2094(linked->rotation[1] + 90.0f, angle) <
            func_800F2094(linked->rotation[1] - 90.0f, angle)) {
            spawn_yaw = linked->rotation[1] + 90.0f;
        } else {
            spawn_yaw = linked->rotation[1] - 90.0f;
        }
        _chbounce_entrypoint_3(rand_fBounded(-30.0f, 30.0f) + spawn_yaw);
        _chbaddiesetup_entrypoint_5((void (*)()) _chbaddiesetup_entrypoint_10, 0x21, *(s32 *) &pos[0],
                                    (*(s32 *) &pos[1]), (*(s32 *) &pos[2]), *(s32 *) &zero);
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_8080A120_chdiggerboss);
    }

//Grunty
s32 func_808070B0_chdiggerboss(Actor *actor)
{
    DiggerBossAdditionalMem0 *data;
    Actor *linked;
    Actor *linked_2;

    data = actor_getAdditionalMem(actor, 0);
    func_80802C40_chdiggerboss(actor);
    switch (data->unk7C) {
        case 1:
            if (timer_reachedZero(&data->unk84)) {
                data->unk7C = 2;
            }
            break;
        case 2:
            if (func_808063C8_chdiggerboss(actor, 1, 80.0f)) {
                linked = func_80802228_chdiggerboss(actor);
                if (func_8080761C_chdiggerboss(actor)) {
                    func_808008C0_chdiggerboss(linked, 3, 1);
                    func_808008C0_chdiggerboss(linked, 4, 1);
                    func_8080041C_chdiggerboss(linked, 0x11);
                } else {
                    func_808008C0_chdiggerboss(linked, 3, 1);
                    func_8080041C_chdiggerboss(linked, 15);
                }
                data->unk7C = 3;
            }
            break;
        case 3:
            linked_2 = func_80802228_chdiggerboss(actor);
            func_808063C8_chdiggerboss(actor, 1, 80.0f);
            if (func_80101E14(linked_2, 0.14f)) {
                actor_queueSpawnCall(actor, 1);
            }
            if (func_8080761C_chdiggerboss(actor) && func_80101E14(linked_2, 0.28f)) {
                actor_queueSpawnCall(actor, 2);
            }
            break;
        case 4:
            if (timer_reachedZero(&data->unk84)) {
                data->unk7C = 2;
            }
            break;
        case 5:
            if (!_subaddiefind_entrypoint_2(PROP_4F3_HAG_1_SHELL, 0) && !_subaddiefind_entrypoint_2(PROP_4F4_HAG_1_SHELL_PIECE, 0)) {
                data->unk7C = 0;
                func_80802CB4_chdiggerboss(actor);
                return 1;
            }
    }
    return 0;
}

//Grunty
void func_80807280_chdiggerboss(Actor* arg0, s32 arg1, DiggerBossShellAttack* arg2) {
	DiggerBossAdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	rare_memcpy(&sp1C->unk88, arg2, sizeof(DiggerBossShellAttack));
	func_808027F4_chdiggerboss(arg0);
	func_80802C0C_chdiggerboss(arg0);
	func_80803BE8_chdiggerboss(arg0, arg1, 1);
	sp1C->unk7C = 1;
	sp1C->unk84 = 1.5f;
	sp1C->unk7E = arg2->unk0;
}

//Grunty
void func_80807304_chdiggerboss(Actor *actor, s32 side)
{
        DiggerBossAdditionalMem0 *data;
        Actor *linked;
        Actor *shell;
        s32 target;
        f32 spawn_pos[3];
        Vec3f dest;
        f32 base_yaw;
        f32 rand_min;
        f32 rand_max;
        f32 yaw_offset;

        data = actor_getAdditionalMem(actor, 0);
        linked = func_80802228_chdiggerboss(actor);
        target = func_80802248_chdiggerboss(actor);
        if (func_8080761C_chdiggerboss(actor)) {
            base_yaw = func_8010CD50(actor, target);
            rand_min = data->unk88.unk2;
            rand_max = data->unk88.unk4;
            yaw_offset = side == 2 ? -90.0f : 90.0f;
            func_8010D09C(target, dest.f, 0.0);
            ml_translateAngleDist(dest.f, rand_fBounded(-80.0f, 80.0f) + (base_yaw + yaw_offset),
                          rand_fBounded(rand_min, rand_max));
        } else {
            func_8010D09C(target, dest.f, 0.0);
        }
        dest.pos.y = 0.0f;
        if (ml_vec3f_magnitude_sq(dest.f) > 3240000.0f) {
            ml_vec3f_set_length(dest.f, 1800.0f);
        }
        dest.pos.y = actor->position[1];
        switch (side) {
            case 1:
                func_808008C0_chdiggerboss(linked, 3, 0);
                _subaddieskeleton_entrypoint_2(linked->unk0, 11, spawn_pos);
                shell = func_80108528(PROP_4F3_HAG_1_SHELL, spawn_pos, 0, &actor);
                ml_vec3f_copy(DIGGERBOSS_DATA(shell)->unk0, dest.f);
                func_80102FDC(shell, 0.25f);
                shell->unk54 = 0.0f;
                DIGGERBOSS_DATA(shell)->unkC = rand_fBounded(data->unk88.unkC, data->unk88.unkE);
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_8080A140_chdiggerboss);
                if (data->unk7E > 0) {
                    data->unk7E = data->unk7E - 1;
                }
                break;
            case 2:
                func_808008C0_chdiggerboss(linked, 4, 0);
                _subaddieskeleton_entrypoint_2(linked->unk0, 10, spawn_pos);
                shell = func_80108528(PROP_4F3_HAG_1_SHELL, spawn_pos, 0, &actor);
                ml_vec3f_copy(DIGGERBOSS_DATA(shell)->unk0, dest.f);
                func_80102FDC(shell, 0.25f);
                shell->unk54 = 45.0f;
                DIGGERBOSS_DATA(shell)->unkC = rand_fBounded(data->unk88.unkC, data->unk88.unkE);
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_8080A140_chdiggerboss);
        }
        if (!func_8080761C_chdiggerboss(actor) || side == 2) {
            if (data->unk7E == 0) {
                data->unk7C = 5;
            } else {
                data->unk7C = 4;
                data->unk84 = data->unk88.unk8;
            }
        }
    }

s16 func_8080761C_chdiggerboss(Actor* arg0) {
	return ((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk80;
}

void func_80807640_chdiggerboss(Actor* arg0) {
	((Hag1AdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unkA0 = 0;
}

void func_80807664_chdiggerboss(Actor* arg0) {
	Hag1AdditionalMem0* sp1C;
	sp1C = actor_getAdditionalMem(arg0, 0U);
	sp1C->unkA0 = _subaddieaudioloop_entrypoint_3(sp1C->unkA0);
}

//Grunty
void func_80807698_chdiggerboss(Actor* arg0, s32 arg1)
{
	Actor* temp_s4;
	s32 var_s0;
	s32 var_v0;
	s32 temp;
	DiggerBossAdditionalMem0* temp_s3;

	temp_s3 = actor_getAdditionalMem(arg0, 0U);
	temp_s4 = func_80802228_chdiggerboss(arg0);
	if (arg1 != 0)
	{
		temp = 1;
	}
	else
	{
		if (temp_s3->unkA3 != 0)
		{
			var_v0 = 1;
		}
		else
		{
			var_v0 = 0;
		}
		temp = var_v0;
	}
	for (var_s0 = 0; var_s0 < 4; var_s0++)
	{
		if (temp_s3->unkA2 & (1 << var_s0))
		{
			func_80805448_chdiggerboss(temp_s4, var_s0, temp);
		}
	}
}

//Grunty
void func_80807754_chdiggerboss(Actor* arg0, s32 arg1, f32 arg2) {
	Actor* temp_s2;
	s32 var_s0;
	DiggerBossAdditionalMem0* temp_s1;

	temp_s1 = actor_getAdditionalMem(arg0, 0U);
	temp_s2 = func_80802228_chdiggerboss(arg0);
	var_s0 = 0;
	temp_s1->unk98 = arg2;
	temp_s1->unk9C = 2.0f;
	temp_s1->unkA3 = 1;
	temp_s1->unkA2 = 0U;
	for (var_s0 = 0; var_s0 < 4; var_s0++)
	{
		if (func_80805798_chdiggerboss(temp_s2, var_s0) != 0)
		{
			temp_s1->unkA2 |= (1 << var_s0);
		}
	}
	func_808027F4_chdiggerboss(arg0);
	func_80803BE8_chdiggerboss(arg0, arg1, 1);
	func_808041E4_chdiggerboss(func_80802228_chdiggerboss(arg0), 3);
}

//Grunty
s32 func_8080783C_chdiggerboss(Actor *actor, s32 state)
{
    DiggerBossAdditionalMem0 *data;
    Actor *linked;
    f32 bone_pos[3];
    s32 i;
    Actor *linked_2;
    s32 hud_count;

    data = actor_getAdditionalMem(actor, 0);
    linked = func_80802228_chdiggerboss(actor);
    hud_count = func_80802314_chdiggerboss();
    func_800D2498(0x10B, hud_count, 0);
    if (character_includedInTransformMask(character_getActiveIndex(), 0x10000)) {
        linked_2 = func_80802228_chdiggerboss(actor);
        if (_subaddieskeleton_entrypoint_2(linked_2->unk0, 7, bone_pos) &&
            func_8010CFBC(bone_pos, 0, 50)) {
            data->unkA0 = 1;
            actor->unk74_17 = data->unkA0;
            func_800FE850();
            _gcgoto_entrypoint_1(0x18A, 1);
        }
    }
    switch (data->unkA3) {
        case 0:
            if (timer_reachedZero(&data->unk9C)) {
                for (i = 0; i < 4; i++) {
                    if (data->unkA2 & (1 << i)) {
                        func_80805448_chdiggerboss(linked, i, 1);
                    }
                }
                data->unkA3 = 1;
                data->unk9C = 2.0f;
            }
            break;
        case 1:
            if (timer_reachedZero(&data->unk9C)) {
                for (i = 0; i < 4; i++) {
                    if (data->unkA2 & (1 << i)) {
                        func_80805448_chdiggerboss(linked, i, 0);
                    }
                }
                data->unk9C = 0.8f;
                data->unkA3 = 2;
            }
            break;
        case 2:
            for (i = 0; i < 4; i++) {
                if (data->unkA2 & (1 << i)) {
                    func_80805448_chdiggerboss(linked, i, rand_percentChance(0.5f) ? 0 : 1);
                }
            }
            if (timer_reachedZero(&data->unk9C)) {
                for (i = 0; i < 4; i++) {
                    if (data->unkA2 & (1 << i)) {
                        func_80805448_chdiggerboss(linked, i, 0);
                    }
                }
                data->unkA3 = 0;
                data->unk9C = 2.0f;
            }
    }
    if (timer_reachedZero_dupe(&data->unk98) && data->unkA0 == 0) {
        if (!func_80802170_chdiggerboss(actor, 10)) {
            func_80803660_chdiggerboss(actor, ASSET_1728_DIALOG_GRUNTY_HAG_1_GEARBOX, 0x106);
        }
        func_808041E4_chdiggerboss(func_80802228_chdiggerboss(actor), 2);
        func_80805D64_chdiggerboss(actor, state);
        return 1;
    }
    return 0;
}

void func_80807B18_chdiggerboss(Actor* arg0) {
	DiggerBossAdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unkA4 = 0;
	temp_v0->unkC8 = 0;
	temp_v0->unkA6 = 0;
	temp_v0->unkA7 = 4;
}

void func_80807B4C_chdiggerboss(Actor* arg0) 
{
}

//Grunty
void func_80807B54_chdiggerboss(Actor *actor)
{
    f32 arc;
    s32 done;
    Actor *shell;
    f32 t;
    s32 player;
    s32 iter;
    Actor *child;
    DiggerBossAdditionalMem0 *data;

    data = actor_getAdditionalMem(actor, 0);
    switch (data->unkA4) {
        case 0:
            if (data->unkA5 && _subaddiefind_entrypoint_9(PROP_131_DIGGER_GROUND) < data->unkA6) {
                data->unkA4 = 1;
                actor_queueSpawnCall(actor, 4);
            }
        case 1:
            break;
        case 2:
            done = timer_reachedZero(&data->unkC4);
            shell = actorList_getFromMarker(data->unkC8);
            t = ml_map_f(data->unkC4, 0.0f, 1.0f, 1.0f, 0.0f);
            ml_vec3f_interpolate(shell->position, data->unkB4, data->unkA8,
                          t);
            arc = ml_sin_rad(t * 3.141592741f);
            shell->position[1] += arc * 500.0f;
            player = character_getActiveIndex();
            func_800F4F34(player, shell->position, shell->scale * 90.0f,
                          shell->scale * 100.0f);
            if (done) {
                func_800B4470(shell->position, 0, D_8080A150_chdiggerboss, 1, 0.8f, 0.0f, 100,
                              150, 0);
                func_800C4104(SFX_419_BANJO_LANDING_09, 1.0f, 28000, shell->position, 1200.0f, 8000.0f);
                shell->unk64_20 = 1;
                data->unkA4 = 3;
            }
            break;
        case 3:
            _sucoaster_entrypoint_4(actorList_getFromMarker(data->unkC8));
            if (data->unkA5)
                data->unkA4 = 0;
            else
                data->unkA4 = 4;
            data->unkC8 = 0;
            break;
        case 4:
            if (data->unkA7)
                data->unkA7--;
            else {
                child = _subaddiefind_entrypoint_2(PROP_131_DIGGER_GROUND, &iter);
                while (child) {
                    event_sendToActor(child, EVENT_9A_COASTER_DIE, 0);
                    child = _subaddiefind_entrypoint_3(PROP_131_DIGGER_GROUND, &iter);
                }
                data->unkA4 = 0;
            }
    }
}

//grunty
void func_80807DC0_chdiggerboss(Actor* arg0, s32 arg1) {
	DiggerBossAdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unkA5 = 1;
	temp_v0->unkA6 = (s8)arg1;
}

void func_80807DF4_chdiggerboss(Actor* arg0)
{
	DiggerBossAdditionalMem0* temp_v0;
	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unkA5 = 0;
	if ((temp_v0->unkA4 != 1) && (temp_v0->unkA4 != 2) && (temp_v0->unkA4 != 3)) {
		temp_v0->unkA4 = 4U;
	}
}

//Grunty
void func_80807E3C_chdiggerboss(Actor *actor, s32 event)
{
    DiggerBossAdditionalMem0 *data;
    f32 unk_0[3];
    Actor *spawned;
    s32 player;
    f32 scale;
    f32 angle;

    data = actor_getAdditionalMem(actor, 0);
    if (event == 4) {
        player = func_80802248_chdiggerboss(actor);
        ml_vec3f_clear(unk_0);
        if (!func_800F1E6C(actor->position, unk_0, &data->unkC0)) {
            angle = func_8010CD50(actor, player);
            if (rand_percentChance(0.5f)) {
                scale = 1.0f;
            } else {
                scale = -1.0f;
            }
            data->unkC0 = scale * 45.0f + angle;
        }
        ml_vec3f_copy(data->unkB4, actor->position);
        data->unkB4[1] += 500.0f;
        ml_vec3f_copy(data->unkA8, actor->position);
        ml_translateAngleDist(data->unkA8, data->unkC0, 600.0f);
        spawned = func_80108528(PROP_131_DIGGER_GROUND, data->unkB4, (s32) data->unkC0,
                                &actor);
        spawned->unk74_17 = 0;
        spawned->rotation[1] = data->unkC0;
        scale = rand_fBounded(1.2f, 1.6f);
        func_80102FDC(spawned, scale);
        data->unkC8 = spawned->unk0;
        data->unkC4 = 1.0f;
        data->unkA4 = 2;
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_8080A154_chdiggerboss);
    }
}

void func_80807FD8_chdiggerboss(Actor* arg0) {
	Hag1AdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unkA8 = 0;
	temp_v0->unkA6 = 0;
}

void func_80808000_chdiggerboss(Actor* arg0) {
	Hag1AdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	sp1C->unkA6 = _subaddieaudioloop_entrypoint_3(sp1C->unkA6);
}

//Hag-1
void func_80808034_chdiggerboss(Actor* arg0) {
	Hag1AdditionalMem0* sp24;
	s32 sp20;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	sp20 = 0;
	if (sp24->unkA4 == 1) {
		sp20 = 1;
		if (globalTimer_getTimeMasked(1) != 0) {
			func_808081AC_chdiggerboss(arg0);
		}
	}
	sp24->unkA6 = _subaddieaudioloop_entrypoint_7((s32)sp24->unkA6, arg0->position, sp20, D_8080A160_chdiggerboss, arg0->unk70_0);
}
//Hag-1
void func_808080C0_chdiggerboss(Actor* arg0, s32 arg1)
{
	Hag1AdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	sp1C->unkA4 = arg1;
	switch (arg1)
	{
		case 0:
			if (sp1C->unkA8 != NULL)
			{
				event_sendToActorByMarker(sp1C->unkA8, EVENT_4F_FINISHED, 0);
				sp1C->unkA8 = NULL;
				return;
			}
		case 1:
			return;
		case 2:
			if (sp1C->unkA8 == NULL)
			{
				actor_queueSpawnCall(arg0, 3U);
			}
			break;
	}
}
void func_8080815C_chdiggerboss(Actor* arg0, s32 arg1) {
	Hag1AdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	if (arg1 == 3) {
		sp1C->unkA8 = spawn_child_actor(PROP_178_FOG, &arg0)->unk0;
	}
}

void func_808081AC_chdiggerboss(Actor* arg0) {
	f32 sp34[3];
	f32 sp28[3];

	ml_vec3f_copy(sp28, arg0->position);
	ml_translateAngleDist(sp28, arg0->rotation[1], -80.0f);
	sp28[1] += 80.0f;
	ml_vec3f_copy(sp34, sp28);
	ml_translateAngleDist(sp34, arg0->rotation[1] + 90.0f, 200.0f);
	func_800BBCB8(sp34, arg0->position, 1.0f, 1, D_8080A16C_chdiggerboss);
}
//Grunty
void func_80808258_chdiggerboss(Actor *actor)
{
    DiggerBossAdditionalMem0 *data;
    Actor *carried;
    Actor *unk_0;
    Actor *carried_b;
    s16 unk_1;
    s16 player;

    data = actor_getAdditionalMem(actor, 0);
    func_800D2498(0x10A, data->unk2, 0);
    func_808087F0_chdiggerboss(actor);
    switch (data->unkCC) {
        case 0:
            break;
        case 1:
            actor_queueSpawnCall(actor, 5);
            break;
        case 2:
            carried = func_808086A8_chdiggerboss(actor);
            if (carried) {
                func_80102FDC(carried,
                              ml_map_f(func_80101F24(actor), 0.0f, 1.0f, 0.1f, 0.8f));
            }
            if (func_80101DDC(actor)) {
                if (data->unkCD) {
                    func_80808560_chdiggerboss(actor);
                    return;
                }
                func_80800180_chdiggerboss(actor, 0xB);
                data->unkCC = 3;
            }
            break;
        case 3:
            if (data->unkCD)
                func_80808560_chdiggerboss(actor);
            break;
        case 4:
            if (timer_reachedZero(&data->unkD0)) {
                func_80800180_chdiggerboss(actor, 0xC);
                data->unkCC = 5;
            }
            break;
        case 5:
            carried_b = func_808086A8_chdiggerboss(actor);
            if (func_80101E14(actor, 0.33f)) {
                player = func_80802248_chdiggerboss(actor);
                event_setFloat(800.0f);
                event_sendToActor(carried_b, EVENT_0A_TRIGGER, (player << 16) | 0xDAC);
                data->unkD4 = 0;
            }
            if (func_80101DDC(actor)) {
                func_80800180_chdiggerboss(actor, 8);
                data->unkCC = 1;
                data->unkD0 = 0.5f;
            }
    }
}

void func_8080843C_chdiggerboss(Actor* arg0)
{
	DiggerBossAdditionalMem0* sp1C;
	sp1C = actor_getAdditionalMem(arg0, 0U);
	sp1C->unk78 = _subaddieaudioloop_entrypoint_3(sp1C->unk78);
}

//Grunty
void func_80808470_chdiggerboss(Actor* arg0, s32 arg1) {
	DiggerBossAdditionalMem0* temp_s1;
	s32 sp40;
	f32 sp34[3];
	f32 sp28[3];

	temp_s1 = actor_getAdditionalMem(arg0, 0U);
	sp40 = func_80802248_chdiggerboss(arg0);
	temp_s1->unk3 = 1;
	temp_s1->unkD8 = 0;
	func_80803BE8_chdiggerboss(arg0, arg1, 8);
	character_getCoords(sp40, sp34);
	ml_vec3f_assign_value(sp28, 0.0f, func_800F1DF4(sp34, arg0->position), 0.0f);
	character_setIdealRotation(sp40, sp28);
	if (func_808021E8_chdiggerboss(arg0, 0xB) == 0)
	{
		func_80802878_chdiggerboss(arg0, 3, 1);
		func_80803660_chdiggerboss(arg0, ASSET_172D_DIALOG_GRUNTY_HAG_1_WINKYBUNION, 0x10E);
		temp_s1->unkCC = 1;
		return;
	}
	func_80109FE8(arg0, 1);
	temp_s1->unkCC = 1;
}

//Grunty
void func_80808560_chdiggerboss(Actor* arg0)
{
	DiggerBossAdditionalMem0* sp24;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	func_80102FDC(func_808086A8_chdiggerboss(arg0), 0.8f);
	func_80800180_chdiggerboss(arg0, 0xB);
	func_808027F4_chdiggerboss(arg0);
	func_80109FE8(arg0, 1);
	sp24->unkCC = 4;
	sp24->unkD0 = 0.5f;
}

//Grunty
void func_808085E0_chdiggerboss(Actor* arg0, s32 arg1)
{
	DiggerBossAdditionalMem0* temp_s0;
	Actor* sp20;

	temp_s0 = actor_getAdditionalMem(arg0, 0U);
	if (arg1 == 5) 
	{
		sp20 = spawn_child_actor(PROP_4F6_GRUNTY_FIREBALL_BIG, &arg0);
		temp_s0->unkD4 = sp20->unk0;
		func_808087F0_chdiggerboss(arg0);
		if (func_80802170_chdiggerboss(arg0, 0xB) == 0) 
		{
			func_80102FDC(sp20, 0.1f);
			func_80800180_chdiggerboss(arg0, 0xA);
			temp_s0->unkCC = 2;
			return;
		}
		func_80102FDC(sp20, 0.8f);
		func_80800180_chdiggerboss(arg0, 0xB);
		temp_s0->unkCC = 4;
		temp_s0->unkD0 = 0.5f;
	}
}

Actor* func_808086A8_chdiggerboss(Actor* arg0) {
	DiggerBossAdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	if (temp_v0->unkD4 != NULL) {
		return actorList_getFromMarker(temp_v0->unkD4);
	}
	return NULL;
}

//Grunty
void func_808086E8_chdiggerboss(Actor *boss, ActorMarker *other)
{
    u32 type_id;
    DiggerBossAdditionalMem0 *data;

    data = actor_getAdditionalMem(boss, 0);
    data->unkD8 = func_80806F10_chdiggerboss(boss, data->unkD8);
    if ((data->unkD4 != 0) &&
        ((type_id = other->unk24_22, (type_id == 0x26C)) ||
         (type_id == 0x26D) || (type_id == 0x26E) || (type_id == 0x26F))) {
        func_80109FE8(boss, 0);
        func_80803BE8_chdiggerboss(boss, 0x41, 0xD);
        func_80802878_chdiggerboss(boss, 3, 1);
        func_80803660_chdiggerboss(boss, ASSET_1735_DIALOG_GRUNTY_HAG_1_DROPPED_SPELL, 0x14C);
        func_800F7B9C(func_80802248_chdiggerboss(boss), 0x63);
        event_sendToActorByMarker(data->unkD4, EVENT_9B_SPELL_DROPPED,
                      (s32) (boss->position[1] + 200.0f));
        data->unkD4 = 0;
        data->unkCC = 0;
        data->unk2 = 0;
    }
}

void func_808087F0_chdiggerboss(Actor* arg0) 
{
	DiggerBossAdditionalMem0* sp44;
	Actor* sp40;
	f32 sp34[3];
	f32 sp28[3];
	f32 sp24;

	sp44 = actor_getAdditionalMem(arg0, 0U);
	sp40 = func_808086A8_chdiggerboss(arg0);
	if (sp40 != NULL) 
	{
		if (_subaddieskeleton_entrypoint_0(arg0, 0x10, sp34) != 0)
		{
			sp24 = arg0->rotation[1] + sp44->unk10;
			_subaddieskeleton_entrypoint_0(arg0, 0x1E, sp28);
			ml_vec3f_interpolate(sp40->position, sp34, sp28, 0.5f);
			ml_translateAngleDist(sp40->position, sp24, 80.0f);
			sp40->position[1] += 80.0f;
		}
	}
}

void func_808088AC_chdiggerboss(Actor* arg0)
{
    func_80808B40_chdiggerboss(arg0,1);
}

//Hag-1
void func_808088CC_chdiggerboss(Actor* arg0)
{
	s32 var_s0;
	Hag1AdditionalMem0* hag1Mem;

	var_s0 = 0;
	hag1Mem = actor_getAdditionalMem(arg0, 0U);
	for (var_s0 = 0; var_s0 < 4; var_s0++)
	{
		if (hag1Mem->unkB0[var_s0] != NULL)
		{
			func_80808BE4_chdiggerboss(arg0, actorList_getFromMarker(hag1Mem->unkB0[var_s0]), var_s0);
		}
	}
}

//Hag-1
void func_80808948_chdiggerboss(Actor* arg0) {
	s32 var_s0;
	Hag1AdditionalMem0* hag1Mem;

	hag1Mem = actor_getAdditionalMem(arg0, 0U);
	for (var_s0 = 0; var_s0 < 4; var_s0++)
	{
		if (hag1Mem->unkB0[var_s0] != NULL)
		{
			if (func_801069A4(hag1Mem->unkB0[var_s0]) != 0)
			{
				actorMarker_mark_delete(hag1Mem->unkB0[var_s0]);
			}
			hag1Mem->unkB0[var_s0] = NULL;
		}
	}
}

void func_808089BC_chdiggerboss(Actor *actor, s32 event)
{
    Hag1AdditionalMem0 *data;
    s32 i;
    Actor *deflector;
    data = actor_getAdditionalMem(actor, 0);
    if (event == 6) {
        for (i = 0; i != 2; i++) {
            deflector = func_80108528(PROP_50A_LIGHT_HALO, actor->position, 10, &actor);
            func_80103110(deflector, 1);
            func_80102FDC(deflector, 1.5f);
            deflector->unk74_17 = 0;
            deflector->unk74_7 = 0x43;
            func_80808BE4_chdiggerboss(actor, deflector, i);
            data->unkB0[i] = deflector->unk0;
        }
        for (; i < 4; i++) {
            deflector = func_80108528(PROP_50A_LIGHT_HALO, actor->position, 10, &actor);
            func_80103110(deflector, 1);
            func_80102FDC(deflector, 0.8f);
            _subaddiefade_entrypoint_12(deflector, 0xFF, 0, 0);
            deflector->unk74_17 = 0;
            deflector->unk74_7 = 0x3E;
            func_80808BE4_chdiggerboss(actor, deflector, i);
            data->unkB0[i] = deflector->unk0;
        }
    }
}

void func_80808B40_chdiggerboss(Actor* arg0, s32 arg1)
{
	ActorMarker* temp_a0;
	s32 var_s1;
	Hag1AdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	if (arg1 != temp_v0->unkAC)
	{
		temp_v0->unkAC = arg1;
		if (temp_v0->unkAC != 0)
		{
			if (temp_v0->unkB0[0] == 0)
			{
				actor_queueSpawnCall(arg0, 6U);
			}
		}
		else
		{
			for (var_s1 = 0; var_s1 < 4; var_s1++)
			{
				temp_a0 = temp_v0->unkB0[var_s1];
				if (temp_a0 != NULL)
				{
					actorMarker_mark_delete(temp_a0);
					temp_v0->unkB0[var_s1] = NULL;
				}
			}
		}
	}
}

void func_80808BE4_chdiggerboss(Actor* arg0, Actor* arg1, s32 arg2)
{
	func_800EEC30(arg1->position, D_8080A1BC_chdiggerboss[arg2], arg0->rotation[1] + D_8080A1AC_chdiggerboss[arg2], D_8080A1CC_chdiggerboss[arg2]);
	ml_vec3f_add(arg1->position, arg0->position);
	func_80103014(arg1);
}

//Hag-1
void func_80808C64_chdiggerboss(Actor* arg0)
{
	Hag1AdditionalMem0* sp1C;
	s32 var_v1;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	for (var_v1 = 0; var_v1 < 2; var_v1++)
	{
		sp1C->unkC0[var_v1] = 0.0f;
	}
	ml_vec3f_copy(sp1C->unkD4, arg0->position);
	sp1C->unkE0 = arg0->rotation[1];
}

//Hag-1
void func_80808CD0_chdiggerboss(Actor* arg0) {
	Hag1AdditionalMem0* sp24;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	func_80808D54_chdiggerboss(arg0, 0, -1.0f, D_8080A1E8_chdiggerboss);
	func_80808D54_chdiggerboss(arg0, 1, 1.0f, D_8080A1DC_chdiggerboss);
	func_80808F44_chdiggerboss(arg0);
	ml_vec3f_copy(sp24->unkD4, arg0->position);
	sp24->unkE0 = arg0->rotation[1];
}

void func_80808D54_chdiggerboss(Actor *actor, s32 index, f32 flip, f32 *offset)
{
    Hag1AdditionalMem0 *data;
    f32 dt;
    f32 target_a[3];
    f32 target_b[3];
    f32 delta;
    f32 direction;
    f32 unk_0;
    f32 unk_1;
    s32 angle;

    data = actor_getAdditionalMem(actor, 0);
    dt = time_getDelta();
    ml_vec3f_yaw_rotate_copy(target_a, offset, actor->rotation[1]);
    ml_vec3f_add(target_a, actor->position);
    ml_vec3f_yaw_rotate_copy(target_b, offset, data->unkE0);
    ml_vec3f_add(target_b, data->unkD4);
    delta = ml_vec3f_distance(target_a, target_b);
    if (ml_vec3f_is_equal(actor->position, data->unkD4)) {
        direction = (mlDiffDegF(data->unkE0, actor->rotation[1]) <= 0.0f ? 1.0f
                                                                                          : -1.0f) *
                  flip;
    } else {
        direction = 1.0f;
    }
    data->unkC8[index] += (((delta * 12.0f) * direction) * 64.0f) * dt;
    angle = (s32) data->unkC8[index];
    if (angle >= 8192) {
        data->unkC8[index] -= 8192.0f;
    } else if (angle < 0) {
        data->unkC8[index] += 8192.0f;
    }
    data->unkD0[index] = (s32) data->unkC8[index];
    data->unkC0[index] +=
        ((delta * 0.01333333366f) * direction) * 57.29578018f;
}

void func_80808F44_chdiggerboss(Actor* arg0) {
	GlIdMake* temp_v0;

	temp_v0 = func_801065A4(arg0);
	if (temp_v0 != 0)
	{
		_glid_entrypoint_0(temp_v0, 1, (GlIdRunFunc) _chdiggerboss_entrypoint_3, arg0->unk0);
		_glid_entrypoint_0(temp_v0, 2, (GlIdRunFunc) _chdiggerboss_entrypoint_3, arg0->unk0);
	}
}

void chdiggerboss_entrypoint_3(s32 mode, Vtx *src, Vtx *dst, // Vertex callback: shifts a texture coordinate by the animated offset.
                               s32 count, ActorMarker *owner)
{
    Hag1AdditionalMem0 *data;
    s32 shift;
    Vtx *end;

    data = actor_getAdditionalMem(actorList_getFromMarker(owner), 0);
    switch (mode) {
        case 1:
            shift = data->unkD0[0];
            end = src + count;
            for (; src < end; src++, dst++) {
                dst->v.tc[1] = src->v.tc[1] + shift;
            }
            break;
        case 2:
            shift = data->unkD0[1];
            end = src + count;
            for (; src < end; src++, dst++) {
                dst->v.tc[1] = src->v.tc[1] + shift;
            }
    }
}

void func_80809078_chdiggerboss(Actor *actor, Unkfunc_800E0960_1 *target, ModelBin *param_2)
{
    Hag1AdditionalMem0 *data;
    s32 i;
    data = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < 3; i++) {
        func_800E0AFC(target, D_8080A1F4_chdiggerboss[i], 1.0f, data->unkC0[0], 0.0f,
                      0.0f);
    }
    for (i = 0; i < 3; i++) {
        func_800E0AFC(target, D_8080A1FC_chdiggerboss[i], 1.0f, data->unkC0[1], 0.0f,
                      0.0f);
    }
}

void func_80809150_chdiggerboss(Actor* arg0)
{
	Actor* sp24;
	DiggerBossAdditionalMem0* temp_s0;

	sp24 = func_80802228_chdiggerboss(arg0);
	temp_s0 = actor_getAdditionalMem(arg0, 0U);
	func_80808B40_chdiggerboss(sp24, 0);
	func_80803BE8_chdiggerboss(arg0, 0x43, 1);
	flag_setValueTrue(FLAG_043_CK_HAG_1_DEFEATED);
	_gcfrontend_entrypoint_9(0x83);
	func_800FDC28(0x16U);
	temp_s0->unkDC = -1;
	temp_s0->unkE4 = 0;
	temp_s0->unkE8 = 0;
	temp_s0->unkEC = 0;
	temp_s0->unkF0 = 0;
	temp_s0->unkF4 = 0;
	func_80809234_chdiggerboss(arg0);
}

s32 func_808091E4_chdiggerboss(Actor* arg0)
{
	if ((timer_reachedZero(&((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unkE0) != 0) && (func_80809234_chdiggerboss(arg0) == 0))
	{
		return 0;
	}
	return 1;
}

s32 func_80809234_chdiggerboss(Actor* arg0)
{
	DiggerBossAdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unkDC++;
	if (temp_v0->unkDC >= 5U)
	{
		func_800FC74C(D_8080A204_chdiggerboss[temp_v0->unkDC - 1].unk2);
		temp_v0->unkE4 = 0;
		return 0;
	}
	temp_v0->unkE0 = D_8080A204_chdiggerboss[temp_v0->unkDC].unk4;
	_chexploder_entrypoint_5(arg0, 0x91C, arg0->position, arg0->rotation[1], 1.0f, 7);
	if (temp_v0->unkDC != 0)
	{
		func_800FC74C(D_8080A204_chdiggerboss[temp_v0->unkDC - 1].unk2);
	}
	comusic_playTrack(D_8080A204_chdiggerboss[temp_v0->unkDC].unk2);
	return 1;
}

void func_80809310_chdiggerboss(Actor* arg0)
{
	Actor* temp_s0;
	DiggerBossAdditionalMem0* sp20;
	Actor* temp_v0_2;
	ActorMarker* temp_a0;

	temp_s0 = actorList_getFromMarker(event_getPointer());
	sp20 = actor_getAdditionalMem(arg0, 0U);
	func_80802938_chdiggerboss(arg0, temp_s0->unk0, D_8080A204_chdiggerboss[sp20->unkDC].unk0, 0x28);
	_chexploder_entrypoint_6(temp_s0, 1000.0f, 1200.0f);
	_chexploder_entrypoint_12(temp_s0, 0xFA);
	_chexploder_entrypoint_11(temp_s0, D_8080A240_chdiggerboss);
	func_808093F8_chdiggerboss(arg0);
	temp_a0 = sp20->unkE4;
	if (temp_a0 != NULL) {
		actorMarker_mark_delete(temp_a0);
	}
	sp20->unkE4 = temp_s0->unk0;
	if (arg0->unk3C != NULL) {
		temp_v0_2 = func_80802228_chdiggerboss(arg0);
		temp_v0_2->unk3C = NULL;
		arg0->unk3C = NULL;
		actor_mark_delete(temp_v0_2);
	}
}

void func_808093F8_chdiggerboss(Actor *actor)
{
    f32 center[3];
    f32 angles[3];
    f32 spark_pos[3];
    DiggerBossAdditionalMem0 *data;
    Emitter *emitter;
    s32 i;

    data = actor_getAdditionalMem(actor, 0);
    ml_vec3f_copy(center, actor->position);
    center[1] += 300.0f;
    if (data->unkE8) {
        func_800B5450(data->unkE8);
    }
    data->unkE8 = func_800BBCB8(center, center, 3.0f, 1, D_8080A25C_chdiggerboss);
    if (data->unkEC) {
        func_800B5450(data->unkEC);
    }
    emitter = func_800B53A4(8);
    data->unkEC = emitter;
    for (i = 0; i != 8; i++) {
        ml_vec3f_getVecFromYaw(spark_pos, i * 45.0f, rand_fBounded(120.0f, 160.0f));
        ml_vec3f_add(spark_pos, center);
        spark_pos[1] += rand_fBounded(10.0f, 50.0f);
        func_800BABB8(emitter, spark_pos, center, 1.0f, D_8080A2B8_chdiggerboss);
    }
    if (data->unkF0) {
        func_800B5450(data->unkF0);
    }
    data->unkF0 = func_800BBCB8(center, center, 1.0f, 1, D_8080A294_chdiggerboss);
    if (data->unkF4) {
        func_800B5450(data->unkF4);
    }
    viewport_getRotation_vec3f(angles);
    emitter = func_800B53A4(1);
    data->unkF4 = emitter;
    func_800BABB8(emitter, center, center, 1.0f, D_8080A294_chdiggerboss);
    func_800BA77C(emitter, (s16) (s32) (angles[0] + 90.0f), (s16) (s32) angles[1],
                  (s16) (s32) angles[2]);
    func_800BA22C(emitter, 1);
    _subaddieaudioquick_entrypoint_2(actor, actor->position, D_8080A250_chdiggerboss);
    func_8010D930(7, -1, actor->position, D_8080A22C_chdiggerboss);
}
