#include "core2/1EE06E0.h"

extern FreeList* D_80136F00;
extern f32 D_80136F10;
extern u8 D_8012762C;

typedef struct {
    u8 pad_0[0x94];
    u16 unk_94_0 : 2;
    u16 record_index : 10; // index into the respawn freelist, 0 = none
    u16 local_2 : 4;
} local_2;
typedef struct {
    u8 pad_0[0x5C];
    u8 unk_5C[3];
    u8 local_2[5];
    u32 unk_64_0 : 1;
    u32 unk_64_1 : 1;
    u32 unk_64_2 : 5;
    u32 unk_64_7 : 1;
    u32 unk_64_8 : 7;
    u32 unk_64_15 : 1;
    u32 unk_64_16 : 16;
    u32 unk_68;
    u32 unk_6C;
    u32 unk_70_0 : 15;
    u32 unk_70_15 : 1;
    u32 unk_70_16 : 16;
    u32 unk_74_0 : 7;
    u32 unk_74_7 : 1;
    u32 unk_74_8 : 3;
    u32 unk_74_11 : 1;
    u32 unk_74_12 : 20;
    u32 unk_78_0 : 14;
    u32 unk_78_14 : 2;
    u32 unk_78_16 : 16;
    u32 unk_7C_0 : 19;
    u32 unk_7C_19 : 1;
    u32 unk_7C_20 : 12;
} local_type_80107448;

s16 D_801244F0[6] = {19, 1262, 13, 243, 268, 0};
s16 D_801244FC[6] = {19, 1261, 13, 243, 268, 0};
s16 D_80124508[24] = {
    29, 2538, 21, 0, 102, 34, 25, 30, 64, 76, 39, 0, 400, 0, 440, 22, 12288, 43, 64, 89, 48, 230, 0,
    0
};
s16 D_80124538[12] = {45, 300, 400, 282, 0, 0, 0, 0, 0, 0, 0, 0};
Unk80107388Entry D_80124550[5] = {{2, 1}, {14, 1}, {13, 1}, {16, 1}, {14, 1}};
Unk80107388Entry D_80124564[7] = {{1, 1}, {15, 1}, {13, 1}, {14, 1}, {15, 1}, {0, 0}, {0, 0}};

void func_80106DF0(void) {
	D_80136F00 = freelist_new(0x18, 0xC);
}

void func_80106E18(void) {
    if (D_80136F00 != NULL) {
        freelist_free(D_80136F00);
        D_80136F00 = NULL;
    }
}

void func_80106E50()
{
    if(D_80136F00)
    {
       D_80136F00 = freelist_defrag(D_80136F00);
    }
}

Unk80136F00Entry* func_80106E88(Actor* arg0) {
    Unk80136F00Entry* entry = NULL;

    if (actor_getActorData(arg0)->unk44 != NULL && arg0->unk6C_21) {
        entry = func_80107320(arg0);
    }
    return entry;
}

void func_80106EE0(Actor* arg0) {
    if (arg0->unk94_20) {
        freelist_erase(D_80136F00, arg0->unk94_20);
        arg0->unk94_20 = 0;
    }
}

Unk80136F00Entry* func_80106F30(Actor* arg0) {
    if (arg0->unk94_20 == 0) {
        return NULL;
    }
    return freelist_at(D_80136F00, arg0->unk94_20);
}

void func_80106F70(Actor* arg0) {
    Unk80136F00Entry* entry;
    f32 position[3];

    entry = func_80106F30(arg0);
    switch (entry->unkA) {
        case 1:
            if (func_80107858(arg0, entry)) {
                func_80107070(arg0, 4);
            }
            break;
        case 2:
            if (!_subaddiefade_entrypoint_0(arg0)) {
                func_80107070(arg0, 3);
            }
            break;
        case 3:
            if (func_801078AC(arg0, entry)) {
                ml_vec3s_to_vec3f(position, entry->unk4);
                if (!func_8010CAC0(position, 200)) {
                    func_80107070(arg0, 4);
                }
            }
            break;
        case 4:
            if (func_80107784(arg0, entry)) {
                func_80107070(arg0, 0);
            }
            break;
    }
}

s32 func_80107070(Actor* arg0, s32 state) {
    Unk80136F00Entry* entry;

    entry = func_80106F30(arg0);
    if (entry == NULL) {
        return FALSE;
    }
    if (state == entry->unkA) {
        return TRUE;
    }
    switch (state) {
        case 0:
            func_80103110(arg0, 1);
            break;
        case 1:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_801244F0);
            if (!func_801073F8(arg0, 1, 1)) {
                func_80103110(arg0, 0);
            }
            func_80107750(arg0, entry);
            break;
        case 2:
            if (!func_801073F8(arg0, 2, 1)) {
                func_80103110(arg0, 0);
            }
            func_80107750(arg0, entry);
            break;
        case 3:
            if (!func_801073F8(arg0, 3, 1)) {
                func_80103110(arg0, 0);
            }
            func_80107448(arg0, entry);
            break;
        case 4:
            if (!func_801073F8(arg0, 4, 1)) {
                func_80103110(arg0, 0);
            }
            func_8010754C(arg0, entry);
            func_801075E4(arg0, entry);
            break;
    }
    func_801073AC(arg0, state);
    entry->unkA = state;
    return TRUE;
}

void func_80107200(Actor* arg0) {
    Unk80136F00Entry* entry;

    entry = func_80106F30(arg0);
    if (entry != NULL) {
        ml_vec3f_to_vec3s(entry->unk4, arg0->position);
        entry->unkC_8 = arg0->unk70_4;
        entry->unkC_20 = arg0->unk70_25;
        entry->unk12 = arg0->rotation[1];
        entry->unkA = 0;
        entry->unk0 = 0.0f;
    }
}

s32 func_801072A8(Actor* arg0) {
    Unk80136F00Entry* entry;

    entry = func_80106F30(arg0);
    if (entry == NULL) {
        return FALSE;
    }
    return entry->unkA != 0;
}

s32 func_801072E4(Actor* arg0) {
    Unk80136F00Entry* entry;

    entry = func_80106F30(arg0);
    if (entry == NULL) {
        return FALSE;
    }
    return entry->unkA == 4;
}

Unk80136F00Entry* func_80107320(Actor* arg0) {
    s32 index = 0;
    Unk80136F00Entry* entry;

    entry = freelist_next(&D_80136F00, &index);
    bzero(entry, sizeof(Unk80136F00Entry));
    arg0->unk94_20 = index;
    func_80107200(arg0);
    return entry;
}

Unk80107388Entry* func_80107388(Actor* arg0) {
    return actor_getActorData(arg0)->unk44;
}

void func_801073AC(Actor* arg0, s32 state) {
    func_80102424(arg0, func_80107388(arg0)[state].unk0);
    event_sendToActor(arg0, 0x8F, state);
}

s32 func_801073F8(Actor* arg0, s32 state, s32 mask) {
    return (func_80107388(arg0)[state].unk2 & mask) ? TRUE : FALSE;
}

void func_80107448(Actor* actor, Unk80136F00Entry* record)
{
    s32 i;

if (!func_801073F8(((local_type_80107448 *)actor), 3, 4)) {
    ((local_type_80107448 *)actor)->unk_74_11 = 0;
    ((local_type_80107448 *)actor)->unk_64_15 = ((local_type_80107448 *)actor)->unk_74_11;
    ((local_type_80107448 *)actor)->unk_7C_19 = 0;
}

((local_type_80107448 *)actor)->unk_74_7 = 0;
((local_type_80107448 *)actor)->unk_64_7 = 0;
((local_type_80107448 *)actor)->unk_78_14 = 0;
((local_type_80107448 *)actor)->unk_64_0 = 0;
((local_type_80107448 *)actor)->unk_64_1 = 0;
((local_type_80107448 *)actor)->unk_70_15 = 0;
actor_disableCollision(((local_type_80107448 *)actor));
func_8010A624(((local_type_80107448 *)actor));
func_80104580(((local_type_80107448 *)actor));
func_8010754C(((local_type_80107448 *)actor), ((f32 *)record));
i = 0;
do {
    ++i;
    ((local_type_80107448 *)actor)->unk_5C[i - 1] = 99;
} while (i != 3);
// Starts the countdown.
record->unk0 = func_80107A80();
}

void func_8010754C(Actor* arg0, Unk80136F00Entry* arg1) {
    ml_vec3s_to_vec3f(arg0->position, arg1->unk4);
    arg0->unk70_4 = arg1->unkC_8;
    arg0->unk70_25 = arg1->unkC_20;
    arg0->rotation[1] = arg1->unk12;
    func_80103014(arg0);
}

void func_801075E4(Actor* arg0, Unk80136F00Entry* arg1) {
    ActorData* data;

    data = actor_getActorData(arg0);
    func_8010754C(arg0, arg1);
    if (!func_801073F8(arg0, 3, 4)) {
        _subaddiefade_entrypoint_2(arg0);
        arg0->unk64_16 = TRUE;
        if (data->unk1C != 0) {
            arg0->unk74_20 = TRUE;
        } else {
            arg0->unk74_20 = FALSE;
        }
        arg1->unk0 = 0.0f;
    } else {
        arg1->unk0 = 1.8f;
    }
    arg0->unk64_31 = func_80102FA0(data, 0x80000004);
    arg0->unk64_30 = func_80102FA0(data, 0x80000008);
    arg0->unk14 |= 0x80000;
    arg0->unk70_16 = func_80102FA0(data, 0x80001000);
    arg1->unk14 = 0;
    if (!func_801073F8(arg0, 4, 2)) {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_801244FC);
    }
}

void func_80107750(Actor* arg0, Unk80136F00Entry* arg1) {
    _subaddiefade_entrypoint_5(arg0);
    actor_disableCollision(arg0);
    func_8010A624(arg0);
}

s32 func_80107784(Actor* arg0, Unk80136F00Entry* arg1) {
    if (!func_801073F8(arg0, arg1->unkA, 2)) {
        func_801078DC(arg0, &arg1->unk14);
    }
    if (_subaddiefade_entrypoint_0(arg0) == 0xFF && timer_reachedZero_dupe(&arg1->unk0)) {
        arg0->unk64_24 = func_80102F74(arg0, 0x80000001);
        if (!func_80102F74(arg0, 0x80000002)) {
            actor_enableCollision(arg0);
        }
        if (func_80102F74(arg0, 0x800)) {
            func_8010A63C(arg0);
        }
        return TRUE;
    }
    return FALSE;
}

s32 func_80107858(Actor* arg0, Unk80136F00Entry* arg1) {
    if (!func_801073F8(arg0, arg1->unkA, 2)) {
        func_801078DC(arg0, &arg1->unk14);
    }
    if (!_subaddiefade_entrypoint_0(arg0)) {
        return TRUE;
    }
    return FALSE;
}

s32 func_801078AC(Actor* arg0, Unk80136F00Entry* arg1) {
    if (timer_reachedZero_dupe(&arg1->unk0)) {
        return TRUE;
    }
    return FALSE;
}

s32 func_801078DC(Actor* arg0, s16* arg1) {
    f32 points[20][3];
    f32 sp84[3];
    s32 count;
    s32 i;
    s32 sp78;
    s32 sp74;
    f32 sp68[3];
    f32 sp5C[3];

    sp74 = *arg1;
    count = _subaddievolume_entrypoint_0(arg0, points, 3, 0x14, &sp74);
    *arg1 = sp74;
    if (count > 0) {
        func_80103F38(arg0, sp84);
        sp78 = func_800B5BE4(0x11);
        func_800BABB8(sp78, NULL, NULL, 1.0f, D_80124508);
    }
    for (i = 0; i < count; i++) {
        ml_getdiff_vec3f(sp68, points[i], sp84);
        ml_vec3f_set_length(sp68, 40.0f);
        ml_vec3f_add(points[i], sp68);
        ml_getdiff_vec3f(sp68, sp84, points[i]);
        ml_vec3f_apply_scale(sp68, -1.0f);
        ml_vec3f_sum(sp5C, points[i], sp68);
        func_800BABB8(sp78, points[i], sp5C, 1.0f, D_80124538);
    }
    return count >= 0;
}

f32 func_80107A80(void) {
    switch (D_8012762C) {
        case 0x13:
            return 40.0f;
        case 0x10:
            return 30.0f;
        case 0xF:
            return 28.0f;
        case 0x12:
            return 26.0f;
        case 0x14:
            return 24.0f;
        case 0x15:
            return 22.0f;
        case 0x16:
            return 20.0f;
        case 0x17:
            return 18.0f;
        case 0x18:
            return 16.5f;
        case 0x19:
            return 14.0f;
        case 0x1A:
            return 30.0f;
    }
    return 30.0f;
}

s32 func_80107B70(Actor* arg0, f32 arg1[3]) {
    Unk80136F00Entry* entry;

    entry = func_80106F30(arg0);
    if (entry == NULL) {
        return FALSE;
    }
    ml_vec3s_to_vec3f(arg1, entry->unk4);
    return TRUE;
}

void func_80107BB0(void) {
    Prop* props[4];
    s32 pad[2];

    if (_gccubesearch_entrypoint_9(0x4F0, props, 4) > 0) {
        D_80136F10 = _gspropmarker_entrypoint_3(props[0]);
    } else {
        D_80136F10 = 1.0f;
    }
}

f32 func_80107C00(void) {
    return D_80136F10;
}
