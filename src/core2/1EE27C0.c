#include "core2/1EE27C0.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 pad2[0xE];
} Unk801245A0Entry;

extern u8 D_8012762C;

typedef struct {
    u8 pad00[0x5C];
    u8 health[3];
} LocalHealth;
typedef struct {
    void *data;
    void *bones;
    u8 pad08[0x12];
    u16 id : 11;
    u16 pad1A : 5;
    u8 pad1C[8];
    u32 kind : 10;
    u32 pad24 : 22;
} LocalMarker_80108F08;
extern s32 _glhittableDll_entrypoint_10(s32);
extern s32 _glhittableDll_entrypoint_7(s32);
extern s32 func_800F70EC(s32);
extern void _chflamer_entrypoint_1(Actor *, LocalMarker_80108F08 *);
extern void _chfreezy_entrypoint_1();
extern void func_800EB860();
extern void func_800EB874(void);
extern void _subaddiejoy_entrypoint_10(Actor *, f32, f32);
typedef struct LocalMarker_8010A01C {
    u8 pad00[0x14];
    u16 id;
    u8 pad16[2];
    u16 flags18;
    u8 pad1A[0xA];
    u32 kind : 10, pad24 : 22;
    u32 pad28 : 22, enabled : 1, tail28 : 9;
} LocalMarker_8010A01C;
typedef struct LocalEntry {
    LocalMarker_8010A01C *marker;
    u32 unknown;
    u32 pad08 : 27, selected : 1, tail08 : 3, valid : 1;
} LocalEntry;
typedef struct LocalActor {
    u8 pad00[0x64];
    union {
        struct {
            u32 upper : 14, disabled : 1, lower : 17;
        } bits;
        struct {
            u16 upper, mask;
        } halves;
    } flags;
    u8 pad68[0x2C];
    u32 upper94 : 14, enabled : 1, lower94 : 17;
} LocalActor;

void func_80108F08(LocalMarker_80108F08 *victim, LocalMarker_80108F08 *attacker, s32 hit);

Unk801245A0Entry D_801245A0[3] = {{2532, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {2533, {0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0}}, {2530, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}};
s32 D_801245D0 = (s32)func_80109F18;
s32 D_801245D4[4] = {(s32)func_80109F40, (s32)func_80109F68, (s32)func_80108F08, 0};
s32 D_801245E4 = (s32)func_80109F18;
s32 D_801245E8[4] = {(s32)func_80109F40, (s32)func_80109F68, (s32)func_80108F08,
    (s32)func_80109F90};
s32 D_801245F8 = (s32)func_80109F18;
s32 D_801245FC[4] = {(s32)func_80109F40, (s32)func_80109F68, 0, 0};
u8 D_8012460C[16] = {0x0, 0x21, 0x0,  0x16, 0x65, 0x90, 0x0, 0x1,
                     0x3, 0x20, 0x13, 0x88, 0x0,  0x0,  0x0, 0x0};
s32 D_8012461C = 0x1D09DD;
s32 D_80124620[11] = {0x2B0066, 0x800022, 0xCC0133, 0x1660199, 0x150019, 0x990019,
    7, 0x2D0032, 0x508002, 0xE000A, 0x140000};
s32 D_8012464C = 0x150066;
s32 D_80124650[14] = {0xCC0027, 0xC8, 0xF0, 0x161000, 0x150019, 0x660022, 0x660080,
    0x400059, 0x2B0066, 0x80002D, 0x12C0190, 0xE000A, 0x140A1A, 0};
s32 D_80124688 = 0x878787A0;

void* func_80108ED0(void)
{
    return &D_801245D0;
}

void* func_80108EDC(void)
{
    return &D_801245E4;
}

void* func_80108EE8(void) 
{
    return &D_801245F8;
}

s32 func_80108EF4(Prop* arg0, Actor* arg1)
{
    return arg0->PropID == 0x23A;
}

// Applies a hit to one of three health counters at actor+0x5C; knockback, reactions, drop on death.
void func_80108F08(LocalMarker_80108F08 *victim, LocalMarker_80108F08 *attacker, s32 hit)
{
    Actor *actor;
    s32 drop_type;
    s32 knockback;
    s32 damage;
    s32 health_idx;
    void *info;
    s32 temp;
    s32 attacker_id;
    s32 amount;
    f32 unk_0;
    f32 attacker_pos[3];
    s16 unk_1[3];
    f32 unk_2;
    f32 drop_pos[3];
    void *unk_3;
    s32 *unk_4;
    s32 unk_5[3];
    f32 drop_y;
    f32 unk_6;

    actor = func_80106790(victim);
    drop_type = _glhittableDll_entrypoint_10(hit);
    knockback = _glhittableDll_entrypoint_7(hit);
    damage = _glhittableDll_entrypoint_9(hit);
    health_idx = _glhittableDll_entrypoint_6(hit);
    info = actor_getActorData(actor);
    temp = attacker->kind == 0;
    if (temp) {
        attacker_id = attacker->id;
        if (!func_800F70EC(attacker_id) || !func_800F6C1C(attacker_id)) {
            if (_glhittableDll_entrypoint_8(hit))
                return;
        }
    }
    if (!health_idx) {
        if (!damage && attacker->kind)
            return;
        if (damage <= 0)
            damage = 1;
    }
    if (damage) {
        amount = func_80102FA0(info, 0x80000020) ? damage : 100 / damage;
        temp = ((LocalHealth *) actor)->health[health_idx] - amount;
        amount = temp < 0 ? 0 : temp;
        if ((((LocalHealth *) actor)->health[health_idx] = amount) && damage >= 2)
            knockback /= 2;
    }
    if (knockback) {
        func_800EC398(attacker, attacker_pos);
        unk_0 = func_800F1DF4(attacker_pos, actor->position);
        _chbounce_entrypoint_3(unk_0);
        _chbounce_entrypoint_2(unk_0);
        if (actor->unk64_25)
            _chbounce_entrypoint_5(knockback + 10, actor);
        else
            _chbounce_entrypoint_5(knockback + 5, actor);
    }
    if (damage) {
        switch (health_idx) {
            case 2:
                if (func_80102FA0(info, 0x2000000))
                    func_80109600(actor, attacker);
                break;
            case 1:
                if (func_80102FA0(info, 0x1000000))
                    func_80109600(actor, attacker);
        }
        if (func_80102FA0(info, 0x80020000) && attacker->kind == 0x26D) {
            _chflamer_entrypoint_1(actor, attacker);
        }
        if (func_80102FA0(info, 0x200) && attacker->kind == 0x26E) {
            func_800EC370(attacker, unk_1);
            _chfreezy_entrypoint_1(actor, unk_1);
        }
        if (!((LocalHealth *) actor)->health[health_idx] ||
            (health_idx && func_80102FA0(info, 0x10000))) {
            if (((LocalHealth *) actor)->health[health_idx])
                health_idx--;
            if (health_idx != 2)
                ((LocalHealth *) actor)->health[health_idx] = 99;
            if (health_idx == 2 && drop_type && func_8010A430(actor)) {
                unk_2 = func_8010CD28(actor) + 180.0f;
                ml_vec3f_to_vec3i(unk_5, actor->position);
                if (victim->bones)
                    func_800DBEFC(victim->bones, 14, drop_pos);
                func_800EB860(func_80108EF4, actor);
                if (victim->bones &&
                    !(drop_pos[0] == 0.0f && drop_pos[1] == 0.0f && drop_pos[2] == 0.0f)) {
                    _chbaddiesetup_entrypoint_5(_chbaddiesetup_entrypoint_10, drop_type + 2,
                                                *(s32 *) &drop_pos[0], *(s32 *) &drop_pos[1],
                                                *(s32 *) &drop_pos[2], *(s32 *) &unk_2);
                } else if (func_80102FA0(info, 0x81000000) &&
                           // Matching: the temporary assigned inside the argument is needed.
                           _gccubesearch_entrypoint_16(
                               unk_5, &unk_3, &unk_4, 3,
                               (s32) (unk_6 = func_800EC708(victim) * 4.0f))) {
                    ml_vec3s_to_vec3f(drop_pos, unk_4);
                    _chbaddiesetup_entrypoint_5(_chbaddiesetup_entrypoint_10, drop_type + 2,
                                                *(s32 *) &drop_pos[0], *(s32 *) &drop_pos[1],
                                                *(s32 *) &drop_pos[2], *(s32 *) &unk_2);
                } else {
                    drop_y = actor->position[1] + func_800EC708(victim);
                    _chbaddiesetup_entrypoint_5(_chbaddiesetup_entrypoint_10, drop_type + 2,
                                                *(s32 *) &actor->position[0], *(s32 *) &drop_y,
                                                *(s32 *) &actor->position[2], *(s32 *) &unk_2);
                }
                func_800EB874();
            }
            func_800EB210(victim, attacker, health_idx);
        }
        if (health_idx && knockback) {
            func_800C4B7C(actor->unk6C_9 == 0x31E ? 0x41F : 0x415);
            func_8010D930(1, *(u32 *) ((u8 *) actor + 0x70) & 1, actor->position, D_8012460C);
            if (func_80102FA0(info, 0x2000000) || func_80102FA0(info, 0x1000000)) {
                _subaddiejoy_entrypoint_10(actor, 1.0f, 0.25f);
            }
        }
    }
}

void func_801094E0(f32* arg0, f32 arg1)
{
    func_800BBCB8(arg0, arg0, arg1, 3, &D_8012461C);
}

s32* func_80109518(void)
{
    return &D_8012464C;
}

s16 func_80109524(s32 arg0)
{
    return D_801245A0[arg0].unk0;
}

void func_80109538(Actor* arg0, f32* arg1, Unk80132ED0* arg2, s32 arg3)
{
    f32 pos[3];
    s32 asset;
    s32 id;

    if (_subaddiecustomhits_entrypoint_4(arg0, pos, NULL) == 0)
    {
        ml_vec3f_copy(pos, arg1);
    }
    if (arg2 != NULL)
    {
        if (arg2->unk24_22 == 0)
        {
            asset = 0;
        }
        else
        {
            asset = 1;
        }
    }
    else
    {
        asset = 0;
    }
    if (arg3)
    {
        id = func_800B53A4(0xA);
        asset = func_80109524(asset);
        func_800BA3FC(id, asset);
        func_800BABB8(id, pos, pos, 1.0f, func_80109518());
    }
    func_801094E0(pos, 1.0f);
}

void func_80109600(Actor* arg0, Unk80132ED0* arg1)
{
    f32 pos[3];

    func_80103DFC(arg0, pos);
    func_80109538(arg0, pos, arg1, 1);
}

void func_8010963C(Actor* arg0, f32* arg1, Unk80132ED0* arg2)
{
    func_80109538(arg0, arg1, arg2, 1);
}

void func_8010965C(Actor* arg0)
{
    f32 pos[3];
    s32 id;

    if (_subaddiecustomhits_entrypoint_4(arg0, pos, NULL))
    {
        id = func_800B53A4(0xA);
        func_800BA3FC(id, func_80109524(2));
        func_800BABB8(id, pos, pos, 1.0f, func_80109518());
    }
}

void func_801096C8(Actor* arg0, Unk80132ED0* arg1)
{
    f32 pos[3];

    func_80103DFC(arg0, pos);
    func_80109538(arg0, pos, arg1, 0);
}

void func_80109704(Actor* arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    func_80109748(arg0->position, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}

void func_80109748(f32 arg0[3], s32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    f32 dir[3];
    f32 pos[3];
    s32 i;

    pos[0] = arg0[0];
    pos[2] = arg0[2];
    for (i = 0; i < arg1; i++)
    {
        pos[1] = arg0[1] + rand_fBounded((f32)arg2, (f32)arg3);
        dir[1] = rand_fBounded(4.0f, 10.0f);
        dir[0] = rand_fBounded(-8.0f, 8.0f);
        dir[2] = rand_fBounded(-8.0f, 8.0f);
        func_800B4470(pos, dir, &D_80124688, 1, arg4, 50.0f, arg5, rand_iBounded(arg6, arg7), 0);
    }
}

s32 func_801098D0(f32 arg0[3], f32 arg1, Unk80132ED0* arg2)
{
    f32 diff[3];
    f32 r;
    Unk800CD6B4* funcs;
    f32 sp38[3];
    s32 hit;

    if (arg2->unkC != 0 && (funcs = ((Unk800CD6B4* (*)(void))arg2->unkC)())->unkC != NULL)
    {
        hit = funcs->unkC(arg2, arg0, arg1, sp38, arg2->unk18_1);
        if (hit)
        {
            arg2->unk18_17 = hit;
            return TRUE;
        }
        return FALSE;
    }
    r = func_800EC75C((s32)arg2, diff) + arg1;
    ml_vec3f_subtract(diff, arg0);
    return (ml_vec3f_magnitude_sq(diff) < r * r) ? TRUE : FALSE;
}

s32 func_801099D0(f32 arg0[3], f32 arg1, s32 arg2, int (*arg3)(Actor*, s32), s32 arg4, Unk80132ED0* arg5)
{
    s32 found;
    void** cubes;
    Unk80132ED0_2* obj;
    Unk80132ED0_2* end;
    Unk80132ED0* marker;
    Actor* actor;
    CallbackTable* callbacks;
    s32 mask;

    found = FALSE;
    cubes = func_800BE444(arg0);
    if (func_800CB854(NULL) != 0)
    {
        mask = 1 << (func_800CB854(NULL) - 1);
    }
    else
    {
        mask = 0;
    }
    for (; *cubes != NULL; cubes++)
    {
        obj = func_800E9E88(*cubes);
        end = func_800E9EB4(*cubes);
        for (; obj < end; obj++)
        {
            if (obj->unkA_4 && obj->unkA_0)
            {
                marker = (Unk80132ED0*)obj->unk0;
                if (marker != arg5 && marker->unk28_9 && marker->unk18_16 && marker->unk14 != 0 && marker->unk14 != 0xFFFF)
                {
                    actor = func_80106790(marker);
                    if (!actor->unk64_17 && !(actor->unk64_0 & mask) && (arg3 == NULL || arg3(actor, arg4)) && func_801098D0(arg0, arg1, marker))
                    {
                        callbacks = func_800EC3C4(marker);
                        if (callbacks->unk10 == NULL || callbacks->unk10(marker, arg5))
                        {
                            found = TRUE;
                            if (!_glhittableDll_entrypoint_1(arg5, marker))
                            {
                                func_800EB210(marker, arg5, arg2);
                            }
                        }
                    }
                }
            }
        }
    }
    return found;
}

void func_80109BEC(f32 arg0[3], f32 arg1, s32 arg2, int (*arg3)(Actor*, s32), s32 arg4, Unk80132ED0* arg5)
{
    func_801099D0(arg0, arg1, arg2, arg3, arg4, arg5);
}

void func_80109C20(f32 arg0[3], f32 arg1, s32 arg2, int (*arg3)(Actor*, s32))
{
    func_801099D0(arg0, arg1, arg2, arg3, 0, NULL);
}

void func_80109C4C(f32 arg0[3], f32 arg1, s32 arg2, int (*arg3)(Actor*, s32), s32 arg4, Unk80132ED0* arg5, s32 arg6)
{
    s32 pad;
    s32 id;

    id = arg5->unk24_22;
    arg5->unk24_22 = arg6;
    func_801099D0(arg0, arg1, arg2, arg3, arg4, arg5);
    arg5->unk24_22 = id;
}

s32 func_80109CC4(f32* arg0, f32 arg1, Unk80132ED0* arg2)
{
    s32 found;
    void** cubes;
    Unk80132ED0_2* obj;
    Unk80132ED0_2* end;
    Unk80132ED0* marker;
    Actor* actor;
    CallbackTable* callbacks;
    s32 mask;

    found = FALSE;
    cubes = func_800BE444(arg0);
    if (func_800CB854(NULL) != 0)
    {
        mask = 1 << (func_800CB854(NULL) - 1);
    }
    else
    {
        mask = 0;
    }
    for (; *cubes != NULL; cubes++)
    {
        obj = func_800E9E88(*cubes);
        end = func_800E9EB4(*cubes);
        for (; obj < end; obj++)
        {
            if (obj->unkA_4 && obj->unkA_0)
            {
                marker = (Unk80132ED0*)obj->unk0;
                if (marker != arg2 && marker->unk28_9 && marker->unk18_16 && marker->unk14 != 0 && marker->unk14 != 0xFFFF && marker->unk24_22 != arg2->unk24_22)
                {
                    actor = func_80106790(marker);
                    if (!actor->unk64_17 && !(actor->unk64_0 & mask) && func_801098D0(arg0, arg1, marker))
                    {
                        callbacks = func_800EC3C4(marker);
                        if (callbacks->unk10 == NULL || callbacks->unk10(marker, arg2))
                        {
                            actor->unk70_1 = TRUE;
                            found = TRUE;
                            if (!_glhittableDll_entrypoint_1(arg2, marker))
                            {
                                func_800EB210(marker, arg2, 1);
                            }
                        }
                    }
                }
            }
        }
    }
    return found;
}

s32 func_80109EE0(Actor* arg0, s32 arg1)
{
    return arg0->unk64_0 & arg1;
}

void func_80109EEC(Actor* arg0, s32 arg1)
{
    arg0->unk64_0 = arg1;
}

void func_80109EF4(Actor* arg0, s32 arg1)
{
    arg0->unk64_0 &= ~arg1;
}

void func_80109F08(Actor* arg0, s32 arg1)
{
    arg0->unk64_0 |= arg1;
}

void func_80109F18(s32 arg0, s32 arg1)
{
    func_8010114C(arg0, EVENT_3E_ACTOR_TOUCHED, arg1);
    if (arg1) {}
}

void func_80109F40(s32 arg0, s32 arg1)
{
    func_8010114C(arg0, 0x3F, arg1);
    if (arg1) {}
}

void func_80109F68(s32 arg0, s32 arg1)
{
    func_8010114C(arg0, 0x40, arg1);
    if (arg1) {}
}

void func_80109F90(s32 arg0, s32 arg1)
{
    func_8010114C(arg0, 0x41, arg1);
    if (arg1) {}
}

void func_80109FB8(Unk80132ED0* arg0, Unk80132ED0* arg1)
{
    func_80106790(arg1)->unk3C = arg0;
    if (arg1) {}
}

void func_80109FE8(Actor* arg0, s32 arg1)
{
    if (arg1)
    {
        arg0->unk0->unk18_0 = 0;
    }
    else
    {
        arg0->unk0->unk18_0 = 1;
    }
}

// Nearest marker of the given kind (-1 = any) whose target point lies inside the cone.
Unk80132ED0* func_8010A01C(f32* origin, f32* dir, f32 unk_0, f32 unk_1, s32 kind)
{
    void **cubes;
    s32 mask;
    f32 best_dist_sq;
    f32 unk_2;
    f32 dir_copy[3];
    s32 count;
    LocalActor *actor;
    LocalEntry *entry;
    LocalEntry *end;
    f32 *point;
    f32 dist_sq;
    LocalMarker_8010A01C *marker;
    LocalMarker_8010A01C *best;
    f32 actor_pos[3];
    f32 point_pos[3];
    f32 offset[3];
    u16 id;

    cubes = func_800BE444(origin);
    if (func_800CB854(0))
        mask = 1 << (func_800CB854(0) + 0x1F);
    else
        mask = 0;
    ml_vec3f_copy(dir_copy, dir);
    unk_2 = func_800F0C68(origin, dir_copy, unk_0, unk_1);
    best_dist_sq = 1e+08f;
    best = 0;
    while (*cubes) {
        entry = func_800E9E88(*cubes);
        end = func_800E9EB4(*cubes);
        for (; entry < end; entry++) {
            if (!(entry->selected && entry->valid))
                continue;
            marker = entry->marker;
            if (!(!(kind + 1) || kind == (s32) marker->kind) || !marker->enabled)
                continue;
            id = marker->id;
            if (!(id && id != 0xFFFF && (marker->flags18 & 1)))
                continue;
            actor = (LocalActor *) func_80106790((Unk80132ED0 *) marker);
            if (!actor->enabled)
                continue;
            if (actor->flags.bits.disabled || (actor->flags.halves.mask & mask))
                continue;
            count = event_sendToActor((Actor *) actor, 0xA2, 0);
            if (count > 0) {
                point = (f32 *) func_80101080();
            } else {
                func_80103DFC((Actor *) actor, actor_pos);
                point = actor_pos;
                count = 1;
            }
            while (count--) {
                ml_vec3f_copy(point_pos, point);
                ml_getdiff_vec3f(offset, point_pos, origin);
                dist_sq = ml_vec3f_magnitude_sq(offset);
                if (dist_sq < best_dist_sq && func_800F0BD0(offset, dir_copy, unk_0, unk_2)) {
                    best_dist_sq = dist_sq;
                    best = marker;
                }
                point += 3;
            }
        }
        cubes++;
    }
    return best;
}

void func_8010A2FC(Actor* arg0, f32* arg1, f32* arg2)
{
    f32 (*pts)[3];
    s32 n;
    f32 best;
    f32 pos[3];
    f32 d;

    n = event_sendToActor(arg0, 0xA2, 0);
    if (n > 0)
    {
        pts = func_80101080();
        best = 1e8f;
        while (n--)
        {
            ml_vec3f_copy(pos, *pts);
            d = ml_vec3f_distance_sq(pos, arg2);
            if (d < best)
            {
                ml_vec3f_copy(arg1, pos);
                best = d;
            }
            pts++;
        }
    }
    else
    {
        func_800EC75C((s32)arg0->unk0, arg1);
    }
}

void func_8010A3E8(Actor* arg0, f32 arg1)
{
    arg0->unk92 = (s16)(256.0f * arg1);
}

f32 func_8010A40C(Actor* arg0)
{
    return (f32)arg0->unk92 * 0.00390625f;
}

s32 func_8010A430(Actor* arg0)
{
    if (func_80102F74(arg0, 0x8000))
    {
        return TRUE;
    }
    switch (D_8012762C)
    {
        case 0x13:
            return rand_percentChance(1.0f);
        case 0x10:
            return rand_percentChance(0.899993896484375f);
        case 0xF:
            return rand_percentChance(0.79998779296875f);
        case 0x12:
            return rand_percentChance(0.6999969482421875f);
        case 0x14:
            return rand_percentChance(0.5999908447265625f);
        case 0x15:
            return rand_percentChance(0.5f);
        case 0x16:
            return rand_percentChance(0.399993896484375f);
        case 0x17:
            return rand_percentChance(0.29998779296875f);
        case 0x18:
            return rand_percentChance(0.1999969482421875f);
        case 0x19:
            return rand_percentChance(0.0999908447265625f);
        case 0x1A:
            return rand_percentChance(0.899993896484375f);
    }
    return TRUE;
}

s32 actor_disableCollision(Actor* arg0)
{
    return actor_setCollision(arg0,0);
}

s32 actor_enableCollision(Actor* arg0)
{
    return actor_setCollision(arg0,1);
}

s32 actor_setCollision(Actor* arg0, s32 arg1)
{
    s32 currentState;

    currentState = actor_getCollision(arg0);
    if (arg1 != 0)
    {
        arg0->unk0->unk28_9 = 1;
    }
    else
    {
        arg0->unk0->unk28_9 = 0;
    }
    return currentState;
}

u32 actor_getCollision(Actor* arg0)
{
    return arg0->unk0->unk28_9;
}

void func_8010A624(Actor* arg0)
{
    arg0->unk0->unk0->unkA_3 = 0;
}

void func_8010A63C(Actor* arg0)
{
    arg0->unk0->unk0->unkA_3 = 1;
}

u32 func_8010A654(Actor* arg0, s32 arg1)
{
    s32 returnVal;
    returnVal = arg0->unk0->unk0->unkA_3;
    if (arg1 != 0)
    {
        arg0->unk0->unk0->unkA_3 = 1;
    }
    else
    {
        arg0->unk0->unk0->unkA_3 = 0;
    }
    return returnVal;
}

u32 func_8010A698(Actor* arg0)
{
    return arg0->unk0->unk0->unkA_3;
}

s32 func_8010A6B0(Actor* arg0, s32 arg1)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    if (func_800F4B4C(arg1) == 0)
    {
        return 0;
    }
    func_800F57F0(arg1, &sp28);
    func_80103DFC(arg0, &sp34);
    if (func_800C6A7C(sp28, sp34, sp1C, 0x4A0021) != 0)
    {
        return 0;
    }
    return 1;
}
