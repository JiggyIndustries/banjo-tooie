#include "ch/flamer.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8[3];
    /* 0x10 */ f32 unk10;
} FlamerEntry;

typedef struct {
    /* 0x000 */ s32 light;
    /* 0x004 */ s16 unk4;
    /* 0x008 */ f32 unk8[3];
    /* 0x014 */ u8 unk14;
    /* 0x016 */ s16 count;
    /* 0x018 */ s16 unk18;
    /* 0x01C */ FlamerEntry entries[20];
    /* 0x1AC */ s32 unk1AC;
    /* 0x1B0 */ f32 unk1B0;
    /* 0x1B4 */ BaddieLink link;
} FlamerMem;

void func_80800738_chflamer(Actor* arg0);
s32 func_808007A8_chflamer(Actor* arg0, Actor* arg1);
void func_808008C0_chflamer(Actor* arg0, f32 arg1[3]);
void func_8080098C_chflamer(Actor* arg0);
void func_808009C0_chflamer(Actor* arg0, Actor* arg1);

void func_80800050_chflamer(Actor* arg0);
void func_80800434_chflamer(Actor* arg0, GraphicsBuffers *gfx);
void func_8080000C_chflamer(Actor* arg0);
s32 func_80800594_chflamer(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800B20_chflamer = {MARKER_30B_FLAMER, PROP_3A2_FLAMER, 0xFFFF, 1, NULL, func_80800050_chflamer, func_80105834, func_80800434_chflamer,
    0, 0, 0.0f, 0, 0, {{2, 0}}, NULL, NULL, 0x1BC, 0, func_8080000C_chflamer, actor_new,
    {{-32768, 2}}, func_80800594_chflamer, NULL};
s16 D_80800B68_chflamer[10] = {19, SFX_483_FIRE_CRACKING, 22, 14000, 14, 307, 368, 384, 0, 0};
s32 D_80800B7C_chflamer[3] = {224, 224, 128};

ActorData* chflamer_entrypoint_0(void)
{
    return &D_80800B20_chflamer;
}

void func_8080000C_chflamer(Actor* arg0)
{
    FlamerMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->count = 0;
    mem->unk18 = 0;
    mem->unk1AC = 0;
    if (func_800BF8E4() > 0) {
        mem->unk4 = 400;
    }
}

void func_80800050_chflamer(Actor* arg0)
{
    FlamerMem* mem;
    Actor* link;
    FlamerEntry* entry;
    f32 dt;
    f32 pull;
    f32 rise;
    s32 i;
    f32 pos[3];
    f32 diff[3];

    mem = actor_getAdditionalMem(arg0, 0);
    link = _subaddielink_entrypoint_4(&mem->link);
    if (link != NULL && !func_801072A8(link)) {
        mem->unk1B0 = func_80103F38(link, NULL);
        ml_vec3f_copy(arg0->position, link->position);
        ml_vec3f_copy(arg0->rotation, link->rotation);
        arg0->scale = link->scale;
    }
    func_8080098C_chflamer(arg0);
    switch (arg0->unk70_10) {
        case 1:
            if (link == NULL || !link->unk74_24) {
                func_80800738_chflamer(arg0);
                link = NULL;
            }
            mem->unk18 += 2;
            if (mem->unk18 >= 20) {
                mem->unk18 = 20;
                arg0->unk70_10 = 2;
            }
            break;

        case 2:
            if (timer_reachedZero(&arg0->unk58) || link == NULL || !link->unk74_24) {
                func_80800738_chflamer(arg0);
                link = NULL;
            }
            break;

        case 3:
            mem->unk18--;
            if (mem->unk18 <= 0) {
                mem->unk18 = 0;
                if (mem->count == 0) {
                    if (func_800BF8E4() > 0) {
                        mem->light = _chlightfader_entrypoint_1(mem->light, 1.0f, 2);
                    }
                    actorMarker_mark_delete(arg0->unk0);
                    return;
                }
            }
            break;
    }
    if (func_808007A8_chflamer(arg0, link)) {
        dt = time_getDelta();
        entry = mem->entries;
        pull = dt * 50.0f;
        rise = dt * 300.0f;
        for (i = 0; i < mem->count;) {
            entry->unk0 += dt * 15.0f;
            if ((s32)entry->unk0 >= 9) {
                mem->count--;
                if (mem->count > 0) {
                    rare_memcpy(entry, &mem->entries[mem->count], sizeof(FlamerEntry));
                }
                continue;
            }
            entry->unk4 += rise;
            entry->unk8[1] += dt * entry->unk4;
            ml_vec3s_to_vec3f(pos, entry->unk8);
            ml_vec3f_add(pos, arg0->position);
            if (ml_vec3f_horizontal_distance_squared_zero_likely(pos, arg0->position) > 1600.0f) {
                ml_getdiff_vec3f(diff, arg0->position, pos);
                diff[1] = 0.0f;
                ml_vec3f_set_length(diff, pull);
                entry->unk8[0] += diff[0];
                entry->unk8[2] += diff[2];
            }
            entry++;
            i++;
        }
    }
    if (func_800BF8E4() > 0) {
        func_808009C0_chflamer(arg0, link);
    }
}

void func_80800434_chflamer(Actor* arg0, GraphicsBuffers *gfx)
{
    FlamerMem* mem;
    FlamerEntry* entry;
    ImageStruct *model;
    s32 i;
    f32 base;
    f32 pos[3];
    f32 scale3[3];

    mem = actor_getAdditionalMem(arg0, 0);
    model = asset_load(ASSET_9CE_SPRITE_FIRE);
    func_800E2588(1);
    func_800E2594(gfx, model);
    base = ml_map_f(mem->unk1B0, 50.0f, 200.0f, 0.6f, 1.6f) * 0.5f;
    entry = mem->entries;
    for (i = 0; i < mem->count; i++, entry++) {
        f32 scale;

        scale = entry->unk10 * base;
        ml_vec3s_to_vec3f(pos, entry->unk8);
        ml_vec3f_add(pos, arg0->position);
        ml_vec3f_assign_value(scale3, scale, scale, scale);
        func_800E2720(gfx, (s32)entry->unk0, entry->unk6, pos, scale3, 0xC0);
    }
    func_800E2A14(gfx);
}

s32 func_80800594_chflamer(Actor* arg0, s32 msg, s32 arg2)
{
    FlamerMem* mem;

    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            mem = actor_getAdditionalMem(arg0, 0);
            _subaddielink_entrypoint_3(&mem->link);
            if (func_800BF8E4() > 0) {
                mem->light = light_createNew();
                mem->unk14 = FALSE;
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void chflamer_entrypoint_1(Actor* arg0, Unk80132ED0* arg1)
{
    if (!arg0->unk64_17 && !arg0->unk74_24) {
        if (arg1 != NULL && arg1->unk18_16) {
            event_sendToActorByMarker(arg1, EVENT_92_EGG_LIT_FIRE, 0);
        }
        arg0->unk74_24 = TRUE;
        event_sendToActor(arg0, EVENT_2B_ON_FIRE, 1);
        _chbaddiesetup_entrypoint_2(_chflamer_entrypoint_2, (s32)arg0->unk0, 0);
    }
}

void chflamer_entrypoint_2(Unk80132ED0* arg0, s32 arg1)
{
    Actor* owner;
    Actor* flamer;

    owner = actorList_getFromMarker(arg0);
    if (!owner->unk64_17) {
        flamer = spawn_child_actor(PROP_3A2_FLAMER, &owner);
        if (flamer != NULL) {
            _subaddielink_entrypoint_1(&((FlamerMem*)actor_getAdditionalMem(flamer, 0))->link, arg0);
            flamer->unk58 = rand_fBounded(4.0f, 6.0f);
            flamer->unk70_10 = 1;
        }
    }
}

void func_80800738_chflamer(Actor* arg0)
{
    FlamerMem* mem;
    Actor* link;

    mem = actor_getAdditionalMem(arg0, 0);
    link = _subaddielink_entrypoint_4(&mem->link);
    if (link != NULL) {
        link->unk74_24 = FALSE;
        event_sendToActor(link, EVENT_2B_ON_FIRE, 0);
    }
    _subaddielink_entrypoint_0(&mem->link);
    arg0->unk70_10 = 3;
}

s32 func_808007A8_chflamer(Actor* arg0, Actor* arg1)
{
    f32 points[20][3];
    FlamerMem* mem;
    s32 found;
    s32 n;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    found = 0;
    if (mem->count >= mem->unk18) {
        return TRUE;
    }
    while (mem->count < mem->unk18) {
        n = _subaddievolume_entrypoint_0(arg1, points, 2, ml_min_i(20, mem->unk18 - mem->count), &mem->unk1AC);
        if (n >= 0) {
            found++;
        }
        if (n <= 0) {
            break;
        }
        for (i = 0; i < n; i++) {
            func_808008C0_chflamer(arg0, points[i]);
        }
    }
    return found;
}

void func_808008C0_chflamer(Actor* arg0, f32 arg1[3])
{
    FlamerMem* mem;
    FlamerEntry* entry;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->count < mem->unk18) {
        entry = &mem->entries[mem->count];
        entry->unk0 = 0.0f;
        entry->unk4 = rand_iBounded(30, 40);
        entry->unk10 = rand_fBounded(0.8f, 1.2f);
        entry->unk6 = rand_percentChance(0.5f);
        ml_vec3f_subtract(arg1, arg0->position);
        ml_vec3f_to_vec3s(entry->unk8, arg1);
        mem->count++;
    }
}

void func_8080098C_chflamer(Actor* arg0)
{
    _subaddieaudioloop_entrypoint_5(arg0, arg0->position, 1, -1, D_80800B68_chflamer);
}

void func_808009C0_chflamer(Actor* arg0, Actor* arg1)
{
    FlamerMem* mem;
    f32 pos[3];
    f32 radius;
    f32* prev;
    s32 color[3];

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg1 != NULL) {
        radius = func_80103F38(arg1, pos) * 0.75f;
        mem->unk4 = radius;
        prev = mem->unk8;
    } else {
        prev = mem->unk8;
        radius = mem->unk4;
        ml_vec3f_copy(pos, prev);
    }
    if (!mem->unk14 || func_800E3E8C(arg0->position, 3.0f * radius) || func_800E3E8C(prev, 3.0f * radius)) {
        func_800F2F60(color, D_80800B7C_chflamer, rand_fBounded(0.8f, 1.0f));
        ml_vec3f_copy(prev, pos);
        light_setPosition(mem->light, pos);
        light_setColors(mem->light, color);
        func_800C8E54(mem->light, radius, 3.0f * radius);
    }
    mem->unk14 = TRUE;
}
