#include "su/baddiestore.h"

// Matching: the bit fields' mixed types are needed for the match.
typedef struct {
    /* 0x00 */ Actor actor;
    /* 0x9C */ u32 unk9C_31 : 1;
    /* 0x9C */ u8 unk9C_30 : 1;
    /* 0x9C */ u8 unk9C_29 : 1;
    /* 0x9C */ u32 unk9C_19 : 10;
    /* 0x9C */ u32 unk9C_16 : 3;
    /* 0x9C */ u32 unk9C_2 : 14;
    /* 0x9C */ u32 unk9C_1 : 1;
    /* 0x9C */ u32 pad9C_0 : 1;
    /* 0xA0 */ f32 unkA0;
    /* 0xA4 */ u16 unkA4;
    /* 0xA6 */ u16 unkA6;
    /* 0xA8 */ u16 unkA8;
    /* 0xAA */ u16 unkAA;
    /* 0xAC */ u32 unkAC_31 : 1;
    /* 0xAC */ u16 unkAC_16 : 15;
    /* 0xAC */ u32 unkAC_15 : 1;
    /* 0xAC */ u32 unkAC_9 : 6;
    /* 0xAC */ u8 unkAC_8 : 1;
    /* 0xAC */ u32 unkAC_7 : 1;
    /* 0xAC */ u32 padAC_0 : 7;
} StoredActor;

typedef struct {
    /* 0x0 */ s16 full_count;
    /* 0x2 */ s16 id_count;
} StoreHeader;

s32 _glcutDll_entrypoint_8(void);
u32 func_8008B29C(AnimCtrl *);
f32 func_8008B2AC(AnimCtrl *);
f32 func_8008B2D4(AnimCtrl *);
void func_8008B238(AnimCtrl *, f32 *, f32 *);
void func_8008B2DC(AnimCtrl *, f32);

s32 func_80800260_subaddiestore(Actor *actor);
int func_80800330_subaddiestore(StoredActor *record);
s32 func_808003AC_subaddiestore(s32 *out_full_count, s32 *out_id_count);
u8 *func_808004FC_subaddiestore(Actor *actor, StoredActor *out);
u8 *func_80800AD8_subaddiestore(Actor *actor, u8 *out);
void func_80800B24_subaddiestore(StoredActor *record, Actor *actor);
s32 func_80800F98_subaddiestore(Actor *actor);
StoredActor *func_80800FD0_subaddiestore(StoredActor *record);
int func_80801054_subaddiestore(StoreHeader *blob, Actor *actor, StoredActor **out_record);

// Group: serialise actors and look up their records for save-and-restore.
// Serialises the live actors into the blob.
u8 *subaddiestore_entrypoint_0(u8 *blob, u8 *blob_end)
{
    s32 add_size;
    s32 blob_size;
    u8 *write;
    u8 *id_write;
    Actor *actor;
    s32 pad;
    s32 full_count;
    s32 id_count;
    s32 iter;

    add_size = func_808003AC_subaddiestore(&full_count, &id_count);
    blob_size = blob_end - blob;
    blob = heap_realloc(blob, blob_size + add_size);
    write = blob + blob_size;
    ((StoreHeader *) write)->full_count = full_count;
    ((StoreHeader *) write)->id_count = id_count;
    write += sizeof(StoreHeader);
    for (actor = actorList_getLast(&iter); actor; actor = actorList_getNext(&iter)) {
        write = func_808004FC_subaddiestore(actor, (StoredActor *) write);
    }
    id_write = write;
    for (actor = actorList_getLast(&iter); actor; actor = actorList_getNext(&iter)) {
        id_write = func_80800AD8_subaddiestore(actor, id_write);
    }
    return blob;
}

// Restores the blob: matches live actors by unique id, despawns unlisted ones, respawns missing ones.
void subaddiestore_entrypoint_1(void *unk_0, StoreHeader *blob)
{
    Actor *actor;
    StoredActor *record;
    s32 kind;
    s32 iter;
    s32 i;
    StoreHeader *counts = blob;

    for (actor = actorList_getLast(&iter); actor != 0; actor = actorList_getNext(&iter)) {
        // Matching: empty block steers IDO's register allocation.
        if (1) {
        }
        if (actor->unk6C_21 != 0) {
            kind = func_80801054_subaddiestore(blob, actor, &record);
            if (kind != 0) {
                if (kind == 1 && (!record->actor.unk70_17 || _glcutDll_entrypoint_1())) {
                    func_80800B24_subaddiestore(record, actor);
                }
            } else if (!actor->unk70_17 && func_80102F74(actor, 0x80000) == 0) {
                actor_mark_delete(actor);
            }
        }
    }
    record = (StoredActor *) (blob + 1);
    for (i = 0; i < counts->full_count; i++) {
        if (func_80800330_subaddiestore(record)) {
            func_80800B24_subaddiestore(
                record, func_80108474(record->actor.unk6C_9, record->actor.position,
                                      (s32) record->actor.rotation[1]));
        }
        record = func_80800FD0_subaddiestore(record);
    }
}

// Group: restore a snapshot onto the map (match, apply, despawn, respawn).
// Classifies an actor: 0 skip, 1 store fully, 2 store id only.
s32 func_80800260_subaddiestore(Actor *actor)
{
    s32 active;
    if (actor->unk0 == NULL) {
        return 0;
    }
    if (!actor->unk74_17 || actor->unk64_17) {
        return 0;
    }
    if (actor->unk70_17) {
        active = func_800DB9B0() && _glcutDll_entrypoint_8() != map_getCurrent();
        return active ? 1 : 0;
    }
    if (func_80102F74(actor, 0x80) != 0) {
        return 2;
    }
    // Matching: empty if keeps the parameter in its home slot.
    if (actor) {
    }
    return 1;
}

// True if the stored actor has no live counterpart.
int func_80800330_subaddiestore(StoredActor *record)
{
    u32 unique_id;
    s32 iter;
    Actor *other;

    unique_id = record->actor.unk6C_21;
    if (unique_id == 0) {
        return 1;
    }
    for (other = actorList_getLast(&iter); other; other = actorList_getNext(&iter)) {
        if (unique_id == other->unk6C_21) {
            return 0;
        }
    }
    return 1;
}

// Computes the blob size and the counts of full and id-only actors.
s32 func_808003AC_subaddiestore(s32 *out_full_count, s32 *out_id_count)
{
    s32 full_count;
    s32 id_count;
    s32 size;
    Actor *actor;
    s32 has_data;
    s32 iter;
    s32 j;

    full_count = 0;
    id_count = 0;
    size = sizeof(StoreHeader);
    for (actor = actorList_getLast(&iter); actor; actor = actorList_getNext(&iter)) {
        has_data = 0;
        switch (func_80800260_subaddiestore(actor)) {
            case 0:
                break;
            case 1:
                size += sizeof(StoredActor);
                if (actor->unk7C_0) {
                    size += sizeof(Unk80105494);
                }
                if (actor->unk94_20) {
                    size += sizeof(Unk80136F00Entry);
                }
                for (j = 0; j < 3; j++) {
                    if (actor->unk82[j]) {
                        has_data = 1;
                        size += func_8001B7B8(actor->unk82[j]);
                    }
                }
                if (has_data) {
                    size += 3 * sizeof(s32);
                }
                full_count++;
                break;
            case 2:
                size += sizeof(u32);
                id_count++;
        }
    }
    *out_full_count = full_count;
    *out_id_count = id_count;
    return size;
}

// Serialises a full actor into the blob; returns the new write pointer.
u8 *func_808004FC_subaddiestore(Actor *actor, StoredActor *out)
{
    s32 unused; // Matching: unused local reserves a frame slot.
    s32 size;
    f32 range_start;
    f32 range_end;
    u8 *prev; // old write pointer, kept across the copy call
    u8 *dst;
    s32 *sizes;
    s32 i;
    s32 tmp;

    if (func_80800260_subaddiestore(actor) != 1) {
        return (u8 *) out;
    }
    rare_memcpy(out, actor, sizeof(Actor));
    out->actor.unk60 = 0;
    out->actor.unk74_18 = 0;
    out->actor.unk64_26 = 0;
    out->actor.unk5F = 0;
    out->actor.unk40 = NULL;
    out->actor.unk3C = NULL;
    out->actor.unk90 = 0;
    out->actor.unk80 = 0;
    out->actor.unk8E = 0;
    out->actor.unk70_3 = 0;
    out->actor.unk74_31 = 0;
    out->unk9C_19 = actor->unk0->unk24_22;
    out->unkAC_16 = actor->unk0->unk12_1;
    out->unk9C_30 = actor->unk0->unk28_10;
    out->unk9C_29 = actor->unk0->unk28_9;
    tmp = func_8010A698(actor);
    out->unk9C_1 = tmp;
    out->unkAC_9 = actor->unk0->unk28_1;
    tmp = actor->unk0->unk12_0;
    out->unkAC_8 = tmp;
    out->unkAC_7 = actor->unk0->unk18_0;
    if (actor->unk8C != 0) {
        tmp = (s32) func_80104248(actor);
        out->unk9C_2 = anctrl_getIndex((AnimCtrl *) tmp);
        out->unk9C_16 = anctrl_getPlaybackType((AnimCtrl *) tmp);
        out->unkAC_31 = func_8008B28C((AnimCtrl *) tmp);
        out->unk9C_31 = func_8008B29C((AnimCtrl *) tmp);
        out->unkA0 = func_8008B2AC((AnimCtrl *) tmp);
        func_8008B238((AnimCtrl *) tmp, &range_start, &range_end);
        out->unkA8 = (u32) (range_start * 32768);
        out->unkAA = (u32) (range_end * 32768);
        out->unkA4 = (u32) (anctrl_getAnimTimer((AnimCtrl *) tmp) * 32768);
        out->unkA6 = (u32) (func_8008B2D4((AnimCtrl *) tmp) * 32768);
    }
    if (actor->unk8C != 0) {
        out->unkAC_15 = 1;
    } else {
        out->unkAC_15 = 0;
    }
    out->actor.unk8C = 0;
    out->actor.unk0 = NULL;
    dst = (u8 *) (out + 1);
    if (actor->unk7C_0) {
        prev = dst;
        rare_memcpy(dst, func_80105494(actor), sizeof(Unk80105494));
        dst = prev + sizeof(Unk80105494);
    }
    prev = dst;
    if (actor->unk94_20 != 0) {
        rare_memcpy(dst, func_80106F30(actor), sizeof(Unk80136F00Entry));
        dst = prev + sizeof(Unk80136F00Entry);
    }
    if (func_80800F98_subaddiestore(actor) != 0) {
        sizes = (s32 *) dst;
        dst += 3 * sizeof(s32);
        for (i = 0; i < 3; i++) {
            if (actor->unk82[i] != 0) {
                size = func_8001B7B8(actor->unk82[i]);
                sizes[i] = size;
                rare_memcpy(dst, func_8001B798(actor->unk82[i]), size);
                dst += size;
            } else {
                sizes[i] = 0;
            }
        }
    }
    return dst;
}

// Writes the unique id of an id-only actor.
u8 *func_80800AD8_subaddiestore(Actor *actor, u8 *out)
{
    if (func_80800260_subaddiestore(actor) != 2) {
        return out;
    }
    *(u32 *) out = actor->unk6C_21;
    return out + sizeof(u32);
}

// Restores a stored record into the live actor.
void func_80800B24_subaddiestore(StoredActor *record, Actor *actor)
{
    void *tmp;
    u8 *src;
    s32 *sizes;
    u8 *src_prev;
    Unk80105494 *dst;
    s32 i;
    s32 unk_0;
    s32 unk_1;
    s32 unk_2;
    f32 timer;
    f32 unk_3;
    f32 range_start;
    f32 range_end;
    f32 scale;

    tmp = record + 1;
    src = tmp;

    record->actor.unk0 = actor->unk0;
    record->actor.unk8C = actor->unk8C;

    if (actor->unk7C_0 != 0) {
        func_80105634(actor);
    }

    if (actor->unk94_20 != 0) {
        func_80106EE0(actor);
    }

    if (record->actor.unk7C_0 != 0) {
        src_prev = src;
        record->actor.unk7C_0 = 0;
        dst = func_8010556C(&record->actor);
        rare_memcpy(dst, src, sizeof(Unk80105494));
        src = src_prev + sizeof(Unk80105494);
    }

    if (record->actor.unk94_20 != 0) {
        tmp = src;
        record->actor.unk94_20 = 0;
        dst = func_80106E88(&record->actor);
        rare_memcpy(dst, src, sizeof(Unk80136F00Entry));
        src = (u8 *) tmp + sizeof(Unk80136F00Entry);
    }

    if (func_80800F98_subaddiestore(&record->actor)) {
        sizes = (s32 *) src;
        src += 3 * sizeof(s32);
        for (i = 0; i < 3; i++) {
            if (actor->unk82[i] != 0) {
                func_8001B754(actor->unk82[i]);
                actor->unk82[i] = 0;
            }
            if (sizes[i] > 0) {
                record->actor.unk82[i] = func_8001B668(0, sizes[i]);
                rare_memcpy(func_8001B798(record->actor.unk82[i]), src, sizes[i]);
                src = sizes[i] + src;
            }
        }
    }

    rare_memcpy(actor, record, sizeof(Actor));

    if ((actor->unk8C != 0) || record->unkAC_15) {
        tmp = func_80104248(actor);

        if (record->unkAC_15) {
            if (tmp == NULL) {
                tmp = func_801042B8(actor);
            }

            if (record->unk9C_16) {
                anctrl_setPlaybackType(tmp, record->unk9C_16);
            }

            anctrl_setIndex(tmp, record->unk9C_2);
            func_8008B188(tmp, record->unkAC_31);
            anctrl_setSmoothTransition(tmp, record->unk9C_31);
            anctrl_setDuration(tmp, record->unkA0);

            scale = 0.000030517578125f;
            range_start = (f32) record->unkA8 * scale;
            range_end = (f32) record->unkAA * scale;
            timer = (f32) record->unkA4 * scale;
            timer = ml_clamp_f(timer, range_start, range_end);
            unk_3 = (f32) record->unkA6 * scale;
            unk_3 = ml_clamp_f(unk_3, range_start, range_end);

            func_8008B10C(tmp, timer);
            anctrl_setSubrange(tmp, range_start, range_end);
            anctrl_start(tmp);
            func_8008B2DC(tmp, unk_3);
            func_8008B10C(tmp, timer);
        } else {
            func_80104328(actor);
        }
    }

    actor->unk0->unk12_1 = record->unkAC_16;

    func_8010A654(actor, record->unk9C_1);

    actor->unk0->unk28_10 = record->unk9C_30;

    actor->unk0->unk28_9 = record->unk9C_29;

    actor->unk7C_15 = 0;
    actor->unk7C_12 = 0;

    actor->unk0->unk28_1 = record->unkAC_9;

    actor->unk0->unk12_0 = record->unkAC_8;

    actor->unk0->unk18_0 = record->unkAC_7;

    func_80103014(actor);
}

// True if any of the three data handles is set.
s32 func_80800F98_subaddiestore(Actor *actor)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (actor->unk82[i] != 0) {
            return 1;
        }
    }
    return 0;
}

// Returns the end of this record, i.e. the start of the next one.
StoredActor *func_80800FD0_subaddiestore(StoredActor *record)
{
    u8 *end;
    s32 i;
    s32 *sizes;

    end = (u8 *) (record + 1);
    if (record->actor.unk7C_0) {
        end += sizeof(Unk80105494);
    }
    if (record->actor.unk94_20) {
        end += sizeof(Unk80136F00Entry);
    }
    if (func_80800F98_subaddiestore(&record->actor)) {
        sizes = (s32 *) end;
        end += 3 * sizeof(s32);
        for (i = 0; i < 3; i++) {
            end = sizes[i] + end;
        }
    }
    return (StoredActor *) end;
}

// Finds the full record (returns 1) or id-only entry (returns 2) for the actor's unique id; 0 if none.
int func_80801054_subaddiestore(StoreHeader *blob, Actor *actor, StoredActor **out_record)
{
    s16 id_count;
    StoredActor *record;
    u32 *id_ptr;
    s32 i;
    u32 unique_id;

    unique_id = actor->unk6C_21;
    record = (StoredActor *) (blob + 1);
    for (i = 0; i < blob->full_count; i++) {
        if (unique_id == record->actor.unk6C_21) {
            *out_record = record;
            return 1;
        }
        record = func_80800FD0_subaddiestore(record);
    }
    id_ptr = (u32 *) record;
    for (i = 0; i < blob->id_count; i++) {
        if (unique_id == *id_ptr) {
            *out_record = NULL;
            return 2;
        }
        id_ptr++;
    }
    return 0;
}
