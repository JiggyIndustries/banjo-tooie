#include "ch/fantasy/lakebits.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s32 offsetY;
    /* 0x10 */ f32 playerPos[3];
    /* 0x1C */ f32 timer;
} LakeBitsData;

#define LAKEBITS_DATA(a) ((LakeBitsData*)(a)->actorData)

void func_80800300_chfantasylakebits(Actor* arg0, s16 offset);
void func_80800344_chfantasylakebits(Actor* arg0, s32 state);

void func_8080007C_chfantasylakebits(Actor* arg0);
s32 func_80800570_chfantasylakebits(Actor* arg0, s32 msg, s32 arg2);
void func_808006F4_chfantasylakebits(Actor* arg0);
s32 func_8080073C_chfantasylakebits(Actor *actor, s32 message, s32 arg);

s16 D_80800920_chfantasylakebits[4] = {2, 19, SFX_56A_DRAIN_LOOP, 0};
s16 D_80800928_chfantasylakebits[6] = {2, 19, SFX_3EC_CCW_DOOR_OPENING, 22, 32000, 0};
f32 D_80800934_chfantasylakebits[3] = {-1.25e+04f, -4e+03f, 6e+03f};
s16 D_80800940_chfantasylakebits[32] = {
    29, ASSET_9CB_SPRITE_REFRACTIVE_BUBBLE, 22, 4624, 27, 300, 600, 44, -150, 0, -150, 150, 0, 150, 14, 100, 100, 34, 25, 51, 38,
    76, 21, 179, 230, 43, 51, 102, 7, 1, 0, 0
};
s16 D_80800980_chfantasylakebits[28] = {
    29, ASSET_9F3_MODEL_WATER_DROP, 32, -1, -332, 34, 102, 128, 51, 76, 27, -3500, -3500, 7, 1, 43, 2560, 2560, 22, 512,
    14, 75, 75, 30, 200, 200, 0, 0
};
f32 D_808009B8_chfantasylakebits[3] = {-1.252e+04f, -4.5e+03f, 6.08e+03f};
f32 D_808009C4_chfantasylakebits[3] = {-1.252e+04f, -3e+03f, 6.08e+03f};
f32 D_808009D0_chfantasylakebits[3] = {-1.252e+04f, -5e+03f, 6.08e+03f};
s16 D_808009DC_chfantasylakebits[42] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 22, 4624, 24, 0, 7, 3840, 7680, 27, -600, -400, 44, -150, 0, -150, 150, 0, 150, 14,
    100, 100, 34, 128, 128, 384, 768, 21, 51, 128, 43, 204, 307, 47, 53, 102, 53, 0, 0, 0, 204, 0
};
ActorData D_80800A30_chfantasylakebits = {MARKER_158_GENERIC, PROP_415_CCL_LAKE_DRAIN, 0, 1, NULL, func_8080007C_chfantasylakebits, func_80105834, actor_drawWithPreDrawEvent,
    0, 0x3A98, 0.0f, 0, 0, {{0, 4096}}, NULL, func_80108ED0, 0, 0, NULL, actor_new,
    {{-32768, 9218}}, func_80800570_chfantasylakebits, NULL};
s16 D_80800A78_chfantasylakebits[30] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 2048, 2560, 34, 384, 512, 1152, 1536, 21, 0, 38, 25, 0, 7, 45, 50, 100, 32, -8537,
    29120, 10, -100, 25, -100, 100, 75, 100, 0
};
s16 D_80800AB4_chfantasylakebits[20] = {29, ASSET_92F_MODEL_TALON_TORPEDO_BOULDER_PIECE, 20, 45, 400, 600, 27, -800, -600, 34, 179, 204, 179, 179, 30, 50, 50, 13, 75, 0};
s16 D_80800ADC_chfantasylakebits[10] = {19, SFX_413_EXPLOSION_1, 10, 230, 22, 28000, 2, 27, 0, 0};
ActorData D_80800AF0_chfantasylakebits = {MARKER_10B_TALON_TORPEDO_BOULDER, PROP_414_CCL_TALON_TORPEDO_BOULDER, ASSET_92A_MODEL_TALON_TORPEDO_BOULDER, 1, NULL, NULL, func_80105834, actor_drawWithPreDrawEvent, 0, 0, 0.0f, 0, 0,
    {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_808006F4_chfantasylakebits, actor_new,
    {{-32768, 11264}}, func_8080073C_chfantasylakebits, NULL};

// Vertex callback: tints the lake mesh yellow and offsets its height.
void chfantasylakebits_entrypoint_0(s32 unk_0, Vtx* src_vtx, Vtx* dst_vtx, s32 count, Unk80132ED0* handle)
{
    Actor *lake;
    Vtx *end;
    lake = actorList_getFromMarker(handle);
    end = dst_vtx + count;
    for (; dst_vtx < end; dst_vtx++, src_vtx++) {
        dst_vtx->v.cn[0] = 0xFF;
        dst_vtx->v.cn[1] = 0xFF;
        dst_vtx->v.cn[2] = 0;
        dst_vtx->v.ob[1] = src_vtx->v.ob[1] + lake->actorData[3];
    }
}

void func_8080007C_chfantasylakebits(Actor* arg0)
{
    s16 offset;

    switch (arg0->unk70_10) {
        case 2:
            if (!func_800DB9B0()) {
                _capod_entrypoint_13(arg0->unk0, NULL, 0x23, 0x30);
            }
            timer_reachedValueInc(&arg0->unk58, 12.0f);
            func_80800300_chfantasylakebits(arg0, ml_map_f(arg0->unk58, 0.0f, 12.0f, 0, -3200.0f));
            _subaddieaudioloop_entrypoint_4(arg0, D_80800934_chfantasylakebits, 1, D_80800920_chfantasylakebits);
            break;

        case 3:
            if (arg0->unk58 < 6.0f) {
                func_800BBCB8(D_80800934_chfantasylakebits, D_80800934_chfantasylakebits, 1.0f, 2, D_80800940_chfantasylakebits);
            }
            timer_reachedValueInc(&arg0->unk58, 12.0f);
            offset = ml_map_f(arg0->unk58, 0.0f, 12.0f, 0, -3200.0f);
            _subaddieaudioloop_entrypoint_4(arg0, D_80800934_chfantasylakebits, 1, D_80800920_chfantasylakebits);
            func_80800300_chfantasylakebits(arg0, offset);
            break;

        case 4:
            func_800BBCB8(D_808009B8_chfantasylakebits, NULL, 1.0f, 2, D_80800980_chfantasylakebits);
            timer_reachedZero_dupe(&LAKEBITS_DATA(arg0)->timer);
            ml_vec3f_interpolate(arg0->position, D_808009C4_chfantasylakebits, D_808009D0_chfantasylakebits, ml_map_f(LAKEBITS_DATA(arg0)->timer, 5.0f, 0.0f, 0.0f, 1.0f));
            arg0->unk54 = ml_map_f(LAKEBITS_DATA(arg0)->timer, 5.0f, 0.0f, 1.0f, 2.0f);
            _subaddieaudioloop_entrypoint_4(arg0, D_80800934_chfantasylakebits, 1, D_80800928_chfantasylakebits);
            _subaddieaudioloop_entrypoint_0(arg0, 1.0f);
            if (LAKEBITS_DATA(arg0)->timer > 2.0f) {
                func_800BBCB8(D_808009B8_chfantasylakebits, NULL, 1.0f, 1, D_808009DC_chfantasylakebits);
            }
            func_800F8418(character_getActiveIndex(), LAKEBITS_DATA(arg0)->playerPos);
            break;
    }
}

void func_80800300_chfantasylakebits(Actor* arg0, s16 offset)
{
    IdWibble *wibble;

    wibble = _idworld_entrypoint_4(func_800BEA88(1), 1);
    if (wibble) {
        _idwibble_entrypoint_5(wibble, offset);
    }
}

void func_80800344_chfantasylakebits(Actor* arg0, s32 state)
{
    GlIdMake *id;
    s32 pad;
    GlIdMake *id2;

    switch (state) {
        case 1:
            id = func_800BEA88(1);
            arg0->unk58 = 0.0f;
            func_800BF744(1, 1);
            LAKEBITS_DATA(arg0)->offsetY = 0;
            _idworldmake_entrypoint_1(id, 0x654, 1, 1);
            _glid_entrypoint_0(id, 1, (GlIdRunFunc) _chfantasylakebits_entrypoint_0, arg0->unk0);
            if (map_getCurrent() == MAP_13A_CCL_CENTRAL_CAVERN) {
                id = func_800BEA88(0);
                LAKEBITS_DATA(arg0)->offsetY = 0;
                _idworldmake_entrypoint_1(id, 0x59B, 2, 1);
            }
            arg0->unk64_16 = FALSE;
            func_80103110(arg0, 0);
            break;

        case 2:
            func_800F9C38();
            func_80103110(arg0, 1);
            arg0->unk58 = 0.0f;
            _subaddieDll_entrypoint_0(arg0);
            arg0->unk54 = 1.0f;
            func_80103140(arg0, ASSET_8DE_MODEL_CCL_LAKE_DRAIN_UNKNOWN, arg0->unk0->unk16);
            break;

        case 3:
            func_8010A800(arg0, 2);
            character_getCoords(character_getActiveIndex(), LAKEBITS_DATA(arg0)->playerPos);
            LAKEBITS_DATA(arg0)->playerPos[1] = character_getGroundHeight(character_getActiveIndex());
            break;

        case 4:
            func_800BF744(1, 0);
            arg0->unk64_16 = TRUE;
            LAKEBITS_DATA(arg0)->timer = 5.0f;
            _subaddieaudioloop_entrypoint_2(arg0);
            break;

        case 5:
            id2 = func_800BEA88(1);
            func_800BF744(1, 0);
            LAKEBITS_DATA(arg0)->offsetY = -0xC80;
            _glid_entrypoint_0(id2, 1, (GlIdRunFunc) _chfantasylakebits_entrypoint_0, arg0->unk0);
            _idworldmake_entrypoint_1(id2, 0x654, 1, 1);
            flag_setValueTrue(FLAG_327_TDL_DIPPYS_POOL_FULL);
            flag_setValueFalse(FLAG3_9FC_CCL_LAKE_STOPPER_DESTROYED);
            arg0->unk64_16 = FALSE;
            _subaddieaudioloop_entrypoint_2(arg0);
            actor_mark_delete(arg0);
            break;
    }
    func_80101FDC(arg0, state);
}

s32 func_80800570_chfantasylakebits(Actor* arg0, s32 msg, s32 arg2)
{
    f32 sp24[3];

    switch (msg) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg2 == 0x23) {
                _capod_entrypoint_14();
                func_80800344_chfantasylakebits(arg0, 5);
                _glcutDll_entrypoint_6(0x112, 0x36);
                return 4;
            }
            return 3;

        case EVENT_0C_CAMERA_AT_KEY_NODE:
            if (arg0->unk70_10 == 2) {
                func_80800344_chfantasylakebits(arg0, 3);
                return 3;
            }
            if (arg0->unk70_10 == 3) {
                func_80800344_chfantasylakebits(arg0, 4);
            }
            return 3;

        case EVENT_36_LAKE_STOPPER_DESTROYED:
            func_80800344_chfantasylakebits(arg0, 2);
            return 1;

        case EVENT_1F_ACTOR_PRE_DRAW:
            if (arg0->unk64_16) {
                actor_predrawMethod(arg0);
                viewport_getPosition_vec3f(sp24);
                arg0->rotation[1] = func_800F1DF4(arg0->position, sp24);
                func_800DF500(arg0->unk54, 4.0f, arg0->unk54);
            }
            return 1;

        case EVENT_95_ACTOR_SPAWNED:
            if (flag_getValue(FLAG_327_TDL_DIPPYS_POOL_FULL)) {
                func_80800344_chfantasylakebits(arg0, 5);
                return 1;
            }
            func_80800344_chfantasylakebits(arg0, 1);
            return 1;
    }
    return 0;
}

ActorData* chfantasylakebits_entrypoint_1(void)
{
    return &D_80800A30_chfantasylakebits;
}
void func_808006F4_chfantasylakebits(Actor* arg0)
{
    if (flag_getValue(FLAG_327_TDL_DIPPYS_POOL_FULL) || flag_getValue(FLAG3_9FC_CCL_LAKE_STOPPER_DESTROYED)) {
        actorMarker_mark_delete(arg0->unk0);
    }
}

// Stopper: when hit by the right attack it explodes, releases bubbles and starts the draining.
s32 func_8080073C_chfantasylakebits(Actor *actor, s32 message, s32 arg)
{
    Emitter *bubbles;
    Actor *stopper;

    switch (message) {
        case EVENT_40_ACTOR_KILLED:
            if (func_8008FCC8(actor->unk0) == 20) {
                bubbles = _fxairbub_entrypoint_1(actor->position, 200.0f,
                                                 actor->position[1] + 500.0f, 3.0f);
                func_800BA930(bubbles, -60, -250, -60, 60, 0, 60);
                func_800BA22C(bubbles, 10);
                func_800BBCB8(actor->position, actor->position, actor->scale, 3,
                              D_80800A78_chfantasylakebits);
                func_800BBCB8(actor->position, actor->position, actor->scale, 8,
                              D_80800AB4_chfantasylakebits);
                sfx_playCommandList(actor->position, D_80800ADC_chfantasylakebits);
                event_sendToActorsOfType(PROP_415_CCL_LAKE_DRAIN, EVENT_36_LAKE_STOPPER_DESTROYED, 0);
                _chskeletonexplode_entrypoint_7(actor, actor->position);
                flag_setValueTrue(FLAG3_9FC_CCL_LAKE_STOPPER_DESTROYED);
                return 1;
            } else {
            }
            return 0;
        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(actor);
            modelRender_setAppendageVisibility(1, 1);
            modelRender_setAppendageVisibility(2, 1);
            return 1;
        case EVENT_0F_SKELETON_EXPLODE_CREATED:
            stopper = actorList_getFromMarker(event_getPointer());
            _chskeletonexplode_entrypoint_3(stopper, 1, 2);
            _chskeletonexplode_entrypoint_3(stopper, 2, 1);
            _chskeletonexplode_entrypoint_4(stopper, 1);
            actorMarker_mark_delete(actor->unk0);
            return 1;
        default:
            return 0;
    }
}

ActorData* chfantasylakebits_entrypoint_2(void)
{
    return &D_80800AF0_chfantasylakebits;
}
