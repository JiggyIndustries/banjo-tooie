#include "core2/1EC4CC0.h"

typedef struct {
    /* 0x0000 */ Unk80132ED0 markers[200];
    /* 0x2580 */ u8 unk2580[0x19];
    /* 0x2599 */ u8 pad2599[0x3];
    /* 0x259C */ s32 unk259C;
} UNKD_80132ED0;
extern UNKD_80132ED0 D_80132ED0;

typedef struct {
	s32 unk0[3];
	s32 unkC;
	s32 unk10;
	s32 unk14;
	s32 unk18;
	s32 unk1C;
	s32 (*unk20)(Prop*, s32);
	s32 unk24;
} UNKD_80132EA0;
extern UNKD_80132EA0 D_80132EA0;

extern s32 D_8013546C;

typedef struct {
    /* 0x0 */ Unk80132ED0_2* prop;
    /* 0x4 */ s32 dist;
} PropEntry;

typedef struct {
    s32 pad;
    s16 pos[3];
} MarkerEB;
typedef struct {
    MarkerEB *prop;
    s32 dist_sq;
} EntryEB;
typedef struct {
    void *lists[7];
    s16 cur_layer;
} G_EB70C;

s32 aligned4_memmove_raw();
EntryEB * vector_begin_raw(void *);
EntryEB * vector_end_raw(void *);
void * vector_new_raw(s32, s32);
void * vector_push_back_raw(void **);

Vector* D_80132E80[7];
s16 D_80132E9C;
CallbackTable D_80123540 = {NULL, NULL, NULL, NULL, NULL};
s32 D_80123554[11] = {127, 191, 223, 239, 247, 251, 253, 254, 0, 0, 0};

// Per-frame prop draw ordering: distance-sorted draw lists for 7 layers, and their drawing.
// Inserts the prop into the distance-sorted draw list of the given layer.
void func_800EB3D0(Unk80132ED0_2* prop, s32 layer, s16* ref_pos)
{
    s32 dx, dy, dz;
    EntryEB *slot, *begin, *last;
    void *list;
    if (!(*(G_EB70C *)&D_80132E80).lists[layer])
        (*(G_EB70C *)&D_80132E80).lists[layer] = vector_new_raw(8, 5);
    vector_push_back_raw(&(*(G_EB70C *)&D_80132E80).lists[layer]);
    dx = ((MarkerEB *)prop)->pos[0] - ref_pos[0];
    dy = ((MarkerEB *)prop)->pos[1] - ref_pos[1];
    dz = ((MarkerEB *)prop)->pos[2] - ref_pos[2];
    dx = dx * dx + dy * dy + dz * dz;
    list = (*(G_EB70C *)&D_80132E80).lists[layer];
    begin = vector_begin_raw(list);
    last = vector_end_raw(list) - 1;
    slot = last - 1;
    while (slot >= begin) {
        if (dx < slot->dist_sq)
            break;
        slot--;
    }
    slot++;
    if (slot < last)
        aligned4_memmove_raw(slot + 1, slot, (last - slot) * sizeof(EntryEB));
    slot->dist_sq = dx;
    slot->prop = ((MarkerEB *)prop);
}

void func_800EB51C(s32 index, GraphicsBuffers* gfx)
{
    Vector* list;
    Unk80132ED0_2* prop;
    PropEntry* begin;
    PropEntry* end;
    PropEntry* it;

    list = D_80132E80[index];
    if (list != NULL) {
        begin = vector_begin(list);
        end = vector_end(list);
        if (end != begin) {
            D_80132E9C = index;
            for (it = begin; it < end; it++) {
                prop = it->prop;
                if (prop->unkA_0) {
                    func_800EC7D4((Unk80132ED0*)prop->unk0, gfx);
                } else {
                    _gspropprop_entrypoint_3((PropPropRecord*)prop, gfx);
                }
            }
        }
    }
}

void func_800EB5E0(void* cube, s32 arg1)
{
    Unk80132ED0_2* prop;
    Unk80132ED0_2* end;
    s16 position[3];
    Unk80132ED0* marker;
    s32 i;

    func_800E3A30(position);
    prop = func_800E9E88(cube);
    end = func_800E9EB4(cube);
    for (; prop < end; prop++) {
        if (prop->unkA_4) {
            if (!prop->unkA_1) {
                _gspropprop_entrypoint_2((PropPropRecord*)prop);
            }
            if (prop->unkA_0) {
                marker = (Unk80132ED0*)prop->unk0;
                if (func_800EC800(marker)) {
                    for (i = 0; i < 7; i++) {
                        if (marker->unk28_1 & (1 << i)) {
                            func_800EB3D0(prop, i, position);
                        }
                    }
                }
            } else {
                func_800EB3D0(prop, prop->unkA_3 ? 1 : 0, position);
            }
        }
    }
}

// Resets the 7 draw lists.
void func_800EB70C(void)
{
    s32 i;
    (*(G_EB70C *)&D_80132E80).cur_layer = -1;
    for (i = 0; i < 7; i++) {
        (*(G_EB70C *)&D_80132E80).lists[i] = 0;
    }
}

void func_800EB750(void)
{
    int i;
    for (i = 0; i < 0x7; i++)
    {
        if (D_80132E80[i]) {
            vector_free(D_80132E80[i]);
            D_80132E80[i] = 0;
        }
    }
}

void func_800EB7A8(void)
{
    s32 i;
    Vector* list;

    for (i = 0; i < 7; i++) {
        list = D_80132E80[i];
        if (list != NULL) {
            D_80132E80[i] = vector_defrag(list);
        }
    }
}

void func_800EB800(void)
{
    s32 i;
    Vector* list;

    for (i = 0; i < 7; i++) {
        list = D_80132E80[i];
        if (list != NULL) {
            vector_clear(list);
        }
    }
}

s32 func_800EB854(void) {
	return D_80132E9C;
}

void func_800EB860(s32 (*arg0)(Prop*, s32), s32 arg1) {
	D_80132EA0.unk20 = arg0;
	D_80132EA0.unk24 = arg1;
}

void func_800EB874(void) {
	D_80132EA0.unk20 = 0;
}

void func_800EB880(s32 position[3], s32 arg1, s32 radius)
{
    D_80132EA0.unk0[0] = position[0];
    D_80132EA0.unk0[1] = position[1];
    D_80132EA0.unk0[2] = position[2];
    D_80132EA0.unk10 = arg1;
    D_80132EA0.unk14 = 0;
    D_80132EA0.unkC = radius * radius;
    D_80132EA0.unk18 = 0;
    D_80132EA0.unk1C = 0;
}


void func_800EB8C0(s16* cube)
{
    Unk80132ED0_2* prop;
    Unk80132ED0_2* propEnd;
    Prop* node;
    Prop* nodeEnd;
    s32 dist;

    if (func_800E9DCC(cube) && ((D_80132EA0.unk10 == 1) || (D_80132EA0.unk10 == 2))) {
        prop = func_800E9E88(cube);
        propEnd = func_800E9EB4(cube);
        for (; prop < propEnd; prop++) {
            if (!prop->unkA_0) {
                dist = (prop->unk4 - D_80132EA0.unk0[0]) * (prop->unk4 - D_80132EA0.unk0[0])
                    + (prop->unk6 - D_80132EA0.unk0[1]) * (prop->unk6 - D_80132EA0.unk0[1])
                    + (prop->unk8 - D_80132EA0.unk0[2]) * (prop->unk8 - D_80132EA0.unk0[2]);
                if ((dist < D_80132EA0.unkC) && ((prop->unkA_1 ? 2 : 1) == D_80132EA0.unk10)) {
                    D_80132EA0.unkC = dist;
                    D_80132EA0.unk14 = (s32)cube;
                    D_80132EA0.unk18 = (s32)prop;
                    D_80132EA0.unk1C = D_80132EA0.unk10;
                }
            }
        }
    }
    if (func_800E9DC4(cube) && (D_80132EA0.unk10 == 3)) {
        node = func_800E9D68(cube);
        nodeEnd = func_800E9D90(cube);
        for (; node < nodeEnd; node++) {
            if (((node->position[0] - D_80132EA0.unk0[0]) * (node->position[0] - D_80132EA0.unk0[0])
                    + (node->position[1] - D_80132EA0.unk0[1]) * (node->position[1] - D_80132EA0.unk0[1])
                    + (node->position[2] - D_80132EA0.unk0[2]) * (node->position[2] - D_80132EA0.unk0[2])) < D_80132EA0.unkC) {
                if ((D_80132EA0.unk20 == NULL) || D_80132EA0.unk20(node, D_80132EA0.unk24)) {
                    D_80132EA0.unkC = (node->position[0] - D_80132EA0.unk0[0]) * (node->position[0] - D_80132EA0.unk0[0])
                        + (node->position[1] - D_80132EA0.unk0[1]) * (node->position[1] - D_80132EA0.unk0[1])
                        + (node->position[2] - D_80132EA0.unk0[2]) * (node->position[2] - D_80132EA0.unk0[2]);
                    D_80132EA0.unk14 = (s32)cube;
                    D_80132EA0.unk18 = (s32)node;
                    D_80132EA0.unk1C = D_80132EA0.unk10;
                }
            }
        }
    }
}

s32 func_800EBB30(s32* arg0, s32* arg1) {
	*arg0 = D_80132EA0.unk14;
	*arg1 = D_80132EA0.unk18;
	return D_80132EA0.unk1C;
}

CallbackTable* func_800EBB50(void) {
	return &D_80123540;
}
void func_800EBB5C(void) {
	D_8013546C = 0x6B7;
}
void func_800EBB6C(void) {
}

s32 func_800EBB74(void)
{
    return (s32)D_80132ED0.markers ? TRUE : FALSE;
}

void func_800EBB94(void)
{
    s32 i;

    for (i = 0; i < 0x19; i++) {
        D_80132ED0.unk2580[i] = 0;
    }
    for (i = 0; i < 200; i++) {
        D_80132ED0.markers[i].unk12_1 = 0;
    }
}

void func_800EBC04(void) {
}

void func_800EBC0C(s16* cube, s32 position[3], Unk80132ED0* marker, s32 arg3)
{
    PropPropRecord* record;

    record = func_800E99E0(cube);
    record->position[0] = position[0];
    record->position[1] = position[1];
    record->position[2] = position[2];
    record->marker = marker;
    record->unkA_1 = arg3;
    record->unkA_11 = 0;
    record->unkA_5 = FALSE;
    record->unkA_6 = rand2_iBounded(0, 0x20);
    marker->unk0 = (Unk80132ED0_2*)record;
    marker->unk1C = func_800BD948(cube);
}

void func_800EBCD0(Unk80132ED0* marker, s32 position[3], s16* oldCube, s16* newCube)
{
    Unk80132ED0_2* prop;
    s32 ret;
    u16 flags;

    prop = marker->unk0;
    flags = ((PropPropRecord*)prop)->flags;
    ret = func_800E9AC0(oldCube, prop);
    func_800EBC0C(newCube, position, marker, ret);
    ((PropPropRecord*)marker->unk0)->flags = flags;
}

void func_800EBD2C(Unk80132ED0* marker, s32* position, s32 index)
{
    func_800EBCD0(marker, position, func_800BDB9C(marker->unk1C), func_800BDB9C(index));
}

Unk80132ED0* func_800EBD78(void)
{
    s32 i;
    s32 used;
    s32 mask;
    s32 bit;

    for (i = 0; (i < 0x19) && (D_80132ED0.unk2580[i] == 0xFF); i++) {}
    if (i == 0x19) {
        return NULL;
    }
    used = D_80132ED0.unk2580[i];
    for (mask = 0x80, bit = 0; used & mask; mask >>= 1, bit++) {}
    D_80132ED0.unk2580[i] = used | mask;
    return D_80132ED0.markers + i * 8 + bit;
}

void func_800EBE24(Unk80132ED0* marker)
{
    s32 index;

    index = marker - D_80132ED0.markers;
    marker->unk12_1 = 0;
    D_80132ED0.unk2580[index >> 3] = D_80132ED0.unk2580[index >> 3] & D_80123554[index & 7];
}

void func_800EBE74(s32 position[3], Unk80132ED0* marker, s32 arg2)
{
    func_800EBC0C(marker->unk12_0 ? (s16*)func_800BDC44() : func_800BDBC4(position), position, marker, arg2);
}

Unk80132ED0* func_800EBED4(s32* position, s32 arg1, s32 arg2, s32 arg3)
{
    Unk80132ED0* marker;

    marker = func_800EBD78();
    bzero(marker, sizeof(Unk80132ED0));
    marker->unk12_1 = func_800EC854();
    marker->unk24_22 = arg2;
    marker->unk12_0 = arg3;
    marker->unk8 = func_800EBB50;
    marker->unk28_9 = TRUE;
    func_800EBE74(position, marker, arg1);
    return marker;
}

Unk80132ED0* func_800EBF8C(f32 position[3], s32 arg1, s32 arg2, s32 arg3)
{
    s32 pos[3];

    ml_vec3f_to_vec3i(pos, position);
    return func_800EBED4(pos, arg1, arg2, arg3);
}

Unk80132ED0* func_800EBFD4(f32 a0[3], s32 a1, s32 a2)
{
	return func_800EBF8C(a0, a1, a2, 0);
}

void func_800EBFF4(Unk80132ED0* arg0)
{
	func_800E9AC0(func_800BDB9C(arg0->unk1C), arg0->unk0);
	func_800EBE24(arg0);
}

void func_800EC030(Unk80132ED0* arg0, s32* arg1)
{
	arg0->unk0->unk4 = arg1[0];
	arg0->unk0->unk6 = arg1[1];
	arg0->unk0->unk8 = arg1[2];
}

void func_800EC058(s32* arg0, Unk80132ED0* arg1)
{
	s32 var_a2;

	if (arg1->unk12_0)
	{
		var_a2 = -1;
	}
	else
	{
		var_a2 = func_800BD97C(arg0);
	}
	if (var_a2 == arg1->unk1C)
	{
		func_800EC030(arg1, arg0);
	}
	else
	{
		func_800EBD2C(arg1, arg0, var_a2);
	}
	if (arg1->unk28_10)
	{
		func_800CDFD0(arg1);
	}
}

void func_800EC0EC(f32* arg0, Unk80132ED0* arg1)
{
	s32 sp1C[3];

	ml_vec3f_to_vec3i(sp1C, arg0);
	func_800EC058(sp1C, arg1);
}

void func_800EC124(f32* position, Unk80132ED0* marker, f32* rotation)
{
    marker->unk24_7 = ml_normalizeAngle_f(rotation[0]);
    marker->unk28_23 = ml_normalizeAngle_f(rotation[1]);
    marker->unk28_14 = ml_normalizeAngle_f(rotation[2]);
    func_800EC0EC(position, marker);
}

void func_800EC340(Unk80132ED0* arg0, s32 arg1)
{
	arg0->unk18_5 = arg1;
}

void func_800EC358(Unk80132ED0* arg0, s32 arg1) {
	arg0->unkC = arg1;
}

void func_800EC360(Unk80132ED0* arg0, s32 arg1) {
	arg0->unk14 = arg1;
}

void func_800EC368(Unk80132ED0* arg0, s32 arg1) {
	arg0->unk16 = arg1;
}

void func_800EC370(Unk80132ED0* arg0, s16* arg1)
{
	arg1[0] = (arg0->unk0->unk4);
	arg1[1] = (arg0->unk0->unk6);
	arg1[2] = (arg0->unk0->unk8);
}

void func_800EC398(Unk80132ED0* arg0, f32* arg1) {
	ml_vec3s_to_vec3f(arg1, &arg0->unk0->unk4);
}

CallbackTable* func_800EC3C4(Unk80132ED0* arg0)
{
	return arg0->unk8();
}

ImageStruct* func_800EC3E8(Unk80132ED0* arg0)
{
	if ((arg0->unk14 == 0) || (arg0->unk14 == 0xFFFF)) {
		return NULL;
	}
	return asset_load((s32)arg0->unk14);
}

ModelBin* func_800EC428(Unk80132ED0* marker)
{
    if (marker->unk18_16) {
        return (ModelBin*)func_801039E4(marker);
    }
    if ((marker->unk14 == 0) || (marker->unk14 == 0xFFFF)) {
        return NULL;
    }
    return asset_load(marker->unk14);
}

f32 func_800EC48C(Unk80132ED0* marker)
{
    f32 radius;

    if ((marker->unk14 == 0) || (marker->unk14 == 0xFFFF)) {
        return 0.0f;
    }
    radius = func_800B0CFC(func_800EC3E8(marker)) * 0.5f;
    marker->unk20s = radius;
    return radius;
}

f32 func_800EC504(Unk80132ED0* marker)
{
    f32 radius;
    f32 center[3];
    ModelBin* model;
    s32 loaded;

    if ((marker->unk14 == 0) || (marker->unk14 == 0xFFFF)) {
        return 1.0f;
    }
    loaded = func_800D73CC(marker->unk14);
    model = asset_load(marker->unk14);
    if (model == NULL) {
        return 1.0f;
    }
    func_800D62E4(marker->unk14);
    func_800B237C((void*)func_800B2840(model), center, &radius);
    ml_vec3f_to_vec3s(&marker->unk1E, center);
    if (!loaded) {
        func_800D6CEC(marker->unk14);
    }
    return radius;
}

f32 func_800EC5C0(PropPropRecord* record, f32 (*func)(Unk80132ED0*))
{
    Unk80132ED0* marker;
    f32 radius;

    marker = record->marker;
    radius = marker->unk18_21;
    if (radius == 0.0f) {
        radius = marker->unk18_21 = func(marker);
    }
    if (marker->unk18_16) {
        radius *= func_80106790(marker)->scale;
    }
    return radius;
}

f32 func_800EC708(Unk80132ED0* marker)
{
    PropPropRecord* record;

    record = (PropPropRecord*)marker->unk0;
    if (record->unkA_1) {
        return func_800EC5C0(record, func_800EC504);
    } else {
        return func_800EC5C0(record, func_800EC48C);
    }
}

f32 func_800EC75C(s32 arg0, f32 position[3])
{
    f32 radius;
    f32 offset[3];
    Unk80132ED0* marker;

    marker = (Unk80132ED0*)arg0;
    radius = func_800EC708(marker);
    ml_vec3s_to_vec3f(position, &marker->unk1E);
    if (marker->unk18_16) {
        ml_vec3f_apply_scale(position, func_80106790(marker)->scale);
    }
    func_800EC398(marker, offset);
    ml_vec3f_add(position, offset);
    return radius;
}

void func_800EC7D4(Unk80132ED0* arg0, GraphicsBuffers* arg1)
{
	func_8010A79C(func_80106790(arg0), arg1);
}

int func_800EC800(Unk80132ED0* arg0)
{
	return (arg0->unk18_16) && arg0->unk14;
}

void func_800EC828(void) {
	D_80132ED0.unk259C--;
	if (D_80132ED0.unk259C < 0x6B7)
	{
		D_80132ED0.unk259C = 0x7FFF;
	}
}

s32 func_800EC854(void)
{
    s32 id;

    id = D_80132ED0.unk259C++;
    if (D_80132ED0.unk259C >= 0x8000) {
        D_80132ED0.unk259C = 0x6B7;
    }
    return id;
}
