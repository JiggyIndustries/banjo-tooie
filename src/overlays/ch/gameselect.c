#include "ch/gameselect.h"
#include "gc/zoomboxdata.h"

// Selector (actor 0x4AB).
typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u8 pad4[8];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 pad10[0xC];
    /* 0x1C */ f32 unk1C;
} GameselectData2;

#define GAMESELECT2_DATA(a) ((GameselectData2 *) (a)->actorData)

// Its additional memory 0.
typedef struct {
    /* 0x00 */ f32 unk0[8][3];
    /* 0x60 */ f32 unk60[8][3];
    /* 0xC0 */ u8 unkC0[8];
    /* 0xC8 */ f32 unkC8[3];
    /* 0xD4 */ f32 unkD4;
} GameSelectStruct;

extern s32 gCrashScreenEnabled;

// Camera (actor 0x4B9).
typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
}GameSelectActorData;

#define GAMESELECTACTOR_DATA(a) ((GameSelectActorData *) (a)->actorData)

// Controller (actor 0x4A7) and the actors it made.
typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ ActorMarker *unkC; // 0x4A9
    /* 0x10 */ ActorMarker *unk10; // 0x4AB
    /* 0x14 */ ActorMarker *unk14; // 0x4AA
    /* 0x18 */ ActorMarker *unk18; // 0x4AC
    /* 0x1C */ ActorMarker *unk1C; // 0x1E8
} GameSelectData;

#define GAMESELECT_DATA(arg0) ((GameSelectData*)(arg0->actorData))

// Text boxes (actors 0x4A9 and 0x4AA).
typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ char *unkC;
    /* 0x10 */ ZoomBox *unk10;
    /* 0x14 */ u32 unk14;
    /* 0x18 */ u8 *unk18;
    /* 0x1C */ char *unk1C;
} GameSelectTextData;

#define GAMESELECTTEXT_DATA(a) ((GameSelectTextData *) (a)->actorData)

// Menu (actor 0x4AC); its additional memory is a NewOptionMenu and the items.
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
} GameSelectMenuData;

#define GAMESELECTMENU_DATA(a) ((GameSelectMenuData *) (a)->actorData)

typedef struct {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ s8 unk2;
    /* 0x3 */ s8 unk3;
    /* 0x4 */ s16 unk4;
} GameSelectItem;

void func_80803638_chgameselect(void);
void func_808036D8_chgameselect(void);
void func_80803C80_chgameselect(void);

#include "macros.h"

extern u8 func_800AA194(void);
extern void _sumultiscore_entrypoint_1(s32 *, s32 *, s32);
extern void func_800AA220(s32, s32);
typedef struct {
    /* 0x00 */ s32 (*enter)(Actor *);
    /* 0x04 */ void (*leave)(Actor *);
    /* 0x08 */ s32 (*unk8)(Actor *, s32, s32 *);
    /* 0x0C */ void (*unkC)(Actor *, NewOptionMenu *, s32, s32);
    /* 0x10 */ s32 (*unk10)(Actor *, NewOptionMenu *, s32);
    /* 0x14 */ void (*unk14)(Actor *, NewOptionMenu *, s32, Actor *);
    /* 0x18 */ void (*unk18)(Actor *, NewOptionMenu *, s32, Actor *);
    /* 0x1C */ void (*unk1C)(Actor *, NewOptionMenu *, s32);
    /* 0x20 */ void (*unk20)(Actor *, NewOptionMenu *, s32, s32);
    /* 0x24 */ void (*unk24)(Actor *, NewOptionMenu *, s32, s32);
    /* 0x28 */ void (*unk28)(Actor *, s32 *);
    /* 0x2C */ void (*unk2C)(Actor *, NewOptionMenu *, s32);
    /* 0x30 */ void (*unk30)(Actor *, NewOptionMenu *, s32, s32);
} GameSelectState;
typedef struct {
    s16 string_id;
    s16 state;
} GameSelectSlot;
extern void _gcstatusDll_entrypoint_6(s32, s32);
extern void _gczoombox_entrypoint_16(ZoomBox *);
extern void _gcfrontend_entrypoint_8(s32, s32);
extern int _gcnewoption_entrypoint_20(NewOptionMenu *, int);
extern void _gczoombox_entrypoint_26(ZoomBox *, int, f32, f32, s32);
extern s16 func_800AA16C(s32);
extern s16 func_800AA180(s32);
extern void func_800AA1A0(void);
extern void timed_sendDelayElapsed(f32, ActorMarker *, s32);
extern void func_800F16AC(f32 *, f32 *, f32 *, f32);
typedef struct {
    u16 unk0;
    s16 unk2;
} GameSelectPair;
typedef struct {
    s16 a, b;
} S16Pair;
// Argument of the 0x21 event.
typedef union {
    s32 word;
    S16Pair half;
} GameSelectEvent;
typedef struct {
    u8 count;
    u8 unk1;
    u8 unk2;
    s8 unk3;
    s16 unk4;
    s16 unk6;
    u8 *unk8;
} GameSelEntry;
// What runs when the game of that id starts or ends.
typedef struct {
    s32 id;
    void (*fn)(void);
} GameSelectHook;
// Scoreboard (actor 0x4B6), additional memory 0.
typedef struct {
    /* 0x00 */ ZoomBox *unk0[4];
    /* 0x10 */ char *unk10[4];
    /* 0x20 */ char *unk20;
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
} GameSelectScores;
extern void _sumultiscore_entrypoint_0(s32 *, s32 *, s32);
extern s32 _gcnewoption_entrypoint_43(NewOptionMenu *, s32, s32);
// Menu (actor of func_8080569C), additional memory 1.
typedef struct {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ f32 unk4[4];
} GameSelectInputMem;
void func_80800478_chgameselect(Actor *actor, s32 new_state);
void func_808005D4_chgameselect(Actor *actor, s32 slot);
void func_808006A0_chgameselect(Actor *actor, s32 item);
void func_8080145C_chgameselect(f32 *param_0, f32 param_1, f32 *param_2, f32 *param_3);
void func_808015DC_chgameselect(ActorMarker *handle, s32 color);
void func_80801714_chgameselect(ActorMarker *handle, s32 arg);
void func_80801D74_chgameselect(Actor *actor, ModelBin *model);
void func_80802070_chgameselect(Actor *actor, s32 active);
void func_808020CC_chgameselect(Actor *actor, s32 flag);
void func_8080218C_chgameselect(s32 slot, s32 flag);
void func_80802640_chgameselect(ActorMarker *handle, s32 string_id, s32 unk_2);
void func_808026C8_chgameselect(ActorMarker *handle, s32 text_index);
void func_80802780_chgameselect(ActorMarker *handle, s32 enable);
void func_808030EC_chgameselect(Actor *actor, NewOptionMenu *menu, s32 index, s32 action);
void func_80803604_chgameselect(NewOptionMenu *menu, s32 index, s32 unk_2, s32 play_sound);
int func_80803738_chgameselect(s32 slot, s32 *out_time, s32 *out_count);
void func_80803D00_chgameselect(s32 unk_0, s32 unk_1);
s32 func_80803DCC_chgameselect(s32 index);
int func_80803E40_chgameselect(void);
void func_80803E94_chgameselect(char *buffer, s32 string_id, s32 text_index, s32 unk_3, s32 *args);
void func_8080401C_chgameselect(NewOptionMenu *menu, s32 index, s32 play_sound);
void func_8080407C_chgameselect(NewOptionMenu *menu, s32 index, s32 play_sound);
void func_808040DC_chgameselect(NewOptionMenu *menu, s32 index, s32 play_sound);
int func_80804948_chgameselect(s32 item);
void func_8080499C_chgameselect(s32 item, s32 value);
void func_808049E8_chgameselect(NewOptionMenu *menu, s32 item, s32 choice);
void func_80804A38_chgameselect(Actor *actor);
void func_80804C30_chgameselect(Actor *actor, s32 mode);
void func_80804D30_chgameselect(Actor *actor, s32 group);
void func_80805310_chgameselect(Actor *actor);
void func_80805BA0_chgameselect(NewOptionMenu *menu, s32 item, s32 flag);
s32 func_80805ECC_chgameselect(Actor *actor, s32 kind);
void func_80806068_chgameselect(Actor *actor, s32 kind, s32 value);
extern void func_80806218_chgameselect(NewOptionMenu *, s32, s32, s32);
void func_808065C0_chgameselect(Actor *param_0);
void func_808065F4_chgameselect(Actor *actor);
s32 func_808066CC_chgameselect(void);
void func_80806744_chgameselect(Actor *actor);
s32 func_808068E8_chgameselect(void);
void func_808069C8_chgameselect(s32 selection);
int func_80806A30_chgameselect(void);
s32 func_80806AA8_chgameselect(void);
extern void func_80806AF4_chgameselect(NewOptionMenu *, s32, s32);
void func_8080086C_chgameselect(Actor *actor, s32 item);
void func_808034BC_chgameselect(Actor *actor, NewOptionMenu *menu, u32 index, s32 action);
int func_80803D60_chgameselect(s32 index);
void func_808051B4_chgameselect(Actor *actor, NewOptionMenu *param_1, s32 unused);
void func_808075D0_chgameselect(Actor *actor, s32 state);
void func_80807A10_chgameselect(Actor *param_0, s32 node, s32 mode);
void func_808016E8_chgameselect(ActorMarker *handle, s32 slot);
void func_80806834_chgameselect(Actor *actor);
void func_80806540_chgameselect(Actor *actor);
void func_80806408_chgameselect(Actor *actor);
void func_808061A8_chgameselect(Actor *actor);
void func_80805FCC_chgameselect(Actor *unused, s32 choice);
void func_80805F30_chgameselect(volatile Actor *unused, s32 choice);
void func_80805CD8_chgameselect(Actor *actor, s32 selected);
void func_80806370_chgameselect(Actor *actor, NewOptionMenu *menu);
void func_808073AC_chgameselect(Actor *actor);
void func_80807824_chgameselect(Actor *actor);

s32 func_80800D3C_chgameselect(ActorMarker *handle);
void func_80801338_chgameselect(Actor *actor, s32 step);
void func_808013C8_chgameselect(Actor *actor, s32 slot);
s32 func_808014F0_chgameselect(Actor *actor, f32 *target);
void func_80801658_chgameselect(ActorMarker *handle, s32 enable);
void func_808029D8_chgameselect(Actor *actor);
void func_8080537C_chgameselect(Actor *actor, s32 layout, s32 selected);
void func_80802BE8_chgameselect(ActorMarker *arg0);
void func_80803678_chgameselect(s32 slot);
void func_808036B8_chgameselect(void);
void func_80803C60_chgameselect(void);
void func_80803CA0_chgameselect(void);
void func_80803CC0_chgameselect(void);
void func_80803CE0_chgameselect(void);
void func_80805474_chgameselect(Actor *arg0,s32 arg1);
void func_808062CC_chgameselect(s32 arg0, s32 arg1);
void func_80806A88_chgameselect(s32 value);
void func_808008D0_chgameselect(Actor *actor, NewOptionMenu *arg1, s32 arg2);
void func_80800944_chgameselect(Actor *actor, NewOptionMenu *arg1, s32 arg2);
void func_80800998_chgameselect(Actor *actor, NewOptionMenu *arg1, s32 arg2);
void func_808009EC_chgameselect(Actor *actor, NewOptionMenu *arg1, s32 arg2);
void func_80800A9C_chgameselect(Actor *actor, NewOptionMenu *arg1, s32 arg2, s32 arg3);
void func_80800AEC_chgameselect(ActorMarker *handle, NewOptionMenu *arg1, s32 arg2, s32 event);
void func_80800CA0_chgameselect(ActorMarker *handle);
void func_80800D74_chgameselect(Actor *actor);
s32 func_808011B4_chgameselect(Actor *actor, s32 msg, s32 arg);
void func_808012E4_chgameselect(Actor *obj, GraphicsBuffers *arg);
void func_808016A0_chgameselect(ActorMarker *handle, s32 enable);
void func_80801758_chgameselect(ActorMarker *handle, s32 blocked_slot);
void func_8080179C_chgameselect(Actor *actor);
void func_80801AC4_chgameselect(Actor *actor);
s32 func_80801BA8_chgameselect(Actor *actor, s32 msg, s32 arg);
void func_808021E4_chgameselect(Actor *actor);
void func_80802248_chgameselect(Actor *actor);
void func_80802480_chgameselect(Actor *actor);
void func_808024D4_chgameselect(Actor *actor);
void func_80802530_chgameselect(Actor *actor);
void func_80802588_chgameselect(Actor *actor);
s32 func_808025EC_chgameselect(Actor *actor, s32 msg, s32 arg);
void func_80802730_chgameselect(ActorMarker *handle, char *text);
void func_808027DC_chgameselect(Actor *actor);
void func_80802994_chgameselect(Actor *actor, GraphicsBuffers *unk_1);
s32 func_80802A0C_chgameselect(Actor *actor, s32 msg, s32 event);
void func_80802AD4_chgameselect(ActorMarker *handle, s32 unk_1, s32 count, s32 unk_3, s32 max_rows);
void func_80802C10_chgameselect(ActorMarker *handle);
void func_80802C48_chgameselect(ActorMarker *handle);
void func_80802C7C_chgameselect(ActorMarker *handle);
void func_80802CC0_chgameselect(ActorMarker *handle);
void func_80802D04_chgameselect(ActorMarker *handle, s32 busy);
void func_80802D40_chgameselect(ActorMarker *handle, s32 count, s32 string_id);
void func_80802DB4_chgameselect(ActorMarker *handle, s32 unk_1, s32 unk_2, s32 unk_3, s32 unk_4, s32 unk_5);
void func_80802E38_chgameselect(ActorMarker *handle, s32 unk_1, s32 unk_2, s32 max_rows);
s32 func_80802F8C_chgameselect(ActorMarker *handle);
void func_80802FE4_chgameselect(Actor *actor);
void func_80803048_chgameselect(Actor *actor, NewOptionMenu *menu);
void func_808031F4_chgameselect(ActorMarker *handle, s32 count);
void func_80803248_chgameselect(ActorMarker *handle, s32 unk_1, s32 unk_2, s32 unk_3, s32 unk_4);
void func_808032CC_chgameselect(ActorMarker *handle, s32 unk_1, s32 unk_2, s32 max_rows);
void func_80803420_chgameselect(Actor *actor, NewOptionMenu *menu);
void func_80803888_chgameselect(Actor *actor, u32 unk_1, u32 unk_2);
void func_808038EC_chgameselect(Actor *actor, s32 unk_1, s32 unk_2);
void func_80803940_chgameselect(void);
void func_80803988_chgameselect(void);
void func_808039D0_chgameselect(void);
void func_80803A18_chgameselect(void);
void func_80803A58_chgameselect(void);
void func_80803A88_chgameselect(void);
void func_80803AB0_chgameselect(void);
void func_80803B3C_chgameselect(Actor *actor);
void func_80803B84_chgameselect(Actor *actor);
void func_80803BE8_chgameselect(Actor *actor);
void func_80803F90_chgameselect(char *unk_0, s32 count, S16Pair *pairs);
s32 func_808041C8_chgameselect(Actor *actor);
void func_80804220_chgameselect(Actor *actor);
void func_80804404_chgameselect(Actor *actor, s32 *unk_1);
s32 func_8080444C_chgameselect(Actor *actor);
void func_808044A4_chgameselect(Actor *actor);
void func_808045E4_chgameselect(Actor *actor, s32 *unused);
s32 func_8080462C_chgameselect(Actor *actor);
void func_80804694_chgameselect(Actor *actor);
void func_808046D0_chgameselect(Actor *unused, NewOptionMenu *menu);
s32 func_80804750_chgameselect(Actor *actor, NewOptionMenu *menu, s32 item);
void func_80804878_chgameselect(Actor *actor, NewOptionMenu *menu, s32 item);
void func_808048F8_chgameselect(Actor *actor, s32 *next_state);
void func_80804A8C_chgameselect(Actor *actor, NewOptionMenu *menu, s32 item);
void func_80804AF0_chgameselect(Actor *actor, NewOptionMenu *menu, s32 item);
s32 func_80804B4C_chgameselect(Actor *actor);
void func_80804BB4_chgameselect(Actor *actor, NewOptionMenu *unused, s32 item);
void func_80804BF4_chgameselect(Actor *actor, NewOptionMenu *unused, s32 item);
s32 func_80804E34_chgameselect(Actor *actor);
void func_80804F14_chgameselect(Actor *actor);
void func_80804F38_chgameselect(Actor *actor, NewOptionMenu *param_1, s32 item);
void func_80805498_chgameselect(Actor *actor, NewOptionMenu *menu);
void func_8080569C_chgameselect(Actor *actor, NewOptionMenu *menu);
s32 func_8080595C_chgameselect(Actor *actor, NewOptionMenu *menu, s32 item);
void func_80805AC0_chgameselect(Actor *actor, NewOptionMenu *menu, s32 item);
void func_80805BFC_chgameselect(Actor *actor, s32 selected);
void func_808062EC_chgameselect(NewOptionMenu *menu, s32 row, s32 delta);
void func_808064E8_chgameselect(Actor *unused_0, NewOptionMenu *unused_1, s32 entry, s32 kind);
void func_80806800_chgameselect(Actor *actor, s32 *param_1);
void func_808068AC_chgameselect(Actor *actor, NewOptionMenu *param_1);
void func_80806C54_chgameselect(Actor *actor);
void func_80806D98_chgameselect(Actor *this);
void func_80806FAC_chgameselect(Actor *actor, GraphicsBuffers *param_1);
void func_80807030_chgameselect(Actor *actor);
s32 func_808070C0_chgameselect(Actor *actor, s32 msg, s32 index);
void func_8080714C_chgameselect(Actor *actor, s16 (*get_score)(s32), s32 param_2, s32 param_3, s32 param_4, s32 param_5, s32 param_6);
void func_808074C8_chgameselect(Actor *actor);
int func_80807790_chgameselect(Actor *actor, s32 state);
void func_80807900_chgameselect(Actor *actor);
s32 func_808079D0_chgameselect(Actor *actor, s32 msg, s32 args);
void func_8080015C_chgameselect(Actor *actor);
s32 func_8080413C_chgameselect(Actor *actor);
s32 func_808042A8_chgameselect(Actor *actor, s32 slot, s32 *out_state);
s32 func_8080450C_chgameselect(Actor *actor, s32 slot, s32 *next_state);
void func_80806B5C_chgameselect(Actor *param_0, NewOptionMenu *param_1, s32 param_2);
void func_80806BD4_chgameselect(Actor *param_0, NewOptionMenu *param_1, s32 param_2);
void func_80804B90_chgameselect(Actor* arg0);
void func_80800440_chgameselect(Actor* arg0);
void func_8080000C_chgameselect(Actor* arg0);
s32 func_80800228_chgameselect(Actor *this, s32 msg, s32 arg);
void func_80800E24_chgameselect(Actor* arg0);
void func_808025CC_chgameselect(Actor* arg0, GraphicsBuffers* gfx);
void func_80802620_chgameselect(Actor* arg0);
s32 func_808036F8_chgameselect(s32 slot);
s32 func_80803718_chgameselect(void);
s32 func_80806AD4_chgameselect(void);
void func_808027D4_chgameselect(Actor *arg0);
void func_808079C8_chgameselect(Actor *arg0);
void func_808078F0_chgameselect(Actor* arg0);
s32 func_808062A8_chgameselect(s32 player);

// TU-NOTE: this .bss is defined in C ahead of its first use: IDO places .bss objects used before their definition
// first, the rest in definition order. The _pad objects fill bytes no code names.
S16Pair B_80808550_chgameselect[2];
char *B_80808558_chgameselect[2];
s32 B_80808560_chgameselect[3];
u8 B_80808560_chgameselect_pad[4];
S16Pair B_80808570_chgameselect[2];
f32 B_80808578_chgameselect[3];
s32 B_80808588_chgameselect[2];
s16 B_80808590_chgameselect[3];
GameSelectSlot D_80807DB0_chgameselect[8] = {ASSET_18DE_DIALOG_GAME_SELECT_PLAY_MENU, 0x2, ASSET_18DE_DIALOG_GAME_SELECT_PLAY_MENU, 0x2, ASSET_18DE_DIALOG_GAME_SELECT_PLAY_MENU, 0x2, ASSET_18DF_DIALOG_GAME_SELECT_COPY_MENU, 0x3,
                                              ASSET_18E0_DIALOG_GAME_SELECT_ERASE_MENU, 0x4, ASSET_18E1_DIALOG_GAME_SELECT_MULTIPLAYER_MENU, 0x5, ASSET_18E2_DIALOG_GAME_SELECT_SETTINGS_MENU, 0x6, ASSET_18E3_DIALOG_GAME_SELECT_REPLAY_MENU, 0x7};
GameSelectState D_80807DD0_chgameselect[10] = {0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0x0,
                                                    0x0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0x0,
                                                    0x0,
                                                    func_8080413C_chgameselect,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0x0,
                                                    0x0,
                                                    func_808041C8_chgameselect,
                                                    func_80804220_chgameselect,
                                                    func_808042A8_chgameselect,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    func_80804404_chgameselect,
                                                    0x0,
                                                    0x0,
                                                    func_8080444C_chgameselect,
                                                    func_808044A4_chgameselect,
                                                    func_8080450C_chgameselect,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    func_808045E4_chgameselect,
                                                    0x0,
                                                    0x0,
                                                    func_80804E34_chgameselect,
                                                    func_80804F14_chgameselect,
                                                    0,
                                                    (void *) func_80805498_chgameselect,
                                                    func_8080595C_chgameselect,
                                                    (void *) func_80805AC0_chgameselect,
                                                    (void *) func_80804F38_chgameselect,
                                                    func_808051B4_chgameselect,
                                                    (void *) func_8080569C_chgameselect,
                                                    func_808064E8_chgameselect,
                                                    func_80806800_chgameselect,
                                                    func_80806B5C_chgameselect,
                                                    (void *) func_80806BD4_chgameselect,
                                                    func_8080462C_chgameselect,
                                                    func_80804694_chgameselect,
                                                    0,
                                                    (void *) func_808046D0_chgameselect,
                                                    func_80804750_chgameselect,
                                                    (void *) func_80804878_chgameselect,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    func_808048F8_chgameselect,
                                                    func_80804A8C_chgameselect,
                                                    (void *) func_80804AF0_chgameselect,
                                                    func_80804B4C_chgameselect,
                                                    func_80804B90_chgameselect,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    (void *) func_80804BB4_chgameselect,
                                                    func_80804BF4_chgameselect,
                                                    0,
                                                    0,
                                                    0,
                                                    0x0,
                                                    0x0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0x0,
                                                    0x0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0x0,
                                                    0x0};
ActorData D_80807FD8_chgameselect = {MARKER_158_GENERIC, PROP_4A7_GAME_SELECT_CONTROLLER, 0, 9, NULL, func_8080015C_chgameselect, func_80102EC0, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 0}}, func_80800440_chgameselect, NULL, 0, 0, func_8080000C_chgameselect,
    actor_new, {{-32768, 9218}}, func_80800228_chgameselect, NULL};
ActorAnimation D_80808020_chgameselect[3] = {{0.0f, 0, 0}, {1.0f, ASSET_3D0_ANIM_JIGGY_CURSOR_IDLE, 9}, {2.6f, ASSET_3D4_ANIM_JIGGY_CURSOR_WIN, 74}};
ActorData D_80808038_chgameselect = {MARKER_158_GENERIC, PROP_4AB_GAME_SELECT_CURSOR, ASSET_862_MODEL_CURSOR, 1, D_80808020_chgameselect, func_80800E24_chgameselect, func_80102EC0,
    func_808012E4_chgameselect, 0, 0, 0.0f, 0, 0, {{0, 1092}}, NULL, NULL, 0xD8,
    0, func_80800D74_chgameselect, actor_new, {{-32640, 18}}, func_808011B4_chgameselect,
    NULL};
ActorAnimation D_80808080_chgameselect[5] = {{0.0f, 0, 0}, {0.0f, ASSET_35B_ANIM_GAME_SELECT_ITEM_HIGHLIGHT, 68}, {0.0f, 0, 0}, {3.75f, ASSET_35B_ANIM_GAME_SELECT_ITEM_HIGHLIGHT, 9}, {3.75f, ASSET_35B_ANIM_GAME_SELECT_ITEM_HIGHLIGHT, 10}};
GameSelectPair D_808080A8_chgameselect[8] = {ASSET_80C_MODEL_FILE_1_FRAME, 0x8, ASSET_80D_MODEL_FILE_2_FRAME, 0x9, ASSET_80E_MODEL_FILE_3_FRAME, 0xA, ASSET_80F_MODEL_FILE_CAMERA, 0x2,
                                             ASSET_813_MODEL_FILE_WASTEBASKET, 0x3, ASSET_812_MODEL_FILE_MULTIPLAYER, 0x4, ASSET_811_MODEL_FILE_GAMESETTINGS, 0x5, ASSET_810_MODEL_FILE_REPLAYMODE, 0x6};
ActorData D_808080C8_chgameselect = {MARKER_158_GENERIC, PROP_4A8_GAME_SELECT_ITEM, 0, 1, D_80808080_chgameselect, func_80801AC4_chgameselect, func_80102EC0,
    actor_drawWithPreDrawEvent, 0, 0, 0.0f, 0, 0, {{0, 1060}}, NULL, NULL, 0, 0, NULL, actor_new,
    {{-32640, 8194}}, func_80801BA8_chgameselect, NULL};
f32 D_80808110_chgameselect[8][11] = {
    0.51f, 0.6f, 0.67f, 0.72f, 0.77f, 0.79f, 0.83f, 0.87f, -1.0f, -1.0f, -1.0f,
    0.08f, 0.14f, 0.23f, 0.28f, 0.325f, 0.36f, 0.39f, 0.43f, -1.0f, -1.0f, -1.0f,
    0.31f, 0.38f, 0.44f, 0.5f, 0.55f, 0.58f, 0.62f, 0.66f, -1.0f, -1.0f, -1.0f,
    0.14f, 0.22f, 0.315f, 0.38f, 0.46f, 0.52f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f,
    0.18f, 0.57f, 0.73f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f,
    0.26f, 0.312f, 0.363f, 0.42f, 0.484f, 0.535f, 0.59f, 0.65f, 0.66f, -1.0f, -1.0f,
    0.28f, 0.37f, 0.46f, 0.52f, 0.62f, 0.66f, 0.85f, -1.0f, -1.0f, -1.0f, -1.0f,
    0.19f, 0.21f, 0.23f, 0.255f, 0.28f, 0.3f, 0.41f, 0.45f, 0.61f, 0.65f, -1.0f};
u16 D_80808270_chgameselect[8] = {SFX_411_BANJO_LANDING_08, SFX_411_BANJO_LANDING_08, SFX_411_BANJO_LANDING_08, SFX_564_UNKNOWN, SFX_627_LOGGO_LID_CLAP, SFX_564_UNKNOWN, SFX_564_UNKNOWN, SFX_564_UNKNOWN};
u8 D_80808280_chgameselect[8] = {0x9, 0x9, 0x9, 0x12, 0x14, 0x12, 0x12, 0x12};
f32 D_80808288_chgameselect[4] = {0.08f, 0.47f, 0.64f, -1.0f};
ActorData D_80808298_chgameselect = {MARKER_158_GENERIC, PROP_4A9_GAME_SELECT_FILE_TEXT_BOX, 0xFFFF, 1, NULL, func_80802248_chgameselect, func_80102EC0, func_808025CC_chgameselect,
    0, 0, 0.0f, 0, 0, {{2, 1028}}, func_80802480_chgameselect, NULL, 0, 0, func_808021E4_chgameselect,
    actor_new, {{-32768, 8194}}, func_808025EC_chgameselect, NULL};
ActorData D_808082E0_chgameselect = {MARKER_158_GENERIC, PROP_4AA_GAME_SELECT_MENU_TEXT_BOX, 0xFFFF, 1, NULL, func_80802530_chgameselect, func_80102EC0, func_808025CC_chgameselect,
    0, 0, 0.0f, 0, 0, {{2, 1028}}, func_80802588_chgameselect, NULL, 0, 0, func_808024D4_chgameselect,
    actor_new, {{-32768, 8194}}, func_808025EC_chgameselect, NULL};
ActorData D_80808328_chgameselect = {MARKER_158_GENERIC, PROP_4AC_GAME_SELECT_MENU, 0xFFFF, 1, NULL, func_808027DC_chgameselect, func_80102EC0, func_80802994_chgameselect,
    0, 0, 0.0f, 0, 0, {{2, 1028}}, func_808029D8_chgameselect, NULL, 0, 0, func_808027D4_chgameselect,
    actor_new, {{-32768, 8194}}, func_80802A0C_chgameselect, NULL};
GameSelectHook D_80808370_chgameselect[6] = {
    {0x40, func_808039D0_chgameselect}, {0x42, func_808039D0_chgameselect},
    {0x48, func_808039D0_chgameselect}, {0x46, func_80803A18_chgameselect},
    {0x4C, func_80803A18_chgameselect}, {0x4D, func_80803A88_chgameselect}};
GameSelectHook D_808083A0_chgameselect[5] = {
    {0x40, func_80803AB0_chgameselect}, {0x42, func_80803AB0_chgameselect},
    {0x48, func_80803AB0_chgameselect}, {0x46, func_80803A58_chgameselect},
    {0x4C, func_80803A58_chgameselect}};
s16 D_808083C8_chgameselect[4] = {0, 255, 255, 0};
s16 D_808083D0_chgameselect[4] = {255, 255, 255, 0};
s16 D_808083D8_chgameselect[4] = {255, 255, 0, 0};
s16 D_808083E0_chgameselect[4] = {ZOOMBOX_SPRITE_AF_MRS_BOTTLES, ZOOMBOX_SPRITE_47_BOGGY, ZOOMBOX_SPRITE_A3_MR_TANNOY, 0x0};
s16 D_808083E8_chgameselect[3][3] = {ASSET_18E5_DIALOG_REPLAY_MINIGAME_NAMES, 0x0, ZOOMBOX_SPRITE_41_SAUCER, ASSET_18E6_DIALOG_REPLAY_BOSS_NAMES, 0x1, ZOOMBOX_SPRITE_42_OLD_KING_COAL, ASSET_18E8_DIALOG_REPLAY_CINEMA_NAMES, 0x2, ZOOMBOX_SPRITE_22_GRUNTY};
u8 D_808083FC_chgameselect[4] = {ZOOMBOX_SPRITE_10_MUMBO, ZOOMBOX_SPRITE_6F_JAMJARS, ZOOMBOX_SPRITE_22_GRUNTY, 0x0};
u8 D_80808400_chgameselect[4] = {12, 13, 16, 0};
u8 D_80808404_chgameselect[4] = {0xC, 0x9F, 0x6F, 0x5};
u8 D_80808408_chgameselect[4] = {54, 107, 70, 172};
u8 D_8080840C_chgameselect[8] = {ZOOMBOX_SPRITE_0D_KAZOOIE, ZOOMBOX_SPRITE_7E_BLOBBELDA, ZOOMBOX_SPRITE_40_WUMBA, ZOOMBOX_SPRITE_A2_OOGLE_BOOGLE, ZOOMBOX_SPRITE_CB_HEGGY, 0x0, 0x0, 0x0};
u8 D_80808414_chgameselect[8] = {5, 6, 7, 8, 9, 0, 0, 0};
u8 D_8080841C_chgameselect[8] = {ZOOMBOX_SPRITE_0C_BANJO, ZOOMBOX_SPRITE_10_MUMBO, ZOOMBOX_SPRITE_13_BLUE_JINJO, ZOOMBOX_SPRITE_6F_JAMJARS, ZOOMBOX_SPRITE_22_GRUNTY, 0x0, 0x0, 0x0};
GameSelEntry D_80808424_chgameselect[12] = {
    0x0, 0x0,  0x0, 0x0,  0x0,    0x0,    0,
    0x3, 0xF,  0x3, -0x1, ASSET_18E1_DIALOG_GAME_SELECT_MULTIPLAYER_MENU, 0x0,    D_80808400_chgameselect,
    0x0, 0x0,  0x0, 0x0,  0x0,    0x0,    0,
    0x0, 0x0,  0x0, 0x0,  0x0,    0x0,    0,
    0x0, 0x0,  0x0, 0x0,  0x0,    0x0,    0,
    0x4, 0x14, 0x8, -0x1, ASSET_18F5_DIALOG_MULTIPLAYER_GAME_LENGTHS, 0x0,    D_80808408_chgameselect,
    0x0, 0x0,  0x0, 0x0,  0x0,    0x0,    0,
    0x5, 0x0,  0xA, 0xA,  ASSET_18F1_DIALOG_MULTIPLAYER_EGG_TYPES, ASSET_18F1_DIALOG_MULTIPLAYER_EGG_TYPES, D_80808414_chgameselect,
    0x0, 0x0,  0x0, 0x0,  0x0,    0x0,    0,
    0x0, 0x0,  0x0, 0x0,  0x0,    0x0,    0,
    0x4, 0x0,  0x8, -0x1, ASSET_18F5_DIALOG_MULTIPLAYER_GAME_LENGTHS, 0x0,    D_80808408_chgameselect,
    0x4, 0xA,  0x8, -0x1, ASSET_18F5_DIALOG_MULTIPLAYER_GAME_LENGTHS, 0x0,    D_80808408_chgameselect};
ActorData D_808084B4_chgameselect = {MARKER_158_GENERIC, PROP_4B6_GAME_SELECT_SCOREBOARD, 0xFFFF, 1, NULL, func_80806D98_chgameselect, func_80102EC0, func_80806FAC_chgameselect,
    0, 0, 0.0f, 0, 0, {{2, 1028}}, func_80807030_chgameselect, NULL, 0x28, 0, func_80806C54_chgameselect,
    actor_new, {{-32768, 8194}}, func_808070C0_chgameselect, NULL};
s16 D_808084FC_chgameselect[4] = {255, 255, 255, 0};
ActorData D_80808504_chgameselect = {MARKER_158_GENERIC, PROP_4B9_GAME_SELECT_CAMERA, 0, 1, NULL, func_80807900_chgameselect, func_80102EC0, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 4}}, func_808079C8_chgameselect, NULL, 0, 0, func_808078F0_chgameselect,
    actor_new, {{-32768, 8194}}, func_808079D0_chgameselect, NULL};

ActorData* chgameselect_entrypoint_0(void)
{
    return &D_80807FD8_chgameselect;
}

void func_8080000C_chgameselect(Actor* arg0) {
    s32 temp_s0;
    u32 var_s0;

    joy_setControllerCount(4);
    temp_s0 = game_isReplayMinigame();
    _gcfrontend_entrypoint_0();
    if (func_800AA0B8() != 0)
    {
        arg0->unk79_4 = 5;
        arg0->unk6C_0 = 5;
    }
    else if (temp_s0 != 0)
    {
        arg0->unk79_4 = 7;
        arg0->unk6C_0 = 7;
        func_800AA00C();
    }
    else
    {
        arg0->unk79_4 = 0;
        arg0->unk6C_0 = 1;
        func_800AA00C();
    }
    func_80803638_chgameselect();
    actor_queueSpawnCall(arg0, PROP_4AB_GAME_SELECT_CURSOR);
    for (var_s0 = 0; var_s0 < 8; var_s0++) {
        actor_queueSpawnCall(arg0, var_s0);
    }
    actor_queueSpawnCall(arg0, PROP_4AA_GAME_SELECT_MENU_TEXT_BOX);
    actor_queueSpawnCall(arg0, PROP_4A9_GAME_SELECT_FILE_TEXT_BOX);
    actor_queueSpawnCall(arg0, PROP_4AC_GAME_SELECT_MENU);
    actor_queueSpawnCall(arg0, PROP_4B9_GAME_SELECT_CAMERA);
    GAMESELECT_DATA(arg0)->unk1C = NULL;
    arg0->unk58 = 0.1f;
    //I didn't want to mess with the actor data until I saw this happening multiple times
    arg0->unk50p = heap_alloc(0x100);
}

void func_8080015C_chgameselect(Actor *actor)
{
    s32 unk_0;

    switch (actor->unk70_10) {
        case 1:
            unk_0 = func_80803E40_chgameselect();
            if (unk_0 && _gcstatusDll_entrypoint_10() != unk_0)
                _gcstatusDll_entrypoint_2(unk_0);
            break;
        case 9:
            if (timer_reachedZero(&actor->unk58)) {
                if (gCrashScreenEnabled)
                    func_80803C80_chgameselect();
                func_808016E8_chgameselect(GAMESELECT_DATA(actor)->unk10, actor->unk79_4);
                func_80800478_chgameselect(actor, actor->unk6C_0);
            }
            break;
    }
}

s32 func_80800228_chgameselect(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* temp_v0;
    switch (arg1)
    {
    case EVENT_95_ACTOR_SPAWNED:
        func_80803D00_chgameselect(0, 0);
        break;

    case EVENT_3D_SPAWN_QUEUE_CALL:
    {
        if (arg2 >= 9)
        {
            temp_v0 = func_80108528(arg2, B_80808578_chgameselect, 0, &arg0);
            temp_v0->unk79_4 = arg0->unk79_4;
            switch (arg2)
            {
            default:
                arg0->unk3C = temp_v0->unk0;
                break;
            case 0x4AB:
                GAMESELECT_DATA(arg0)->unk10 = temp_v0->unk0;
                temp_v0->scale = arg0->scale;
                break;
            case 0x4AA:
                GAMESELECT_DATA(arg0)->unk14 = temp_v0->unk0;
                break;
            case 0x4A9:
                GAMESELECT_DATA(arg0)->unkC = temp_v0->unk0;
                temp_v0->unk64_20 = 1;
                break;
            case 0x4AC:
                GAMESELECT_DATA(arg0)->unk18 = temp_v0->unk0;
                break;
            case 0x1E8:
                GAMESELECT_DATA(arg0)->unk1C = temp_v0->unk0;
                break;
            }
        }
        else
        {
            temp_v0 = func_80108528(PROP_4A8_GAME_SELECT_ITEM, B_80808578_chgameselect, 0, &arg0);
            temp_v0->unk79_4 = arg2;
            func_808020CC_chgameselect(temp_v0, func_80803D60_chgameselect(arg2));
        }
        temp_v0->unk3C = arg0->unk0;
        break;
    }
    case EVENT_0A_TRIGGER:
        func_808005D4_chgameselect(arg0, arg2);
        break;
    case EVENT_07_ACTIVATE:
        func_808006A0_chgameselect(arg0, arg2);
        break;
    case EVENT_08_DEACTIVATE:
        func_8080086C_chgameselect(arg0, arg2);
        break;
    case EVENT_23_UNKNOWN:
    {
        if ((arg0->unk70_10) == 5)
        {
            func_808065F4_chgameselect(arg0);
        }
        break;
    }
    default:
        return 0;
    }

    return 1;
}

void func_80800440_chgameselect(Actor* arg0) {
    char *temp_a0;

    func_808036D8_chgameselect();
    temp_a0 = arg0->unk50p;
    if (temp_a0 != 0)
    {
        heap_free(temp_a0);
    }
}

// Switches the menu state machine: runs the old state's exit, then the new state's enter callback.
void func_80800478_chgameselect(Actor *actor, s32 new_state)
{
    s32 text_id = -1;
    s32 state;
    s32 (*enter_fn)(Actor *);

    state = actor->unk70_10;
    if (new_state != state) {
        if (D_80807DD0_chgameselect[state].leave)
            D_80807DD0_chgameselect[state].leave(actor);
        func_80101FDC(actor, new_state);
        GAMESELECT_DATA(actor)->unk0 = 0;
        GAMESELECT_DATA(actor)->unk4 = GAMESELECT_DATA(actor)->unk8 =
            -1;
        state = actor->unk70_10;
        enter_fn = D_80807DD0_chgameselect[state].enter;
        if (enter_fn) {
            text_id = enter_fn(actor);
            state = actor->unk70_10;
        }
        switch (state) {
            case 8:
                func_80802780_chgameselect(GAMESELECT_DATA(actor)->unkC, 0);
                func_8080218C_chgameselect(actor->unk79_4, 1);
                func_80801658_chgameselect(GAMESELECT_DATA(actor)->unk10, 1);
                func_80801714_chgameselect(GAMESELECT_DATA(actor)->unk10, 0);
                break;
            case 1:
                text_id = func_80803DCC_chgameselect(actor->unk79_4);
                func_80803D00_chgameselect(0, 1);
                break;
        }
        if (text_id != -1)
            func_808026C8_chgameselect(GAMESELECT_DATA(actor)->unk14, text_id);
    }
}

void func_808005D4_chgameselect(Actor *actor, s32 slot)
{
    s32 state;

    actor->unk79_4 = slot;
    state = actor->unk70_10;
    if (state == 1 || state == 9) {
        switch (actor->unk79_4) {
            case 0:
            case 1:
            case 2:
                func_80803678_chgameselect(actor->unk79_4);
                break;
            default:
                func_808036B8_chgameselect();
                break;
        }
        func_80802640_chgameselect(GAMESELECT_DATA(actor)->unk14,
                                   D_80807DB0_chgameselect[actor->unk79_4].string_id, 0);
        func_808026C8_chgameselect(GAMESELECT_DATA(actor)->unk14, func_80803DCC_chgameselect(actor->unk79_4));
    }
}

void func_808006A0_chgameselect(Actor *actor, s32 item)
{
    s32 text_id;
    s32 handled;
    text_id = -1;
    handled = 0;
    if (D_80807DD0_chgameselect[actor->unk70_10].unk8) handled = D_80807DD0_chgameselect[actor->unk70_10].unk8(actor, item, &text_id);
    if (actor->unk70_10 == 1) {
        switch (item) {
            case 3:
            if (!func_80803718_chgameselect()) text_id = 5;
            else if (func_808036F8_chgameselect(0) && func_808036F8_chgameselect(1) && func_808036F8_chgameselect(2)) text_id = 7;
            break;
            case 4:
            if (!func_80803718_chgameselect()) text_id = 4;
            break;
            case 5:
            if (!func_80803D60_chgameselect(item)) text_id = 0;
            else if (func_80803E40_chgameselect() < 2) text_id = 0x23;
            break;
            case 7:
            if (!func_80803D60_chgameselect(item)) text_id = 0;
            break;
        }
        if (text_id != -1) handled = 1;
        else func_80800478_chgameselect(actor, D_80807DB0_chgameselect[actor->unk79_4].state);
    }
    if (handled) func_80803C60_chgameselect();
    if (text_id != -1) func_808026C8_chgameselect(GAMESELECT_DATA(actor)->unk14, text_id);
}

void func_8080086C_chgameselect(Actor *actor, s32 item)
{
    switch (actor->unk70_10) {
        case 1:
            func_80803D00_chgameselect(0, 3);
            break;
        case 2:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            break;
        default:
            func_80800478_chgameselect(actor, 1);
            break;
    }
}

// Calls the current state's unk10 callback and shows the returned text.
void func_808008D0_chgameselect(Actor *actor, NewOptionMenu *arg1, s32 arg2)
{
    s32 (*callback)(Actor *, NewOptionMenu *, s32);
    s32 text_id;
    text_id = -1;
    callback = D_80807DD0_chgameselect[actor->unk70_10].unk10;
    if (callback != NULL) {
        text_id = callback(actor, arg1, arg2);
    }
    if (text_id != -1) {
        func_808026C8_chgameselect(GAMESELECT_DATA(actor)->unk14, text_id);
    }
}

// Calls the current state's unk14 callback.
void func_80800944_chgameselect(Actor *actor, NewOptionMenu *arg1, s32 arg2)
{
    // Matching: `^ 0` makes the first argument a fresh value in a0, so actor lives on in the a3 copy.
    if (D_80807DD0_chgameselect[actor->unk70_10].unk14 != NULL) {
        D_80807DD0_chgameselect[actor->unk70_10].unk14((Actor *) ((intptr_t) actor ^ 0), arg1, arg2,
                                                      actor);
    }
    // Matching: the empty if keeps actor alive across the call.
    if (actor) {
    }
}

// Calls the current state's unk18 callback.
void func_80800998_chgameselect(Actor *actor, NewOptionMenu *arg1, s32 arg2)
{
    // Matching: `^ 0` makes the first argument a fresh value in a0, so actor lives on in the a3 copy.
    if (D_80807DD0_chgameselect[actor->unk70_10].unk18 != NULL) {
        D_80807DD0_chgameselect[actor->unk70_10].unk18((Actor *) ((intptr_t) actor ^ 0), arg1, arg2,
                                                      actor);
    }
    // Matching: the empty if keeps actor alive across the call.
    if (actor) {
    }
}

// Per-frame update: current state's callback, or fall back to state 1.
void func_808009EC_chgameselect(Actor *actor, NewOptionMenu *arg1, s32 arg2)
{
    void (*update)(Actor *, NewOptionMenu *, s32);

    update = D_80807DD0_chgameselect[actor->unk70_10].unk1C;
    if (update != NULL) {
        update(actor, arg1, arg2);
    } else {
        func_80800478_chgameselect(actor, 1);
    }
}

void func_80800A4C_chgameselect(Actor* arg0, NewOptionMenu *arg1, s32 arg2)
{
    void (*temp_v0)(Actor *, NewOptionMenu *, s32);

    temp_v0 = D_80807DD0_chgameselect[arg0->unk70_10].unk2C;
    if (temp_v0 != NULL)
    {
        temp_v0(arg0, arg1, arg2);
    }
}

void func_80800A9C_chgameselect(Actor *actor, NewOptionMenu *arg1, s32 arg2, s32 arg3)
{
    void (*callback)(Actor *, NewOptionMenu *, s32, s32);
    callback = D_80807DD0_chgameselect[actor->unk70_10].unk30;
    if (callback != NULL) {
        callback(actor, arg1, arg2, arg3);
    }
}

// Dispatches an event for the controller actor to the matching per-state handler.
void func_80800AEC_chgameselect(ActorMarker *handle, NewOptionMenu *arg1, s32 arg2, s32 event)
{
    Actor *actor = actorList_getFromMarker(handle);
    switch (event) {
        case 0:
            D_80807DD0_chgameselect[actor->unk70_10].unkC(actor, arg1, arg2, event);
            break;
        case 3:
            func_80800998_chgameselect(actor, arg1, arg2);
            break;
        case 2:
            func_808009EC_chgameselect(actor, arg1, arg2);
            break;
        case 4:
            func_808008D0_chgameselect(actor, arg1, arg2);
            break;
        case 5:
            func_80800944_chgameselect(actor, arg1, arg2);
            break;
        case 6:
            func_80800A9C_chgameselect(actor, arg1, arg2, event);
            break;
        case 7:
            func_80800A4C_chgameselect(actor, arg1, arg2);
            break;
        case 0xFF:
            D_80807DD0_chgameselect[actor->unk70_10].unk20(actor, arg1, arg2, event);
            break;
        case 0xFC:
        case 0xFD:
        case 0xFE:
            D_80807DD0_chgameselect[actor->unk70_10].unk24(actor, arg1, arg2, event);
            break;
    }
}

void func_80800CA0_chgameselect(ActorMarker *handle)
{
    s32 text_id;
    Actor *actor;

    text_id = -1;
    actor = actorList_getFromMarker(handle);
    if (D_80807DD0_chgameselect[actor->unk70_10].unk28 != NULL) {
        D_80807DD0_chgameselect[actor->unk70_10].unk28(actor, &text_id);
    }
    if (text_id != -1) {
        func_808026C8_chgameselect(GAMESELECT_DATA(actor)->unk14, text_id);
    }
}

s32 func_80800D3C_chgameselect(ActorMarker *handle)
{
    return actorList_getFromMarker(handle)->unk70_10 != 9;
}

ActorData* chgameselect_entrypoint_1(void)
{
    return &D_80808038_chgameselect;
}
void func_80800D74_chgameselect(Actor *actor)
{
    GameSelectStruct *data;

    data = actor_getAdditionalMem(actor, 0);
    ml_vec3f_clear(actor->position);
    actor->rotation[0] = 45.0f;
    actor->rotation[2] = 45.0f;
    actor->rotation[1] = 60.0f;
    func_808015DC_chgameselect(actor->unk0, 0);
    actor->unk64_20 = 0;
    GAMESELECT2_DATA(actor)->unk1C = 1.0f;
    ml_vec3f_assign_value(data->unkC8, 0.0f, 0.0f, 1.0f);
    ml_vec3f_normalizeMagnitude(data->unkC8);
    data->unkD4 = 200.0f;
}

void func_80800E24_chgameselect(Actor* arg0)
{
    GameSelectStruct* sp34;
    f32 sp30;
    f32 sp28[2];


    sp34 = (GameSelectStruct*)actor_getAdditionalMem(arg0, 0U);
    sp30 = time_getDelta();
    if (func_80800D3C_chgameselect(arg0->unk3C) != 0)
    {
        if (arg0->unk58 >= 0.0f)
        {
            arg0->unk58 = arg0->unk58 - sp30;
        }
        if (!(arg0->unk64_19) && (arg0->unk58 <= 0.0f))
        {
            controller_copyJoystick(0U, sp28);
            if (mlAbsF(sp28[0]) > mlAbsF(sp28[1]))
            {
                sp28[1] = 0.0f;
            }
            else
            {
                sp28[0] = 0.0f;
            }
            if ((sp28[0] < -0.1f) && (arg0->unk79_4 & 3))
            {
                func_80801338_chgameselect(arg0, -1);
            }
            else if ((sp28[0] > 0.1f) && ((arg0->unk79_4 & 3) != 3))
            {
                func_80801338_chgameselect(arg0, 1);
            }
            if ((sp28[1] < -0.1f) && ((arg0->unk79_4 & 4) != 4))
            {
                func_808013C8_chgameselect(arg0, arg0->unk79_4 + 4);
            }
            else if (sp28[1] > 0.1f)
            {
                if (arg0->unk79_4 & 4)
                {
                    func_808013C8_chgameselect(arg0, arg0->unk79_4 - 4);
                }
            }
        }
        if (flag_getValue(FLAG2_64A_ANTI_TAMPER_GAME_SELECT) != 0)
        {
            if (controller_getHeldFrames(0U, 1U) == 1)
            {
                event_sendToActorByMarker(arg0->unk3C, EVENT_08_DEACTIVATE, arg0->unk79_4);
            }
            else if (controller_getHeldFrames(0U, 0U) == 1)
            {
                event_sendToActorByMarker(arg0->unk3C, EVENT_07_ACTIVATE, arg0->unk79_4);
            }
        }
        if (((arg0->unk6C_0) == 1) && (arg0->unk7C_12))
        {
            if ((sp34->unkC0[arg0->unk79_4] != 0) && (func_808014F0_chgameselect(arg0, sp34->unk60[arg0->unk79_4])))
            {
                arg0->unk58 = 0.0f;
            }
        }
        if ((arg0->unk64_19) && !(arg0->unk64_20))
        {
            if (GAMESELECT2_DATA(arg0)->unk1C > 0.0f)
            {
                GAMESELECT2_DATA(arg0)->unk1C -= ((1 * time_getDelta()));
                if (GAMESELECT2_DATA(arg0)->unk1C < 0.0f)
                {
                    GAMESELECT2_DATA(arg0)->unk1C = 0;
                }
            }
        }
        else if (GAMESELECT2_DATA(arg0)->unk1C < 1.0f)
        {
            GAMESELECT2_DATA(arg0)->unk1C += ((1 * time_getDelta()));
            if (GAMESELECT2_DATA(arg0)->unk1C > 1.0f)
            {
                GAMESELECT2_DATA(arg0)->unk1C = 1.0f;
            }
        }
    }
}

s32 func_808011B4_chgameselect(Actor *actor, s32 msg, s32 arg)
{
    GameSelectStruct *data;
    GameSelectStruct *data2;
    s32 i;

    switch (msg) {
        default:
            return 0;
        case EVENT_23_UNKNOWN:
            data = actor_getAdditionalMem(actor, 0);
            for (i = 0; i < 8; i++) {
                if (data->unkC0[i] != 0) {
                    func_8080145C_chgameselect(data->unkC8, data->unkD4, data->unk60[i], data->unk0[i]);
                }
            }
            actor->unk6C_0 = 1;
            break;
        case EVENT_31_RETURNED:
            if (actor->unk74_21) {
                data2 = actor_getAdditionalMem(actor, 0);
                event_getVec3(data2->unk0[arg]);
                data2->unkC0[arg] = 1;
                func_8080145C_chgameselect(data2->unkC8, data2->unkD4, data2->unk60[arg], data2->unk0[arg]);
                return 1;
            }
            return 0;
    }
    return 1;
}

void func_808012E4_chgameselect(Actor *obj, GraphicsBuffers *arg)
{
    f32 unk_0;
    Actor *obj_copy;
    s32 alpha;
    // Matching: the extra copy of obj is needed for the match.
    unk_0 = (alpha = 255.0f * GAMESELECT2_DATA(obj)->unk1C);
    if (alpha != 0) {
        _subaddiefade_entrypoint_8(obj, alpha);
        actor_draw(obj_copy = obj, arg);
    }
}

void func_80801338_chgameselect(Actor *actor, s32 step)
{
    s32 target;
    u32 column;
    target = actor->unk79_4 + step;
    column = actor->unk79_4 & 3;
    if (GAMESELECT2_DATA(actor)->unk0 && target + 1 == actor->actorData[0]) {
        column = target & 3;
        if (!step)
            step = target == 0 ? 1 : -1;
        target += step;
    }
    if (step < 0 && column != 0)
        func_808013C8_chgameselect(actor, target);
    else if (step > 0 && column != 3)
        func_808013C8_chgameselect(actor, target);
}

void func_808013C8_chgameselect(Actor *actor, s32 slot)
{
    if (!actor->unk64_20 || slot < 3) {
        actor->unk79_4 = slot;
        event_sendToAllActors(EVENT_0A_TRIGGER, actor->unk79_4);
        actor->unk6C_0 = 1;
        func_80102424(actor, 1);
        actor->unk58 = 0.5f;
    }
}

// Intersects a ray with a plane.
void func_8080145C_chgameselect(f32 *plane_normal, f32 plane_dist, f32 *out_pos, f32 *ray_origin)
{
    f32 ray_dir[3];
    f32 t;
    viewport_getPosition_vec3f(ray_dir);
    ml_vec3f_subtract(ray_dir, ray_origin);
    t = ml_vec3f_dot_product(ray_dir, plane_normal);
    if (t != 0.0f) {
        t = (plane_dist - ml_vec3f_dot_product(ray_origin, plane_normal)) / t;
        ml_vec3f_scaled_sum(out_pos, ray_origin, ray_dir, t);
    }
}

s32 func_808014F0_chgameselect(Actor *actor, f32 *target)
{
    f32 delta[3];
    f32 current[3];
    f32 speed;
    f32 dist;

    _subaddieskeleton_entrypoint_1(actor, 5, current);
    ml_getdiff_vec3f(delta, target, current);
    dist = ml_vec3f_magnitude(delta);
    if (dist != 0.0f) {
        speed = func_800FF060(dist, &GAMESELECT2_DATA(actor)->unkC, 4000.0f, -4000.0f,
                                3000.0f, time_getDelta());
        ml_vec3f_translate_scale(actor->position, delta, speed / dist);
    }
    return (dist == 0.0f || GAMESELECT2_DATA(actor)->unkC < 0.01f) ? 1 : 0;
}

void func_808015DC_chgameselect(ActorMarker *handle, s32 color)
{
    Actor *actor;
    actor = actorList_getFromMarker(handle);
    switch (color) {
        case 1:
            _subaddiefade_entrypoint_12(actor, 0xff, 0, 0);
            return;
        case 2:
            _subaddiefade_entrypoint_12(actor, 0, 0xff, 0);
            return;
        default:
            _subaddiefade_entrypoint_12(actor, 0xff, 0xff, 0xff);
            return;
    }
}

void func_80801658_chgameselect(ActorMarker *handle, s32 enable)
{
    Actor *actor;
    actor = actorList_getFromMarker(handle);
    if (enable != 0) {
        actor->unk64_19 = 1;
    } else {
        actor->unk64_19 = 0;
    }
}

void func_808016A0_chgameselect(ActorMarker *handle, s32 enable)
{
    Actor *actor;
    actor = actorList_getFromMarker(handle);
    if (enable != 0) {
        actor->unk64_20 = 1;
    } else {
        actor->unk64_20 = 0;
    }
}

void func_808016E8_chgameselect(ActorMarker *handle, s32 slot)
{
    func_808013C8_chgameselect(actorList_getFromMarker(handle), slot);
}

void func_80801714_chgameselect(ActorMarker *handle, s32 arg)
{
    Actor *actor;
    actor = actorList_getFromMarker(handle);
    func_80102424(actor, 2);
    actor->unk64_19 = 1;
    func_80803C80_chgameselect();
}

void func_80801758_chgameselect(ActorMarker *handle, s32 blocked_slot)
{
    Actor *actor = actorList_getFromMarker(handle);
    GAMESELECT2_DATA(actor)->unk0 = blocked_slot + 1;
    func_80801338_chgameselect(actor, 0);
}

ActorData* chgameselect_entrypoint_2(void)
{
    return &D_808080C8_chgameselect;
}
void func_8080179C_chgameselect(Actor *actor)
{
    switch (actor->unk79_4) {
        case 4:
            if (func_80101E4C(actor, D_80808288_chgameselect)) {
                func_800C3F48(((u16) (u32) (rand_fBounded(0.7f, 0.8f) * 1023.0f) << 21) + 0xFA000 + SFX_4D5_UNKNOWN);
            }
            break;
        case 6:
            if (func_80101E14(actor, 0.77f)) {
                func_800C3F48(((u16) (u32) (rand_fBounded(0.9f, 1.1f) * 1023.0f) << 21) + 0xDA800 + SFX_4D5_UNKNOWN);
            }
            break;
    }
    if (func_80101E4C(actor, D_80808110_chgameselect[actor->unk79_4])) {
        func_800C3F48((((D_80808270_chgameselect[actor->unk79_4] & 0x7FF) +
                        ((((D_80808280_chgameselect[actor->unk79_4] * 1000) >> 5) & 0x3FF) << 11)) +
                       ((u32) (u16) (u32) (rand_fBounded(0.9f, 1.1f) * 1023.0f) << 21)));
    }
}

void func_80801AC4_chgameselect(Actor *actor)
{
    VertexList *unk_0;
    f32 pos[3];
    f32 unk_1;

    if (!actor->unk64_20) {
        if ((unk_0 = func_80103C94(actor)) != NULL) {
            func_800B237C(unk_0, pos, &unk_1);
            event_setVec3(pos);
            if (event_sendToActorsOfType(PROP_4AB_GAME_SELECT_CURSOR, EVENT_31_RETURNED, actor->unk79_4)) {
                actor->unk64_20 = 1;
            }
        }
    }
    if (_subaddiefade_entrypoint_0(actor) < 100) {
        _subaddiefade_entrypoint_1(actor, 100);
    }
    switch (actor->unk70_10) {
        case 2:
        case 3:
            break;
        case 4:
            if (func_80101DDC(actor)) {
                func_80102424(actor, 2);
            }
    }
    func_8080179C_chgameselect(actor);
}

s32 func_80801BA8_chgameselect(Actor *actor, s32 msg, s32 arg)
{
    AnimCtrl *unk_0;
    DbSkeleton *unk_1;
    s32 unk_2;
    s16 unk_3;
    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            func_801032B0(actor, D_808080A8_chgameselect[actor->unk79_4].unk0, 0);
            unk_0 = func_80104248(actor);
            func_8008B304(unk_0);
            unk_1 = modelbin_getSkeleton(actor_getModel(actor->unk0));
            func_8008C200(actor->unk0->unk10, unk_1, func_8008AEDC(unk_0));
            func_80102424(actor, 2);
            unk_2 = actor->unk79_4;
            switch (unk_2) {
                case 5:
                    if (!_gcfrontend_entrypoint_1(3))
                        _subaddiefade_entrypoint_1(actor, 100);
                    break;
                case 7:
                    if (!_gcfrontend_entrypoint_2())
                        _subaddiefade_entrypoint_1(actor, 100);
                    break;
            }
            break;
        case EVENT_0A_TRIGGER:
            if (arg == actor->unk79_4) {
                unk_2 = 1;
            } else {
                unk_2 = 0;
            }
            func_80802070_chgameselect(actor, unk_2);
            if (arg == actor->unk79_4) {
                unk_3 = D_808080A8_chgameselect[arg].unk2;
                if (unk_3 >= 0)
                    func_80803D00_chgameselect(unk_3, 2);
            }
            break;
        case EVENT_1F_ACTOR_PRE_DRAW:
            func_80801D74_chgameselect(actor, (ModelBin *) arg);
            break;
        case EVENT_21_UNKNOWN:
            if (actor->unk79_4 == ((s16 *) &arg)[0]) {
                func_808020CC_chgameselect(actor, ((s16 *) &arg)[1]);
                break;
            }
        default:
            return 0;
    }
    return 1;
}

void func_80801D74_chgameselect(Actor *actor, ModelBin *model)
{
    AnimCtrl *anctrl;
    ActorMarker *handle;
    DbSkeleton *unk_2;
    f32 pos[3];
    f32 unk_4;
    u8 unk_5;
    s32 i;
    s32 controllers;

    func_80103D48(actor);
    anctrl = func_80104248(actor);
    handle = actor->unk0;
    if (anctrl && !actor->unk7C_12) {
        func_8008B304(anctrl);
    }
    if (handle->unk10) {
        unk_2 = modelbin_getSkeleton(model);
        if (anctrl && unk_2 && !actor->unk7C_12) {
            func_8008C200(handle->unk10, unk_2, func_8008AEDC(anctrl));
        }
        func_800DF72C(func_800AE080(handle->unk10));
    }
    if (_subaddiefade_entrypoint_0(actor) < 255) {
        modelRender_setAlpha(_subaddiefade_entrypoint_0(actor));
    }
    modelRender_setDepthMode(actor->unk7A_14);
    modelRender_setRefPoints(_subaddieskeleton_entrypoint_4(actor));
    if (!actor->unk7C_12) {
        func_800B237C((void *) modelbin_getVtxList(model), pos, &unk_4);
        handle->unk1E = pos[0] * actor->scale;
        handle->unk20s = pos[1] * actor->scale;
        handle->unk22 = pos[2] * actor->scale;
        handle->unk18_21 = (u32) unk_4;
    }
    unk_5 = func_800D731C(actor->unk0->unk14);
    if (unk_5) {
        modelRender_setAnimatedTexturesCacheId(unk_5);
    }
    func_80103D70(actor);
    actor->unk7C_12 = TRUE;
    switch (actor->unk79_4) {
        case 0:
        case 1:
        case 2:
            modelRender_setAppendageVisibility(actor->unk79_4 + 1, actor->unk64_19 ? 2 : 1);
            break;
        case 5:
            controllers = 0;
            for (i = 0; i < 4; i++) {
                if (controller_isConnected(i))
                    controllers |= 1 << i;
            }
            func_800DF7C4(3, controllers);
    }
}

void func_80802070_chgameselect(Actor *actor, s32 active)
{
    if (active != 0) {
        if (actor->unk70_10 != 3) {
            func_80102424(actor, 3);
        }
    } else if (actor->unk70_10 == 3) {
        func_80102424(actor, 4);
    }
}

void func_808020CC_chgameselect(Actor *actor, s32 flag)
{
    if (flag != actor->unk64_19) {
        if (flag) {
            switch (actor->unk79_4) {
                case 0:
                case 1:
                case 2:
                    break;
                default:
                    _subaddiefade_entrypoint_4(actor);
            }
        } else {
            switch (actor->unk79_4) {
                case 0:
                case 1:
                case 2:
                    break;
                default:
                    _subaddiefade_entrypoint_5(actor);
            }
        }
        actor->unk64_19 = flag;
    }
}

void func_8080218C_chgameselect(s32 slot, s32 flag)
{
    GameSelectEvent event;
    event.half.a = slot;
    if (flag)
        event.half.b = 1;
    else
        event.half.b = 0;
    event_sendToActorsOfType(PROP_4A8_GAME_SELECT_ITEM, EVENT_21_UNKNOWN, event.word);
}

ActorData* chgameselect_entrypoint_3(void)
{
    return &D_80808298_chgameselect;
}
ActorData* chgameselect_entrypoint_4(void)
{
    return &D_808082E0_chgameselect;
}
void func_808021E4_chgameselect(Actor *actor)
{
    ZoomBox *zoombox;

    zoombox = _gczoombox_entrypoint_5(0xC8, ZOOMBOX_SPRITE_0C_BANJO, 2, 0, 0);
    GAMESELECTTEXT_DATA(actor)->unk10 = zoombox;
    _gczoombox_entrypoint_19(zoombox);
    GAMESELECTTEXT_DATA(actor)->unkC = heap_alloc(0x40);
    GAMESELECTTEXT_DATA(actor)->unk1C = heap_alloc(0x40);
}

void func_80802248_chgameselect(Actor *actor)
{
    u32 file_num;
    s32 unk_1;
    s32 unk_2;
    s32 unk_3;

    file_num = 0;
    if (actor->unk64_20) {
        switch (actor->unk79_4) {
            case 0:
            case 1:
            case 2:
                file_num = actor->unk79_4 + 1;
        }
    }
    if (GAMESELECTTEXT_DATA(actor)->unk0) {
        _gczoombox_entrypoint_18(GAMESELECTTEXT_DATA(actor)->unk10);
        _gczoombox_entrypoint_16(GAMESELECTTEXT_DATA(actor)->unk10);
        _gczoombox_entrypoint_9(GAMESELECTTEXT_DATA(actor)->unk10);
        _gczoombox_entrypoint_11(GAMESELECTTEXT_DATA(actor)->unk10);
    } else if (file_num) {
        if (file_num != GAMESELECTTEXT_DATA(actor)->unk14) {
            _gczoombox_entrypoint_18(GAMESELECTTEXT_DATA(actor)->unk10);
            _gczoombox_entrypoint_16(GAMESELECTTEXT_DATA(actor)->unk10);
            _gczoombox_entrypoint_9(GAMESELECTTEXT_DATA(actor)->unk10);
            _gczoombox_entrypoint_11(GAMESELECTTEXT_DATA(actor)->unk10);
            string_setNull(GAMESELECTTEXT_DATA(actor)->unkC);
            string_setNull(GAMESELECTTEXT_DATA(actor)->unk1C);
            unk_3 = actor->unk79_4 + 1;
            if (func_80803738_chgameselect(actor->unk79_4, &unk_1, &unk_2)) {
                func_80803E94_chgameselect(GAMESELECTTEXT_DATA(actor)->unkC, ASSET_18F3_DIALOG_GAME_FILE_AND_STANDINGS_TEXT, 1, 1, &unk_3);
                time_to_string(GAMESELECTTEXT_DATA(actor)->unkC, unk_1);
                string_concatChar(GAMESELECTTEXT_DATA(actor)->unkC, 0x2C);
                unk_3 = unk_2;
                if (unk_2 == 1) {
                    func_80803E94_chgameselect(GAMESELECTTEXT_DATA(actor)->unk1C, ASSET_18F3_DIALOG_GAME_FILE_AND_STANDINGS_TEXT, 3, 1, &unk_3);
                } else {
                    func_80803E94_chgameselect(GAMESELECTTEXT_DATA(actor)->unk1C, ASSET_18F3_DIALOG_GAME_FILE_AND_STANDINGS_TEXT, 2, 1, &unk_3);
                }
            } else {
                func_80803E94_chgameselect(GAMESELECTTEXT_DATA(actor)->unkC, ASSET_18F3_DIALOG_GAME_FILE_AND_STANDINGS_TEXT, 0, 1, &unk_3);
            }
            _gczoombox_entrypoint_32(GAMESELECTTEXT_DATA(actor)->unk10);
            if (*GAMESELECTTEXT_DATA(actor)->unk1C) {
                B_80808558_chgameselect[0] = GAMESELECTTEXT_DATA(actor)->unkC;
                B_80808558_chgameselect[1] = GAMESELECTTEXT_DATA(actor)->unk1C;
                _gczoombox_entrypoint_7(GAMESELECTTEXT_DATA(actor)->unk10, 2, B_80808558_chgameselect);
            } else {
                _gczoombox_entrypoint_8(GAMESELECTTEXT_DATA(actor)->unk10, GAMESELECTTEXT_DATA(actor)->unkC);
            }
        }
    } else {
        _gczoombox_entrypoint_15(GAMESELECTTEXT_DATA(actor)->unk10);
        _gczoombox_entrypoint_17(GAMESELECTTEXT_DATA(actor)->unk10);
        _gczoombox_entrypoint_12(GAMESELECTTEXT_DATA(actor)->unk10);
        _gczoombox_entrypoint_10(GAMESELECTTEXT_DATA(actor)->unk10);
    }
    GAMESELECTTEXT_DATA(actor)->unk14 = file_num;
    _gczoombox_entrypoint_4(GAMESELECTTEXT_DATA(actor)->unk10);
}

void func_80802480_chgameselect(Actor *actor)
{
    if (GAMESELECTTEXT_DATA(actor)->unkC != NULL) {
        heap_free(GAMESELECTTEXT_DATA(actor)->unkC);
    }
    if (GAMESELECTTEXT_DATA(actor)->unk1C != NULL) {
        heap_free(GAMESELECTTEXT_DATA(actor)->unk1C);
    }
    func_80802620_chgameselect(actor);
}

void func_808024D4_chgameselect(Actor *actor)
{
    ZoomBox *zoombox;

    zoombox = _gczoombox_entrypoint_5(0x1C, ZOOMBOX_SPRITE_0D_KAZOOIE, 2, 1, 0);
    GAMESELECTTEXT_DATA(actor)->unk10 = zoombox;
    _gczoombox_entrypoint_9(zoombox);
    _gczoombox_entrypoint_11(GAMESELECTTEXT_DATA(actor)->unk10);
    GAMESELECTTEXT_DATA(actor)->unk4 = -1;
}

void func_80802530_chgameselect(Actor *actor)
{
    s32 zoom_state;

    _gczoombox_entrypoint_4(GAMESELECTTEXT_DATA(actor)->unk10);
    zoom_state = _gczoombox_entrypoint_3(GAMESELECTTEXT_DATA(actor)->unk10);
    if (zoom_state != GAMESELECTTEXT_DATA(actor)->unk8) {
        GAMESELECTTEXT_DATA(actor)->unk8 = zoom_state;
        if (zoom_state == 3) {
            func_80800CA0_chgameselect(actor->unk3C);
        }
    }
}

void func_80802588_chgameselect(Actor *actor)
{
    if (GAMESELECTTEXT_DATA(actor)->unk18 != NULL) {
        _gldbstring_free(GAMESELECTTEXT_DATA(actor)->unk0);
        GAMESELECTTEXT_DATA(actor)->unk18 = NULL;
    }
    func_80802620_chgameselect(actor);
}

void func_808025CC_chgameselect(Actor* arg0, GraphicsBuffers* gfx)
{
    _gczoombox_entrypoint_2(GAMESELECTTEXT_DATA(arg0)->unk10, gfx);
}

s32 func_808025EC_chgameselect(Actor *actor, s32 msg, s32 arg)
{
    switch (msg) {
        case EVENT_0A_TRIGGER:
            actor->unk79_4 = arg;
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80802620_chgameselect(Actor* arg0)
{
    _gczoombox_entrypoint_0(GAMESELECTTEXT_DATA(arg0)->unk10);
}

void func_80802640_chgameselect(ActorMarker *handle, s32 string_id, s32 unk_2)
{
    Actor *actor;
    actor = actorList_getFromMarker(handle);
    if (string_id != GAMESELECTTEXT_DATA(actor)->unk0) {
        if (GAMESELECTTEXT_DATA(actor)->unk18) {
            _gldbstring_free(GAMESELECTTEXT_DATA(actor)->unk0);
            GAMESELECTTEXT_DATA(actor)->unk18 = NULL;
        }
        GAMESELECTTEXT_DATA(actor)->unk0 = string_id;
        if (GAMESELECTTEXT_DATA(actor)->unk0) {
            GAMESELECTTEXT_DATA(actor)->unk18 = _gldbstring_entrypoint_0(GAMESELECTTEXT_DATA(actor)->unk18, GAMESELECTTEXT_DATA(actor)->unk0);
        }
        GAMESELECTTEXT_DATA(actor)->unk4 = -1;
        _gczoombox_entrypoint_32(GAMESELECTTEXT_DATA(actor)->unk10);
    }
}

void func_808026C8_chgameselect(ActorMarker *handle, s32 text_index)
{
    Actor *state;
    state = actorList_getFromMarker(handle);
    if (text_index != GAMESELECTTEXT_DATA(state)->unk4) {
        GAMESELECTTEXT_DATA(state)->unk4 = text_index;
        _gczoombox_entrypoint_32(GAMESELECTTEXT_DATA(state)->unk10);
        _gczoombox_entrypoint_8(GAMESELECTTEXT_DATA(state)->unk10,
                                _gldbstring_entrypoint_1(GAMESELECTTEXT_DATA(state)->unk18,
                                                         GAMESELECTTEXT_DATA(state)->unk4));
        GAMESELECTTEXT_DATA(state)->unk8 = -1;
    }
}

void func_80802730_chgameselect(ActorMarker *handle, char *text)
{
    Actor *state;
    state = actorList_getFromMarker(handle);
    GAMESELECTTEXT_DATA(state)->unk4 = -1;
    _gczoombox_entrypoint_32(GAMESELECTTEXT_DATA(state)->unk10);
    _gczoombox_entrypoint_8(GAMESELECTTEXT_DATA(state)->unk10, text);
    GAMESELECTTEXT_DATA(state)->unk8 = -1;
}

void func_80802780_chgameselect(ActorMarker *handle, s32 enable)
{
    Actor *actor;
    actor = actorList_getFromMarker(handle);
    if (enable != 0) {
        actor->unk64_20 = 1;
    } else {
        actor->unk64_20 = 0;
    }
}

ActorData* chgameselect_entrypoint_5(void)
{
    return &D_80808328_chgameselect;
}
void func_808027D4_chgameselect(Actor *arg0)
{
}
void func_808027DC_chgameselect(Actor *actor)
{
    // Matching: needed for the match.
    s32 pad[4];
    NewOptionMenu *menu;
    GameSelectItem *items;
    s32 i;
    s8 text_index;
    menu = actor_getAdditionalMem(actor, 0);
    if (!menu)
        return;
    if (actor->unk64_20 && _gcnewoption_entrypoint_48(menu)) {
        func_80800AEC_chgameselect(actor->unk3C, menu, -1, 0xFF);
    }
    switch (actor->unk70_10) {
        case 2:
            items = actor_getAdditionalMem(actor, 1);
            text_index = (items + _gcnewoption_entrypoint_45(menu))->unk3;
            if (text_index >= 0) {
                func_808026C8_chgameselect(GAMESELECT_DATA(actorList_getFromMarker(actor->unk3C))->unkC,
                                           text_index);
            }
            break;
        case 3:
            if (func_80015FA0(0) == 1) {
                for (i = 0; i < GAMESELECTMENU_DATA(actor)->unk14; i++) {
                    if (_gcnewoption_entrypoint_17(menu, i))
                        break;
                }
                if (i < GAMESELECTMENU_DATA(actor)->unk14)
                    _gcnewoption_entrypoint_37(menu, 0);
                else
                    func_80803C60_chgameselect();
            } else if (func_80016B54(0, 0) == 1) {
                for (i = 0; i < GAMESELECTMENU_DATA(actor)->unk14; i++) {
                    func_80803604_chgameselect(menu, i, 0, 0);
                }
                func_80803CE0_chgameselect();
            }
    }
    _gcnewoption_entrypoint_0(menu);
}

void func_80802994_chgameselect(Actor *actor, GraphicsBuffers *unk_1)
{
    if (actor_getAdditionalMem(actor, 0) != 0) {
        _gcnewoption_entrypoint_1(actor_getAdditionalMem(actor, 0), unk_1);
    }
}

void func_808029D8_chgameselect(Actor *actor)
{
    if (actor_getAdditionalMem(actor, 0)) {
        _gcnewoption_entrypoint_6(actor, 0);
    }
}

s32 func_80802A0C_chgameselect(Actor *actor, s32 msg, s32 event)
{
    if (msg == EVENT_20_OPTION_MENU_CALLBACK) {
        switch (actor->unk70_10) {
            case 2:
                func_808030EC_chgameselect(actor, event_getPointer(), ((s16 *) &event)[0],
                                           ((s16 *) &event)[1]);
                break;
            case 3:
                func_808034BC_chgameselect(actor, event_getPointer(), ((s16 *) &event)[0],
                                           ((s16 *) &event)[1]);
                break;
            default:
                func_80800AEC_chgameselect(actor->unk3C, event_getPointer(), ((s16 *) &event)[0],
                                           ((s16 *) &event)[1]);
        }
    } else
        return 0;
    return 1;
}

void func_80802AD4_chgameselect(ActorMarker *handle, s32 unk_1, s32 count, s32 unk_3, s32 max_rows)
{
    Actor *actor;
    NewOptionMenu *menu;
    actor = actorList_getFromMarker(handle);
    _gcnewoption_entrypoint_4(actor, 0, _gcnewoption_entrypoint_35, 0, unk_1);
    menu = actor_getAdditionalMem(actor, 0);
    _gcnewoption_entrypoint_36(menu);
    if (max_rows <= 0)
        max_rows = 5;
    _gcnewoption_entrypoint_8(menu, count < max_rows ? count : max_rows);
    _gcnewoption_entrypoint_9(menu, count);
    _gcnewoption_entrypoint_10(menu, unk_3 ? 2 : 3);
    _gcnewoption_entrypoint_40(menu, 0x41, 0x22, 0x20, 0.8f, 1.0f);
    _gcnewoption_entrypoint_42(menu, 0.1f);
    _gcnewoption_entrypoint_11(menu);
    func_80101FDC(actor, 1);
}

void func_80802BE8_chgameselect(ActorMarker *arg0)
{
    func_808029D8_chgameselect(actorList_getFromMarker(arg0));
}

void func_80802C10_chgameselect(ActorMarker *handle)
{
    Actor *actor;
    actor = actorList_getFromMarker(handle);
    _gcnewoption_entrypoint_38(actor_getAdditionalMem(actor, 0), 1);
}

void func_80802C48_chgameselect(ActorMarker *handle)
{
    Actor *actor;
    actor = actorList_getFromMarker(handle);
    _gcnewoption_entrypoint_39(actor_getAdditionalMem(actor, 0));
}

void func_80802C7C_chgameselect(ActorMarker *handle)
{
    Actor *actor;
    actor = actorList_getFromMarker(handle);
    actor->unk64_20 = 0;
    _gcnewoption_entrypoint_37(actor_getAdditionalMem(actor, 0), 1);
}

void func_80802CC0_chgameselect(ActorMarker *handle)
{
    Actor *actor;

    actor = actorList_getFromMarker(handle);
    actor->unk64_20 = 0;
    _gcnewoption_entrypoint_37(actor_getAdditionalMem(actor, 0), 0);
}

void func_80802D04_chgameselect(ActorMarker *handle, s32 busy)
{
    actorList_getFromMarker(handle)->unk64_20 = busy;
}

void func_80802D40_chgameselect(ActorMarker *handle, s32 count, s32 string_id)
{
    Actor *actor;

    actor = actorList_getFromMarker(handle);
    GAMESELECTMENU_DATA(actor)->unk10 = count;
    GAMESELECTMENU_DATA(actor)->unk14 = 0;
    func_80802640_chgameselect(GAMESELECT_DATA(actorList_getFromMarker(actor->unk3C))->unkC, string_id,
                               0);
    actor_reallocAdditionalMem(actor, 1, GAMESELECTMENU_DATA(actor)->unk10 * sizeof(GameSelectItem));
    func_80101FDC(actor, 2);
}

void func_80802DB4_chgameselect(ActorMarker *handle, s32 unk_1, s32 unk_2, s32 unk_3, s32 unk_4,
                                s32 unk_5)
{
    Actor *actor;
    GameSelectItem *item;

    actor = actorList_getFromMarker(handle);
    item = actor_getAdditionalMem(actor, 1);
    item = &item[GAMESELECTMENU_DATA(actor)->unk14];
    item->unk0 = unk_1;
    item->unk1 = unk_2;
    item->unk2 = unk_3;
    item->unk3 = unk_4;
    item->unk4 = unk_5;
    GAMESELECTMENU_DATA(actor)->unk14++;
}

void func_80802E38_chgameselect(ActorMarker *handle, s32 unk_1, s32 unk_2, s32 max_rows)
{
    Actor *actor;
    NewOptionMenu *menu;
    s32 i;
    GameSelectItem *item;

    actor = actorList_getFromMarker(handle);
    _gcnewoption_entrypoint_4(actor, 0, _gcnewoption_entrypoint_35, 0, unk_1);
    menu = actor_getAdditionalMem(actor, 0);
    _gcnewoption_entrypoint_36(menu);
    if (max_rows <= 0)
        max_rows = 5;
    _gcnewoption_entrypoint_8(
        menu, GAMESELECTMENU_DATA(actor)->unk14 < max_rows ? GAMESELECTMENU_DATA(actor)->unk14 : max_rows);
    _gcnewoption_entrypoint_9(menu, GAMESELECTMENU_DATA(actor)->unk14);
    _gcnewoption_entrypoint_10(menu, 0);
    GAMESELECTMENU_DATA(actor)->unk18 = unk_2;
    i = 0;
    item = actor_getAdditionalMem(actor, 1);
    for (; i < GAMESELECTMENU_DATA(actor)->unk14; i++, item++) {
        _gcnewoption_entrypoint_31(menu, i, item->unk4);
    }
    _gcnewoption_entrypoint_40(menu, 0x41, 0x22, 0x20, 0.8f, 1.0f);
    _gcnewoption_entrypoint_42(menu, 0.1f);
    _gcnewoption_entrypoint_11(menu);
}

s32 func_80802F8C_chgameselect(ActorMarker *handle)
{
    Actor *actor;
    s32 result;

    actor = actorList_getFromMarker(handle);
    result = _gcnewoption_entrypoint_37(actor_getAdditionalMem(actor, 0), 1);
    if (result != 0) {
        actor->unk64_20 = 0;
    }
    return result;
}

void func_80802FE4_chgameselect(Actor *actor)
{
    Actor *parent;

    actor_reallocAdditionalMem(actor, 1, 0);
    GAMESELECTMENU_DATA(actor)->unk14 = 0;
    GAMESELECTMENU_DATA(actor)->unk10 = 0;
    actor->unk64_20 = 0;
    _gcnewoption_entrypoint_6(actor, 0);
    parent = actorList_getFromMarker(actor->unk3C);
    func_80802640_chgameselect(GAMESELECT_DATA(parent)->unkC, 0, 0);
}

void func_80803048_chgameselect(Actor *actor, NewOptionMenu *menu)
{
    s32 i;
    GameSelectItem *item;

    item = actor_getAdditionalMem(actor, 1);
    for (i = 0; i < GAMESELECTMENU_DATA(actor)->unk14; i++) {
        _gcnewoption_entrypoint_12(menu, i, item->unk1);
        if (item->unk2 >= 0) {
            func_8080401C_chgameselect(menu, i, 0);
        }
        item++;
    }
    _gcnewoption_entrypoint_41(menu, GAMESELECTMENU_DATA(actor)->unk18);
}

void func_808030EC_chgameselect(Actor *actor, NewOptionMenu *menu, s32 index, s32 action)
{
    s32 item_id;
    s32 unk_0;
    Actor *parent;
    switch (action) {
        case 0:
            func_80803048_chgameselect(actor, menu);
            return;
        case 3:
            if (_gcnewoption_entrypoint_19(menu, index) != 0) {
                func_80803C60_chgameselect();
                parent = actorList_getFromMarker(actor->unk3C);
                func_808026C8_chgameselect(
                    GAMESELECT_DATA(parent)->unk14,
                    ((GameSelectItem *) actor_getAdditionalMem(actor, 1) + index)->unk2);
                return;
            }
        case 2:
            item_id = ((GameSelectItem *) actor_getAdditionalMem(actor, 1) + index)->unk0;
            func_80802FE4_chgameselect(actor);
            func_80800AEC_chgameselect(actor->unk3C, 0, item_id, action);
    }
}

void func_808031F4_chgameselect(ActorMarker *handle, s32 count)
{
    Actor *actor;
    actor = actorList_getFromMarker(handle);
    GAMESELECTMENU_DATA(actor)->unk14 = 0;
    GAMESELECTMENU_DATA(actor)->unk10 = count;
    actor_reallocAdditionalMem(actor, 1, count * sizeof(GameSelectItem));
    func_80101FDC(actor, 3);
}

void func_80803248_chgameselect(ActorMarker *handle, s32 unk_1, s32 unk_2, s32 unk_3, s32 unk_4)
{
    Actor *actor;
    GameSelectItem *item;

    actor = actorList_getFromMarker(handle);
    item = actor_getAdditionalMem(actor, 1);
    item = &item[GAMESELECTMENU_DATA(actor)->unk14];
    item->unk0 = unk_1;
    item->unk1 = unk_2;
    item->unk2 = -1;
    item->unk3 = unk_3;
    item->unk4 = unk_4;
    GAMESELECTMENU_DATA(actor)->unk14++;
}

void func_808032CC_chgameselect(ActorMarker *handle, s32 unk_1, s32 unk_2, s32 max_rows)
{
    Actor *actor;
    NewOptionMenu *menu;
    s32 i;
    GameSelectItem *item;

    actor = actorList_getFromMarker(handle);
    _gcnewoption_entrypoint_4(actor, 0, _gcnewoption_entrypoint_35, 0, unk_1);
    menu = actor_getAdditionalMem(actor, 0);
    _gcnewoption_entrypoint_36(menu);
    if (max_rows <= 0)
        max_rows = 5;
    _gcnewoption_entrypoint_8(
        menu, GAMESELECTMENU_DATA(actor)->unk14 < max_rows ? GAMESELECTMENU_DATA(actor)->unk14 : max_rows);
    _gcnewoption_entrypoint_9(menu, GAMESELECTMENU_DATA(actor)->unk14);
    _gcnewoption_entrypoint_10(menu, 2);
    GAMESELECTMENU_DATA(actor)->unk18 = unk_2;
    i = 0;
    item = actor_getAdditionalMem(actor, 1);
    for (; i < GAMESELECTMENU_DATA(actor)->unk14; i++, item++) {
        _gcnewoption_entrypoint_31(menu, i, item->unk4);
    }
    _gcnewoption_entrypoint_40(menu, 0x41, 0x22, 0x20, 0.8f, 1.0f);
    _gcnewoption_entrypoint_42(menu, 0.1f);
    _gcnewoption_entrypoint_11(menu);
}

void func_80803420_chgameselect(Actor *actor, NewOptionMenu *menu)
{
    s32 i;
    GameSelectItem *item;

    item = actor_getAdditionalMem(actor, 1);
    for (i = 0; i < GAMESELECTMENU_DATA(actor)->unk14; i++) {
        _gcnewoption_entrypoint_12(menu, i, item->unk1);
        func_80803604_chgameselect(menu, i, item->unk3, 0);
        item++;
    }
    _gcnewoption_entrypoint_41(menu, GAMESELECTMENU_DATA(actor)->unk18);
}

void func_808034BC_chgameselect(Actor *actor, NewOptionMenu *menu, u32 index, s32 action)
{
  switch (action)
  {
    case 0 :
      func_80803420_chgameselect(actor, menu);
      break;

    case 4 :
      func_80803604_chgameselect(menu, index, _gcnewoption_entrypoint_20(menu, index), 1);
      break;

    case 5 :
      _gcnewoption_entrypoint_37(menu, 1);
      break;

    case 2 :
    case 3 :
    {
      s32 i;
      GameSelectItem *items;
      u32 mode;

      items = actor_getAdditionalMem(actor, 1);
      func_80800AEC_chgameselect(actor->unk3C, menu, -1, 0xFC);
      for (i = 0; i < GAMESELECTMENU_DATA(actor)->unk14; i++) {
          if (_gcnewoption_entrypoint_17(menu, i) != 0)
          {
            mode = 0xFE;
          }
          else
          {
            mode = 0xFD;
          }
          func_80800AEC_chgameselect(actor->unk3C, menu, items[i].unk0, mode);
      }
      func_80802FE4_chgameselect(actor);
      func_80800AEC_chgameselect(actor->unk3C, 0, -1, action);
    }

  }
}

void func_80803604_chgameselect(NewOptionMenu *menu, s32 index, s32 unk_2, s32 play_sound)
{
    if (unk_2) {
        func_8080407C_chgameselect(menu, index, play_sound);
    } else {
        func_808040DC_chgameselect(menu, index, play_sound);
    }
}

void func_80803638_chgameselect(void)
{
    _glsavegame_entrypoint_0();
}

void func_80803658_chgameselect(s32 slot)
{
    _glsavegame_entrypoint_9(slot);
}

void func_80803678_chgameselect(s32 slot)
{
    gameState_selectFile(slot);
}

void func_80803698_chgameselect(s32 dst, s32 src)
{
    _glsavegame_entrypoint_10(dst, src);
}

void func_808036B8_chgameselect(void)
{
    gameState_clearFile();
}

void func_808036D8_chgameselect(void)
{
    _glsavegame_entrypoint_1();
}

s32 func_808036F8_chgameselect(s32 slot)
{
    return _glsavegame_entrypoint_2(slot);
}

s32 func_80803718_chgameselect(void)
{
    return _glsavegame_entrypoint_3();
}

int func_80803738_chgameselect(s32 slot, s32 *out_time, s32 *out_count)
{
  u8 *save;
  if (func_808036F8_chgameselect(slot))
  {
    save = _glsavegame_entrypoint_4(slot);
    *out_time = itemscore_timeScores_getTotalFromSaveData(save);
    *out_count = collectable_getCollectedCountInSaveData(save, TYPE_1_JIGGY);
    return ((*out_time) < 0) ? (0) : (1);
  }
  return 0;
}
s32 func_808037C0_chgameselect(s32 slot)
{
    u8 *save;
    s32 unk_0;
    s32 unk_1;
    s32 unk_2;

    if (func_808036F8_chgameselect(slot)) {
        save = _glsavegame_entrypoint_4(slot);
        unk_0 = flag_getValueFromSaveData(save, 0x441);
        unk_1 = collectable_isCollectedInSaveData(save, 0x5A, TYPE_1_JIGGY);
        unk_2 = flag_getValueFromSaveData(save, 0x360);
        if (!unk_0 && unk_1 && !unk_2)
            return 0xA4;
        if (unk_0 && unk_2)
            return 0xA5;
        return itemscore_timeScores_getFromSaveData(save, 0x1A) > 0 ? 0xA3 : 0xA2;
    }
    return 0xA1;
}

// Its one caller passes 0 for bottlesRevenge.
void func_80803888_chgameselect(Actor *actor, u32 unk_1, u32 bottlesRevenge)
{
    joy_setControllerCount(bottlesRevenge ? 2 : 1);
    timedFunc_set_2(1.5f, _gcfrontend_entrypoint_8, unk_1, bottlesRevenge);
    func_80800478_chgameselect(actor, 8);
}

void func_808038EC_chgameselect(Actor *actor, s32 unk_1, s32 unk_2)
{
    joy_setControllerCount(1);
    timedFunc_set_2(1.5f, _gcfrontend_entrypoint_7, unk_1, unk_2);
    func_80800478_chgameselect(actor, 8);
}

void func_80803940_chgameselect(void)
{
    _gcstatusDll_entrypoint_6(0, 0);
    _gcstatusDll_entrypoint_6(1, 1);
    _gcstatusDll_entrypoint_6(2, 2);
    _gcstatusDll_entrypoint_6(3, 3);
}

void func_80803988_chgameselect(void)
{
    _gcstatusDll_entrypoint_3(0, 1);
    _gcstatusDll_entrypoint_3(1, 1);
    _gcstatusDll_entrypoint_3(2, 1);
    _gcstatusDll_entrypoint_3(3, 1);
}

void func_808039D0_chgameselect(void)
{
    _gcstatusDll_entrypoint_4(2);
    _gcstatusDll_entrypoint_8(0);
    _gcstatusDll_entrypoint_7(2);
    _gcstatusDll_entrypoint_9(2);
    func_80803940_chgameselect();
    func_80803988_chgameselect();
}

void func_80803A18_chgameselect(void)
{
    _gcstatusDll_entrypoint_4(6);
    _gcstatusDll_entrypoint_8(0xA);
    _gcstatusDll_entrypoint_7(2);
    func_80803940_chgameselect();
    func_80803988_chgameselect();
}

void func_80803A58_chgameselect(void)
{
    _gcstatusDll_entrypoint_4(6);
    func_80803940_chgameselect();
    func_80803988_chgameselect();
}

void func_80803A88_chgameselect(void)
{
    _gcstatusDll_entrypoint_8(0);
    _gcstatusDll_entrypoint_7(3);
}

void func_80803AB0_chgameselect(void)
{
    s32 i;
    switch (_gcstatusDll_entrypoint_14()) {
        case 4:
            break;
        case 5:
            i = 0;
            do {
                _gcstatusDll_entrypoint_6(i, _gcstatusDll_entrypoint_15() == i ? 5 : 4);
                i++;
            } while (i < 4);
        case 6:
            break;
        default:
            func_80803940_chgameselect();
    }
}

void func_80803B3C_chgameselect(Actor *actor)
{
    joy_setControllerCount(_gcstatusDll_entrypoint_10());
    timedFunc_set_0(1.5f, func_800AA1A0);
    func_80800478_chgameselect(actor, 8);
}

void func_80803B84_chgameselect(Actor *actor)
{
    s32 i;
    s32 key;
    key = func_800AA120();
    for (i = 0; i < 6; i++) {
        if (key == D_80808370_chgameselect[i].id) {
            D_80808370_chgameselect[i].fn();
            break;
        }
    }
    func_80803B3C_chgameselect(actor);
}

void func_80803BE8_chgameselect(Actor *actor)
{
    s32 i;
    s32 key;
    func_800AA074();
    func_800AA054(actor->unk54s);
    key = func_800AA120();
    for (i = 0; i < 5; i++) {
        if (key == D_808083A0_chgameselect[i].id) {
            D_808083A0_chgameselect[i].fn();
            break;
        }
    }
    func_80803B3C_chgameselect(actor);
}

void func_80803C60_chgameselect(void)
{
    func_800FC660(0xF);
}

void func_80803C80_chgameselect(void)
{
    func_800FC660(0xE);
}

void func_80803CA0_chgameselect(void)
{
    func_800FC660(0x10);
}

void func_80803CC0_chgameselect(void)
{
    func_800FC660(0x96);
}

void func_80803CE0_chgameselect(void)
{
    func_800FC660(0x97);
}

void func_80803D00_chgameselect(s32 unk_0, s32 unk_1)
{
    GameSelectEvent packed;
    f32 pos[3];
    f32 rot[3];

    packed.half.a = unk_1;
    packed.half.b = unk_0;
    if (!event_sendToActorsOfType(PROP_4B9_GAME_SELECT_CAMERA, EVENT_21_UNKNOWN, packed.word)) {
        func_800A5800(unk_0);
        _cadbfunc_entrypoint_0(pos);
        _cadbfunc_entrypoint_2(rot);
        viewport_setPositionAndRotation(pos, rot);
    }
}

int func_80803D60_chgameselect(s32 index)
{
    switch (index) {
        case 0:
        case 1:
        case 2:
            return func_808036F8_chgameselect(index);

        case 5:
            return _gcfrontend_entrypoint_1(3);

        case 7:
            return _gcfrontend_entrypoint_2();

        default:
            return 1;
    }
}

s32 func_80803DCC_chgameselect(s32 index)
{
    switch (index) {
        case 5:
            return _gcfrontend_entrypoint_1(3) ? 1 : 0;
        case 7:
            return _gcfrontend_entrypoint_2() ? 1 : 0;
        default:
            return 0;
    }
}

// Returns the index of the first player slot without a controller (4 if all are connected).
int func_80803E40_chgameselect(void)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        if (!controller_isConnected(i)) {
            return i;
        }
    }

    return i;
}

// Builds a string from a text entry, substituting '~' with the given args.
void func_80803E94_chgameselect(char *buffer, s32 string_id, s32 text_index, s32 unk_3, s32 *args)
{
    char *out;
    char *src;
    s32 arg_index;

    src = _gldbstring_entrypoint_1(_gldbstring_entrypoint_0(0, string_id), (s16) text_index);
    out = buffer;
    arg_index = 0;
    for (; *src; src++) {
        *out = 0;

        if (*src == '~') {
            string_IToA(buffer, args[arg_index++]);
            out = buffer;
            while (*out) {
                out++;
            }
        } else {
            *out++ = *src;
        }
    }
    *out = 0;
    _gldbstring_free(string_id);
}

void func_80803F90_chgameselect(char *unk_0, s32 count, S16Pair *pairs)
{
    u8 *strings;
    s32 i;
    string_setNull(unk_0);
    // Matching: empty condition is needed for the match.
    if ((unk_0 && unk_0) && unk_0) {
    }
    for (i = 0; i < count; i++) {
        strings = _gldbstring_entrypoint_0(NULL, pairs[i].a);

        if (strings != NULL) {
            string_concat(unk_0,
                          _gldbstring_entrypoint_1(strings, pairs[i].b));
        }

        _gldbstring_free(pairs[i].a);
    }
}

void func_8080401C_chgameselect(NewOptionMenu *menu, s32 index, s32 play_sound)
{
    if (!_gcnewoption_entrypoint_19(menu, index)) {
        _gcnewoption_entrypoint_23(menu, index);
        _gcnewoption_entrypoint_13(menu, index, D_808083C8_chgameselect);
        if (play_sound != 0) {
            func_80803CE0_chgameselect();
        }
    }
}

void func_8080407C_chgameselect(NewOptionMenu *menu, s32 index, s32 play_sound)
{
    if (!_gcnewoption_entrypoint_17(menu, index)) {
        _gcnewoption_entrypoint_21(menu, index);
        _gcnewoption_entrypoint_13(menu, index, D_808083D0_chgameselect);
        if (play_sound != 0) {
            func_80803CC0_chgameselect();
        }
    }
}

void func_808040DC_chgameselect(NewOptionMenu *menu, s32 index, s32 play_sound)
{
    if (!_gcnewoption_entrypoint_18(menu, index)) {
        _gcnewoption_entrypoint_22(menu, index);
        _gcnewoption_entrypoint_13(menu, index, D_808083D8_chgameselect);
        if (play_sound != 0) {
            func_80803CE0_chgameselect();
        }
    }
}

s32 func_8080413C_chgameselect(Actor *actor)
{
    func_8080218C_chgameselect(actor->unk79_4, 1);
    func_80801658_chgameselect(GAMESELECT_DATA(actor)->unk10, 1);
    func_80803D00_chgameselect(actor->unk79_4 + 8, 1);
    flag_setValue(FLAG5_D69_ANY_SAVE_FILE_EXISTS, func_80803718_chgameselect());
    func_80803888_chgameselect(
        actor, func_808037C0_chgameselect(actor->unk79_4), 0);
    return -1;
}

s32 func_808041C8_chgameselect(Actor *actor)
{
    func_808015DC_chgameselect(GAMESELECT_DATA(actor)->unk10, 2);
    func_808016A0_chgameselect(GAMESELECT_DATA(actor)->unk10, 1);
    func_808016E8_chgameselect(GAMESELECT_DATA(actor)->unk10, 0);
    func_80803D00_chgameselect(1, 1);
    return 1;
}

void func_80804220_chgameselect(Actor *actor)
{
    func_8080218C_chgameselect(GAMESELECT_DATA(actor)->unk4,
                               func_80803D60_chgameselect(GAMESELECT_DATA(actor)->unk4));
    func_8080218C_chgameselect(GAMESELECT_DATA(actor)->unk8,
                               func_80803D60_chgameselect(GAMESELECT_DATA(actor)->unk8));
    func_80801758_chgameselect(GAMESELECT_DATA(actor)->unk10, -1);
    func_80801658_chgameselect(GAMESELECT_DATA(actor)->unk10, 0);
    func_808015DC_chgameselect(GAMESELECT_DATA(actor)->unk10, 0);
    func_808016A0_chgameselect(GAMESELECT_DATA(actor)->unk10, 0);
    func_808016E8_chgameselect(GAMESELECT_DATA(actor)->unk10, 3);
}

s32 func_808042A8_chgameselect(Actor *actor, s32 slot, s32 *out_state)
{
    s32 result;

    // Matching: empty block is needed for the match.
    if (1) {
    }
    result = 0;
    switch (GAMESELECT_DATA(actor)->unk0) {
        case 0:
            if (func_808036F8_chgameselect(slot)) {
                *out_state = 2;
                GAMESELECT_DATA(actor)->unk0 = 1;
                GAMESELECT_DATA(actor)->unk4 = slot;
                func_80801758_chgameselect(GAMESELECT_DATA(actor)->unk10, slot);
                func_8080218C_chgameselect(slot, 0);
            } else {
                *out_state = 6;
                result = 1;
            }
            break;
        case 1:
            if (func_808036F8_chgameselect(slot)) {
                *out_state = 8;
                result = 1;
            } else {
                *out_state = 3;
                GAMESELECT_DATA(actor)->unk0 = 2;
                GAMESELECT_DATA(actor)->unk8 = slot;
                func_80801658_chgameselect(GAMESELECT_DATA(actor)->unk10, 1);
                actor->unk64_20 = 1;
            }
            break;
        case 2:
            if (!actor->unk64_20) {
                *out_state = 4;
                GAMESELECT_DATA(actor)->unk0 = 3;
                func_80803698_chgameselect(GAMESELECT_DATA(actor)->unk8,
                                           GAMESELECT_DATA(actor)->unk4);
                func_80801714_chgameselect(GAMESELECT_DATA(actor)->unk10, 1);
            }
    }
    return result;
}

void func_80804404_chgameselect(Actor *actor, s32 *unk_1)
{
    if (GAMESELECT_DATA(actor)->unk0 >= 3) {
        func_80800478_chgameselect(actor, 1);
    } else {
        actor->unk64_20 = 0;
    }
}

s32 func_8080444C_chgameselect(Actor *actor)
{
    ActorMarker *child;
    child = GAMESELECT_DATA(actor)->unk10;
    func_808015DC_chgameselect(child, 1);
    func_808016A0_chgameselect(GAMESELECT_DATA(actor)->unk10, 1);
    func_808016E8_chgameselect(GAMESELECT_DATA(actor)->unk10, 0);
    func_80803D00_chgameselect(1, 1);
    return 1;
}

void func_808044A4_chgameselect(Actor *actor)
{
    func_8080218C_chgameselect(GAMESELECT_DATA(actor)->unk4,
                               func_80803D60_chgameselect(GAMESELECT_DATA(actor)->unk4));
    func_80801658_chgameselect(GAMESELECT_DATA(actor)->unk10, 0);
    func_808015DC_chgameselect(GAMESELECT_DATA(actor)->unk10, 0);
    func_808016A0_chgameselect(GAMESELECT_DATA(actor)->unk10, 0);
    func_808016E8_chgameselect(GAMESELECT_DATA(actor)->unk10, 4);
}

s32 func_8080450C_chgameselect(Actor *actor, s32 slot, s32 *next_state)
{
    s32 done;

    done = 0;
    switch (GAMESELECT_DATA(actor)->unk0) {
        case 0:
            if (func_808036F8_chgameselect(slot) != 0) {
                *next_state = 2;
                GAMESELECT_DATA(actor)->unk0 = 1;
                GAMESELECT_DATA(actor)->unk4 = slot;
                func_80801658_chgameselect(GAMESELECT_DATA(actor)->unk10, 1);
                actor->unk64_20 = 1;
            } else {
                *next_state = 5;
                done = 1;
            }
            break;
        case 1:
            if (!actor->unk64_20) {
                *next_state = 3;
                GAMESELECT_DATA(actor)->unk0 = 2;
                func_80803658_chgameselect(GAMESELECT_DATA(actor)->unk4);
                func_80801714_chgameselect(GAMESELECT_DATA(actor)->unk10, 1);
            }
    }
    return done;
}

void func_808045E4_chgameselect(Actor *actor, s32 *unused)
{
    if (GAMESELECT_DATA(actor)->unk0 >= 2) {
        func_80800478_chgameselect(actor, 1);
    } else {
        actor->unk64_20 = 0;
    }
}

s32 func_8080462C_chgameselect(Actor *actor)
{
    func_80801658_chgameselect(GAMESELECT_DATA(actor)->unk10, 1);
    func_80802AD4_chgameselect(GAMESELECT_DATA(actor)->unk18,
                               D_80807DB0_chgameselect[actor->unk79_4].string_id, 3, 1, 0);
    func_80803D00_chgameselect(5, 1);
    return 1;
}

void func_80804694_chgameselect(Actor *actor)
{
    func_80801658_chgameselect(GAMESELECT_DATA(actor)->unk10, 0);
    func_80802BE8_chgameselect(GAMESELECT_DATA(actor)->unk18);
    _glglobalsettings_entrypoint_2();
}

void func_808046D0_chgameselect(Actor *unused, NewOptionMenu *menu)
{
    s32 i;
    s16 *table;
    table = D_808083E0_chgameselect;
    for (i = 0; i < 3; i++) {
        func_808049E8_chgameselect(menu, i, func_80804948_chgameselect(i));
        _gcnewoption_entrypoint_31(menu, i, *table);
        table += 1;
    }
}

s32 func_80804750_chgameselect(Actor *actor, NewOptionMenu *menu, s32 item)
{
    s32 next_state;
    s32 value;

    next_state = -1;
    if (GAMESELECT_DATA(actor)->unk0 == -2) {
        func_80804A38_chgameselect(actor);
    } else if (GAMESELECT_DATA(actor)->unk0 != 0) {
        value = _gcnewoption_entrypoint_20(menu, item);
        func_80803C80_chgameselect();
        func_8080499C_chgameselect(item, value);
        if (item == 1) {
            if (value) {
                next_state = 6;
            } else {
                next_state = 7;
            }
            GAMESELECT_DATA(actor)->unk0 = -2;
        } else {
            func_80804A38_chgameselect(actor);
        }
    } else if (GAMESELECT_DATA(actor)->unk0 == 0) {
        func_80802C10_chgameselect(GAMESELECT_DATA(actor)->unk18);
        switch (item) {
            case 0:
                next_state = 2;
                GAMESELECT_DATA(actor)->unk0 = -1;
                actor_queueSpawnCall(actor, 0x1E8);
                break;
            case 1:
                next_state = 3;
                GAMESELECT_DATA(actor)->unk0 = 2;
                break;
            case 2:
                next_state = 4;
                GAMESELECT_DATA(actor)->unk0 = 4;
        }
    }
    return next_state;
}

void func_80804878_chgameselect(Actor *actor, NewOptionMenu *menu, s32 item)
{
    if (GAMESELECT_DATA(actor)->unk0) {
        func_80804A38_chgameselect(actor);
        if (!item) {
            _glglobalsettings_entrypoint_6(0, 0);
        } else {
            func_808049E8_chgameselect(menu, item, func_80804948_chgameselect(item));
        }
    } else {
        func_80802C7C_chgameselect(GAMESELECT_DATA(actor)->unk18);
    }
}

void func_808048F8_chgameselect(Actor *actor, s32 *next_state)
{
    if (GAMESELECT_DATA(actor)->unk0 < -1) {
        func_80802C48_chgameselect(GAMESELECT_DATA(actor)->unk18);
        GAMESELECT_DATA(actor)->unk0 = 0;
        *next_state = 1;
    }
}

// Reads the global setting behind an options item.
int func_80804948_chgameselect(s32 item)
{
    switch (item) {
        case 1:
            return _settings_isWideScreenEnabled();
        case 2:
            return _glglobalsettings_entrypoint_7();
        default:
            return 0;
    }
}

// Writes the global setting behind an options item.
void func_8080499C_chgameselect(s32 item, s32 value)
{
    switch (item) {
        case 1:
            _glglobalsettings_entrypoint_4(value);
            break;
        case 2:
            _glglobalsettings_entrypoint_8(value);
    }
}

// Shows the text of the given choice on an options row.
void func_808049E8_chgameselect(NewOptionMenu *menu, s32 item, s32 choice)
{
    s16 entry_id;
    int index;
    index = (item * 5) + choice;
    entry_id = (s16) (index + 0xA);
    _gcnewoption_entrypoint_24(menu, item, choice);
    _gcnewoption_entrypoint_12(menu, item, entry_id);
}

void func_80804A38_chgameselect(Actor *actor)
{
    func_80802C48_chgameselect(GAMESELECT_DATA(actor)->unk18);
    func_808026C8_chgameselect(GAMESELECT_DATA(actor)->unk14, 1);
    GAMESELECT_DATA(actor)->unk0 = 0;
    if (GAMESELECT_DATA(actor)->unk1C != NULL) {
        actorMarker_mark_delete(GAMESELECT_DATA(actor)->unk1C);
        GAMESELECT_DATA(actor)->unk1C = NULL;
    }
}

// Cycles an options row to the next choice, wrapping around.
void func_80804A8C_chgameselect(Actor *actor, NewOptionMenu *menu, s32 item)
{
    s32 choice;

    if (GAMESELECT_DATA(actor)->unk0 > 0) {
        choice = _gcnewoption_entrypoint_20(menu, item) + 1;
        if (choice >= GAMESELECT_DATA(actor)->unk0) {
            choice = 0;
        }
        func_808049E8_chgameselect(menu, item, choice);
    }
}

// Cycles an options row to the previous choice, wrapping around.
void func_80804AF0_chgameselect(Actor *actor, NewOptionMenu *menu, s32 item)
{
    s32 choice;
    if (GAMESELECT_DATA(actor)->unk0 > 0) {
        choice = _gcnewoption_entrypoint_20(menu, item) - 1;
        if (choice < 0) {
            choice = GAMESELECT_DATA(actor)->unk0 - 1;
        }
        func_808049E8_chgameselect(menu, item, choice);
    }
}

s32 func_80804B4C_chgameselect(Actor *actor)
{
    func_80801658_chgameselect(GAMESELECT_DATA(actor)->unk10, 1);
    func_80803D00_chgameselect(6, 1);
    func_80804C30_chgameselect(actor, 0);
    return -1;
}

void func_80804B90_chgameselect(Actor* arg0)
{
    func_80801658_chgameselect(GAMESELECT_DATA(arg0)->unk10, 0);
}

void func_80804BB4_chgameselect(Actor *actor, NewOptionMenu *unused, s32 item)
{
    if (item < 3) {
        func_80804D30_chgameselect(actor, item);
    } else {
        func_808038EC_chgameselect(actor, item, 1);
    }
}

void func_80804BF4_chgameselect(Actor *actor, NewOptionMenu *unused, s32 item)
{
    if (item < 3) {
        func_80800478_chgameselect(actor, 1);
    } else {
        func_80804C30_chgameselect(actor, GAMESELECT_DATA(actor)->unk0);
    }
}

// Fills the info panel with the game modes that are available.
void func_80804C30_chgameselect(Actor *actor, s32 mode)
{
    s32 i;
    s32 count = 0;
    s32 selected = 0;

    func_80802D40_chgameselect(GAMESELECT_DATA(actor)->unk18, 3, 0);
    for (i = 0; i != 3; i++) {
        if (_gcfrontend_entrypoint_1(D_808083E8_chgameselect[i][1])) {
            func_80802DB4_chgameselect(GAMESELECT_DATA(actor)->unk18, i, i + 10, -1, -1,
                                       D_808083E8_chgameselect[i][2]);
            if (mode == D_808083E8_chgameselect[i][1]) {
                selected = count;
            }
            count++;
        }
    }
    func_80802E38_chgameselect(GAMESELECT_DATA(actor)->unk18,
                               D_80807DB0_chgameselect[actor->unk79_4].string_id, selected, 0);
    func_808026C8_chgameselect(GAMESELECT_DATA(actor)->unk14, 2);
}

// Fills the info panel with the entries of one game mode group.
void func_80804D30_chgameselect(Actor *actor, s32 group)
{
    s32 i;
    s32 first;
    s32 count;
    s32 mode;

    mode = D_808083E8_chgameselect[group][1];
    count = _gcfrontend_entrypoint_4(mode);
    first = _gcfrontend_entrypoint_5(mode);
    func_80802D40_chgameselect(GAMESELECT_DATA(actor)->unk18, count, 0);
    for (i = 0; i < count; i++) {
        if (_gcfrontend_entrypoint_3((first + i))) {
            func_80802DB4_chgameselect(GAMESELECT_DATA(actor)->unk18, (first + i),
                                       i, -1, -1,
                                       _gcfrontend_entrypoint_14((first + i)));
        }
    }
    func_80802E38_chgameselect(GAMESELECT_DATA(actor)->unk18, D_808083E8_chgameselect[group][0],
                               0, 0);
    func_808026C8_chgameselect(GAMESELECT_DATA(actor)->unk14, group + 3);
    GAMESELECT_DATA(actor)->unk0 = mode;
}

s32 func_80804E34_chgameselect(Actor *actor)
{
    ActorMarker **menu = &GAMESELECT_DATA(actor)->unk10;
    func_80801658_chgameselect(*menu, 1);
    if (_gcstatusDll_entrypoint_18() == 0xA) {
        GAMESELECT_DATA(actor)->unk8 = 0;
    } else if (_gcstatusDll_entrypoint_18() == 0x14) {
        GAMESELECT_DATA(actor)->unk8 = 1;
    } else if (_gcstatusDll_entrypoint_17() == 5) {
        GAMESELECT_DATA(actor)->unk8 = 2;
    } else if (_gcstatusDll_entrypoint_17() == 0xA) {
        GAMESELECT_DATA(actor)->unk8 = 3;
    } else {
        GAMESELECT_DATA(actor)->unk8 = 0;
    }
    actor->unk64_20 = 0;
    if (func_800AA0B8()) {
        func_808065C0_chgameselect(actor);
    } else {
        func_80805310_chgameselect(actor);
        func_80803D00_chgameselect(4, 1);
    }
    return -1;
}

void func_80804F14_chgameselect(Actor *actor)
{
    func_80801658_chgameselect(GAMESELECT_DATA(actor)->unk10, 0);
}

void func_80804F38_chgameselect(Actor *actor, NewOptionMenu *param_1, s32 item)
{
    switch (GAMESELECT_DATA(actor)->unk0) {
        case 0:
            func_80802BE8_chgameselect(GAMESELECT_DATA(actor)->unk18);
            _gcstatusDll_entrypoint_2(item + 2);
            func_808069C8_chgameselect(func_808068E8_chgameselect());
            func_80806A88_chgameselect(func_80806A30_chgameselect());
            if (_gcstatusDll_entrypoint_10() < 3 && _gcstatusDll_entrypoint_14() == 4) {
                _gcstatusDll_entrypoint_4(1);
            }
            func_80805474_chgameselect(actor,0);
            break;
        case 1:
            switch (item) {
                case 0:
                    func_80805BFC_chgameselect(actor, 0);
                    break;
                case 1:
                    func_80806408_chgameselect(actor);
                    break;
                case 2:
                    func_80806540_chgameselect(actor);
            }
            break;
        case 2:
            actor->unk54s = item;
            switch (_gcfrontend_entrypoint_6(item)) {
                case 1:
                    func_80805CD8_chgameselect(actor, 0);
                    break;
                case 2:
                    func_8080537C_chgameselect(actor, 10, 0);
                    break;
                case 3:
                    func_8080537C_chgameselect(actor, 11, 0);
                    break;
                default:
                    func_80803BE8_chgameselect(actor);
            }
            break;
        case 10:
            func_80805F30_chgameselect(actor, item);
            func_80803BE8_chgameselect(actor);
            break;
        case 11:
            func_80805FCC_chgameselect(actor, item);
            func_80803BE8_chgameselect(actor);
            break;
        case 8:
            func_80806744_chgameselect(actor);
            break;
        case 3:
            switch (item) {
                case 0:
                    func_808061A8_chgameselect(actor);
                    break;
                case 2:
                    func_80806834_chgameselect(actor);
                    break;
                default:
                    func_8080537C_chgameselect(actor, item + 4,
                                               func_80805ECC_chgameselect(actor, item));
            }
            break;
        case 5:
        case 6:
        case 7:
            func_80806068_chgameselect(actor, GAMESELECT_DATA(actor)->unk0 - 4, item);
            func_808051B4_chgameselect(actor, param_1, item);
            break;
        default:
            func_80800478_chgameselect(actor, 1);
    }
}

void func_808051B4_chgameselect(Actor *actor, NewOptionMenu *param_1, s32 unused)
{
    switch (GAMESELECT_DATA(actor)->unk0) {
        case 0:
            func_80802BE8_chgameselect(GAMESELECT_DATA(actor)->unk18);
            func_80800478_chgameselect(actor, 1);
            break;
        case 1:
            func_80805310_chgameselect(actor);
            break;
        case 2:
            func_80805474_chgameselect(actor,0);
            break;
        case 8:
            func_80805474_chgameselect(actor,1);
            break;
        case 3:
            if (actor->unk64_20)
                func_80803BE8_chgameselect(actor);
            else
                func_80805BFC_chgameselect(actor, 0);
            break;
        case 10:
        case 11:
            func_80805BFC_chgameselect(actor, 0);
            break;
        case 5:
            func_80805CD8_chgameselect(actor, 1);
            break;
        case 6:
            func_808068AC_chgameselect(actor, param_1);
            func_80805CD8_chgameselect(actor, 2);
            break;
        case 7:
            func_80805CD8_chgameselect(actor, 3);
            break;
        case 4:
            func_80806370_chgameselect(actor, param_1);
            func_80805CD8_chgameselect(actor, 0);
            break;
        default:
            func_80800478_chgameselect(actor, 1);
    }
}

void func_80805310_chgameselect(Actor *actor)
{
    ActorMarker *panel;
    s16 sound;
    panel = GAMESELECT_DATA(actor)->unk18;
    sound = D_80807DB0_chgameselect[actor->unk79_4].string_id;
    func_80802AD4_chgameselect(panel, sound, 3, 1, 0);
    func_80802D04_chgameselect(GAMESELECT_DATA(actor)->unk18, 1);
    func_808026C8_chgameselect(GAMESELECT_DATA(actor)->unk14, 2);
    GAMESELECT_DATA(actor)->unk0 = 0;
}

void func_8080537C_chgameselect(Actor *actor, s32 layout, s32 selected)
{
    s32 i;

    func_80802D40_chgameselect(GAMESELECT_DATA(actor)->unk18, D_80808424_chgameselect[layout].count,
                               D_80808424_chgameselect[layout].unk6);
    for (i = 0; i < D_80808424_chgameselect[layout].count; i++) {
        func_80802DB4_chgameselect(
            GAMESELECT_DATA(actor)->unk18, i, D_80808424_chgameselect[layout].unk1 + i, -1,
            (D_80808424_chgameselect[layout].unk3 >= 0)
                ? D_80808424_chgameselect[layout].unk3 + i
                : -1,
            D_80808424_chgameselect[layout].unk8 ? D_80808424_chgameselect[layout].unk8[i]
                                                    : 0x9D);
    }
    func_80802E38_chgameselect(GAMESELECT_DATA(actor)->unk18, D_80808424_chgameselect[layout].unk4, selected,
                               4);
    func_808026C8_chgameselect(GAMESELECT_DATA(actor)->unk14, D_80808424_chgameselect[layout].unk2);
    GAMESELECT_DATA(actor)->unk0 = layout;
}

void func_80805474_chgameselect(Actor *arg0,s32 arg1)
{
    func_8080537C_chgameselect(arg0,0x1,arg1);
}

void func_80805498_chgameselect(Actor *actor, NewOptionMenu *menu)
{
    s32 i;
    s32 player_count;

    switch (GAMESELECT_DATA(actor)->unk0) {
        case 0:
            for (i = 0; i != 3; i++) {
                _gcnewoption_entrypoint_12(menu, i, i + 0xC);
                _gcnewoption_entrypoint_31(menu, i, D_808083FC_chgameselect[i]);
                func_80805BA0_chgameselect(menu, i, 0);
            }
            _gcnewoption_entrypoint_41(
                menu, _gcstatusDll_entrypoint_10() >= 2 ? _gcstatusDll_entrypoint_10() - 2 : 0);
            break;
        case 4:
            player_count = _gcstatusDll_entrypoint_10();
            for (i = 0; i < player_count; i++) {
                func_80806218_chgameselect(menu, i, func_808062A8_chgameselect(i),
                                           0);
            }
            break;
        case 6:
            _gcnewoption_entrypoint_12(menu, 0, 0);
            _gcnewoption_entrypoint_12(menu, 1, 1);
            _gcnewoption_entrypoint_12(menu, 2, 2);
            func_80806AF4_chgameselect(menu, 4, func_80806A30_chgameselect());
            if (_gcstatusDll_entrypoint_10() < 3) {
                _gcnewoption_entrypoint_12(menu, 3, 0xC);
                func_8080401C_chgameselect(menu, 3, 0);
            } else {
                func_80806AF4_chgameselect(menu, 3, func_808068E8_chgameselect());
            }
            for (i = 0; i != 5; i++) {
                _gcnewoption_entrypoint_31(menu, i, D_8080840C_chgameselect[i]);
            }
            _gcnewoption_entrypoint_41(menu, func_80805ECC_chgameselect(actor, 2));
    }
}

void func_8080569C_chgameselect(Actor *actor, NewOptionMenu *menu)
{
    s32 player_count;
    s32 i;
    s32 buttons[6];
    f32 stick[2];
    GameSelectInputMem *input;
    u8 *player_state;

    switch (GAMESELECT_DATA(actor)->unk0) {
        case 0:
        for (i = 0; i != 3; i++) {
            func_80805BA0_chgameselect(menu, i, 1);
        }
        return;
        case 4:
        player_count = _gcstatusDll_entrypoint_10();
        input = actor_getAdditionalMem(actor, 1);
        i = 0;
        if (player_count > 0) {
            player_state = input->unk0;
            do {
                controller_copyJoystick(i, stick);
                controller_copyFaceButtons(i, buttons);

                switch (*player_state) {
                    case 1:
                    if (timer_reachedZero(&input->unk4[i])) *player_state = 0;
                    break;
                    case 0:
                    if (1 == buttons[0]) {
                        *player_state = 2;
                        _gcnewoption_entrypoint_43(menu, i, 1);
                        func_80803CC0_chgameselect();
                    } else if (stick[0] > 0.8f) {
                        func_808062EC_chgameselect(menu, i, 1);
                        *player_state = 1;
                        input->unk4[i] = 0.5f;
                    } else if (stick[0] < -0.8f) {
                        func_808062EC_chgameselect(menu, i, -1);
                        *player_state = 1;
                        input->unk4[i] = 0.5f;
                    }
                    break;
                    case 2:
                    if (1 == buttons[1]) {
                        *player_state = 0;
                        _gcnewoption_entrypoint_43(menu, i, 0);
                        func_80803CE0_chgameselect();
                    }
                }
                i++;
                player_state++;
            } while (i != player_count);
        }
        i = 0;
        if (player_count > 0) {
            player_state = input->unk0;
            do {
                if (2 != *player_state) break;
                i++;
                player_state++;
            } while (i < player_count);
        }
        if (i == player_count && func_80802F8C_chgameselect(GAMESELECT_DATA(actor)->unk18)) {
            actor->unk64_20 = 1;
        }
        return;
        case 6:
        func_808026C8_chgameselect(GAMESELECT_DATA(actor)->unkC, _gcnewoption_entrypoint_45(menu) + 0x1E);
        return;
        default:
        if (func_80015FA0(0) && func_80802F8C_chgameselect(GAMESELECT_DATA(actor)->unk18)) {
            actor->unk64_20 = 1;
        }
    }
}

s32 func_8080595C_chgameselect(Actor *actor, NewOptionMenu *menu, s32 item)
{
    s32 choice;

    switch (GAMESELECT_DATA(actor)->unk0) {
        case 0:
            if (_gcnewoption_entrypoint_19(menu, item)) {
                func_80803C60_chgameselect();
                return item + 0x23;
            }
            func_80802CC0_chgameselect(GAMESELECT_DATA(actor)->unk18);
            return -1;
        case 6:
            if (item == 3 || item == 4) {
                if (GAMESELECT_DATA(actor)->unk4 != -1) {
                    choice = _gcnewoption_entrypoint_20(menu, item);
                    if (item == 3)
                        func_808069C8_chgameselect(choice);
                    else
                        func_80806A88_chgameselect(choice);
                    GAMESELECT_DATA(actor)->unk4 = -1;
                } else {
                    if (_gcnewoption_entrypoint_19(menu, item)) {
                        func_80803C60_chgameselect();
                        return 0x1E;
                    }

                    func_80802C10_chgameselect(GAMESELECT_DATA(actor)->unk18);
                    GAMESELECT_DATA(actor)->unk4 = item;
                    return (item == 3) ? 0x1F : 0x20;
                }
            }
            func_80802CC0_chgameselect(GAMESELECT_DATA(actor)->unk18);
            func_80803C80_chgameselect();
    }
    return -1;
}

void func_80805AC0_chgameselect(Actor *actor, NewOptionMenu *menu, s32 item)
{
    s32 state;
    s32 pending;

    state = GAMESELECT_DATA(actor)->unk0;
    switch (state) {
        case 0:
            func_80802C7C_chgameselect(GAMESELECT_DATA(actor)->unk18);
            break;
        case 6:
            pending = GAMESELECT_DATA(actor)->unk4;
            if (pending != -1 && item == pending) {
                func_80802C48_chgameselect(GAMESELECT_DATA(actor)->unk18);
                func_808026C8_chgameselect(GAMESELECT_DATA(actor)->unk14, 9);
                GAMESELECT_DATA(actor)->unk4 = -1;
                if (item == 3) {
                    state = func_808068E8_chgameselect();
                } else {
                    state = func_80806A30_chgameselect();
                }
                func_80806AF4_chgameselect(menu, item, state);
            } else {
                func_80802C7C_chgameselect(GAMESELECT_DATA(actor)->unk18);
            }
    }
}

void func_80805BA0_chgameselect(NewOptionMenu *menu, s32 item, s32 flag)
{
    if (func_80803E40_chgameselect() >= (item + 2)) {
        func_8080407C_chgameselect(menu, item, flag);
        return;
    }
    func_8080401C_chgameselect(menu, item, flag);
}

void func_80805BFC_chgameselect(Actor *actor, s32 selected)
{
    s32 count;
    s32 first;
    s32 i;
    count = _gcfrontend_entrypoint_4(3);
    first = _gcfrontend_entrypoint_5(3);
    func_80802D40_chgameselect(GAMESELECT_DATA(actor)->unk18, count, 0);
    for (i = 0; i < count; i++) {
        if (_gcfrontend_entrypoint_3(first + i) != 0) {
            func_80802DB4_chgameselect(GAMESELECT_DATA(actor)->unk18, first + i, i,
                                       -1, -1, _gcfrontend_entrypoint_14(first + i));
        }
    }
    func_80802E38_chgameselect(GAMESELECT_DATA(actor)->unk18, ASSET_18E4_DIALOG_MULTIPLAYER_GAME_NAMES, selected, 0);
    func_808026C8_chgameselect(GAMESELECT_DATA(actor)->unk14, 4);
    GAMESELECT_DATA(actor)->unk0 = 2;
}

void func_80805CD8_chgameselect(Actor *actor, s32 selected)
{
    s32 has_extra;
    s32 value;
    s32 text_id;

    has_extra = 0;
    func_80806068_chgameselect(actor, 1, GAMESELECT_DATA(actor)->unk8);
    if (_gcstatusDll_entrypoint_14() == 6) {
        _gcstatusDll_entrypoint_4(1);
    }
    func_80806068_chgameselect(actor, 2, _gcstatusDll_entrypoint_14() - 1);
    value = func_80805ECC_chgameselect(actor, 2);
    if (value == 2 || value == 4) {
        has_extra = 1;
    }
    switch (value) {
        case 3:
            text_id = func_808068E8_chgameselect() + 10;
            break;
        case 4:
            text_id = func_80806A30_chgameselect() + 20;
            break;
        default:
            text_id = value + 5;
            break;
    }
    func_80802D40_chgameselect(GAMESELECT_DATA(actor)->unk18, 4, 0);
    func_80802DB4_chgameselect(GAMESELECT_DATA(actor)->unk18, 0, 0, -1, -1, D_80808404_chgameselect[0]);
    value = func_80805ECC_chgameselect(actor, 1);
    func_80802DB4_chgameselect(GAMESELECT_DATA(actor)->unk18, 1, value + 0x23, has_extra ? 0x26 : -1, -1,
                               D_80808404_chgameselect[1]);
    func_80802DB4_chgameselect(GAMESELECT_DATA(actor)->unk18, 2, text_id, -1, -1, D_80808404_chgameselect[2]);
    value = func_80805ECC_chgameselect(actor, 3);
    func_80802DB4_chgameselect(GAMESELECT_DATA(actor)->unk18, 3, value + 0x1B, has_extra ? 0x27 : -1, -1,
                               D_80808404_chgameselect[3]);
    func_80802E38_chgameselect(GAMESELECT_DATA(actor)->unk18, ASSET_18F4_DIALOG_MULTIPLAYER_OPTIONS_SUMMARY, selected, 4);
    func_808026C8_chgameselect(GAMESELECT_DATA(actor)->unk14, 6);
    GAMESELECT_DATA(actor)->unk0 = 3;
    func_80802D04_chgameselect(GAMESELECT_DATA(actor)->unk18, 1);
}

// Returns the current setting for the given kind.
s32 func_80805ECC_chgameselect(Actor *actor, s32 kind)
{
    switch (kind) {
        case 1:
            return GAMESELECT_DATA(actor)->unk8;
        case 2:
            return _gcstatusDll_entrypoint_14() - 1;
        case 3:
            return _gcstatusDll_entrypoint_19() - 2;
        default:
            return 0;
    }
}

void func_80805F30_chgameselect(volatile Actor *unused, s32 choice)
{
    switch (choice) {
        case 0:
            _gcstatusDll_entrypoint_8(0xA);
            _gcstatusDll_entrypoint_7(0);
            return;
        case 1:
            _gcstatusDll_entrypoint_8(0x14);
            _gcstatusDll_entrypoint_7(0);
            return;
        case 2:
            _gcstatusDll_entrypoint_8(0);
            _gcstatusDll_entrypoint_7(2);
            return;
        case 3:
            _gcstatusDll_entrypoint_8(0);
            _gcstatusDll_entrypoint_7(5);
            return;
    }
}

void func_80805FCC_chgameselect(Actor *unused, s32 choice)
{
    switch (choice) {
        case 0:
            _gcstatusDll_entrypoint_8(0xF);
            _gcstatusDll_entrypoint_7(0);
            return;
        case 1:
            _gcstatusDll_entrypoint_8(0x1E);
            _gcstatusDll_entrypoint_7(0);
            return;
        case 2:
            _gcstatusDll_entrypoint_8(0);
            _gcstatusDll_entrypoint_7(5);
            return;
        case 3:
            _gcstatusDll_entrypoint_8(0);
            _gcstatusDll_entrypoint_7(0xA);
    }
}

// Applies a setting value for the given kind.
void func_80806068_chgameselect(Actor *actor, s32 kind, s32 value)
{
    switch (kind) {
        case 1:
            GAMESELECT_DATA(actor)->unk8 = value;
            switch (value) {
                case 0:
                    _gcstatusDll_entrypoint_8(10);
                    _gcstatusDll_entrypoint_7(0);
                    return;
                case 1:
                    _gcstatusDll_entrypoint_8(20);
                    _gcstatusDll_entrypoint_7(0);
                    return;
                case 2:
                    _gcstatusDll_entrypoint_8(0);
                    _gcstatusDll_entrypoint_7(5);
                    return;
                case 3:
                    _gcstatusDll_entrypoint_8(0);
                    _gcstatusDll_entrypoint_7(10);
            }
            break;
        case 2:
            _gcstatusDll_entrypoint_4(value + 1);
            switch (value) {
                case 2:
                case 4:
                    func_80806068_chgameselect(actor, 1, 2);
                    _gcstatusDll_entrypoint_9(0);
                    return;
                case 3:
                default:
                    if (!_gcstatusDll_entrypoint_19())
                        _gcstatusDll_entrypoint_9(2);
                    return;
            }
        case 3:
            _gcstatusDll_entrypoint_9(value + 2);
    }
}

void func_808061A8_chgameselect(Actor *actor)
{
    func_80802AD4_chgameselect(GAMESELECT_DATA(actor)->unk18, ASSET_18EF_DIALOG_MULTIPLAYER_CHARACTER_NAMES,
                               _gcstatusDll_entrypoint_10(), 0, 0);
    func_80802D04_chgameselect(GAMESELECT_DATA(actor)->unk18, 1);
    func_808026C8_chgameselect(GAMESELECT_DATA(actor)->unk14, 7);
    GAMESELECT_DATA(actor)->unk0 = 4;
    actor_reallocAdditionalMem(actor, 1, 0x14);
}

void func_80806218_chgameselect(NewOptionMenu *menu, s32 row, s32 choice, s32 refresh)
{
    _gcnewoption_entrypoint_24(menu, row, choice);
    _gcnewoption_entrypoint_12(menu, row, (s16) (row * 10 + choice));
    _gcnewoption_entrypoint_31(menu, row, D_8080841C_chgameselect[choice]);
    if (refresh)
        _gczoomboxdata_entrypoint_0(D_8080841C_chgameselect[choice]);
}

s32 func_808062A8_chgameselect(s32 player)
{
    return _gcstatusDll_entrypoint_13(player) - 1;
}

void func_808062CC_chgameselect(s32 arg0, s32 arg1)
{
    _gcstatusDll_entrypoint_3(arg0, arg1 + 1);
}

// Steps a row's choice by delta within 0..4, skipping choice 2 while it is locked.
void func_808062EC_chgameselect(NewOptionMenu *menu, s32 row, s32 delta)
{
    s32 choice;
    s32 unlocked;
    choice = _gcnewoption_entrypoint_20(menu, row) + delta;
    if (choice == 2) {
        unlocked = flag_getValue(GFLAG_C0B_JINJO_IN_MULTIPLAYER);
        if (!unlocked) {
            choice += delta;
        }
    }
    if (choice >= 5) {
        choice = 0;
    } else if (choice < 0) {
        choice = 4;
    }
    func_80806218_chgameselect(menu, row, choice, 1);
}

void func_80806370_chgameselect(Actor *actor, NewOptionMenu *menu)
{
    s32 player_count;
    s32 i;

    player_count = _gcstatusDll_entrypoint_10();
    i = 0;
    actor->unk64_20 = 0;
    if (player_count > 0) {
        do {
            func_808062CC_chgameselect(i, _gcnewoption_entrypoint_20(menu, i));
            i += 1;
        } while (i < player_count);
    }
    func_80802BE8_chgameselect(GAMESELECT_DATA(actor)->unk18);
    actor_reallocAdditionalMem(actor, 1, 0);
}

void func_80806408_chgameselect(Actor *actor)
{
    s32 first;
    s32 unk_0;
    s32 count;
    s32 i;

    count = _gcfrontend_entrypoint_4(3);
    first = _gcfrontend_entrypoint_5(3);
    func_808031F4_chgameselect(GAMESELECT_DATA(actor)->unk18, count);
    for (i = 0; i < count; i++) {
        if (_gcfrontend_entrypoint_3(first + i) != 0) {
            unk_0 = func_800AA274(first + i);
            func_80803248_chgameselect(GAMESELECT_DATA(actor)->unk18, first + i, i,
                                       unk_0, _gcfrontend_entrypoint_14(first + i));
        }
    }
    func_808032CC_chgameselect(GAMESELECT_DATA(actor)->unk18, ASSET_18E4_DIALOG_MULTIPLAYER_GAME_NAMES, 0, 0);
    func_808026C8_chgameselect(GAMESELECT_DATA(actor)->unk14, 5);
    GAMESELECT_DATA(actor)->unk0 = 8;
}

void func_808064E8_chgameselect(Actor *unused_0, NewOptionMenu *unused_1, s32 entry, s32 kind)
{
    if (kind != 0xFC) {
        if ((kind != 0xFD) && (kind == 0xFE)) {
            func_800AA054(entry);
        }
    } else {
        func_800AA074();
    }
}

void func_80806540_chgameselect(Actor *actor)
{
    s32 count;
    s32 first;
    s32 cur;
    s32 i;

    func_800AA074();
    count = _gcfrontend_entrypoint_4(3);
    first = _gcfrontend_entrypoint_5(3);
    i = 0;
    if (count > 0) {
        cur = first;
        do {
            if (_gcfrontend_entrypoint_3(cur) != 0) {
                func_800AA054(cur);
            }
            i += 1;
            cur += 1;
        } while (i != count);
    }
    func_80806744_chgameselect(actor);
}

void func_808065C0_chgameselect(Actor *param_0)
{
    func_80803D00_chgameselect(7, 1);
    actor_queueSpawnCall(param_0, 0x4B6);
}

void func_808065F4_chgameselect(Actor *actor)
{
    s32 unk_0;
    s32 outcome;
    func_80802640_chgameselect(GAMESELECT_DATA(actor)->unk14,
                               D_80807DB0_chgameselect[actor->unk79_4].string_id, 0);
    if (func_800AA240()) {
        unk_0 = func_800AA0D0();
        if (unk_0 == 1) {
            outcome = 0;
            func_800AA074();
        } else if (func_808066CC_chgameselect() == unk_0) {
            outcome = 2;
            func_800AA074();
        } else
            outcome = 1;
        func_800AA00C();
        func_80805474_chgameselect(actor, outcome);
        func_80803D00_chgameselect(4, 1);
    } else
        func_80806744_chgameselect(actor);
}

s32 func_808066CC_chgameselect(void)
{
    s32 i;
    s32 active;
    s32 count;
    s32 first;
    active = 0;
    count = _gcfrontend_entrypoint_4(3);
    first = _gcfrontend_entrypoint_5(3);
    for (i = 0; i < count; i++) {
        if (_gcfrontend_entrypoint_3(first + i) != 0) {
            active += 1;
        }
    }
    return active;
}

void func_80806744_chgameselect(Actor *actor)
{
    s32 unk_0;
    s32 unk_1;

    unk_0 = func_800AA0C4() + 1;
    B_80808550_chgameselect[0].a = ASSET_18F2_DIALOG_MULTIPLAYER_NEXT_GAME;
    if (func_800AA0D0() == (unk_0 + 1)) {
        B_80808550_chgameselect[0].b = 0x27;
    } else {
        B_80808550_chgameselect[0].b = unk_0;
    }
    B_80808550_chgameselect[1].a = ASSET_18E4_DIALOG_MULTIPLAYER_GAME_NAMES;
    unk_1 = func_800AA120();
    B_80808550_chgameselect[1].b = unk_1 - _gcfrontend_entrypoint_5(3);
    func_80803F90_chgameselect(actor->unk50p, 2, B_80808550_chgameselect);
    string_concatChar(actor->unk50p, 0x21);
    func_80802730_chgameselect(GAMESELECT_DATA(actor)->unk14,
                               actor->unk50p);
    GAMESELECT_DATA(actor)->unk0 = 9;
}

void func_80806800_chgameselect(Actor *actor, s32 *param_1)
{
    if (GAMESELECT_DATA(actor)->unk0 == 9) {
        func_80803B84_chgameselect(actor);
    }
}

void func_80806834_chgameselect(Actor *actor)
{

    func_80802AD4_chgameselect(GAMESELECT_DATA(actor)->unk18, ASSET_18F0_DIALOG_MULTIPLAYER_GAME_TYPES, 5, 1, 4);
    func_80802D04_chgameselect(GAMESELECT_DATA(actor)->unk18, 1);
    func_808026C8_chgameselect(GAMESELECT_DATA(actor)->unk14, 9);
    func_80802640_chgameselect(GAMESELECT_DATA(actor)->unkC, ASSET_18F0_DIALOG_MULTIPLAYER_GAME_TYPES, 0);
    GAMESELECT_DATA(actor)->unk0 = 6;
    GAMESELECT_DATA(actor)->unk4 = -1;
}

void func_808068AC_chgameselect(Actor *actor, NewOptionMenu *param_1)
{
    ActorMarker *unk_0;
    unk_0 = GAMESELECT_DATA(actor)->unk18;
    func_80802BE8_chgameselect(unk_0);
    func_80802640_chgameselect(GAMESELECT_DATA(actor)->unkC, 0, 0);
}

s32 func_808068E8_chgameselect(void)
{
    s32 i;
    s32 count;
    s32 status;
    s32 limit;
    s32 mask;

    mask = 0;
    count = _gcstatusDll_entrypoint_10();
    limit = func_80806AA8_chgameselect();
    for (i = 0; i < count; i++) {
        status = _gcstatusDll_entrypoint_16(i);
        if (status < 4) {
            break;
        }
        if (status == 4) {
            mask |= 1 << i;
        }
    }
    if (i < count) {
        _gcstatusDll_entrypoint_6(0, 4);
        _gcstatusDll_entrypoint_6(1, 5);
        _gcstatusDll_entrypoint_6(2, 5);
        _gcstatusDll_entrypoint_6(3, 5);
        mask = 1;
    }
    if (mask <= 0) {
        mask = 1;
    } else if (limit < mask) {
        mask = limit;
    }
    return mask - 1;
}

void func_808069C8_chgameselect(s32 selection)
{
    s32 i;
    s32 status;

    for (i = 0; i < 4; i++) {
        status = ((1 << i) & (selection + 1)) ? 4 : 5;
        _gcstatusDll_entrypoint_6(i, status);
    }
}

int func_80806A30_chgameselect(void)
{
    s32 index;
    index = _gcstatusDll_entrypoint_15();
    if (index < 0) {
        index = 0;
    } else {
        if (_gcstatusDll_entrypoint_10() <= index) {
            index = _gcstatusDll_entrypoint_10() - 1;
        }
    }
    return index;
}

void func_80806A88_chgameselect(s32 value)
{
    _gcstatusDll_entrypoint_5(value);
}

s32 func_80806AA8_chgameselect(void)
{
    s32 status;
    status = _gcstatusDll_entrypoint_10();
    return (1 << (status + 0x1F)) - 1;
}

s32 func_80806AD4_chgameselect(void)
{
    return _gcstatusDll_entrypoint_10();
}

void func_80806AF4_chgameselect(NewOptionMenu *param_0, s32 param_1, s32 param_2)
{
    s32 offset;

    offset = param_1 == 3 ? 5 : 15;
    _gcnewoption_entrypoint_24(param_0, param_1, param_2);
    _gcnewoption_entrypoint_12(param_0, param_1, (s16) (offset + param_2));
}

void func_80806B5C_chgameselect(Actor *param_0, NewOptionMenu *param_1, s32 param_2)
{
    s32 next;
    s32 count;
    next = _gcnewoption_entrypoint_20(param_1, param_2) + 1;
    if (param_2 == 3) {
        count = func_80806AA8_chgameselect();
    } else {
        count = func_80806AD4_chgameselect();
    }
    if (next >= count) {
        next = 0;
    }
    func_80806AF4_chgameselect(param_1, param_2, next);
}

void func_80806BD4_chgameselect(Actor *param_0, NewOptionMenu *param_1, s32 param_2)
{
    s32 prev;
    s32 count;
    prev = _gcnewoption_entrypoint_20(param_1, param_2) - 1;
    if (param_2 == 3) {
        count = func_80806AA8_chgameselect();
    } else {
        count = func_80806AD4_chgameselect();
    }
    if (prev < 0) {
        prev = count - 1;
    }
    func_80806AF4_chgameselect(param_1, param_2, prev);
}

ActorData* chgameselect_entrypoint_6(void)
{
    return &D_808084B4_chgameselect;
}
// Creates one zoombox per player for the multiplayer scoreboard.
void func_80806C54_chgameselect(Actor *actor)
{
    GameSelectScores *data;
    s32 i;
    data = actor_getAdditionalMem(actor, 0);
    actor->unk6C_0 = _gcstatusDll_entrypoint_10();
    for (i = 0; i < actor->unk6C_0; i++) {
        data->unk0[i] = _gczoombox_entrypoint_5(i * 38 + 66, ZOOMBOX_SPRITE_0C_BANJO, 2, 0, 0);
        _gczoombox_entrypoint_26(data->unk0[i], 65, 0.8f, 1.0f, 0);
        timed_sendDelayElapsed(i * 0.1f, actor->unk0, i);
        data->unk10[i] = heap_alloc(0x100);
    }
    data->unk20 = heap_alloc(0x100);
    data->unk26 = 0;
    data->unk24 = data->unk26;
    func_808073AC_chgameselect(actor);
}

void func_80806D98_chgameselect(Actor *this)
{
    u32 i;
    GameSelectScores *list;

    list = actor_getAdditionalMem(this, 0);
    for (i = 0; i < this->unk6C_0; i++) {
        _gczoombox_entrypoint_4(list->unk0[i]);
    }
    switch (this->unk70_10) {
        case 1:
            if (func_80807790_chgameselect(this, 3)) {
                func_80803CA0_chgameselect();
                func_808075D0_chgameselect(this, 2);
            }
            break;
        case 2:
            func_80807824_chgameselect(this);
            if (timer_reachedZero(&this->unk58) || controller_getHeldFrames(0, 0)) {
                func_808075D0_chgameselect(this, (func_800AA0D0() >= 2) ? 3 : 6);
            }
            break;
        case 3:
            if (func_80807790_chgameselect(this, 4)) {
                func_808075D0_chgameselect(this, 4);
            }
            break;
        case 4:
            if (func_80807790_chgameselect(this, 3)) {
                func_808075D0_chgameselect(this, this->unk64_20 ? 5 : 2);
            }
            break;
        case 5:
            func_80807824_chgameselect(this);
            if (timer_reachedZero(&this->unk58) || controller_getHeldFrames(0, 0) == 1) {
                func_808075D0_chgameselect(this, 6);
            } else if (controller_getHeldFrames(0, 1) == 1) {
                func_808075D0_chgameselect(this, 3);
            }
            break;
        case 6:
            if (func_80807790_chgameselect(this, 6)) {
                event_sendToActorByMarker(this->unk3C, EVENT_23_UNKNOWN, 0);
                actor_mark_delete(this);
            }
    }
}

void func_80806FAC_chgameselect(Actor *actor, GraphicsBuffers *param_1)
{
    GameSelectScores *boxes;
    s32 i;

    boxes = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < actor->unk6C_0; i++) {
        _gczoombox_entrypoint_2(boxes->unk0[i], param_1);
    }
}

// Destroys the zoomboxes and frees their buffers.
void func_80807030_chgameselect(Actor *actor)
{
    s32 i;
    GameSelectScores *data;

    data = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < 4; i++) {
        if (data->unk0[i]) {
            _gczoombox_entrypoint_0(data->unk0[i]);
        }
        if (data->unk10[i]) {
            heap_free(data->unk10[i]);
        }
    }
    if (data->unk20) {
        heap_free(data->unk20);
    }
}

s32 func_808070C0_chgameselect(Actor *actor, s32 msg, s32 index)
{
    GameSelectScores *boxes;
    switch (msg) {
        case EVENT_22_DELAY_ELAPSED:
            boxes = actor_getAdditionalMem(actor, 0);
            _gczoombox_entrypoint_18(boxes->unk0[index]);
            _gczoombox_entrypoint_16(boxes->unk0[index]);
            _gczoombox_entrypoint_9(boxes->unk0[index]);
            _gczoombox_entrypoint_11(boxes->unk0[index]);
            break;
        default:
            return 0;
    }
    return 1;
}

// Ranks the players by score and updates their zoombox texts.
void func_8080714C_chgameselect(Actor *actor, s16 (*get_score)(s32), s32 param_2, s32 param_3,
                                s32 param_4, s32 param_5, s32 param_6)
{
    s32 i;
    GameSelectScores *data;
    s32 scores[4];
    s32 ids[4];

    data = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < actor->unk6C_0; i++) {
        scores[i] = get_score(i);
        ids[i] = i + 1;
    }
    if (param_6 || !func_800AA194()) {
        _sumultiscore_entrypoint_0(scores, ids, actor->unk6C_0);
    } else {
        _sumultiscore_entrypoint_1(scores, ids, actor->unk6C_0);
    }
    for (i = 0; i < actor->unk6C_0; i++) {
        B_80808560_chgameselect[0] = ids[i];
        B_80808560_chgameselect[1] = scores[i];
        B_80808560_chgameselect[2] = (i > 0 && scores[i] == scores[i - 1])
                                           ? B_80808560_chgameselect[2]
                                           : 4 - i;
        if (scores[i] == scores[0]) {
            data->unk24 = i + 1;
        }
        if (param_5 && !actor->unk64_19) {
            func_800AA220(ids[i] - 1, B_80808560_chgameselect[2]);
        }
        func_80803E94_chgameselect(data->unk10[i], ASSET_18F3_DIALOG_GAME_FILE_AND_STANDINGS_TEXT,
                                   (B_80808560_chgameselect[param_2] == 1) ? param_4
                                                                                      : param_3,
                                   3, B_80808560_chgameselect);
        _gczoombox_entrypoint_8(data->unk0[i], data->unk10[i]);
        _gczoombox_entrypoint_27(data->unk0[i], D_808084FC_chgameselect);
    }
    if (param_5) {
        actor->unk64_19 = 1;
    }
}

void func_808073AC_chgameselect(Actor *actor)
{
    ActorMarker *unk_0;
    GameSelectScores *data;
    s32 unk_1;

    unk_0 = GAMESELECT_DATA(actorList_getFromMarker(actor->unk3C))->unk14;
    data = actor_getAdditionalMem(actor, 0);
    if (func_800AA0D0() == 1) {
        func_8080714C_chgameselect(actor, func_800AA180, 1, 0x1E, 0x1F, 0, 0);
    } else {
        func_8080714C_chgameselect(actor, func_800AA180, 2, 0x20, 0x21, 1, 0);
    }
    B_80808570_chgameselect[0].a = ASSET_18E4_DIALOG_MULTIPLAYER_GAME_NAMES;
    unk_1 = func_800AA148();
    B_80808570_chgameselect[0].b = unk_1 - _gcfrontend_entrypoint_5(3);
    B_80808570_chgameselect[1].a = ASSET_18F3_DIALOG_GAME_FILE_AND_STANDINGS_TEXT;
    B_80808570_chgameselect[1].b = 0x14;
    func_80803F90_chgameselect(data->unk20, 2, B_80808570_chgameselect);
    func_80802730_chgameselect(unk_0, data->unk20);
    actor->unk64_20 = 0;
}

void func_808074C8_chgameselect(Actor *actor)
{
    ActorMarker *unk_0;
    GameSelectScores *data;

    unk_0 = GAMESELECT_DATA(actorList_getFromMarker(actor->unk3C))->unk14;
    func_8080714C_chgameselect(actor, func_800AA16C, 1, 0x1E, 0x1F, 0, 1);
    if (func_800AA240()) {
        func_80802640_chgameselect(unk_0, ASSET_18F3_DIALOG_GAME_FILE_AND_STANDINGS_TEXT, 0);
        func_808026C8_chgameselect(unk_0, 0x16);
    } else {
        data = actor_getAdditionalMem(actor, 0);
        B_80808588_chgameselect[0] = func_800AA0C4() + 1;
        B_80808588_chgameselect[1] = func_800AA0D0();
        func_80803E94_chgameselect(data->unk20, ASSET_18F3_DIALOG_GAME_FILE_AND_STANDINGS_TEXT, 0x15, 2,
                                   B_80808588_chgameselect);
        func_80802640_chgameselect(unk_0, 0, 0);
        func_80802730_chgameselect(unk_0, data->unk20);
    }
    actor->unk64_20 = 1;
}

void func_808075D0_chgameselect(Actor *actor, s32 state)
{
    s32 *unk_0;
    GameSelectScores *boxes;
    u32 i;
    boxes = actor_getAdditionalMem(actor, 0);
    switch (state) {
        case 5:
            if (func_800AA240() && !boxes->unk26) {
                func_80803CA0_chgameselect();
                boxes->unk26 = 1;
            }
        case 2:
            actor->unk58 = 7.5f;
            break;
        case 3:
            for (i = 0; i < actor->unk6C_0; i++) {
                _gczoombox_entrypoint_17(boxes->unk0[i]);
                _gczoombox_entrypoint_12(boxes->unk0[i]);
            }
            if (actor->unk70_10 == 2)
                func_808074C8_chgameselect(actor);
            else if (actor->unk70_10 == 5)
                func_808073AC_chgameselect(actor);
            break;
        case 4:
            for (i = 0; i < actor->unk6C_0; i++) {
                _gczoombox_entrypoint_18(boxes->unk0[i]);
                _gczoombox_entrypoint_11(boxes->unk0[i]);
            }
            break;
        case 6:
            for (i = 0; i < actor->unk6C_0; i++)
                _gczoombox_entrypoint_34(boxes->unk0[i]);
    }
    func_80101FDC(actor, state);
}

int func_80807790_chgameselect(Actor *actor, s32 state)
{
    ZoomBox **boxes;
    u32 i;
    boxes = actor_getAdditionalMem(actor, 0);
    // Matching: self-assignment is needed for the match.
    for (i = 0; i < actor->unk6C_0; i++) {
        if (_gczoombox_entrypoint_3(boxes[i]) != state) {
            return 0;
        }
    }
    return 1;
}

// Pulses the tint of the zoomboxes.
void func_80807824_chgameselect(Actor *actor)
{
    s16 brightness;
    GameSelectScores *boxes;
    s32 phase;
    s32 wave;
    s32 i;

    boxes = actor_getAdditionalMem(actor, 0);
    phase = (globalTimer_getTime() << 5) & 0x1FF;
    wave = phase;
    if (phase >= 0x100) {
        wave = 0x200 - phase;
    }
    brightness = (wave / 2) + 0x7F;
    B_80808590_chgameselect[2] = brightness;
    B_80808590_chgameselect[1] = brightness;
    B_80808590_chgameselect[0] = brightness;
    for (i = 0; i < boxes->unk24; i++) {
        _gczoombox_entrypoint_27(boxes->unk0[i], B_80808590_chgameselect);
    }
}


ActorData* chgameselect_entrypoint_7(void)
{
    return &D_80808504_chgameselect;
}

void func_808078F0_chgameselect(Actor* arg0)
{
    arg0->unk6C_0 = 0;
}


// Interpolates the camera between the stored start and target poses.
void func_80807900_chgameselect(Actor *actor)
{
    f32 pos[3];
    f32 rot[3];

    if (actor->unk70_10 == 2) {
        GAMESELECTACTOR_DATA(actor)->unk1C += GAMESELECTACTOR_DATA(actor)->unkC * time_getDelta();
        if (GAMESELECTACTOR_DATA(actor)->unk1C >= 1.0f) {
            GAMESELECTACTOR_DATA(actor)->unk1C = 1.0f;
            func_80101FDC(actor, 1);
        }
        ml_vec3f_interpolate(pos, actor->position, GAMESELECTACTOR_DATA(actor)->unk0,
                      GAMESELECTACTOR_DATA(actor)->unk1C);
        func_800F16AC(rot, actor->rotation, GAMESELECTACTOR_DATA(actor)->unk10,
                      GAMESELECTACTOR_DATA(actor)->unk1C);
        viewport_setPositionAndRotation(pos, rot);
        event_sendToActorsOfType(PROP_4AB_GAME_SELECT_CURSOR, EVENT_23_UNKNOWN, 0);
    }
}

void func_808079C8_chgameselect(Actor *arg0)
{
}
s32 func_808079D0_chgameselect(Actor *actor, s32 msg, s32 args)
{
    if (msg == EVENT_21_UNKNOWN) {
        func_80807A10_chgameselect(actor, ((s16 *) &args)[1], ((s16 *) &args)[0]);
    } else {
        return 0;
    }
    return 1;
}

// Starts a camera move towards a camera-database node.
void func_80807A10_chgameselect(Actor *param_0, s32 node, s32 mode)
{
    f32 dist;
    f32 pos[3];
    f32 rot[3];

    viewport_getPositionAndRotation(param_0->position, param_0->rotation);
    func_800A5800(node);
    _cadbfunc_entrypoint_0(GAMESELECTACTOR_DATA(param_0)->unk0);
    _cadbfunc_entrypoint_2(GAMESELECTACTOR_DATA(param_0)->unk10);
    dist = ml_vec3f_distance(param_0->position, GAMESELECTACTOR_DATA(param_0)->unk0);
    switch (mode) {
        case 0:
            GAMESELECTACTOR_DATA(param_0)->unk1C = 1.0f;
            param_0->unk6C_0 = node;
            param_0->unk64_20 = 0;
            // Matching: int literal, not 1.0f, is needed for the match.
            GAMESELECTACTOR_DATA(param_0)->unkC = 1;
            break;
        case 1:
            GAMESELECTACTOR_DATA(param_0)->unk1C = 0.0f;
            param_0->unk6C_0 = node;
            param_0->unk64_20 = 0;
            GAMESELECTACTOR_DATA(param_0)->unkC = 1.0f;
            break;
        case 2:
            func_800A5800(param_0->unk6C_0);
            _cadbfunc_entrypoint_0(pos);
            _cadbfunc_entrypoint_2(rot);
            ml_vec3f_interpolate(GAMESELECTACTOR_DATA(param_0)->unk0, pos, GAMESELECTACTOR_DATA(param_0)->unk0, 0.3f);
            func_800F16AC(GAMESELECTACTOR_DATA(param_0)->unk10, rot, GAMESELECTACTOR_DATA(param_0)->unk10, 0.3f);
            GAMESELECTACTOR_DATA(param_0)->unk1C = 0.0f;
            if (param_0->unk64_20) {
                dist = ml_vec3f_distance(param_0->position, GAMESELECTACTOR_DATA(param_0)->unk0);
                GAMESELECTACTOR_DATA(param_0)->unkC = 320.0f / dist;
            } else {
                GAMESELECTACTOR_DATA(param_0)->unkC = 1.6666666f;
            }
            param_0->unk64_20 = 1;
            break;
        case 3:
            GAMESELECTACTOR_DATA(param_0)->unk1C = 0.0f;
            param_0->unk6C_0 = node;
            GAMESELECTACTOR_DATA(param_0)->unkC = 1.6666666f;
            param_0->unk64_20 = 0;
    }
    if (dist < 0.01f) {
        func_80101FDC(param_0, 1);
    } else {
        func_80101FDC(param_0, 2);
    }
}
