#include "gs/worldDll.h"

void gsworldDll_entrypoint_0(s32 map, s32 arg1)
{
    File* file;

    core1_15B30_sendMesg3ToRenderThread();
    file = _gsmaker_entrypoint_2(map);
    while (!_gsmaker_entrypoint_16(file, 0))
    {
        if (_gsmaker_entrypoint_16(file, 2))
        {
        }
        else if (_gsmaker_entrypoint_16(file, 1))
        {
            func_800BDC68(file);
        }
        else if (_gsmaker_entrypoint_16(file, 4))
        {
            func_800C90F4(file);
        }
        else if (_gsmaker_entrypoint_16(file, 5))
        {
        }
        else if (_gsmaker_entrypoint_16(file, 6))
        {
            _cadbio_entrypoint_0(file);
        }
        else if (_gsmaker_entrypoint_16(file, 7))
        {
            func_800BDC90(file);
        }
    }
    _gsmaker_entrypoint_0(file);
}

void gsworldDll_entrypoint_1(GsWorldState* self)
{
    _gccollectDll_entrypoint_5();
    func_800EA148(3);
    func_800C00E0();
    _sufade_entrypoint_2();
    _subaddierouteDll_entrypoint_0();
    func_800C7500();
    func_800D8800();
    func_800D743C();
    func_800A5CC4();
    func_800D8898();
    _glcutDll_entrypoint_5();
    func_800F732C();
    graphics_freeSimpleText();
    func_800FA660();
    _chbounce_entrypoint_1();
    func_800E1748();
    func_800A5630();
    pem_freeDependencies();
    pem_freeAll();
    func_800B5054();
    func_800B7CC4();
    _gcgoto_entrypoint_12();
    func_800BD5DC();
    func_800CB9AC();
    func_800C5770();
    func_800BF420();
    func_800BFCB4();
    func_800C90D0();
    func_800BFF28();
    _idworldmake_entrypoint_3();
    func_80100610();
    func_80100B4C();
    _sulights_entrypoint_8();
    func_800C7A60();
    func_800AB9D0();
    func_800FFDBC();
    func_8010D89C();
    func_800E4CE8();
    func_800E9774();
    func_800C6A60();
    func_800D2E4C();
    func_800EBC04();
    _gldialog_entrypoint_3();
    func_800FF038(self->map);
    AnimTextureListCache_free();
    func_800E8B04();
    func_800D2970();
    func_800E86DC();
    func_800BC8A0();
}

void gsworldDll_entrypoint_2(GsWorldState* self, s32 map, s32 arg2, s32 arg3)
{
    self->unkE = self->map;
    self->unk0 = 3;
    self->map = map;
    self->unk4 = _gcsectionDll_entrypoint_2(map);
    self->unk8 = arg2;
    func_800A9EC0(map);
    func_800D8800();
    func_800BC690();
    func_800E829C();
    func_800E8A60();
    func_800EA334(1);
    gsworld_setEnableDraw(1);
    func_800D9FFC();
    func_800A5320();
    func_800D298C();
    func_800A5AB0();
    func_8010052C();
    func_80100B3C();
    func_800C6A68();
    _idworldmake_entrypoint_4();
    func_800C90AC();
    func_800BF444();
    _gcwater_entrypoint_0();
    func_800C5778();
    _gldialog_entrypoint_2();
    func_800D8870();
    func_800A5C04();
    func_800EBB94();
    func_800E9728();
    _gcgoto_entrypoint_13();
    func_800C7A58();
    func_800A55E0();
    func_800B5028();
    pem_setAllInactive();
    pem_initDependencies();
    func_800B7D14();
    func_800BFCBC();
    func_800BFF4C();
    func_800AB980();
    func_800CB988();
    func_800BD570();
    func_800FA010();
    if (arg3 != 0xF)
    {
        gsworldDll_entrypoint_0(map, arg3);
    }
    func_800BF68C();
    func_800D2CD0();
    func_800D5250();
    func_800C00BC();
    flag_clearBlock0();
    _glintrosyncDll_entrypoint_6(map);
    func_800D7418();
    _glhittableDll_entrypoint_0();
    func_8010D790();
    func_800A5C28();
    func_800F73C4(_gcstatusDll_entrypoint_11());
    func_800E1788();
    func_800FE740();
    func_800C73A4();
    _chbounce_entrypoint_0();
    func_800A5124(self->unk8);
    func_800B5DFC();
    func_800A5C94();
    _glcutDll_entrypoint_4();
}

void gsworldDll_entrypoint_3(GsWorldState* self, s32 arg1)
{
    core1_15B30_sendMesg3ToRenderThread();
    func_800A5104(self->unk0, arg1);
    func_800C2A5C(self->unk0, arg1);
    func_800FE8BC(self->unk0, arg1);
    func_800C7574(self->unk0, arg1);
    func_800B5654(self->unk0, arg1);
    self->unk0 = arg1;
}

void func_8080054C_gsworldDll(s32 arg0, s32 arg1, char* arg2) {
}

void gsworldDll_entrypoint_4(GsWorldState* self)
{
    func_8080054C_gsworldDll(1, self->map, "world.gs");
}
