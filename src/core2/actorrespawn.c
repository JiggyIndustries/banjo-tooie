#include "core2/actorrespawn.h"

FreeList* D_80136F00;
u8 D_80136F04[0x4];
u8 D_80136F08[0x8];
f32 D_80136F10;
extern u8 D_8012762C;

s16 D_801244F0[6] = {19, SFX_4EE_DISAPPEAR, 13, 243, 268, 0};
s16 D_801244FC[6] = {19, SFX_4ED_APPEAR, 13, 243, 268, 0};
s16 D_80124508[24] = {
    29, ASSET_9EA_SPRITE_DARK_ORANGE_SPARKLE, 21, 0, 102, 34, 25, 30, 64, 76, 39, 0, 400, 0, 440, 22, 12288, 43, 64, 89, 48, 230, 0,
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

void func_80106E50(void)
{
    if(D_80136F00)
    {
       D_80136F00 = freelist_defrag(D_80136F00);
    }
}

Unk80105494 *func_80106E88(Actor* arg0) {
    Unk80105494 *entry = NULL;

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
    actorRespawn_setState(arg0, state);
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

Unk80105494 *func_80107320(Actor* arg0) {
    s32 index = 0;
    Unk80105494 *entry;

    entry = freelist_next(&D_80136F00, &index);
    bzero(entry, sizeof(Unk80136F00Entry));
    arg0->unk94_20 = index;
    func_80107200(arg0);
    return entry;
}

Unk80107388Entry* func_80107388(Actor* arg0) {
    return actor_getActorData(arg0)->unk44;
}

// func_801073AC
void actorRespawn_setState(Actor* arg0, s32 state) {
    func_80102424(arg0, func_80107388(arg0)[state].unk0);
    event_sendToActor(arg0, EVENT_8F_RESPAWN_STATE, state);
}

s32 func_801073F8(Actor* arg0, s32 state, s32 mask) {
    return (func_80107388(arg0)[state].unk2 & mask) ? TRUE : FALSE;
}

void func_80107448(Actor *actor, Unk80136F00Entry *record)
{
    s32 i;

    if (!func_801073F8(actor, 3, 4)) {
        actor->unk74_20 = 0;
        actor->unk64_16 = actor->unk74_20;
        actor->unk7C_12 = 0;
    }

    actor->unk74_24 = 0;
    actor->unk64_24 = 0;
    actor->unk79_0 = 0;
    actor->unk64_31 = 0;
    actor->unk64_30 = 0;
    actor->unk70_16 = 0;
    actor_disableCollision(actor);
    func_8010A624(actor);
    func_80104580(actor);
    func_8010754C(actor, record);
    for (i = 0; i < 3; i++) {
        actor->unk5C[i] = 99;
    }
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
    Emitter *sp78;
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
        case LEVEL_13_SPIRAL_MOUNTAIN:
            return 40.0f;
        case LEVEL_10_MAYAHEM_TEMPLE:
            return 30.0f;
        case LEVEL_F_GLITTER_GULCH_MINE:
            return 28.0f;
        case LEVEL_12_WITCHYWORLD:
            return 26.0f;
        case LEVEL_14_JOLLY_ROGERS_LAGOON:
            return 24.0f;
        case LEVEL_15_TERRYDACTYLAND:
            return 22.0f;
        case LEVEL_16_GRUNTY_INDUSTRIES:
            return 20.0f;
        case LEVEL_17_HAILFIRE_PEAKS:
            return 18.0f;
        case LEVEL_18_CLOUD_CUCKOOLAND:
            return 16.5f;
        case LEVEL_19_CAULDRON_KEEP:
            return 14.0f;
        case LEVEL_1A_ISLE_O_HAGS:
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

    if (_gccubesearch_entrypoint_9(PROP_4F0_FLYER_ROUTE_SCALE, props, 4) > 0) {
        D_80136F10 = _gspropmarker_entrypoint_3(props[0]);
    } else {
        D_80136F10 = 1.0f;
    }
}

f32 func_80107C00(void) {
    return D_80136F10;
}
