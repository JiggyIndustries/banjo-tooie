#include "ch/weldarhead.h"

typedef struct {
    /* 0x00 */ MarkerRecord marker;
    /* 0x18 */ SubGame game;
} WeldarHeadMem;

void func_8080038C_chweldarhead(Actor* this, s32 text, s32 arg2);

#ifdef NON_MATCHING
#define D_8080053E_chweldarhead (D_80800538_chweldarhead.unk6)
#else
extern s16 D_8080053E_chweldarhead;
#endif

void func_80800170_chweldarhead(Actor* this);
void func_8080000C_chweldarhead(Actor* this);
s32 func_808001E4_chweldarhead(Actor* this, s32 msg, s32 arg2);

f32 D_808004E0_chweldarhead[4] = {146.0f, 146.0f, 146.0f, 73.0f};
ActorData D_808004F0_chweldarhead = {MARKER_158_GENERIC, PROP_146_WELDAR_HEAD, ASSET_870_MODEL_WELDAR_HEAD, 1, NULL, func_80800170_chweldarhead, func_80105834, actor_draw,
    0x3E8, 0, 2.4f, 0, 0, {{0, 1280}}, NULL, NULL, 0x30, 0, func_8080000C_chweldarhead,
    actor_new, {{-32768, 1026}}, func_808001E4_chweldarhead, NULL};
subaddiedialog_UnkStruct0 D_80800538_chweldarhead = {0, 400, 0, 0, 513, ASSET_120F_DIALOG_NPC_REFUSE_STRANGER, 0, ZOOMBOX_SPRITE_B5_WELDAR, 0, 12, 0, 0, 2};

ActorData* chweldarhead_entrypoint_0(void)
{
    return &D_808004F0_chweldarhead;
}
void func_8080000C_chweldarhead(Actor* this)
{
    WeldarHeadMem* mem;
    MarkerRecord record1;
    MarkerRecord record2;
    s32 player;

    mem = actor_getAdditionalMem(this, 0);
    _susubgame_entrypoint_0(this, &mem->game, 0);
    _susubgame_entrypoint_12(&mem->game, D_808004E0_chweldarhead);
    if (!flag_getValue(FLAG_18C_GI_WELDAR_DEFEATED)) {
        actor_mark_delete(this);
        return;
    }
    _subaddiemarker_entrypoint_1(this, PROP_320_POINT_B_UNKNOWN, 0x32, &mem->marker, 1);
    if (flag_getAndSetValue(FLAG3_9C9_GI_WELDAR_JUST_DEFEATED, 0)) {
        player = character_getActiveIndex();
        _subaddiemarker_entrypoint_1(this, PROP_320_POINT_B_UNKNOWN, 0x33, &record1, 1);
        _subaddiemarker_entrypoint_1(this, PROP_320_POINT_B_UNKNOWN, 0x34, &record2, 1);
        func_800F8294(player, record1.position);
        func_800F497C(player);
        func_800F49D4(player, actor_sendGotoDone, this->unk0);
        func_800F4A58(player, record2.position, 250.0f);
        _susubgame_entrypoint_6(this, &mem->game, 0x44, 0x2030, 0);
        func_80102424(this, 2);
        return;
    }
    this->unk64_20 = FALSE;
    actor_queueSpawnCall(this, 0);
}

void func_80800170_chweldarhead(Actor* this)
{
    if (this->unk70_10 == 1) {
        D_8080053E_chweldarhead = rand_iBounded(0, 4) + 0x1361;
        _subaddiedialog_entrypoint_7(this, this->position, &D_80800538_chweldarhead);
    }
    _sudeflect_entrypoint_0(this->position, 20.0f, 120.0f, 0xA);
}

s32 func_808001E4_chweldarhead(Actor* this, s32 msg, s32 arg2)
{
    WeldarHeadMem* mem;
    Actor* spawned;

    mem = actor_getAdditionalMem(this, 0);
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_8080038C_chweldarhead(this, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            return TRUE;

        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return _susubgame_entrypoint_3(this, &mem->game, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 0x10);

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_808004E0_chweldarhead, this->scale);
            return TRUE;

        case EVENT_32_PLAYER_GOTO_DONE:
            _subaddiedialog_entrypoint_11(this->unk0, ASSET_1360_DIALOG_WELDAR_HEAD_MEET, 0xE, this->position, ZOOMBOX_SPRITE_B5_WELDAR);
            return TRUE;

        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg2 == 0x48) {
                _subaddiedialog_entrypoint_11(this->unk0, ASSET_1384_DIALOG_WELDAR_HEAD_JIGGY_HINT, 0xE, this->position, ZOOMBOX_SPRITE_B5_WELDAR);
                return 4;
            }
            return 3;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            spawned = func_80108528(PROP_210_SHOCK_SPRING_PAD, mem->marker.position, mem->marker.rotation, &this);
            func_80102FDC(spawned, mem->marker.value);
            if (this->unk64_20) {
                _chappearfx_entrypoint_1(spawned, 0x22, 1, 1.0f);
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080038C_chweldarhead(Actor* this, s32 text, s32 arg2)
{
    WeldarHeadMem* mem;

    mem = actor_getAdditionalMem(this, 0);
    switch (text) {
        case ASSET_1360_DIALOG_WELDAR_HEAD_MEET:
            _susubgame_entrypoint_6(this, &mem->game, 0x48, 0x30, 0);
            actor_queueSpawnCall(this, 0);
            this->unk64_20 = TRUE;
            return;

        case ASSET_1384_DIALOG_WELDAR_HEAD_JIGGY_HINT:
            _susubgame_entrypoint_4(this, &mem->game);
            break;
    }
    func_80102424(this, 1);
}
