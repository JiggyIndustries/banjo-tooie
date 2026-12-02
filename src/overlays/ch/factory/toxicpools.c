#include "ch/factory/toxicpools.h"
#include "ch/switch.h"

typedef struct {
    /* 0x00 */ s16 wibble;
    /* 0x02 */ s16 state;
    /* 0x04 */ f32 timer;
} ToxicPoolsSwitchMem;

typedef struct {
    /* 0x00 */ s16 id;
    /* 0x04 */ f32 position[3];
    /* 0x10 */ f32 respawn[3];
} ToxicPoolsEntry;

typedef struct {
    /* 0x00 */ s16 current;
    /* 0x02 */ s16 count;
    /* 0x04 */ ToxicPoolsEntry entries[8];
} ToxicPoolsMem;

void func_80800270_chfactorytoxicpools(Actor* this);
void func_808004A4_chfactorytoxicpools(Actor* this);
void func_80800898_chfactorytoxicpools(Actor* this);

extern ActorAnimation D_8011A270[];

void func_808000D0_chfactorytoxicpools(Actor* this);
void func_80800024_chfactorytoxicpools(Actor* this);
s32 func_80800190_chfactorytoxicpools(Actor* this, s32 msg, s32 arg2);
void func_80800338_chfactorytoxicpools(Actor* this);
void func_808002B8_chfactorytoxicpools(Actor* this);
s32 func_808003DC_chfactorytoxicpools(Actor* this, s32 msg, s32 arg2);
void func_80800670_chfactorytoxicpools(Actor* this);
void func_8080057C_chfactorytoxicpools(Actor* this);

ActorData D_80800940_chfactorytoxicpools = {MARKER_343_SWITCH, PROP_3C4_GI_WASTE_DISPOSAL_SWITCH, ASSET_7C1_MODEL_GI_WASTE_DISPOSAL_SWITCH, 1, D_8011A270, func_808000D0_chfactorytoxicpools, func_80102EC0,
    actor_draw, 0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, NULL, 0, 8, func_80800024_chfactorytoxicpools,
    actor_new, {{-32760, 11282}}, func_80800190_chfactorytoxicpools, NULL};
ActorData D_80800988_chfactorytoxicpools = {MARKER_343_SWITCH, PROP_3C5_GI_TOXIC_WASTE_SWITCH, ASSET_749_MODEL_SWITCH_UNKNOWN, 1, D_8011A298, func_80800338_chfactorytoxicpools, func_80102EC0,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 2060}}, NULL, _chswitch_entrypoint_0, 0,
    8, func_808002B8_chfactorytoxicpools, actor_new, {{-32760, 9232}}, func_808003DC_chfactorytoxicpools,
    NULL};
ActorData D_808009D0_chfactorytoxicpools = {MARKER_034_GI_TOXIC_POOL_CONTROLLER, PROP_432_GI_TOXIC_POOL_CONTROLLER, 0, 1, NULL, func_80800670_chfactorytoxicpools, func_80102EC0, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0xE4, 0, func_8080057C_chfactorytoxicpools,
    actor_new, {{-32768, 9730}}, NULL, NULL};
s16 D_80800A18_chfactorytoxicpools[16] = {19, SFX_56A_DRAIN_LOOP, 24, 10, 192, 12, 0, 1843, 192, 268, 21, 51, 1868, 128, 20, 0};
s16 D_80800A38_chfactorytoxicpools[30] = {
    29, ASSET_95C_SPRITE_PARTICLE_UNKNOWN, 44, 0, 30, 0, 0, 60, 0, 27, 10, 20, 34, 25, 51, 12, 25, 21, 51, 204, 11, 20, 120, 20,
    -5, 43, 460, 563, 0, 0
};
s16 D_80800A74_chfactorytoxicpools[30] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 27, 43, 70, 45, 29, 48, 11, 18, 45, 30, 0, 32, -14593, -26715, 22, 512, 21, 51, 179,
    43, 514, 616, 34, 204, 307, 460, 563, 0
};
s16 D_80800AB0_chfactorytoxicpools[12] = {19, SFX_4DC_SIZZLING_NOISE, 13, 256, 332, 21, 0, 128, 102, 2, 0, 0};
f32 D_80800AC8_chfactorytoxicpools[3] = {0.0f, -1.3e+02f, 0.0f};

ActorData* chfactorytoxicpools_entrypoint_0(void)
{
    return &D_80800940_chfactorytoxicpools;
}
ActorData* chfactorytoxicpools_entrypoint_1(void)
{
    return &D_80800988_chfactorytoxicpools;
}
ActorData* chfactorytoxicpools_entrypoint_2(void)
{
    return &D_808009D0_chfactorytoxicpools;
}
void func_80800024_chfactorytoxicpools(Actor* this)
{
    ToxicPoolsSwitchMem* mem;
    s32 drained;

    mem = actor_getAdditionalMem(this, 1);
    drained = flag_getValue(FLAG_18E_GI_WASTE_DISPOSAL_SWITCH_PRESSED);
    if (_chswitch_entrypoint_7(this, FLAG_18E_GI_WASTE_DISPOSAL_SWITCH_PRESSED)) {
        func_80103110(this, 0);
    }
    mem->timer = 8.0f;
    mem->wibble = drained ? 900 : 0;
    mem->state = drained ? 2 : 0;
    if (drained) {
        actor_disableCollision(this);
    }
}

void func_808000D0_chfactorytoxicpools(Actor* this)
{
    ToxicPoolsSwitchMem* mem;
    s32 done;

    mem = actor_getAdditionalMem(this, 1);
    switch (mem->state) {
        case 0:
            _chswitch_update(this);
            break;

        case 1:
            done = timer_reachedZero(&mem->timer);
            mem->wibble = func_800F12D4(mem->timer, 0.0f, 8.0f, 900.0f, 0.0f);
            if (done) {
                mem->state = 2;
                func_80103110(this, 0);
            }
            break;
    }
    func_80800270_chfactorytoxicpools(this);
}

s32 func_80800190_chfactorytoxicpools(Actor* this, s32 msg, s32 arg2)
{
    ToxicPoolsSwitchMem* mem;

    switch (msg) {
        case EVENT_07_ACTIVATE:
            mem = actor_getAdditionalMem(this, 1);
            func_80103110(this, 1);
            actor_disableCollision(this);
            mem->state = 1;
            _capod_entrypoint_13(this->unk0, NULL, 0, 0x10);
            sfx_playCommandList(this->position, D_80800A18_chfactorytoxicpools);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            _idworldmake_entrypoint_1(func_800BEA88(1), 0x659, 1, 1);
            func_80800270_chfactorytoxicpools(this);

        default:
            return _chswitch_entrypoint_10(this, msg, arg2);
    }
    return TRUE;
}

void func_80800270_chfactorytoxicpools(Actor* this)
{
    ToxicPoolsSwitchMem* mem;

    mem = actor_getAdditionalMem(this, 1);
    _idwibble_entrypoint_5(_idworld_entrypoint_4(func_800BEA88(1), 1), mem->wibble);
}

void func_808002B8_chfactorytoxicpools(Actor* this)
{
    ToxicPoolsSwitchMem* mem;
    s32 drained;

    mem = actor_getAdditionalMem(this, 1);
    drained = flag_getValue(FLAG_166_GI_WASTE_DISPOSAL_TOXIC_WASTE_LOWERED);
    _chswitch_entrypoint_14(this, FLAG_166_GI_WASTE_DISPOSAL_TOXIC_WASTE_LOWERED);
    mem->timer = 1.0f;
    mem->state = drained ? 2 : 0;
    if (drained) {
        actor_disableCollision(this);
    }
    func_80105010(this);
}

void func_80800338_chfactorytoxicpools(Actor* this)
{
    ToxicPoolsSwitchMem* mem;

    mem = actor_getAdditionalMem(this, 1);
    switch (mem->state) {
        case 0:
            _chswitch_entrypoint_13(this);
            break;

        case 1:
            if (timer_reachedZero(&mem->timer)) {
                func_80103110(this, 0);
                mem->state = 2;
                func_800F82D4(character_getActiveIndex(), 0);
                _capod_entrypoint_13(this->unk0, NULL, 0x12, 0x2030);
            }
            break;
    }
}

s32 func_808003DC_chfactorytoxicpools(Actor* this, s32 msg, s32 arg2)
{
    ToxicPoolsSwitchMem* mem;

    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            func_808004A4_chfactorytoxicpools(this);
            break;

        case EVENT_07_ACTIVATE:
            mem = actor_getAdditionalMem(this, 1);
            func_80103110(this, 1);
            actor_disableCollision(this);
            mem->state = 1;
            func_800F8300(character_getActiveIndex(), 2, this->position);
            break;

        case EVENT_0B_CAMERA_PATH_ENDED:
            _capod_entrypoint_14();
            _glcutDll_entrypoint_6(MAP_1A7_JRL_JOLLY_ROGERS_LAGOON, 0x2A);
            return 4;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808004A4_chfactorytoxicpools(Actor* this)
{
    GlIdMake *id;

    id = func_800BEA88(1);
    if (id) {
        _idworldmake_entrypoint_1(id, 0x7D, 2, 1);
        _glid_entrypoint_0(id, 2, (GlIdRunFunc) _chfactorytoxicpools_entrypoint_3, this->unk0);
    }
}

void chfactorytoxicpools_entrypoint_3(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4)
{
    Vtx* end;
    s16 offset;

    offset = flag_getValue(FLAG_166_GI_WASTE_DISPOSAL_TOXIC_WASTE_LOWERED) ? -300 : 0;
    for (end = src + count; src < end; src++, dst++) {
        dst->v.ob[1] = src->v.ob[1] + offset;
    }
}

void func_8080057C_chfactorytoxicpools(Actor* this)
{
    ToxicPoolsMem* mem;
    Prop* props[8];
    s32 i;
    f32 pos[3];

    mem = actor_getAdditionalMem(this, 0);
    mem->count = _gccubesearch_entrypoint_9(PROP_154_POINT_A_UNKNOWN, props, 8);
    for (i = 0; i < mem->count; i++) {
        ml_vec3s_to_vec3f(pos, props[i]->position);
        mem->entries[i].id = func_800CBC3C(pos);
        ml_vec3f_clear(mem->entries[i].respawn);
        ml_vec3f_copy(mem->entries[i].position, pos);
    }
    mem->current = -1;
    this->unk58 = 1.2f;
}

void func_80800670_chfactorytoxicpools(Actor* this)
{
    ToxicPoolsMem* mem;
    s32 character;
    s32 i;
    s32 state;
    f32 pos[3];
    f32 height;
    s32 result;
    s32 onGround;

    mem = actor_getAdditionalMem(this, 0);
    switch (this->unk70_10) {
        case 1:
            character = character_getActiveIndex();
            if (func_800F6A38(character)) {
                state = func_800F5C94(character);
                result = func_800F5D18(character);
                if (state != 0xC && state != 0xE && result && timer_reachedZero(&this->unk58)) {
                    func_800F7D90(character, 0x52, mem->entries[mem->current].respawn, 1);
                    func_80101FDC(this, 2);
                    func_80800898_chfactorytoxicpools(this);
                    this->unk58 = 2.5f;
                }
            } else {
                character_getCoords(character, pos);
                for (i = 0; i < mem->count; i++) {
                    height = character_getGroundHeight(character);
                    onGround = height != -18000.0f;
                    if (onGround) {
                        pos[1] = height;
                    } else {
                        pos[1] = mem->entries[i].respawn[1];
                    }
                    if (func_800CC338(pos, mem->entries[i].id, 0) != -1) {
                        if (!onGround) {
                            ml_vec3f_copy(mem->entries[i].respawn, mem->entries[i].position);
                        } else {
                            ml_vec3f_copy(mem->entries[i].respawn, pos);
                        }
                        mem->current = i;
                    }
                }
                this->unk58 = 1.2f;
            }
            break;

        case 2:
            if (timer_reachedZero(&this->unk58) && character_getCurrentHealth(character_getActiveIndex()) > 0) {
                func_80101FDC(this, 1);
                this->unk58 = 1.2f;
            }
            break;
    }
}

void func_80800898_chfactorytoxicpools(Actor* this)
{
    f32 pos[3];
    f32 coords[3];

    character_getCoords(character_getActiveIndex(), coords);
    func_800BBCB8(coords, NULL, 1.0f, 8, D_80800A38_chfactorytoxicpools);
    ml_vec3f_sum(pos, coords, D_80800AC8_chfactorytoxicpools);
    func_800BBCB8(coords, pos, 1.0f, 4, D_80800A74_chfactorytoxicpools);
    _subaddieaudioquick_entrypoint_2(this, coords, D_80800AB0_chfactorytoxicpools);
}
