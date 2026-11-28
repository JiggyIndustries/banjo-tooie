#include "ch/friendlystonehead.h"

void func_80800238_chfriendlystonehead(Actor* this);
void func_80800284_chfriendlystonehead(Actor* this);
void func_808002BC_chfriendlystonehead(Actor* this);
void func_80800328_chfriendlystonehead(Actor* this);
void func_80800444_chfriendlystonehead(Actor* this);
s32 func_80800540_chfriendlystonehead(Actor* this);
void func_808006C4_chfriendlystonehead(Actor* this, s32 textId, s32 arg2);

// Fields of D_80800998_chfriendlystonehead that the match needs as linker symbols (undefined_syms.us.txt).
#ifdef NON_MATCHING
#define D_8080099C_chfriendlystonehead (D_80800998_chfriendlystonehead.unk4)
#define D_8080099E_chfriendlystonehead (D_80800998_chfriendlystonehead.unk6)
#define D_808009A4_chfriendlystonehead (D_80800998_chfriendlystonehead.unkC)
#else
extern u16 D_8080099C_chfriendlystonehead;
extern u16 D_8080099E_chfriendlystonehead;
extern u16 D_808009A4_chfriendlystonehead;
#endif

void func_80800830_chfriendlystonehead(Actor *actor, s16 text_id);
void func_80800020_chfriendlystonehead(Actor* this);
void func_80800160_chfriendlystonehead(Actor* this, GraphicsBuffers *gfx);
void func_80800000_chfriendlystonehead(Actor* this);
s32 func_808001A8_chfriendlystonehead(Actor* this, s32 msg, s32 arg2);

subaddiedialog_UnkStruct1 D_808008C0_chfriendlystonehead[4] = {{128, 3865, 1, 0}, {128, 3866, 2, 0}, {1, 3867, 3, 0}, {0x1000, 3930, 3, 0}};
subaddiedialog_UnkStruct1 D_808008E0_chfriendlystonehead[5] = {
    {513, 4729, 2, 0},
    {0x400, 4831, 2, 0},
    {0x1000, 4832, 2, 0},
    {128, 4727, 1, 0},
    {128, 4728, 2, 0},
};
FriendlyStoneheadText D_80800908_chfriendlystonehead[4] = {{0xF0F, 0xF30}, {0xF11, 0xF10}, {0xF13, 0xF12}, {0xF15, 0xF14}};
ActorAnimation D_80800918_chfriendlystonehead[7] = {
    {0.0f, 0, 0},
    {1.5f, 122, 68},
    {1.5f, 122, 2},
    {4.0f, 123, 1},
    {4.0f, 123, 1},
    {1.3f, 124, 2},
    {4.0f, 123, 1},
};
s16 D_80800950_chfriendlystonehead[6] = {19, 1602, 13, 192, 217, 0};
s16 D_8080095C_chfriendlystonehead[6] = {19, 1602, 13, 166, 192, 0};
f32 D_80800968_chfriendlystonehead[4] = {1.6e+02f, 1e+02f, 1e+02f, 4e+01f};
subaddiedialog_UnkStruct2 D_80800978_chfriendlystonehead = {FLAG_064_DIALOG_MT_MAYAN_KICKBALL_STONY, 0, 300, 53, 0, 14, 0, 0, 4};
subaddiedialog_UnkStruct2 D_80800988_chfriendlystonehead = {FLAG_36E_DIALOG_HFP_COLOSSEUM_KICKBALL_STONY, 0, 300, 53, 0, 14, 0, 0, 4};
subaddiedialog_UnkStruct0 D_80800998_chfriendlystonehead = {0, 300, 0, 0, 0x80, 0, 0, 53, 0, 14, 0x40, 0, 4};
ActorData D_808009B4_chfriendlystonehead = {348, 276, 0x676, 1, D_80800918_chfriendlystonehead, func_80800020_chfriendlystonehead,
    func_80105834, func_80800160_chfriendlystonehead, 0x3E8, 0, 1.2f, 0, 0, {{16384,
    0}}, NULL, NULL, 0, 0, func_80800000_chfriendlystonehead, actor_new, {{-32256,
    9302}}, func_808001A8_chfriendlystonehead, NULL};

void func_80800000_chfriendlystonehead(Actor* this)
{
    func_80102424(this, 1);
}

void func_80800020_chfriendlystonehead(Actor* this)
{
    func_8010C820(this, 0xA0, 0x50);
    switch (this->unk70_10) {
        case 1:
            func_80800238_chfriendlystonehead(this);
            break;

        case 2:
            _subaddieaudioquick_entrypoint_3(this, this->position, D_80800950_chfriendlystonehead, 0.2f);
            func_80800284_chfriendlystonehead(this);
            func_808002BC_chfriendlystonehead(this);
            if (func_80101DDC(this)) {
                func_80102424(this, 3);
            }
            break;

        case 3:
            func_80800284_chfriendlystonehead(this);
            func_808002BC_chfriendlystonehead(this);
            func_80800540_chfriendlystonehead(this);
            break;

        case 4:
            func_808002BC_chfriendlystonehead(this);
            break;

        case 5:
            _subaddieaudioquick_entrypoint_3(this, this->position, D_8080095C_chfriendlystonehead, 0.15f);
            func_80800238_chfriendlystonehead(this);
            if (func_80101DDC(this)) {
                func_80102424(this, 1);
                this->unk0->unk28_13 = FALSE;
            }
            break;

        case 6:
            func_808002BC_chfriendlystonehead(this);
            break;
    }
}

void func_80800160_chfriendlystonehead(Actor* this, GraphicsBuffers *gfx)
{
    modelRender_setAppendageVisibility(3, this->unk0->unk28_13);
    actor_draw(this, gfx);
}

s32 func_808001A8_chfriendlystonehead(Actor* this, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x2E:
            func_80102424(this, 3);
            break;

        case 0x2F:
            func_808006C4_chfriendlystonehead(this, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case 0x52:
            _gcdialogcamera_entrypoint_3(D_80800968_chfriendlystonehead, this->scale);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800238_chfriendlystonehead(Actor* this)
{
    if (func_8010C9B0(this->position, 500)) {
        func_80102424(this, 2);
        this->unk0->unk28_13 = TRUE;
    }
}

void func_80800284_chfriendlystonehead(Actor* this)
{
    if (!func_8010C9B0(this->position, 500)) {
        func_80102424(this, 5);
    }
}

void func_808002BC_chfriendlystonehead(Actor* this)
{
    this->unk54 = func_8010CD28(this);
    func_80102BF8(this, 0.1f, 4.0f, 120.0f);
}

void func_808002F8_chfriendlystonehead(void)
{
    flag_setValueFalse(FLAG_425_DIALOG_MT_MAYAN_KICKBALL_COACH_1);
    flag_setValueFalse(FLAG_426_DIALOG_MT_MAYAN_KICKBALL_COACH_2);
    flag_setValueFalse(FLAG_427_DIALOG_MT_MAYAN_KICKBALL_COACH_3);
}

void func_80800328_chfriendlystonehead(Actor* this)
{
    s32 done;

    done = flag_getValue(FLAG3_9CB_MT_MAYAN_KICKBALL_ROUND_WON) && flag_getValue(FLAG_05F_MT_MAYAN_KICKBALL_SEMIFINAL_WON);
    if (done && !collectable_isSpawned(JIGGY_3_MT_MAYAN_KICKBALL, TYPE_1_JIGGY)) {
        func_80800830_chfriendlystonehead(this, 0xF20);
        _capod_entrypoint_13(this->unk0, NULL, 1, 0x2010);
    } else if (flag_getAndSetValue(FLAG3_9CA_UNKNOWN, 0)) {
        func_80800830_chfriendlystonehead(this, 0xF22);
    } else if (flag_getAndSetValue(FLAG3_9CB_MT_MAYAN_KICKBALL_ROUND_WON, 0)) {
        func_808002F8_chfriendlystonehead();
        if (!flag_getValue(FLAG_05E_MT_MAYAN_KICKBALL_QUARTERFINAL_WON)) {
            func_80800830_chfriendlystonehead(this, 0xF1E);
        } else if (!flag_getValue(FLAG_05F_MT_MAYAN_KICKBALL_SEMIFINAL_WON)) {
            func_80800830_chfriendlystonehead(this, 0xF1F);
        }
    } else {
        _subaddiedialog_entrypoint_8(this, this->position, &D_80800978_chfriendlystonehead, D_808008C0_chfriendlystonehead, 4);
    }
}

void func_80800444_chfriendlystonehead(Actor* this)
{
    s32 done;

    done = flag_getValue(FLAG3_A17_HFP_COLOSSEUM_KICKBALL_ROUND_WON) && flag_getValue(FLAG_369_HFP_COLOSSEUM_KICKBALL_SEMIFINAL_WON);
    if (done && !collectable_isSpawned(JIGGY_44_HFP_COLOSSEUM_KICKBALL, TYPE_1_JIGGY)) {
        func_80800830_chfriendlystonehead(this, 0x127E);
    } else if (flag_getAndSetValue(FLAG3_A16_UNKNOWN, 0)) {
        func_80800830_chfriendlystonehead(this, 0x1280);
    } else if (flag_getAndSetValue(FLAG3_A17_HFP_COLOSSEUM_KICKBALL_ROUND_WON, 0)) {
        if (!flag_getValue(FLAG_368_HFP_COLOSSEUM_KICKBALL_QUARTERFINAL_WON)) {
            func_80800830_chfriendlystonehead(this, 0x127C);
        } else if (!flag_getValue(FLAG_369_HFP_COLOSSEUM_KICKBALL_SEMIFINAL_WON)) {
            func_80800830_chfriendlystonehead(this, 0x127D);
        }
    } else {
        _subaddiedialog_entrypoint_8(this, this->position, &D_80800988_chfriendlystonehead, D_808008E0_chfriendlystonehead, 5);
    }
}

s32 func_80800540_chfriendlystonehead(Actor* this)
{
    u16 textId;
    u16 altText;
    s32 i;

    switch (map_getCurrent()) {
        case MAP_BB_MT_MAYAN_KICKBALL_STADIUM:
            func_80800328_chfriendlystonehead(this);
            return TRUE;

        case MAP_12D_HFP_COLOSSEUM_KICKBALL_LOBBY:
            func_80800444_chfriendlystonehead(this);
            return TRUE;
    }
    i = this->unk74_7 - 1;
    textId = D_80800908_chfriendlystonehead[i].textId;
    if (character_includedInTransformMask(character_getActiveIndex(), 0x1000)) {
        altText = 0xF5A;
    } else {
        altText = D_80800908_chfriendlystonehead[i].unk0;
    }
    if (textId == 0xF30) {
        if (!flag_getMultipleValue(FLAG_32B_MT_PRISON_CODE, 2)) {
            flag_setMultipleValue(FLAG_32B_MT_PRISON_CODE, rand_iBounded(0, 3) + 1, 2);
        }
        textId += flag_getMultipleValue(FLAG_32B_MT_PRISON_CODE, 2) - 1;
    }
    D_8080099C_chfriendlystonehead = textId;
    D_808009A4_chfriendlystonehead = altText;
    D_8080099E_chfriendlystonehead = textId;
    return _subaddiedialog_entrypoint_7(this, this->position, &D_80800998_chfriendlystonehead);
}

void func_80800680_chfriendlystonehead(Actor* this, s32 arg1)
{
    func_800C01A8(0x6B, 0);
    _capod_entrypoint_13(this->unk0, NULL, arg1, 0x2010);
}

void func_808006C4_chfriendlystonehead(Actor* this, s32 textId, s32 arg2)
{
    switch (textId) {
        case 0xF1E:
            flag_setValueTrue(FLAG_05E_MT_MAYAN_KICKBALL_QUARTERFINAL_WON);
            func_80800680_chfriendlystonehead(this, 8);
            break;

        case 0xF1F:
            flag_setValueTrue(FLAG_05F_MT_MAYAN_KICKBALL_SEMIFINAL_WON);
            func_80800680_chfriendlystonehead(this, 10);
            break;

        case 0xF19:
            flag_setValueTrue(FLAG_576_MT_MAYAN_KICKBALL_QUARTERFINAL_DOOR_OPEN);
            func_80800680_chfriendlystonehead(this, 6);
            break;

        case 0xF20:
            collectable_spawnItem(JIGGY_3_MT_MAYAN_KICKBALL, TYPE_1_JIGGY, NULL, 1, NULL);
            break;

        case 0x127C:
            flag_setValueTrue(FLAG_368_HFP_COLOSSEUM_KICKBALL_QUARTERFINAL_WON);
            func_80800680_chfriendlystonehead(this, 2);
            break;

        case 0x127D:
            flag_setValueTrue(FLAG_369_HFP_COLOSSEUM_KICKBALL_SEMIFINAL_WON);
            func_80800680_chfriendlystonehead(this, 4);
            break;

        case 0x1277:
            flag_setValueTrue(FLAG_577_HFP_COLOSSEUM_KICKBALL_QUARTERFINAL_DOOR_OPEN);
            func_80800680_chfriendlystonehead(this, 0);
            break;

        case 0x127E:
            collectable_spawnItem(JIGGY_44_HFP_COLOSSEUM_KICKBALL, TYPE_1_JIGGY, NULL, 1, NULL);
            func_800C01A8(0x64, 0);
            _capod_entrypoint_13(this->unk0, NULL, 6, 0x2010);
            break;
    }
}

void func_80800830_chfriendlystonehead(Actor *actor, s16 text_id)
{
    _subaddiedialog_entrypoint_11(actor->unk0, text_id, 0xE, actor->position, 0x35);
    func_80102424(actor, 6);
    actor->unk0->unk28_13 = 1;
}

ActorData* chfriendlystonehead_entrypoint_0(void)
{
    return &D_808009B4_chfriendlystonehead;
}
