#include "ch/rainbow.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 position[3];
    /* 0x14 */ f32 unk14[3];
} RainbowMem;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ f32 unk1C;
} RainbowData;


#define RAINBOW_DATA(a) ((RainbowData*)(a)->actorData)

void func_80800270_chrainbow(Actor* this, s32 state);
void func_80800440_chrainbow(Actor* this);
void func_808005E0_chrainbow(f32 position[3], s32 arg1);
void func_8080063C_chrainbow(Actor* this, f32 arg1, s32 count);
void func_80800CD4_chrainbow(Actor* this);

typedef struct {
    u8 pad0[8];
    f32 pos[3];
    u8 pad14[0xC];
} RbEnt;

void func_80800838_chrainbow(Actor *actor);
void func_8080003C_chrainbow(Actor* this);
void func_80800EB4_chrainbow(Actor* this, GraphicsBuffers* arg1);
void func_80800000_chrainbow(Actor* this);
s32 func_80800D88_chrainbow(Actor* this, s32 msg, s32 arg2);

s16 D_80800FD0_chrainbow[26] = {
    22, 4612, 27, -400, -600, 34, 51, 76, 0, 0, 21, 0, 153, 43, 76, 153, 47, 128, 128, 0, 51, 51, 0,
    192, 282, 0
};

void func_80800000_chrainbow(Actor* this)
{
    func_80800270_chrainbow(this, flag_getValue(FLAG_1E1_CCL_RAINBOW_SPAWNED) ? 13 : 1);
}

void func_8080003C_chrainbow(Actor* this)
{
    switch (this->unk70_10) {
        case 1:
            if (func_801065A4(this)) {
                func_80103110(this, 0);
            }
            break;

        case 2:
            if (flag_getValue(FLAG3_9DE_MUMBO_SPELL_CAST)) {
                func_80800270_chrainbow(this, 3);
            }
            break;

        case 3:
            if (timer_reachedValueInc(&this->unk58, 5.0f)) {
                func_80800270_chrainbow(this, 4);
            }
            break;

        case 4:
            if (timer_reachedValueInc(&this->unk58, 6.5f)) {
                func_80800270_chrainbow(this, 5);
            }
            RAINBOW_DATA(this)->unk1C = ml_map_f(this->unk58, 5.0f, 6.5f, 0, 1.0f);
            break;

        case 5:
            if (timer_reachedValueInc(&this->unk58, 10.5f)) {
                func_80800270_chrainbow(this, 6);
            }
            break;

        case 6:
            if (timer_reachedValueInc(&this->unk58, 13.5f)) {
                func_80800270_chrainbow(this, 7);
            }
            break;

        case 8:
            if (timer_reachedValueInc(&this->unk58, 18.5f)) {
                func_80800270_chrainbow(this, 9);
            }
            break;

        case 12:
            if (timer_reachedValueInc(&this->unk58, 20.5f)) {
                func_80800270_chrainbow(this, 13);
            }
            RAINBOW_DATA(this)->unk1C = ml_map_f(this->unk58, 18.5f, 20.5f, 1.0f, 0.0f);
            break;

        case 13:
            if (func_801065A4(this) && !this->unk64_20) {
                this->unk64_20 = TRUE;
                _glid_entrypoint_0(func_801065A4(this), 1, (GlIdRunFunc) _chrainbow_entrypoint_0, this->unk0);
            }
            break;
    }
    func_80800838_chrainbow(this);
    if (func_801065A4(this)) {
        _glid_entrypoint_0(func_801065A4(this), 1, (GlIdRunFunc) _chrainbow_entrypoint_0, this->unk0);
    }
}

void func_80800270_chrainbow(Actor* this, s32 state)
{
    switch (state) {
        case 1:
            func_80103110(this, 0);
            this->unk64_20 = FALSE;
            this->unk64_16 = FALSE;
            RAINBOW_DATA(this)->unk1C = this->unk58 = 0.0f;
            break;

        case 2:
            func_80800440_chrainbow(this);
            flag_setValueFalse(FLAG3_9DF_MUMBO_SPELL_DONE);
            break;

        case 3:
            event_sendToActorsOfType(PROP_2B0_MUMBO_PAD, EVENT_BB_MUMBO_MAGIC_DONE, 0xC);
            _capod_entrypoint_13(this->unk0, this->unk0, 9, 0x810);
            this->unk58 = 0.0f;
            break;

        case 4:
            _fxrain_entrypoint_7(func_800B7C54());
            _chglowbo_entrypoint_6();
            flag_setValueTrue(FLAG_580_MUMBO_MAGIC_RAIN_DANCE);
            break;

        case 8:
            this->unk64_16 = TRUE;
            RAINBOW_DATA(this)->unk1C = 1.0f;
            _capod_entrypoint_13(this->unk0, this->unk0, 0xC, 0x4810);
            _subaddieDll_entrypoint_0(this);
            break;

        case 12:
            this->unk58 = 18.5f;
            _capod_entrypoint_13(this->unk0, this->unk0, 0x5A, 0x2810);
            break;

        case 13:
            _fxrain_entrypoint_8(func_800B7C54());
            flag_setValueFalse(FLAG3_9DE_MUMBO_SPELL_CAST);
            flag_setValueTrue(FLAG3_9DF_MUMBO_SPELL_DONE);
            flag_setValueTrue(FLAG_1E1_CCL_RAINBOW_SPAWNED);
            actor_reallocAdditionalMem(this, 0, 0);
            _subaddieDll_entrypoint_0(this);
            func_8010A63C(this);
            this->unk64_20 = FALSE;
            RAINBOW_DATA(this)->unk1C = 0.0f;
            this->unk58 = 20.5f;
            func_80103110(this, 0);
            break;
    }
    func_80101FDC(this, state);
}

void func_80800440_chrainbow(Actor* this)
{
    RainbowMem* mem;
    s32 i;
    f32 offset[3];
    f32 base[3];

    mem = (RainbowMem*)actor_reallocAdditionalMem(this, 0, 0xC0);
    for (i = 0; i < 6; i++) {
        mem[i].unk0 = 1;
        ml_vec3f_clear(mem[i].position);
        mem[i].unk4 = 0.0f;
        func_800EEC70(offset, this->rotation[0], this->rotation[1] - 90.0f, func_80103EAC(this));
        base[0] = this->position[0] + offset[0];
        base[1] = this->position[1] - func_80103EF4(this);
        base[2] = this->position[2] + offset[2];
        func_800EEC70(offset, this->rotation[0], this->rotation[1] - 180.0f, this->scale * 800.0f * (i / 5.0f));
        ml_vec3f_sum(mem[i].unk14, base, offset);
    }
}

void func_808005E0_chrainbow(f32 position[3], s32 arg1)
{
    Emitter *id;

    id = func_800B53A4(1);
    func_800BA3FC(id, arg1 + 0x9DF);
    func_800BABB8(id, position, NULL, 1.0f, D_80800FD0_chrainbow);
}

void func_8080063C_chrainbow(Actor* this, f32 arg1, s32 count)
{
    f32 offset[3];
    f32 base[3];
    f32 position[3];
    s32 i;
    s32 index;
    f32 t;

    for (i = 0; i < count; i++) {
        t = ml_mapNormal_f(rand_f(), 1.0f, arg1);
        index = rand_iBounded(0, 6);
        func_800EEC70(offset, this->rotation[0], this->rotation[1] - 90.0f, func_80103EAC(this));
        base[0] = this->position[0] + ml_mapNormal_f(t, -offset[0], offset[0]);
        base[1] = (this->position[1] - func_80103EF4(this)) + ml_cos_deg(ml_mapNormal_f(t, 90.0f, 270.0f)) * -func_80103EF4(this);
        base[2] = this->position[2] + ml_mapNormal_f(t, -offset[2], offset[2]);
        func_800EEC70(position, this->rotation[0], this->rotation[1] - 180.0f, this->scale * 800.0f * (index / 5.0f));
        ml_vec3f_add(position, base);
        func_808005E0_chrainbow(position, index);
    }
}

void func_80800838_chrainbow(Actor *actor)
{
    RbEnt *ents;
    f32 spin;
    f32 ring_pos[3];
    f32 full_spin;
    f32 unk_0[2];
    f32 ring_pos_b[3];
    f32 progress;
    f32 height;
    f32 unk_1;
    f32 unk_2;
    s32 i;

    full_spin = 720.0f;
    ents = actor_getAdditionalMem(actor, 0);
    switch (actor->unk70_10) {
        case 3:
        case 4:
        case 5:
            progress = ml_map_f(actor->unk58, 0.0f, 10.5f, 0.0f, 1.0f);
            // Matching: the dead assignment to height is needed for the match.
            height = progress * 1000.0f;
            height = ml_map_f(actor->unk58, 0.0f, 5.0f, 0.0f, 200.0f);
            unk_2 = ml_map_f(actor->unk58, 0.0f, 10.5f, 360.0f, 720.0f);
            spin = progress * unk_2;
            progress = 0.0f;
            for (i = 0, unk_1 = 2.0f * spin, spin = 0.0f; i != 6; i++) {
                ml_vec3f_copy(ents[i].pos, actorList_getFromMarker(actor->unk3C)->position);
                unk_2 = (f32) i * 60.0f;
                ml_vec3f_getVecFromYaw(ring_pos, unk_1 + unk_2, 100.0f);
                ml_vec3f_add(ents[i].pos, ring_pos);
                ents[i].pos[1] += height;
                func_808005E0_chrainbow(ents[i].pos, i);
            }
            break;
        case 6:
            progress = ml_map_f(actor->unk58, 10.5f, 13.5f, 0.0f, 1.0f);
            height = progress * 1000.0f + 200.0f;
            unk_1 = progress * 1000.0f + 100.0f;
            spin = progress * full_spin;
                // Matching: needed for the match.
            full_spin = 0.0f;
            unk_2 = 2.0f * spin;
            spin = 0.0f;
            for (i = 0; i != 6; i++) {
                ml_vec3f_copy(ents[i].pos, actorList_getFromMarker(actor->unk3C)->position);
                progress = (f32) i * 60.0f;
                ml_vec3f_getVecFromYaw(ring_pos_b, unk_2 + progress, unk_1);
                ml_vec3f_add(ents[i].pos, ring_pos_b);
                ents[i].pos[1] += height;
                func_808005E0_chrainbow(ents[i].pos, i);
            }
            break;
        case 8:
            func_8080063C_chrainbow(actor, 0.0f, 4);
    }
}

void chrainbow_entrypoint_0(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* marker)
{
    Actor* actor;
    f32 start;
    f32 end;
    Vtx* last;
    f32 x;

    actor = actorList_getFromMarker(marker);
    end = ml_map_f(actor->unk58, 13.5f, 18.0f, -3200.0f, 3200.0f);
    start = ml_map_f(actor->unk58, 14.0f, 18.5f, -3200.0f, 3200.0f);
    for (last = dst + count; dst < last; dst++, src++) {
        x = src->v.ob[0];
        if (x < start) {
            dst->v.cn[3] = src->v.cn[3];
        } else if (x < end) {
            dst->v.cn[3] = ml_map_f(x, start, end, src->v.cn[3], 0.0f);
        } else {
            dst->v.cn[3] = 0;
        }
    }
}

void func_80800CD4_chrainbow(Actor* this)
{
    Actor* actors[3];
    s32 found;
    s32 i;

    i = _subaddiefind_entrypoint_4(PROP_480_CCL_BEANSTALK, actors, 3) - 1;
    found = FALSE;
    for (; i >= 0; i--) {
        if (event_sendToActorByMarker(actors[i]->unk0, EVENT_4B_MUMBO_MAGIC, 0)) {
            found = TRUE;
            break;
        }
    }
    if (found) {
        func_80800270_chrainbow(this, 11);
    } else {
        func_80800270_chrainbow(this, 12);
    }
}

s32 func_80800D88_chrainbow(Actor* this, s32 msg, s32 arg2)
{
    Actor* actor;

    switch (msg) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            _capod_entrypoint_14();
            if (arg2 == 9) {
                if (flag_getValue(FLAG_1E1_CCL_RAINBOW_SPAWNED)) {
                    func_80800CD4_chrainbow(this);
                } else {
                    func_80800270_chrainbow(this, 8);
                }
            } else if (arg2 == 0xC) {
                func_80800CD4_chrainbow(this);
            }
            return 4;

        case EVENT_4B_MUMBO_MAGIC:
            if (arg2 == 0xC) {
                func_80800270_chrainbow(this, 2);
                _subaddieDll_entrypoint_4(this, 1);
                func_80103110(this, 1);
                return TRUE;
            }
            return FALSE;

        case EVENT_4C_SPELL_EFFECT_ENDED:
            func_80800CD4_chrainbow(this);
            return TRUE;

        case EVENT_95_ACTOR_SPAWNED:
            actor = _subaddiefind_entrypoint_2(PROP_2B0_MUMBO_PAD, NULL);
            if (actor != NULL) {
                this->unk3C = actor->unk0;
            }
            return TRUE;
    }
    return FALSE;
}

void func_80800EB4_chrainbow(Actor* this, GraphicsBuffers* arg1)
{
    actor_draw(this, arg1);
    if (this->unk70_10 != 1 && this->unk70_10 != 13) {
        s32 color[3] = {0, 0, 0};
        func_800B99CC(arg1, ml_mapNormal_f(RAINBOW_DATA(this)->unk1C, 0.0f, 100.0f), color);
    }
}

ActorData D_80801010_chrainbow = {MARKER_165_RAINBOW, PROP_40E_RAINBOW, ASSET_8CE_MODEL_RAINBOW_BRIDGE, 1, NULL, func_8080003C_chrainbow, func_80105834, func_80800EB4_chrainbow,
    0, 0x4E20, 0.0f, 0, 0, {{2, 4096}}, NULL, func_80108ED0, 0, 0, func_80800000_chrainbow,
    actor_new, {{-32768, 1026}}, func_80800D88_chrainbow, NULL};

ActorData* chrainbow_entrypoint_1(void)
{
    return &D_80801010_chrainbow;
}
