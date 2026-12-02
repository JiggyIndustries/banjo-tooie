#include "ch/volcanobits.h"

typedef struct {
    /* 0x00 */ s32 id;
    /* 0x04 */ f32 timer;
    /* 0x08 */ f32 height;
} VolcanoBitsEntry;

typedef struct {
    /* 0x00 */ VolcanoBitsEntry entries[8];
    /* 0x60 */ s32 count;
    /* 0x64 */ f32 timer;
} VolcanoBitsMem;

typedef struct {
    /* 0x00 */ f32 duration;
    /* 0x04 */ s16 height;
    /* 0x06 */ s16 flag;
    /* 0x08 */ s16 unk8;
} VolcanoBitsConfig;

typedef struct {
    /* 0x00 */ s32 light;
    /* 0x04 */ u8 pad4[0xC];
    /* 0x10 */ f32 velocity[3];
} VolcanoBitsRockData;

typedef struct {
    /* 0x00 */ f32 end[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 start[3];
} VolcanoBitsPlatformData;

#define ROCK_DATA(a) ((VolcanoBitsRockData*)(a)->actorData)
#define PLATFORM_DATA(a) ((VolcanoBitsPlatformData*)(a)->actorData)

void func_80800914_chvolcanobits(Actor* this);
void func_80800D6C_chvolcanobits(Actor* this);
void func_80800EF0_chvolcanobits(Actor* this);
void func_80801040_chvolcanobits(Actor* this);
VolcanoBitsConfig* func_8080108C_chvolcanobits(Actor* this);

extern ActorAnimation D_8011A270[];

void func_80800170_chvolcanobits(Actor* this);
void func_8080061C_chvolcanobits(Actor* this);
void func_80800030_chvolcanobits(Actor* this);
s32 func_8080027C_chvolcanobits(Actor* this, s32 msg, s32 arg2);
void func_80800664_chvolcanobits(Actor* this);
void func_8080086C_chvolcanobits(Actor* this);
void func_8080065C_chvolcanobits(Actor *arg0);
s32 func_808008A4_chvolcanobits(Actor* this, s32 msg, s32 arg2);
void func_808009A8_chvolcanobits(Actor* this);
s32 func_80800A04_chvolcanobits(Actor* this, s32 msg, s32 arg2);
void func_80800B20_chvolcanobits(Actor* this);
void func_80800AEC_chvolcanobits(Actor* this);
s32 func_80800C5C_chvolcanobits(Actor* this, s32 msg, s32 arg2);

s32 D_80801100_chvolcanobits[3] = {255, 255, 255};
VolcanoBitsConfig D_8080110C_chvolcanobits[6] = {{4.0f, 600, FLAG_31C_HFP_VOLCANO_SWITCH_1_PRESSED, 0}, {5.0f, 900, FLAG_31D_HFP_VOLCANO_SWITCH_2_PRESSED, 3}, {5.0f, 950, FLAG_31E_HFP_VOLCANO_SWITCH_3_PRESSED, 6}, {3.0f, 500, FLAG_31F_HFP_VOLCANO_SWITCH_4_PRESSED,
    9}, {5.0f, 950, FLAG_320_HFP_VOLCANO_SWITCH_5_PRESSED, 11}, {5.0f, 900, FLAG_321_HFP_VOLCANO_SWITCH_JIGGY_PRESSED, 15}};
ActorData D_80801154_chvolcanobits = {MARKER_336_HFP_VOLCANO_ROCK_SPAWNER, PROP_424_HFP_VOLCANO_ROCK_SPAWNER, 0, 1, NULL, func_80800170_chvolcanobits, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 0}}, func_8080061C_chvolcanobits, NULL, 0x68, 0, func_80800030_chvolcanobits,
    actor_new, {{-32768, 1538}}, func_8080027C_chvolcanobits, NULL};
ActorData D_8080119C_chvolcanobits = {MARKER_337_HFP_VOLCANO_ROCK, PROP_425_HFP_VOLCANO_ROCK, ASSET_7BB_MODEL_HFP_VOLCANO_ROCK, 1, NULL, func_80800664_chvolcanobits, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 0}}, func_8080086C_chvolcanobits, func_80108ED0, 0, 0,
    func_8080065C_chvolcanobits, actor_new, {{-32768, 17410}}, func_808008A4_chvolcanobits,
    NULL};
ActorData D_808011E4_chvolcanobits = {MARKER_343_SWITCH, PROP_429_HFP_VOLCANO_SWITCH, ASSET_945_MODEL_HFP_VOLCANO_SWITCH, 1, D_8011A270, _chswitch_update, func_80105834, actor_drawWithPreDrawEvent,
    0, 0, 0.0f, 0, 0, {{16384, 2060}}, NULL, NULL, 0, 0, func_808009A8_chvolcanobits,
    actor_new, {{-32760, 11282}}, func_80800A04_chvolcanobits, NULL};
ActorData D_8080122C_chvolcanobits = {MARKER_158_GENERIC, PROP_42A_HFP_VOLCANO_PLATFORM, 0, 1, NULL, func_80800B20_chvolcanobits, func_80105834, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0xC, 0, func_80800AEC_chvolcanobits,
    actor_new, {{-32768, 3586}}, func_80800C5C_chvolcanobits, NULL};
s16 D_80801274_chvolcanobits[10] = {19, SFX_483_FIRE_CRACKING, 14, 64, 89, 25, 24, 20, 0, 0};
s16 D_80801288_chvolcanobits[10] = {19, SFX_413_EXPLOSION_1, 13, 140, 166, 1, 800, 4000, 0, 0};
s16 D_8080129C_chvolcanobits[8] = {19, SFX_413_EXPLOSION_1, 10, 281, 24, 2, 0, 0};
s16 D_808012AC_chvolcanobits[32] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 22, 4608, 50, 2, 21, 0, 204, 34, 460, 512, 76, 102, 43, 153, 204, 27, 300, 300, 24, 0,
    0, 6400, 6400, 23, 128, 32, -128, 128, 282, 0
};
s16 D_808012EC_chvolcanobits[10] = {19, SFX_4A9_UNKNOWN, 22, 22000, 2, 0, 0, 0, 0, 0};

ActorData* chvolcanobits_entrypoint_0(void)
{
    return &D_80801154_chvolcanobits;
}
ActorData* chvolcanobits_entrypoint_1(void)
{
    return &D_8080119C_chvolcanobits;
}
ActorData* chvolcanobits_entrypoint_2(void)
{
    return &D_808011E4_chvolcanobits;
}
ActorData* chvolcanobits_entrypoint_3(void)
{
    return &D_8080122C_chvolcanobits;
}
void func_80800030_chvolcanobits(Actor* this)
{
    Prop* props[8];
    VolcanoBitsMem* mem;
    s32 count;
    s32 i;
    s32 id;
    f32 pos[3];

    mem = actor_getAdditionalMem(this, 0);
    count = _gccubesearch_entrypoint_9(PROP_154_POINT_A_UNKNOWN, props, 8);
    mem->count = 0;
    for (i = 0; i < count; i++) {
        ml_vec3s_to_vec3f(pos, props[i]->position);
        id = func_800CBC3C(pos);
        if (id != -1) {
            mem->entries[mem->count].height = pos[1];
            mem->entries[mem->count].timer = rand_fBounded(3.0f, 5.0f);
            mem->entries[mem->count].id = id;
            mem->count++;
        }
    }
    mem->timer = 6.4f;
}

void func_80800170_chvolcanobits(Actor* this)
{
    VolcanoBitsMem* mem;
    s32 i;
    s16 payload[2];
    s16 payload2[2];

    mem = actor_getAdditionalMem(this, 0);
    for (i = 0; i < mem->count; i++) {
        if (timer_reachedZero(&mem->entries[i].timer)) {
            payload[0] = i;
            payload[1] = 0;
            actor_queueSpawnCall(this, *(u32*)payload);
        }
    }
    _subaddieaudioloop_entrypoint_4(this, NULL, 1, D_80801274_chvolcanobits);
    switch (map_getCurrent()) {
        case MAP_129_HFP_LAVA_TRAIN_STATION:
            if (_glcutDll_entrypoint_19(0x70) && timer_reachedZero(&mem->timer)) {
                payload2[0] = -1;
                payload2[1] = 1;
                actor_queueSpawnCall(this, *(u32*)payload2);
            }
            break;

        case MAP_133_HFP_INSIDE_VOLCANO:
            break;
    }
}

s32 func_8080027C_chvolcanobits(Actor* this, s32 msg, s32 arg2)
{
    VolcanoBitsMem* mem;
    Actor* rock;
    f32 pos[3];
    s32 index;

    mem = actor_getAdditionalMem(this, 0);
    switch (msg) {
        case EVENT_3D_SPAWN_QUEUE_CALL:
            switch (((s16*)&arg2)[1]) {
                case 0:
                    index = ((s16*)&arg2)[0];
                    func_800CD08C(mem->entries[index].id, pos);
                    pos[1] = mem->entries[index].height;
                    mem->entries[index].timer = rand_fBounded(3.0f, 5.0f);
                    rock = func_80108528(PROP_425_HFP_VOLCANO_ROCK, pos, 0, &this);
                    ml_vec3f_assign_value(ROCK_DATA(rock)->velocity, rand_fBounded(-200.0f, 200.0f), rand_fBounded(600.0f, 1200.0f), rand_fBounded(-200.0f, 200.0f));
                    func_80102FDC(rock, rand_fBounded(0.8f, 1.2f));
                    rock->unk54 = (rand_percentChance(0.5f) ? 1.0f : -1.0f) * rand_fBounded(100.0f, 200.0f);
                    rock->unk50 = (rand_percentChance(0.5f) ? 1.0f : -1.0f) * rand_fBounded(60.0f, 120.0f);
                    rock->unk64_20 = rand_percentChance(0.6f);
                    rock->unk58 = rand_fBounded(0.8f, 1.2f);
                    break;

                case 1:
                    ml_vec3f_assign_value(pos, 250.0f, -815.0f, -400.0f);
                    rock = func_80108528(PROP_425_HFP_VOLCANO_ROCK, pos, 0, &this);
                    ml_vec3f_assign_value(ROCK_DATA(rock)->velocity, 0.0f, 1200.0f, 0.0f);
                    func_80102FDC(rock, rand_fBounded(0.8f, 1.2f));
                    rock->unk54 = (rand_percentChance(0.5f) ? 1.0f : -1.0f) * rand_fBounded(100.0f, 200.0f);
                    rock->unk50 = (rand_percentChance(0.5f) ? 1.0f : -1.0f) * rand_fBounded(60.0f, 120.0f);
                    rock->unk64_20 = TRUE;
                    rock->unk64_19 = TRUE;
                    rock->unk58 = 2.0f;
                    break;
            }
            break;

        case EVENT_95_ACTOR_SPAWNED:
            if (map_getCurrent() == MAP_133_HFP_INSIDE_VOLCANO) {
                hudtimer_pushWaterType(5);
                this->unk64_20 = TRUE;
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080061C_chvolcanobits(Actor* this)
{
    if (this->unk64_20) {
        hudtimer_popWaterType();
        this->unk64_20 = FALSE;
    }
}

void func_8080065C_chvolcanobits(Actor *arg0)
{
}
void func_80800664_chvolcanobits(Actor* this)
{
    f32 dt;
    f32 pos[3];
    s32 pad;

    dt = time_getDelta();
    this->rotation[1] = ml_normalizeAngle_f(this->rotation[1] + this->unk54 * dt);
    this->rotation[0] = ml_normalizeAngle_f(this->rotation[0] + this->unk50 * dt);
    if (this->unk70_10 == 1) {
        if (!func_800BFA1C(this->position) && ROCK_DATA(this)->velocity[1] < 0.0f) {
            actor_mark_delete(this);
            return;
        }
        ROCK_DATA(this)->velocity[1] -= dt * 800.0f;
        func_80800914_chvolcanobits(this);
        if ((func_8010B990(this, 0x400007) & 0x20) || (this->unk64_20 && timer_reachedZero(&this->unk58))) {
            func_800C8E54(ROCK_DATA(this)->light, 400.0f, 1000.0f);
            light_setColors(ROCK_DATA(this)->light, D_80801100_chvolcanobits);
            ROCK_DATA(this)->light = _chlightfader_entrypoint_1(ROCK_DATA(this)->light, 1.8f, 2);
            func_800BBCB8(this->position, NULL, 1.0f, 1, _fxgenlist_entrypoint_2());
            _subaddieaudioquick_entrypoint_2(this, this->position, this->unk64_19 ? D_8080129C_chvolcanobits : D_80801288_chvolcanobits);
            ml_vec3f_copy(pos, this->position);
            pos[1] -= this->scale * 10.0f;
            _chexploder_entrypoint_3(this, pos, 0x1C);
            func_80101FDC(this, 2);
        }
        if (!globalTimer_getTimeMasked(1)) {
            func_800BABB8(func_800B5BE4(0x18), this->position, NULL, 1.0f, D_808012AC_chvolcanobits);
        }
    }
}

void func_8080086C_chvolcanobits(Actor* this)
{
    if (ROCK_DATA(this)->light != 0) {
        func_800C8B84(ROCK_DATA(this)->light);
        ROCK_DATA(this)->light = 0;
    }
}

s32 func_808008A4_chvolcanobits(Actor* this, s32 msg, s32 arg2)
{
    Actor* actor;

    if (msg == EVENT_90_EXPLODER_CREATED) {
        actor = actorList_getFromMarker(event_getPointer());
        _chexploder_entrypoint_6(actor, 1200.0f, 1400.0f);
        _subaddiefade_entrypoint_3(actor);
        return TRUE;
    }
    if (msg == EVENT_95_ACTOR_SPAWNED) {
        ROCK_DATA(this)->light = 0;
        return TRUE;
    }
    return FALSE;
}

void func_80800914_chvolcanobits(Actor* this)
{
    s32 color[3];

    if (ROCK_DATA(this)->light == 0) {
        ROCK_DATA(this)->light = light_createNew();
        func_800C8E54(ROCK_DATA(this)->light, 200.0f, 800.0f);
    }
    light_setPosition(ROCK_DATA(this)->light, this->position);
    func_800F2F60(color, D_80801100_chvolcanobits, rand_fBounded(0.8f, 1.0f));
    light_setColors(ROCK_DATA(this)->light, color);
}

void func_808009A8_chvolcanobits(Actor* this)
{
    VolcanoBitsConfig* config;

    config = func_8080108C_chvolcanobits(this);
    _subaddiefind_entrypoint_10(this, PROP_42A_HFP_VOLCANO_PLATFORM, this->unk74_7);
    _chswitch_entrypoint_7(this, config->flag);
    _chswitch_entrypoint_9(this);
}

s32 func_80800A04_chvolcanobits(Actor* this, s32 msg, s32 arg2)
{
    s32 index;
    s32 i;

    switch (msg) {
        case EVENT_07_ACTIVATE:
            if (this->unk74_7 == 0x37) {
                collectable_spawnItem(JIGGY_3E_HFP_INSIDE_THE_VOLCANO, TYPE_1_JIGGY, NULL, 1, NULL);
            }
            event_sendToActorByMarker(this->unk3C, EVENT_0A_TRIGGER, 0);
            break;

        case EVENT_1F_ACTOR_PRE_DRAW:
            index = this->unk74_7 - 0x32;
            actor_predrawMethod(this);
            for (i = 0; i < 6; i++) {
                modelRender_setAppendageVisibility(i + 1, index == i);
            }
            break;

        default:
            return _chswitch_entrypoint_10(this, msg, arg2);
    }
    return TRUE;
}

void func_80800AEC_chvolcanobits(Actor* this)
{
    ml_vec3f_copy(actor_getAdditionalMem(this, 0), this->position);
}

void func_80800B20_chvolcanobits(Actor* this)
{
    VolcanoBitsConfig* config;
    s32 done;

    config = func_8080108C_chvolcanobits(this);
    switch (this->unk70_10) {
        case 1:
        case 3:
            if (--this->unk79_4 == 0) {
                func_80103110(this, 0);
            }
            break;

        case 2:
            done = timer_reachedZero(&this->unk58);
            ml_vec3f_interpolate(this->position, PLATFORM_DATA(this)->start, PLATFORM_DATA(this)->end, func_800F12D4(this->unk58, 0.0f, config->duration, 1.0f, 0.0f));
            if (this->unk3C != NULL) {
                actorList_getFromMarker(this->unk3C)->position[1] = this->position[1] + this->unk54;
            }
            if (done) {
                flag_setValueTrue(config->flag);
                this->unk79_4 = 2;
                func_80101FDC(this, 3);
                sfxsource_freeSfxsourceByIndex(this->unk5F);
                this->unk5F = 0;
            } else {
                func_80800D6C_chvolcanobits(this);
            }
            break;
    }
    func_80801040_chvolcanobits(this);
}

s32 func_80800C5C_chvolcanobits(Actor* this, s32 msg, s32 arg2)
{
    VolcanoBitsConfig* config;
    s32 id;

    if (msg == EVENT_0A_TRIGGER) {
        config = func_8080108C_chvolcanobits(this);
        id = func_800E1540(0);
        func_800E1378(id);
        func_800E13F0(id, 5.0f);
        func_800E1410(id, -5.0f, config->duration * 0.95f);
        func_800187B4(0, 3.0f, 1.0f, config->duration * 0.95f);
        func_80101FDC(this, 2);
        func_80103110(this, 1);
        this->unk58 = config->duration;
        if (config->unk8 != -1) {
            _capod_entrypoint_13(this->unk0, NULL, config->unk8, 0x10);
        }
        return TRUE;
    }
    if (msg == EVENT_95_ACTOR_SPAWNED) {
        func_80800EF0_chvolcanobits(this);
        return TRUE;
    }
    return FALSE;
}

void func_80800D6C_chvolcanobits(Actor* this)
{
    if (_subaddieaudioloop_entrypoint_4(this, actor_getAdditionalMem(this, 0), 1, D_808012EC_chvolcanobits)) {
        _subaddieaudioloop_entrypoint_1(this, func_800F12D4(this->unk58, 0.0f, func_8080108C_chvolcanobits(this)->duration * 0.6f, 32767.0f, 22000.0f));
    }
}

void chvolcanobits_entrypoint_4(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* marker)
{
    Actor* actor;
    Vtx* end;
    s32 i;

    actor = actorList_getFromMarker(marker);
    for (end = dst + count; dst < end; dst++, src++) {
        for (i = 0; i < 3; i++) {
            dst->v.ob[i] = src->v.ob[i] + actor->position[i];
        }
    }
}

void func_80800EF0_chvolcanobits(Actor* this)
{
    VolcanoBitsConfig* config;
    Actor* child;

    config = func_8080108C_chvolcanobits(this);
    child = NULL;
    _subaddiefind_entrypoint_10(this, PROP_429_HFP_VOLCANO_SWITCH, this->unk74_7 + 1);
    ml_vec3f_clear(this->position);
    ml_vec3f_clear(PLATFORM_DATA(this)->end);
    ml_vec3f_clear(PLATFORM_DATA(this)->start);
    PLATFORM_DATA(this)->start[1] -= config->height;
    if (this->unk3C != NULL) {
        child = actorList_getFromMarker(this->unk3C);
    }
    if (child != NULL) {
        this->unk54 = child->position[1] - this->position[1];
    }
    if (flag_getValue(config->flag)) {
        ml_vec3f_copy(this->position, PLATFORM_DATA(this)->end);
        func_80101FDC(this, 3);
        actor_mark_delete(this);
    } else {
        ml_vec3f_copy(this->position, PLATFORM_DATA(this)->start);
        func_80101FDC(this, 1);
        func_80103110(this, 1);
        this->unk79_4 = 2;
    }
    if (child != NULL) {
        child->position[1] = this->position[1] + this->unk54;
    }
    this->unk5F = 0;
    func_80801040_chvolcanobits(this);
}

void func_80801040_chvolcanobits(Actor* this)
{
    GlIdMake *model;

    model = func_800BEA88(0);
    if (model != NULL) {
        _glid_entrypoint_0(model, this->unk74_7 - 0x31, (GlIdRunFunc) _chvolcanobits_entrypoint_4, this->unk0);
    }
}

VolcanoBitsConfig* func_8080108C_chvolcanobits(Actor* this)
{
    s32 index;

    index = this->unk74_7 - 0x32;
    return &D_8080110C_chvolcanobits[index];
}
