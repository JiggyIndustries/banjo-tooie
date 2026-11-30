#include "core2/spawnqueue.h"
#include "ch/bad/dieDll.h"

BaddieCallQueue D_80127110;

void func_800A5BE0(void)
{
    _chbaddieDll_entrypoint_0(&D_80127110);
}

void func_800A5C04(void) {
    D_80127110.calls = heap_alloc(22 * sizeof(BaddieQueuedCall));
}

void func_800A5C28(void) {
    _gccollectDll_entrypoint_4();
    _chbaddieDll_entrypoint_1(&D_80127110);
    _subaddietaxi_entrypoint_4();
    _cosectionstor_entrypoint_4(map_getCurrent());
    func_80108C14();
    func_800FFB74();
    if (!func_8001E204()) {
        func_800BDCDC();
    }
}

void func_800A5C94(void) {
    if (D_80127110.unk5) {
        func_801002C0();
    }
}

void func_800A5CC4(void) {
    _subaddietaxi_entrypoint_3();
    _chbaddieDll_entrypoint_2(&D_80127110);
}

void func_800A5CF0(s32 arg0) {
    D_80127110.unk5 = arg0;
}

void func_800A5CFC(void)
{
    func_800FF62C();
}

void func_800A5D1C(void) {
    if (D_80127110.count) {
        func_8010D1E8();
        _chbaddieDll_entrypoint_3(&D_80127110);
    }
    func_800FFB74();
}

BaddieCallQueue* func_800A5D60(void)
{
    return &D_80127110;
}

void func_800A5D6C(void) {
    if (D_80127110.calls != NULL) {
        D_80127110.calls = defrag(D_80127110.calls);
    }
}
