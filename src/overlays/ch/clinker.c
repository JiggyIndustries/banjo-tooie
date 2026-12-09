#include "ch/clinker.h"

typedef struct {
    /* 0x00 */ Unk80132ED0* ctrl;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
} ClinkerMem;

typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ f32 time;
    /* 0x08 */ Unk80132ED0* marker[2];
    /* 0x10 */ f32 unk10[2];
    /* 0x18 */ s32 unk18;
} ClinkerCtrlMem;

void func_808000F4_chclinker(Actor* arg0);
void func_80800304_chclinker(Actor* arg0, s32 state);
void func_808003A8_chclinker(Actor* arg0);
s32 func_8080045C_chclinker(Actor** arg0);
void func_80800598_chclinker(Actor* arg0);
void func_808005BC_chclinker(Unk80132ED0* ctrl, Actor* clinker);
void func_808006A4_chclinker(Actor* arg0);
void func_808008E0_chclinker(Actor* arg0, s32 state);
s32 func_80800BDC_chclinker(Actor* arg0, s32 textId);
s32 func_80800C9C_chclinker(Actor* arg0, s32 textId, s32 arg2);
void func_80800D24_chclinker(Actor* arg0, s32 arg1, s32 arg2);

typedef struct {
    s32 unk0;
} ClinkerLocal;
typedef union {
    s32 w;
    struct {
        s16 a;
        s16 b;
    } h;
} ClinkerArg;

void func_8080100C_chclinker(Actor *param_0, s32 param_1);
s32 func_80800E1C_chclinker(Actor *this, s32 msg, ClinkerArg arg);
void func_80800088_chclinker(Actor* arg0);
void func_80800368_chclinker(Actor* arg0, GraphicsBuffers* arg1);
void func_80800000_chclinker(Actor* arg0);
s32 func_808002B0_chclinker(Actor* arg0, s32 msg, s32 arg2);
void func_808007BC_chclinker(Actor* arg0);
void func_808008C0_chclinker(Actor* arg0);
void func_80800574_chclinker(Actor* arg0);
void func_8080112C_chclinker(Actor* arg0);
void func_80801004_chclinker(Actor *arg0);
void func_80800FFC_chclinker(Actor *arg0);
s32 func_808011A8_chclinker(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_808013F0_chclinker[3] = {{0.0f, 0, 0}, {1.3f, ASSET_31B_ANIM_CLINKER_IDLE, 0}, {1.3f, ASSET_31B_ANIM_CLINKER_IDLE, 0}};
s16 D_80801408_chclinker[8] = {19, SFX_63D_UNKNOWN, 1, 300, 2000, 22, 28000, 0};
s16 D_80801418_chclinker[22] = {
    29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 31, -32704, 0, 24, 0, 0, 3840, 3840, 22, 16, 37, 448, 448, 43, 307, 309, 21, 0, 102, 0
};
s16 D_80801444_chclinker[36] = {
    2064, 29, ASSET_84E_MODEL_CLINKER_PART, 1, 0, -150, 0, 0, -300, 0, 11, 1, 1, 30, -30, 22, 1024, 39, -500, -500, 500,
    500, 36, 256, 512, 21, 0, 194, 43, 194, 320, 4, 102, 7, 2, 0
};
s16 D_8080148C_chclinker[36] = {
    1040, 29, ASSET_84E_MODEL_CLINKER_PART, 1, 0, -200, 0, 0, -400, 0, 11, 1, 1, 30, -30, 22, 1024, 39, -250, -250, 250,
    250, 36, 128, 192, 21, 0, 194, 43, 256, 386, 4, 102, 7, 2, 0
};
ActorData D_808014D4_chclinker = {MARKER_16C_CLINKER, PROP_2C1_CLINKER, ASSET_84D_MODEL_CLINKER_ENEMY, 1, D_808013F0_chclinker, func_80800088_chclinker, func_80105834,
    func_80800368_chclinker, 0x5DC, 0, 0.0f, 0, 0, {{0, 256}}, NULL, func_80108ED0,
    0xC, 0, func_80800000_chclinker, actor_new, {{-32768, 9216}}, func_808002B0_chclinker,
    NULL};
s16 D_8080151C_chclinker[12] = {19, SFX_67B_CLINKER_IDLE_1, 1, 300, 1000, 13, 243, 268, 22, 20000, 0, 0};
s16 D_80801534_chclinker[12] = {19, SFX_67C_CLINKER_IDLE_2, 1, 300, 1000, 13, 243, 268, 22, 20000, 0, 0};
u8 D_8080154C_chclinker[4] = {4, 5, 0, 0};
ActorData D_80801550_chclinker = {MARKER_158_GENERIC, PROP_2BF_CLINKERS_CAVERN_CONTROLLER, 0, 1, NULL, func_808007BC_chclinker, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 0}}, func_808008C0_chclinker, NULL, 0x1C, 0, func_80800574_chclinker,
    actor_new, {{-32768, 1538}}, (s32 (*)(Actor *, s32, s32)) func_80800E1C_chclinker, NULL};
ActorData D_80801598_chclinker = {MARKER_158_GENERIC, PROP_2C0_CLINKERS_CAVERN_ENTRANCE_CONTROLLER, 0, 1, NULL, func_8080112C_chclinker, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 0}}, func_80801004_chclinker, NULL, 0, 0, func_80800FFC_chclinker,
    actor_new, {{-32768, 514}}, func_808011A8_chclinker, NULL};

void func_80800000_chclinker(Actor* arg0)
{
    ClinkerMem* mem;
    s32 sp18;
    s32 notSpawned;

    mem = actor_getAdditionalMem(arg0, 0);
    func_808003A8_chclinker(arg0);
    sp18 = game_isReplayMinigame();
    notSpawned = !collectable_isSpawned(JIGGY_35_GI_CLINKERS_CAVERN, TYPE_1_JIGGY);
    if (sp18 || notSpawned) {
        mem->unk4 = 1;
    } else {
        mem->unk4 = 0;
        actor_disableCollision(arg0);
        func_80103110(arg0, 0);
    }
}

void func_80800088_chclinker(Actor* arg0)
{
    ClinkerMem* mem = actor_getAdditionalMem(arg0, 0);

    switch (arg0->unk70_10) {
        case 1:
            func_808005BC_chclinker(mem->ctrl, arg0);
            break;

        case 2:
            func_808000F4_chclinker(arg0);
            break;
    }
}

void func_808000F4_chclinker(Actor* arg0)
{
    ClinkerMem* mem;
    Emitter *emitter;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (mem->unk8) {
        case 0:
            sfx_playCommandList(arg0->position, D_80801408_chclinker);
            func_800BBCB8(arg0->position, NULL, 1.0f, 1, D_80801418_chclinker);
            emitter = func_800BABB8(0, arg0->position, NULL, 1.0f, D_80801444_chclinker);
            func_800BA994(emitter, -30, arg0->rotation[1] - 45.0f, 450, 30, arg0->rotation[1] + 45.0f, 600);
            func_800BA22C(emitter, 8);
            emitter = func_800BABB8(0, arg0->position, NULL, 1.0f, D_8080148C_chclinker);
            func_800BA994(emitter, -30, arg0->rotation[1] - 45.0f, 100, 30, arg0->rotation[1] + 45.0f, 200);
            func_800BA22C(emitter, 4);
            arg0->unk58 = 0.1f;
            mem->unk8 = 1;
            break;

        case 1:
            if (timer_reachedZero(&arg0->unk58)) {
                mem->unk4 = 0;
                func_80103110(arg0, 0);
            }
            break;
    }
}

s32 func_808002B0_chclinker(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            event_sendToActorsOfType(PROP_2BF_CLINKERS_CAVERN_CONTROLLER, EVENT_4F_FINISHED, 0);
            func_80800304_chclinker(arg0, 2);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800304_chclinker(Actor* arg0, s32 state)
{
    ClinkerMem* mem = actor_getAdditionalMem(arg0, 0);

    if (state == 2) {
        actor_disableCollision(arg0);
        _subaddieDll_entrypoint_4(arg0, 1);
        mem->unk8 = 0;
    }
    func_80101FDC(arg0, state);
}

void func_80800368_chclinker(Actor* arg0, GraphicsBuffers* arg1)
{
    modelRender_setAppendageVisibility(3, ((ClinkerMem*)actor_getAdditionalMem(arg0, 0))->unk4);
    actor_draw(arg0, arg1);
}

void func_808003A8_chclinker(Actor* arg0)
{
    f32 front[3];
    f32 back[3];
    f32 hit[3];

    ml_vec3f_copy(front, arg0->position);
    ml_translateAngleDist(front, arg0->rotation[1], 100.0f);
    ml_vec3f_copy(back, arg0->position);
    ml_translateAngleDist(back, arg0->rotation[1], -200.0f);
    if (mapModel_intersectLine(front, back, hit, arg0->unk14)) {
        ml_vec3f_copy(arg0->position, back);
        ml_translateAngleDist(arg0->position, arg0->rotation[1], 5.0f);
        func_80103014(arg0);
        _subaddiezone_entrypoint_0(arg0);
    }
}

ActorData* chclinker_entrypoint_0(void)
{
    return &D_808014D4_chclinker;
}
s32 func_8080045C_chclinker(Actor** arg0)
{
    Actor* actor;
    Unk80132ED0* ctrl;
    Prop* props[0x28];
    ClinkerMem* mem;
    ClinkerCtrlMem* ctrlMem;
    s32 count;
    s32 i;

    actor = *arg0;
    ctrl = actor->unk0;
    count = _gccubesearch_entrypoint_9(PROP_2BA_FIRST_PERSON_SPAWN_POINT, props, 0x28);
    for (i = 0; i < count; i++) {
        actor = func_801085CC(PROP_2C1_CLINKER, props[i]->position, props[i]->FlagOrRotation);
        actor->scale = props[i]->unkC_0 * 0.01f;
        mem = actor_getAdditionalMem(actor, 0);
        mem->ctrl = ctrl;
    }
    actor = actorList_getFromMarker(ctrl);
    ctrlMem = actor_getAdditionalMem(actor, 0);
    ctrlMem->count = count;
    *arg0 = actor;
    return count ? TRUE : FALSE;
}

void func_80800574_chclinker(Actor* arg0)
{
    _susubgame_entrypoint_11(0);
}

void func_80800598_chclinker(Actor* arg0)
{
    ((ClinkerCtrlMem*)actor_getAdditionalMem(arg0, 0))->unk18 = 0;
}

void func_808005BC_chclinker(Unk80132ED0* ctrl, Actor* clinker)
{
    s32 dist;
    ClinkerCtrlMem* mem;
    s32 idx;
    s32 i;

    mem = actor_getAdditionalMem(actorList_getFromMarker(ctrl), 0);
    dist = func_8010C710(clinker);
    idx = 0;
    for (i = 0; i < mem->unk18; i++) {
        if (mem->unk10[i] < (f32)dist) {
            idx = i + 1;
        }
    }
    switch (idx) {
        case 0:
            mem->marker[1] = mem->marker[0];
            mem->unk10[1] = mem->unk10[0];
        case 1:
            mem->marker[idx] = clinker->unk0;
            mem->unk10[idx] = dist;
            mem->unk18++;
            if (mem->unk18 >= 3) {
                mem->unk18 = 2;
            }
            break;
    }
}

void func_808006A4_chclinker(Actor* arg0)
{
    ClinkerCtrlMem* mem;
    Actor* clinker;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < mem->unk18; i++) {
        clinker = actorList_getFromMarker(mem->marker[i]);
        if (func_80101E14(clinker, 0.25f)) {
            func_8010D930(D_8080154C_chclinker[i], 0, clinker->position, D_8080151C_chclinker);
        }
        if (func_80101E14(clinker, 0.8f)) {
            func_8010D930(D_8080154C_chclinker[i], 0, clinker->position, D_80801534_chclinker);
        }
    }
    mem->unk18 = 0;
}

void func_808007BC_chclinker(Actor* arg0)
{
    ClinkerCtrlMem* mem = actor_getAdditionalMem(arg0, 0);

    func_808006A4_chclinker(arg0);
    switch (arg0->unk70_10) {
        case 2:
            func_800D24E8(0x103, mem->count, 0);
            if (func_800CEAD0(0)) {
                func_808008E0_chclinker(arg0, 3);
            }
            break;

        case 3:
            func_800D24E8(0x103, mem->count, 0);
            break;

        case 6:
            mem->time = ml_min_f(time_getDelta() + mem->time, 999.0f);
            func_800D24E8(0x103, mem->count, 0);
            func_800D2498(0xCC, mem->time, 0);
            break;

        case 7:
            break;
    }
}

void func_808008C0_chclinker(Actor* arg0)
{
    func_808008E0_chclinker(arg0,0x5);
}

void func_808008E0_chclinker(Actor* arg0, s32 state)
{
    ClinkerCtrlMem* mem;
    s32 player;
    s32 pad[2];
    s32 textId;

    mem = actor_getAdditionalMem(arg0, 0);
    if (state == arg0->unk70_10) {
        return;
    }
    switch (state) {
        case 2:
            _gcfrontend_entrypoint_9(0x6C);
            func_800D2498(0x103, mem->count, 0);
            func_800CE8D8(0, arg0->unk74_7, arg0->unk74_7);
            func_800CE88C(0, 1);
            break;

        case 4:
            coMusicPlayer_playMusic(0x10, -1);
            func_80800BDC_chclinker(arg0, ASSET_1372_DIALOG_MR_TANNOY_CLINKERS_CAVERN_WIN);
            if (func_800CEAA8(0)) {
                func_800CE88C(0, 0);
            }
            if (arg0->unk3C) {
                event_sendToActorByMarker(arg0->unk3C, EVENT_4F_FINISHED, 0);
                arg0->unk3C = NULL;
            }
            break;

        case 5:
            func_800D284C(0x103);
            if (game_isReplayMinigame()) {
                func_800D284C(0xCC);
            } else {
                if (func_800CEAA8(0)) {
                    func_800CE88C(0, 0);
                }
                func_800D284C(0xCC);
            }
            break;

        case 3:
            actor_queueSpawnCall(arg0, 0);
            func_80800BDC_chclinker(arg0, ASSET_1371_DIALOG_MR_TANNOY_CLINKERS_CAVERN_LOSE);
            break;

        case 9:
            player = character_getActiveIndex();
            func_800F49D4(player, 0, 0);
            func_800F7B9C(player, 0x8F);
            func_800F7B9C(player, 0x62);
            func_800F7C58(player, 0x61, 0);
            func_80800BDC_chclinker(arg0, minigameRecords_get(RECORD_94_CLINKERS_CAVERN_TIME) ? ASSET_137C_DIALOG_MR_TANNOY_CLINKERS_CAVERN_TIME_TO_BEAT : ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN);
            func_800F7F98(character_getActiveIndex(), 1);
            break;

        case 6:
            mem->time = 0.0f;
            func_800D2498(0x103, mem->count, 0);
            func_800D2498(0xCC, mem->time, 0);
            break;

        case 7:
            switch (minigameRecords_submit(1, RECORD_94_CLINKERS_CAVERN_TIME, mem->time)) {
                case -1:
                    textId = ASSET_137F_DIALOG_MR_TANNOY_CLINKERS_CAVERN_RECORD_NOT_BEATEN;
                    break;

                case 0:
                    textId = ASSET_137E_DIALOG_MR_TANNOY_CLINKERS_CAVERN_RECORD_EQUALED;
                    break;

                case 1:
                    textId = ASSET_137D_DIALOG_MR_TANNOY_CLINKERS_CAVERN_NEW_RECORD;
                    break;
            }
            coMusicPlayer_playMusic(0x10, -1);
            func_80800BDC_chclinker(arg0, textId);
            break;

        case 8:
            func_80800BDC_chclinker(arg0, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN);
            break;
    }
    func_80101FDC(arg0, state);
}

s32 func_80800BDC_chclinker(Actor* arg0, s32 textId)
{
    s32 arg2;

    switch (textId) {
        case ASSET_1372_DIALOG_MR_TANNOY_CLINKERS_CAVERN_WIN:
        default:
            arg2 = 0x22;
            func_800F7F98(character_getActiveIndex(), 1);
            break;

        case ASSET_1371_DIALOG_MR_TANNOY_CLINKERS_CAVERN_LOSE:
            arg2 = 0x23;
            break;

        case ASSET_1373_DIALOG_MR_TANNOY_CLINKERS_CAVERN_CLINKERS_LEFT:
            arg2 = 7;
            break;

        case ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN:
        case ASSET_137C_DIALOG_MR_TANNOY_CLINKERS_CAVERN_TIME_TO_BEAT:
            arg2 = 0x23;
            break;

        case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
            arg2 = 0x144;
            break;
    }
    _chmrtannoy_entrypoint_0();
    _subaddiedialog_entrypoint_11(arg0->unk0, textId, arg2, arg0->position, ZOOMBOX_SPRITE_A3_MR_TANNOY);
    return TRUE;
}

s32 func_80800C9C_chclinker(Actor* arg0, s32 textId, s32 arg2)
{
    ClinkerCtrlMem* mem = actor_getAdditionalMem(arg0, 0);

    switch (textId) {
        case 0x137C:
            return minigameRecords_get(RECORD_94_CLINKERS_CAVERN_TIME);

        case 0x137D:
        case 0x137E:
        case 0x137F:
            return mem->time;
    }
    return 0;
}

void func_80800D24_chclinker(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (gcdialog_getCurrentTextId()) {
        case ASSET_1371_DIALOG_MR_TANNOY_CLINKERS_CAVERN_LOSE:
            break;

        case ASSET_1372_DIALOG_MR_TANNOY_CLINKERS_CAVERN_WIN:
            _glcutDll_entrypoint_6(0x187, 0x87);
            break;

        case ASSET_137C_DIALOG_MR_TANNOY_CLINKERS_CAVERN_TIME_TO_BEAT:
            func_80800BDC_chclinker(arg0, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN);
            break;

        case ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN:
            func_800F7F98(character_getActiveIndex(), 0);
            func_808008E0_chclinker(arg0, 6);
            break;

        case ASSET_137D_DIALOG_MR_TANNOY_CLINKERS_CAVERN_NEW_RECORD:
        case ASSET_137E_DIALOG_MR_TANNOY_CLINKERS_CAVERN_RECORD_EQUALED:
        case ASSET_137F_DIALOG_MR_TANNOY_CLINKERS_CAVERN_RECORD_NOT_BEATEN:
            func_808008E0_chclinker(arg0, 8);
            break;

        case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
            if (arg2 > 0) {
                _gcfrontend_entrypoint_11();
            } else {
                _gcfrontend_entrypoint_10();
            }
            break;
    }
}

s32 func_80800E1C_chclinker(Actor *this, s32 msg, ClinkerArg arg)
{
    ClinkerLocal *data;

    data = actor_getAdditionalMem(this, 0);
    switch (msg) {
        case EVENT_49_MAP_LOADED:
            if (func_8080045C_chclinker(&this)) {
                data = actor_getAdditionalMem(this, 0);
                func_80800598_chclinker(this);
                if (game_isReplayMinigame()) {
                    func_808008E0_chclinker(this, 9);
                } else if (!collectable_isSpawned(JIGGY_35_GI_CLINKERS_CAVERN, TYPE_1_JIGGY)) {
                    func_808008E0_chclinker(this, 2);
                }
            }

            break;

        case EVENT_4F_FINISHED:
            if (--data->unk0 != 0) {
                coMusicPlayer_playMusic(0xE, -1);
            } else {
                func_808008E0_chclinker(this, game_isReplayMinigame() ? 7 : 4);
            }
            break;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            this->unk3C = spawn_child_actor(PROP_178_FOG, &this)->unk0;
            break;
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            return func_80800C9C_chclinker(this, arg.h.a, arg.h.b);
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800D24_chclinker(this, arg.h.a, arg.h.b);
            break;
        case EVENT_9F_PLAYER_DIED:
            func_808008E0_chclinker(this, 5);
            break;
        case EVENT_96_PLAYER_RESPAWN:
            if (!game_isReplayMinigame()) {
                return 0;
            }
            func_808008E0_chclinker(this, 8);
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chclinker_entrypoint_1(void)
{
    return &D_80801550_chclinker;
}
void func_80800FFC_chclinker(Actor *arg0) 
{
}
void func_80801004_chclinker(Actor *arg0) 
{
}
void func_8080100C_chclinker(Actor *param_0, s32 param_1)
{
        if (_glcutDll_entrypoint_19(0x87)) {
            _capod_entrypoint_13((param_0)->unk0, 0, 1, 0x900);
            func_80101FDC((param_0), 3);
            param_0->unk58 = 0.15f;
            return;
        }
        switch (map_getCurrentExit()) {
            case 1:
                if (ability_getValue(ABILITY_15_BREEGULL_BLASTER) && character_getTransform(0) == TRANSFORM_1_BK && !flag_getAndSetValue(FLAG2_6BA_GI_CLINKERS_CAVERN_BREEGULL_BLASTER_CUTSCENE, 1)) {
                    func_80101FDC((param_0), 2);
                    _capod_entrypoint_13((param_0)->unk0, 0, 5, 0x2020);
                    func_800F49D4(character_getActiveIndex(), (s32 (*)()) _bsfirstp_entrypoint_18, 0);
                }
                break;
            case 2:
                func_80101FDC((param_0), 4);
                _capod_entrypoint_13((*(Actor **) &param_0)->unk0, 0, 3, 0x2000);
        }
    }

void func_8080112C_chclinker(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 2:
            break;

        case 3:
            if (timer_reachedZero(&arg0->unk58)) {
                collectable_spawnItem(JIGGY_35_GI_CLINKERS_CAVERN, TYPE_1_JIGGY, NULL, 1, NULL);
                func_80101FDC(arg0, 1);
            }
            break;

        case 4:
            break;
    }
}

s32 func_808011A8_chclinker(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_49_MAP_LOADED:
            func_8080100C_chclinker(arg0, arg2);
            return TRUE;

        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg0->unk70_10 == 4) {
                func_800F7F98(character_getActiveIndex(), 0);
                func_800F7B9C(character_getActiveIndex(), 0x73);
                func_80101FDC(arg0, 1);
                if (!collectable_isSpawned(JIGGY_35_GI_CLINKERS_CAVERN, TYPE_1_JIGGY)) {
                    func_80800BDC_chclinker(arg0, ASSET_1373_DIALOG_MR_TANNOY_CLINKERS_CAVERN_CLINKERS_LEFT);
                }
            }
            return 3;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_800F7F98(character_getActiveIndex(), 0);
            return TRUE;

        case EVENT_77_PLAYER_ENTERED_FIRST_PERSON:
            if (arg0->unk70_10 == 2) {
                func_800F7B9C(arg2, 0x73);
                func_80101FDC(arg0, 1);
                _capod_entrypoint_14();
                func_800F7B9C(character_getActiveIndex(), 0x99);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

ActorData* chclinker_entrypoint_2(void)
{
    return &D_80801598_chclinker;
}
