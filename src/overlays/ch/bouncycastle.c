#include "ch/bouncycastle.h"

void func_80800148_chbouncycastle(Actor* arg0);
void func_8080051C_chbouncycastle(Actor* arg0);

void func_80800254_chbouncycastle(Actor* arg0);
void func_80800198_chbouncycastle(Actor* arg0, GraphicsBuffers* arg1);
void func_8080045C_chbouncycastle(Actor* arg0);
s32 func_80800308_chbouncycastle(Actor* arg0, s32 msg, s32 arg2);
void func_808006C4_chbouncycastle(Actor* arg0);
void func_80800670_chbouncycastle(Actor* arg0);
s32 func_80800774_chbouncycastle(Actor* arg0, s32 msg, s32 arg2);
void func_80800828_chbouncycastle(Actor *arg0);
s32 func_80800830_chbouncycastle(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_80800910_chbouncycastle[4] = {{0.0f, 0, 0}, {7.0f, ASSET_112_ANIM_INFLATABLE_CASTLE_INFLATE, 68}, {7.0f, ASSET_112_ANIM_INFLATABLE_CASTLE_INFLATE, 10}, {7.0f, ASSET_112_ANIM_INFLATABLE_CASTLE_INFLATE, 132}};
ActorData D_80800930_chbouncycastle = {MARKER_2AE_WW_INFLATABLE_CASTLE, PROP_34C_WW_INFLATABLE_CASTLE, ASSET_6BD_MODEL_WW_INFLATABLE_CASTLE, 1, D_80800910_chbouncycastle, func_80800254_chbouncycastle, func_80105834,
    func_80800198_chbouncycastle, 0, 0, 0.0f, 0, 0, {{0, 7176}}, NULL, NULL, 0x1C,
    0, func_8080045C_chbouncycastle, actor_new, {{-32768, 9218}}, func_80800308_chbouncycastle,
    NULL};
ActorData D_80800978_chbouncycastle = {MARKER_2B3_WW_CRAZY_CASTLE_STOCKADE_CONTROLLER, PROP_351_WW_CRAZY_CASTLE_STOCKADE_CONTROLLER, 0, 1, NULL, func_808006C4_chbouncycastle, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_80800670_chbouncycastle, actor_new,
    {{-32768, 1538}}, func_80800774_chbouncycastle, NULL};
ActorData D_808009C0_chbouncycastle = {MARKER_0AC_DOOR, PROP_3C7_WW_CRAZY_CASTLE_LOBBY_BK_BARRIER, ASSET_7A0_MODEL_WW_CRAZY_CASTLE_LOBBY_BARRIER, 1, NULL, func_80102EC0, func_80105834, func_8010A73C, 0, 0, 0.0f,
    0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_80800828_chbouncycastle, actor_new,
    {{-32768, 3074}}, func_80800830_chbouncycastle, NULL};
ActorData D_80800A08_chbouncycastle = {MARKER_0AC_DOOR, PROP_3C8_WW_CRAZY_CASTLE_LOBBY_KAZOOIE_BARRIER, ASSET_7A0_MODEL_WW_CRAZY_CASTLE_LOBBY_BARRIER, 1, NULL, func_80102EC0, func_80105834, func_8010A73C, 0, 0, 0.0f,
    0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_80800828_chbouncycastle, actor_new,
    {{-32768, 3074}}, func_80800830_chbouncycastle, NULL};
s16 D_80800A50_chbouncycastle[6] = {19, SFX_4FA_INFLATE, 24, 2, 17, 0};
f32 D_80800A5C_chbouncycastle[5] = {0.2159091f, 0.4f, 0.65f, 0.88f, 0.0f};

ActorData* chbouncycastle_entrypoint_0(void)
{
    return &D_80800930_chbouncycastle;
}
ActorData* chbouncycastle_entrypoint_1(void)
{
    return &D_80800978_chbouncycastle;
}
ActorData* chbouncycastle_entrypoint_2(void)
{
    return &D_808009C0_chbouncycastle;
}
ActorData* chbouncycastle_entrypoint_3(void)
{
    return &D_80800A08_chbouncycastle;
}

void chbouncycastle_entrypoint_4(Actor* arg0)
{
    s32 pad;
    ModelBin* model;
    BouncyCastleData* data;
    AnimCtrl* anim;

    model = actor_getModel(arg0->unk0);
    data = actor_getAdditionalMem(arg0, 0);
    func_80103D48(arg0);
    data->unk0 = model->unk28;
    if (arg0->unk8C != 0 && (arg0->unk70_10 == 2 || arg0->unk79_4 != 0)) {
        anim = func_80104248(arg0);
        func_8008B304(anim);
        modelRender_setBoneTransformList(func_8008B4D4(anim));
    } else {
        model->unk28 = 0;
    }
    if (arg0->unk79_4 != 1 && (arg0->unk70_24 || arg0->unk70_21)) {
        modelRender_setVertexList(actor_getCurrentVertexList(arg0, model));
    }
    modelRender_setDepthMode(1);
    func_80103D70(arg0);
    arg0->unk7C_12 = TRUE;
}

void func_80800148_chbouncycastle(Actor* arg0)
{
    GlIdMake *id;

    id = func_801065A4(arg0);
    if (id) {
        _glidmake_entrypoint_4(id);
    }
    func_8010647C(arg0, _glidmake_entrypoint_5(arg0->unk0->unk14, NULL));
}

void func_80800198_chbouncycastle(Actor* arg0, GraphicsBuffers* arg1)
{
    BouncyCastleData* data;

    data = actor_getAdditionalMem(arg0, 0);
    modelRender_setPreDrawCallback((void (*)(void *)) _chbouncycastle_entrypoint_4, arg0);
    func_800DE448(NULL, NULL, arg0->scale, NULL, func_8010347C(arg0->unk0));
    if (arg0->unk7C_12) {
        func_80103AA0(arg0->unk0)->unk28 = data->unk0;
        if (arg0->unk79_4 != 0) {
            arg0->unk79_4--;
            if (arg0->unk79_4 == 0) {
                func_80800148_chbouncycastle(arg0);
            }
        }
    }
}

void func_80800254_chbouncycastle(Actor* arg0)
{
    s32 state;

    state = arg0->unk70_10;
    if (state == 2) {
        func_8080051C_chbouncycastle(arg0);
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 3);
            flag_setValueTrue(FLAG_0B2_WW_CRAZY_CASTLE_INFLATED);
            arg0->unk79_4 = 3;
        }
        state = arg0->unk70_10;
    }
    if (state == 2 || arg0->unk79_4 != 0) {
        arg0->unk74_22 = TRUE;
    } else {
        arg0->unk74_22 = FALSE;
    }
}

s32 func_80800308_chbouncycastle(Actor* arg0, s32 msg, s32 arg2)
{
    BouncyCastleData* data;
    Actor* spawned;

    switch (msg) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg2 == 1) {
                _capod_entrypoint_14();
                _capod_entrypoint_13(arg0->unk0, NULL, 0xA, 0x2910);
                actor_queueSpawnCall(arg0, 0x210);
                return 4;
            }
            return 3;

        case EVENT_49_MAP_LOADED:
            if (arg2 == 0x20) {
                func_80102424(arg0, 2);
                func_80101EE4(arg0, 0.2159091f);
                arg0->unk79_4 = 0;
                _capod_entrypoint_13(arg0->unk0, NULL, 1, 0x2830);
                return TRUE;
            }
            return FALSE;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            data = actor_getAdditionalMem(arg0, 0);
            spawned = func_80108528(PROP_210_SHOCK_SPRING_PAD, data->unk4.position, data->unk4.rotation, &arg0);
            spawned->unk74_7 = data->unk4.type;
            _chappearfx_entrypoint_1(spawned, 0x22, 1, 1.0f);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080045C_chbouncycastle(Actor* arg0)
{
    BouncyCastleData* data;

    data = actor_getAdditionalMem(arg0, 0);
    _subaddiemarker_entrypoint_0(arg0, PROP_154_POINT_A_UNKNOWN, &data->unk4, 1);
    if (!flag_getValue(FLAG_0B2_WW_CRAZY_CASTLE_INFLATED)) {
        func_80102424(arg0, 1);
        func_80101EE4(arg0, 0.2159091f);
    } else {
        func_80108A30(0x210, data->unk4.position, data->unk4.rotation, data->unk4.type);
        func_80102424(arg0, 3);
    }
    arg0->unk79_4 = 3;
    if (map_getCurrent() != MAP_E1_WW_CRAZY_CASTLE_STOCKADE) {
        func_8010A624(arg0);
    }
}

void func_8080051C_chbouncycastle(Actor* arg0)
{
    s32 i;
    s32 count;
    f32 pitch;
    u8 id;

    count = 4;
    for (i = 0; i < count; i++) {
        if (func_80101E14(arg0, D_80800A5C_chbouncycastle[i])) {
            pitch = ml_map_f(i, 0.0f, count - 1, 0.3f, 0.5f);
            id = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
            func_800C3868(id, 0.15f, 0.25f, pitch, pitch + 0.12f);
            sfxsource_runCommandList(id, arg0->position, D_80800A50_chbouncycastle);
        }
    }
}

void func_80800670_chbouncycastle(Actor* arg0)
{
    arg0->actorData[4] = func_800CBDD4(arg0->position, 100, 1);
    if (arg0->actorData[4] != -1) {
        func_800CBB80(arg0->actorData[4], flag_getValue(FLAG_0B2_WW_CRAZY_CASTLE_INFLATED));
    }
}

void func_808006C4_chbouncycastle(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 2:
            if (timer_reachedZero(&arg0->unk58)) {
                collectable_spawnItem(JIGGY_19_WW_BALLOON_BURST, TYPE_1_JIGGY, NULL, 1, NULL);
                func_80101FDC(arg0, 1);
            }
            break;

        case 3:
            if (timer_reachedZero(&arg0->unk58)) {
                collectable_spawnItem(JIGGY_15_WW_HOOP_HURRY, TYPE_1_JIGGY, NULL, 1, NULL);
                func_80101FDC(arg0, 1);
            }
            break;
    }
}

s32 func_80800774_chbouncycastle(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_49_MAP_LOADED) {
        if (_glcutDll_entrypoint_19(0x22)) {
            _capod_entrypoint_13(arg0->unk0, NULL, 0xF, 0x2910);
            func_80101FDC(arg0, 2);
            arg0->unk58 = 0.15f;
            return TRUE;
        }
        if (_glcutDll_entrypoint_19(0x21)) {
            _capod_entrypoint_13(arg0->unk0, NULL, 0xC, 0x2910);
            func_80101FDC(arg0, 3);
            arg0->unk58 = 0.15f;
            return TRUE;
        }
    }
    return FALSE;
}

void func_80800828_chbouncycastle(Actor *arg0)
{
}

s32 func_80800830_chbouncycastle(Actor* arg0, s32 msg, s32 arg2)
{
    s32 state;
    s32 id;

    if (msg == EVENT_95_ACTOR_SPAWNED) {
        state = (arg0->unk6C_9 == PROP_3C7_WW_CRAZY_CASTLE_LOBBY_BK_BARRIER) ? 1 : 0xB;
        id = (arg0->unk6C_9 == PROP_3C7_WW_CRAZY_CASTLE_LOBBY_BK_BARRIER) ? 2 : 1;
        if (func_8010D278() == state) {
            func_800BF744(id, 0);
            func_8010A624(arg0);
            arg0->unk64_16 = FALSE;
            return TRUE;
        }
        func_800BF744(id, 1);
        return TRUE;
    }
    return FALSE;
}
