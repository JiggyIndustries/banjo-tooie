#include "core2/1EC2FD0.h"

extern Unk800B42FC* D_80132DB0;
extern Unk800B42FC* D_80132DB4;

void func_800E96E0()
{
    func_800EA3A0();
    func_800EBB6C();
}

void func_800E9708()
{
    func_800EA370();
}

void func_800E9728(void)
{
    func_800EA390();
    func_800EB70C();
    D_80132DB0 = func_800B42FC(sizeof(Prop), 10);
    D_80132DB4 = func_800B42FC(sizeof(PropPropRecord), 10);
}

void func_800E9774(void)
{
    func_800EA398();
    func_800EB750();
    func_800B42DC(D_80132DB0);
    D_80132DB0 = NULL;
    func_800B42DC(D_80132DB4);
    D_80132DB4 = NULL;
}

void func_800E97C0(void)
{
	if (func_800EA09C() != 1)
	{
		func_800EA45C();
		func_800A5CFC();
		func_800EA51C();
	}
}

PropPropRecord* func_800E9804(s16* cube)
{
    PropPropRecord* record;
    Unk800B42FC* pool;
    s32 index;

    pool = D_80132DB4;
    index = cube[2];
    record = func_800B3CDC(&D_80132DB4, (Unk800B42FCEntry*)cube + 1);
    record->unkA_0 = FALSE;
    if (pool != D_80132DB4) {
        func_800BE4C4();
    } else if (index != cube[2]) {
        func_800E9CF4(cube);
    }
    return record;
}

Prop* func_800E9898(s16* cube)
{
    return func_800B3CDC(&D_80132DB0, (Unk800B42FCEntry*)cube);
}

void* func_800E98C0(s16* cube)
{
    PropPropRecord* record;

    record = func_800E9804(cube);
    record->unkA_0 = FALSE;
    record->unkA_1 = FALSE;
    record->unkA_11 = 0;
    record->unk0_1 = FALSE;
    record->unkA_6 = rand_f() * 32.0f;
    record->unkA_3 = FALSE;
    record->unkA_2 = FALSE;
    record->unkA_4 = TRUE;
    return record;
}

PropPropRecord* func_800E99E0(s16* cube)
{
    PropPropRecord* record;

    record = func_800E9804(cube);
    record->unkA_0 = TRUE;
    record->unkA_3 = FALSE;
    record->unkA_2 = FALSE;
    record->unkA_4 = TRUE;
    return record;
}

Prop* func_800E9A24(s16* cube)
{
    Prop* prop;

    prop = func_800E9898(cube);
    prop->unkA_0 = 0;
    prop->unk6_7 = 50;
    prop->unk6_1 = 0;
    prop->unk6_0 = FALSE;
    prop->unkA_8 = 0;
    prop->PropID = 0;
    prop->unkC = 0;
    prop->unk12_9_1 = FALSE;
    prop->unk12_8 = TRUE;
    prop->unk12_7 = FALSE;
    prop->unk12_6 = FALSE;
    prop->unk12_5 = FALSE;
    prop->unk12_4_1 = FALSE;
    prop->unk12_2_2 = 0;
    prop->unk12_0_2 = 0;
    return prop;
}

s32 func_800E9AC0(s16* cube, Unk80132ED0_2* obj)
{
    s32 flag;
    s32 index;
    Unk800B42FC* pool;
    s32 start;

    flag = obj->unkA_1;
    index = obj - (Unk80132ED0_2*)func_800E9E88(cube);
    pool = D_80132DB4;
    start = cube[2];
    func_800B3FD0(&D_80132DB4, (Unk800B42FCEntry*)cube + 1, index);
    if (pool != D_80132DB4) {
        func_800BE4C4();
    } else if (start + 1 != cube[2]) {
        func_800E9CF4(cube);
    }
    return flag;
}

void func_800E9B74(s16* cube, Prop* prop)
{
    s32 index;

    index = prop - func_800E9D68(cube);
    if (index < func_800E9DD4(cube)) {
        (*func_800BE5C4(cube))--;
    }
    func_800B3FD0(&D_80132DB0, (Unk800B42FCEntry*)cube, index);
}

Prop* func_800E9BF4(s16* cube, s32 index)
{
    if (index < 0 || index >= cube[1]) {
        return NULL;
    }
    return func_800E9D68(cube) + index;
}

void func_800E9C44(void* cube)
{
    Unk80132ED0_2* obj;
    Unk80132ED0_2* end;

    if (func_800E9E88(cube) != NULL) {
        obj = func_800E9E88(cube);
        end = func_800E9EB4(cube);
        for (; obj < end; obj++) {
            if (obj->unkA_0) {
                func_800EBE24((Unk80132ED0*)obj->unk0);
            }
        }
        func_800B422C(&D_80132DB4, (Unk800B42FCEntry*)cube + 1);
    }
    func_800B422C(&D_80132DB0, (Unk800B42FCEntry*)cube);
    *func_800BE5C4(cube) = 0;
}

void func_800E9CF4(s16* cube)
{
    Unk80132ED0_2* obj;
    Unk80132ED0_2* end;

    if (cube[3] != 0) {
        obj = func_800E9E88(cube);
        end = func_800E9EB4(cube);
        for (; obj < end; obj++) {
            if (obj->unkA_0 == TRUE) {
                ((Unk80132ED0*)obj->unk0)->unk0 = obj;
            }
        }
    }
}

Prop* func_800E9D68(s16* cube)
{
    return func_800B42A0(D_80132DB0, (Unk800B42FCEntry*)cube);
}

Prop* func_800E9D90(s16* cube)
{
    return cube[1] + func_800E9D68(cube);
}

s32 func_800E9DC4(s16* cube)
{
    return cube[1];
}

s32 func_800E9DCC(void* cube)
{
    return ((s16*)cube)[3];
}

s32 func_800E9DD4(s16* cube)
{
    return *func_800BE5C4(cube);
}

void func_800E9DF8(void)
{
    Unk800B42FC* pool;

    D_80132DB0 = defrag(D_80132DB0);
    pool = defrag(D_80132DB4);
    if (pool != D_80132DB4) {
        D_80132DB4 = pool;
        func_800BE4C4();
    }
}

void func_800E9E4C(void* cube, s32* arg1)
{
    func_800B4290((Unk800B42FCEntry*)cube + 1);
    func_800B4290((Unk800B42FCEntry*)cube);
    *func_800BE5C4(cube) = 0;
}

void* func_800E9E88(void* cube)
{
    return func_800B42A0(D_80132DB4, (Unk800B42FCEntry*)cube + 1);
}

void* func_800E9EB4(void* cube)
{
    return ((s16*)cube)[3] + (Unk80132ED0_2*)func_800E9E88(cube);
}

void func_800E9EE8(s32 arg0)
{
    Prop* prop;
    s16* cube;

    prop = _gccubesearch_entrypoint_17(arg0, &cube);
    if (prop != NULL) {
        func_800E9B74(cube, prop);
    }
}
