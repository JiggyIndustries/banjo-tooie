#include "core2/1EE1510.h"

typedef struct {
    u8 b70_a : 7;
    u8 f70_01 : 1;
    u8 b71_a : 2;
    u8 f71_20 : 1;
    u8 b71_b : 5;
    u8 b72;
    u8 b73_a : 4;
    u8 f73_08 : 1;
    u8 b73_b : 3;
} Bytes70;
typedef struct {
    u32 w70_a : 7;
    u32 f70_01 : 1;
    u32 w70_b : 2;
    u32 f71_20 : 1;
    u32 w70_c : 17;
    u32 f73_08 : 1;
    u32 w70_d : 3;
} Word70;
typedef struct {
    u8 b74_a : 6;
    u8 f74 : 1;
    u8 b74_b : 1;
    u8 b75;
    u8 b76;
    u8 b77_a : 1;
    u8 f77 : 1;
    u8 b77_b : 6;
} Bytes74;
typedef struct {
    u32 w74_a : 6;
    u32 f74 : 1;
    u32 w74_b : 1;
    u32 w75 : 16;
    u32 w77_a : 1;
    u32 f77 : 1;
    u32 w77_b : 6;
} Word74;
typedef struct {
    u8 b78[3];
    u8 f7B : 2;
    u8 b7B_a : 4;
    u8 g7B : 1;
    u8 b7B_b : 1;
} Bytes78;
typedef struct {
    u32 w78 : 24;
    u32 f7B : 2;
    u32 w7B_a : 4;
    u32 g7B : 1;
    u32 w7B_b : 1;
} Word78;
typedef struct {
    u8 pad00[0x70];
    union {
        Word70 w;
        Bytes70 b;
    } u70;
    union {
        Word74 w;
        Bytes74 b;
    } u74;
    union {
        Word78 w;
        Bytes78 b;
    } u78;
    u8 pad7C[0x1A];
    u16 f96 : 1;
    u16 u96_b : 15;
} ObjE1510;
typedef struct {
    u8 pad00[0x10];
    u32 unk10_a : 11;
    u32 unk10_19 : 11;
    u32 unk10_b : 5;
    u32 unk10_4 : 1;
    u32 unk10_3 : 2;
    u32 unk10_c : 2;
} NodeE1510;
typedef struct {
    u8 pad00[4];
    u32 unk04 : 31;
    u32 bit0 : 1;
    u8 pad08[8];
    u32 unk10_a : 11;
    u32 unk10_19 : 11;
    u32 unk10_b : 10;
} NodePropE1510;
// TU-NOTE: the .data of this file is defined here in C (formerly asm/data/core2/1EE1510.data.s).
// Its tables point to functions of this file; IDO schedules some of them differently unless the
// tables are defined in the same unit. Values are taken from the ROM. D_80124580 is declared as
// s32[] to match the object (same address).
extern void func_80108F08();

CallbackTable D_80124580 = {NULL, NULL, NULL, func_80108F08, NULL};

CallbackTable* func_80107C20(void)
{
    return &D_80124580;
}

Actor* func_80107C2C(s32 coords[3], s32 arg1, ActorData* actorData, s32 arg3, Prop* prop)
{
    Actor* actor;
    s32 sp38;
    s32 i;

    actor = actorList_pushback(&sp38);
    actor->pointerToSyscallEntry = arg3;
    actor->unk70_10 = actorData->unk6;
    actor->position[0] = coords[0];
    actor->position[1] = coords[1];
    actor->position[2] = coords[2];
    actor->rotation[1] = arg1;
    actor->unk64_16 = 1;
    actor->scale = 1.0f;
    actor->unk54 = arg1;
    actor->unk6C_9 = actorData->unk2;
    ((f32*)actor->actorData)[7] = 0/*.0f*/;
    actor->unk74_0 = 0;
    actor->unk7A_14 = 1;
    actor->unk64_18 = 1;
    actor->unk7C = actorData->unk18;
    if (actorData->unk1C != 0.0f)
    {
        actor->unk74_20 = 1;
    }
    else
    {
        actor->unk74_20 = 0;
    }
    actor->unk94_16 = actor->unk74_20;
    func_80100074(actor, 0U, actorData->unk30);
    func_80100074(actor, 1U, actorData->unk32);
    if (actorData->Model == 0xFFFF)
    {
        actor->unk0 = func_800EBED4(coords, 1, actorData->unk0, (actorData->unk24w & 0x400) ? 1 : 0);
    }
    else
    {
        actor->unk0 = func_800EBED4(coords, func_800D738C(actorData->Model) == 7 ? 0 : 1, actorData->unk0, (actorData->unk24w & 0x400) ? 1 : 0);
    }
    actor->unk0->unk18_16 = 1;
    if (actorData->unk2C_func != NULL)
    {
        actor->unk0->unk8 = actorData->unk2C_func;
    }
    else
    {
        actor->unk0->unk8 = func_80107C20;
    }
    func_800EC340(actor->unk0, sp38);
    func_800EC360(actor->unk0, actorData->Model);
    func_800EC368(actor->unk0, actorData->unk22);
    actor->unk74_16 = 1;
    actor->unk74_19 = ((u16*)actor)[0x74 / 2];
    if (func_80102FA0(actorData, 1) != 0) {
        _subaddieDll_entrypoint_1(actor);
    }
    if (func_80102FA0(actorData, 0x800000) != 0) {
        actor->unk70_21 = 1;
    }
    if (func_80102FA0(actorData, 8) != 0) {
        actor->unk70_24 = 1;
    }
    if (func_80102FA0(actorData, 0x100) != 0) {
        actor->unk74_0 = 1;
    }
    if (func_80102FA0(actorData, 0x200000) != 0) {
        actor->unk64_25 = 1;
    }
    if (func_80102FA0(actorData, 0x04000000) != 0) {
        actor->unk70_22 = 1;
    }
    if (func_80102FA0(actorData, 4) == 0) {
        actor->unk74_17 = 1;
    }
    if (func_80102FA0(actorData, 0x100000) == 0) {
        actor->unk70_20 = 1;
    }
    if (func_80102FA0(actorData, 0x08000000) != 0) {
        actor->unk70_18 = 1;
    }
    if (func_80102FA0(actorData, 0x80000002) != 0) {
        actor->unk0->unk28_9 = 0;
    }
    if (func_80102FA0(actorData, 0x80000004) != 0) {
        actor->unk64_31 = 1;
    }
    if (func_80102FA0(actorData, 0x80000008) != 0) {
        actor->unk64_30 = 1;
    }
    if (func_80102FA0(actorData, 0x80000400) != 0) {
        actor->unk70_17 = 1;
    }
    if (func_80102FA0(actorData, 0x80001000) != 0) {
        actor->unk70_16 = 1;
    }
    if (func_80102FA0(actorData, 0x80002000) != 0) {
        actor->unk74_5 = 1;
    }
    if (func_80102FA0(actorData, 0x80004000) != 0) {
        actor->unk7C_13 = 1;
    }
    if (func_80102FA0(actorData, 0x80000100) != 0) {
        actor->unk74_26 = 1;
    }
    if (func_80102FA0(actorData, 0x80100000) != 0) {
        actor->unk74_23 = 1;
    }
    if (func_80102FA0(actorData, 0x80000001) != 0) {
        actor->unk64_24 = 1;
    }
    if (func_80102FA0(actorData, 0x80000010) != 0) {
        actor->unk7A_1 = 1;
    }
    if (func_80102FA0(actorData, 0x80400000) != 0) {
        actor->unk94_31 = 1;
    }
    if (func_80102FA0(actorData, 0x80800000) != 0) {
        actor->unk94_30 = 1;
    }
    if (func_80102FA0(actorData, 0x80000040) != 0) {
        actor->unk70_2 = 1;
    }
    if (func_80102FA0(actorData, 0x80040000) != 0) {
        actor->unk79_3 = 1;
    }
    if (func_80102FA0(actorData, 0x80200000) != 0) {
        actor->unk94_17 = 1;
    }
    if (func_80102FA0(actorData, 0x84000000) != 0) {
        actor->unk94_14 = 1;
    }
    if (func_80102FA0(actorData, 0x80000080) != 0) {
        actor->unk70_19 = 1;
    }
    if (func_80102FA0(actorData, 0x82000000) != 0) {
        actor->unk94_16 = 0;
    }
    func_8010A800(actor, 0);
    if (func_80102FA0(actorData, 0x800) != 0) {
        func_8010A800(actor, 1);
        func_8010A63C(actor);
    }
    if (func_80102FA0(actorData, 0x20000) != 0)
    {
        func_8010A800(actor, 2);
    }
    else if (func_80102FA0(actorData, 0x400000) != 0)
    {
        func_8010A800(actor, 3);
    }
    else if (func_80102FA0(actorData, 0x80008000) != 0)
    {
        func_8010A800(actor, 4);
    }
    if (func_80102FA0(actorData, 0x80000800) != 0)
    {
        actor->unk7C_14 = 0;
    }
    else
    {
        actor->unk7C_14 = 1;
    }
    if (func_80102FA0(actorData, 0x80000200) != 0)
    {
        actor->unk64_16 = 0;
    }
    else
    {
        actor->unk64_16 = 1;
    }
    if (prop != NULL)
    {
        actor->unk6C_21 = prop->unk10_5;
        actor->unk70_0 = (s32)prop->unk12_1;
    }
    func_80108658(actor, actorData->unk24w, actorData->unk3Cw, prop);
    actor->unk14 = 0x4A0021;
    for (i = 0; i < 3; i++)
    {
        actor->unk5C[i] = 0x63;
    }
    func_800F31FC(&actor->unk98, 0xFF, 0xFF, 0xFF, 0xFF);
    actor->unk74_28 = actorData->eventHandler != 0 ? 1 : 0;
    actor->unk74_27 = 1;
    func_80102424(actor, actor->unk70_10);
    func_80103930(actor);
    func_8010A3E8(actor, 1.0f);
    func_80106E88(actor);
    func_80104F2C(actor, func_80102FA0(actorData, 0x40000000), func_80102FA0(actorData, 0x10));
    if (func_800BEC1C() != 0)
    {
        _subaddiezone_entrypoint_0(actor);
    }

    return actor;
}

Actor* func_80108454(PropId arg0, s32* arg1, s32 arg2)
{
	return func_80108C90(arg0, arg1, (u32)arg2, NULL);
}

Actor* func_80108474(u32 arg0, f32* arg1, s32 arg2)
{
    s32 coords[3];

    ml_vec3f_to_vec3i(coords, arg1);
    return func_80108C90(arg0, coords, arg2, NULL);
}

Actor* func_801084B0(s32 arg0, Actor** arg1)
{
    Actor* actor;
    Unk80132ED0* marker;
    s32 coords[3];

    marker = (*arg1)->unk0;
    ml_vec3f_to_vec3i(coords, (*arg1)->position);
    actor = func_80108C90(arg0, coords, (s32)(*arg1)->rotation[1], NULL);
    *arg1 = func_80106790(marker);
    return actor;
}

Actor* func_80108528(s32 arg0, f32 arg1[3], s32 arg2, Actor** arg3)
{
    Unk80132ED0* marker;
    Actor* actor;

    marker = (*arg3)->unk0;
    actor = func_80108474(arg0, arg1, arg2);
    *arg3 = func_80106790(marker);
    return actor;
}

Actor* func_8010856C(s32 arg0, f32 arg1[3], f32* arg2)
{
    Actor* actor;
    s32 coords[3];

    ml_vec3f_to_vec3i(coords, arg1);
    actor = func_80108DC0(arg0, coords, (s32)arg2[1], 0, 0, NULL);
    actor->rotation[0] = arg2[0];
    return actor;
}

Actor* func_801085CC(s32 arg0, s16 arg1[3], s32 arg2)
{
    s32 coords[3];
    s32 i;

    for (i = 0; i < 3; i++)
    {
        coords[i] = arg1[i];
    }
    return func_80108C90(arg0, coords, arg2, NULL);
}

s32 func_80108618(Actor* arg0, s32 arg1)
{
    if (flag_getValue(arg1))
    {
        actor_mark_delete(arg0);
        return TRUE;
    }
    return FALSE;
}

// Sets the f7B bits from the spawn flags and the placement node.
// Matching: the line breaks in this function are needed for the match.
void func_80108658_impl(ObjE1510 *p, s32 flags, s32 flags2, NodeE1510 *np)
{
    p->f96 = 0;
    p->u74.b.f74 = p->f96; p->u74.b.f77 = p->f96; p->u78.b.f7B = p->f96;
    if (flags & 0x10000000) {
        p->u78.b.f7B = p->u78.b.f7B + 1;
        if (!p->u70.w.f71_20 && !p->u70.b.f70_01) {
            p->u70.b.f71_20 = 1;
        }
    }
    if (flags & 0x20000000) {
        p->u78.b.f7B = p->u78.b.f7B + 2;
        if (!p->u70.w.f71_20 && !p->u70.b.f70_01) {
            p->u70.b.f71_20 = 1;
        }
    }
    if (flags & 0x2000) {
        if (p->u78.b.f7B == 0) {
            p->u78.b.f7B = 1;
        }
        p->u74.b.f77 = 1;
    }
    if ((flags2 & 0x80010000) == 0x80010000) {
        p->u74.b.f74 = 1;
    }
    if ((flags2 & 0x80080000) == 0x80080000) {
        p->f96 = 1;
    }
    if (np != NULL) {
        if ((flags & 0x30002000) != 0) {
            if (np->unk10_3 != 0) {}  // Matching: empty block needed for the match.
        } else {
            p->u78.b.f7B = np->unk10_3;
            p->u74.b.f77 = np->unk10_4;
            if (p->u78.b.f7B != 0 || p->u74.w.f77 != 0) {
                if (!p->u70.w.f71_20 && !p->u70.b.f70_01) {
                    p->u70.b.f71_20 = 1;
                }
            }
        }
    }
    if (p->u78.b.f7B != 0 && p->u70.w.f73_08) {
        func_8010381C(p);
    }
}

// Matching: the line breaks in this function are needed for the match.
void func_801088A8(Actor* actor, s32 flags, s32 flags2, Prop* node)
{
    ((ObjE1510 *)actor)->f96 = 0;
    ((ObjE1510 *)actor)->u74.b.f74 = ((ObjE1510 *)actor)->f96; ((ObjE1510 *)actor)->u74.b.f77 = ((ObjE1510 *)actor)->f96; ((ObjE1510 *)actor)->u78.b.f7B = ((ObjE1510 *)actor)->f96;
    if (func_800BF8E4(((ObjE1510 *)actor)) != 0) {
        func_80108658(((ObjE1510 *)actor), flags, flags2, ((s32)node));
    }
}

void func_80108944(Actor* arg0, Actor* arg1)
{
    s32 flags;
    s32 flags2;
    s32 color[3];

    flags2 = 0;
    flags = 0;
    switch (arg1->unk7A_6)
    {
        case 1:
            flags = 0x10000000;
            break;
        case 2:
            flags = 0x20000000;
            break;
        case 3:
            flags = 0x30000000;
            break;
    }
    if (arg1->unk74_6)
    {
        flags |= 0x2000;
    }
    if (arg1->unk78_1)
    {
        arg0->unk78_1 = 1;
        _subaddiefade_entrypoint_9(arg1, color);
        _subaddiefade_entrypoint_11(arg0, color);
    }
    if (arg1->unk94_15)
    {
        flags2 = 0x80080000;
    }
    func_80108658(arg0, flags, flags2, NULL);
}

void func_80108A30(s32 arg0, s32* arg1, f32 arg2, s32 arg3)
{
    _chbaddiesetup_entrypoint_6(func_80108A8C, arg0, arg1[0], arg1[1], arg1[2], *(s32*)&arg2, arg3);
}

void func_80108A8C(s32 arg0, s32 x, s32 y, s32 z, s32 arg4, s32 arg5)
{
    f32 pos[3];
    f32 yaw;
    Actor* actor;

    yaw = *(f32*)&arg4;
    pos[0] = *(f32*)&x;
    pos[1] = *(f32*)&y;
    pos[2] = *(f32*)&z;
    actor = func_80108474(arg0, pos, yaw);
    if (actor != NULL)
    {
        actor->rotation[1] = yaw;
        actor->unk74_7 = arg5;
    }
}

void func_80108B04(Actor* arg0, u32 arg1)
{
    _chbaddiesetup_entrypoint_3(func_80108B44, *(s32*)&arg0->unk0, arg1, arg0->unk0->unk12_1);
}

void func_80108B44(Unk80132ED0* arg0, s32 arg1, s32 arg2)
{
    if (arg2 == arg0->unk12_1)
    {
        if (func_801069A4(arg0))
        {
            func_8010114C(arg0, 0x3D, arg1);
        }
    }
}

void func_80108B8C(Unk80132ED0* arg0, s32 arg1, s32 arg2)
{
    if (arg2 == arg0->unk12_1)
    {
        if (func_801069A4(arg0))
        {
            func_8010114C(arg0, 0x59, arg1);
        }
    }
}

void func_80108BD4(Actor* arg0, s32 arg1)
{
    _chbaddiesetup_entrypoint_3(func_80108B8C, *(s32*)&arg0->unk0, arg1, arg0->unk0->unk12_1);
}

void func_80108C14(void)
{
    s32 index;
    Actor* actor;
    ActorData* data;

    for (actor = actorList_getLast(&index); actor != NULL; actor = actorList_getNext(&index))
    {
        data = actor_getActorData(actor);
        if (data->unk20 != 0 && flag_getValue(data->unk20))
        {
            actor_mark_delete(actor);
            func_800819B4(actor->pointerToSyscallEntry);
        }
    }
}

Actor* func_80108C90(PropId prop, s32* coords, u32 arg2, Prop* arg3)
{
	ActorData* (*temp_v0_2)(void);
	ActorData* actorData;
	temp_v0_2 = (ActorData * (*)(void))_gemarkersDll_entrypoint_0(prop);
	if (temp_v0_2 == NULL)
	{
		return NULL;
	}
	actorData = temp_v0_2();
	return actorData->unk38_func(coords, arg2, actorData, temp_v0_2, arg3);
}

Prop* func_80108CF4(s32 node_id)
{
    NodePropE1510 *node;
    u32 first;
    u32 next_id;

    node = _gccubesearch_entrypoint_17(node_id, 0);
    first = 1;
    while ((node != NULL) && ((first == 1) || (node->bit0 == 1)) && (node->unk10_19 != 0)) {
        next_id = node->unk10_19;
        node = _gccubesearch_entrypoint_17(next_id, 0);
        first = 0;
    }
    return ((first == 1) || (node == NULL) || (node->bit0 == 1)) ? NULL : node;
}

Actor* func_80108DC0(PropId arg0, s32* arg1, u32 arg2, s32 arg3, s32 arg4, Prop* arg5)
{
    Actor* actor;
    s32 index;
    Prop* prop;
    s32 propPos[3];
    f32 pos[3];
    Unk80105494* record;

    actor = func_80108C90(arg0, arg1, arg2, arg5);
    if (actor != NULL)
    {
        prop = func_80108CF4(arg3);
        if (prop != NULL)
        {
            _gspropctrl_entrypoint_9(prop, propPos);
            index = _glsplinefind_entrypoint_4(arg1, propPos);
        }
        else
        {
            index = _glsplinefind_entrypoint_2(arg1);
        }
        if (index >= 0)
        {
            record = func_8010556C(actor);
            record->unk2_1 = index;
            pos[0] = arg1[0];
            pos[1] = arg1[1];
            pos[2] = arg1[2];
            record->unkC = func_800C82CC(func_800D7520(index), pos);
            actor->unk74_4 = 1;
        }
    }
    return actor;
}
