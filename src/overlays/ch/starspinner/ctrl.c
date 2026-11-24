#include "ch/starspinner/ctrl.h"

typedef struct {
    /* 0x00 */ PowerHutMem hut;
    /* 0x18 */ f32 fade;
} StarSpinnerCtrlMem;

#define HUT_MEM(a) ((StarSpinnerCtrlMem*)actor_getAdditionalMem(a, 0))

void func_808002B4_chstarspinnerctrl(Actor* this);
void func_80800554_chstarspinnerctrl(Actor* this);
void func_8080069C_chstarspinnerctrl(Actor* this);

extern void _chpowerhut_entrypoint_2();

void func_8080003C_chstarspinnerctrl(Actor* this);
void func_80800018_chstarspinnerctrl(Actor* this);
s32 func_80800184_chstarspinnerctrl(Actor* this, s32 msg, s32 arg2);
void func_808003B8_chstarspinnerctrl(Actor* this);
void func_8080044C_chstarspinnerctrl(Actor* this, s32 arg1);
void func_80800374_chstarspinnerctrl(Actor* this);
s32 func_808004CC_chstarspinnerctrl(Actor* this, s32 msg, s32 arg2);

f32 D_808008E0_chstarspinnerctrl[2] = {4e+02f, 9e+02f};
s32 D_808008E8_chstarspinnerctrl[3] = {64, 64, 64};
s32 D_808008F4_chstarspinnerctrl[3] = {255, 255, 255};
s32 D_80800900_chstarspinnerctrl[3] = {96, 96, 96};
s32 D_8080090C_chstarspinnerctrl[3] = {255, 255, 255};
PowerHutConfig D_80800918_chstarspinnerctrl = {0xEA, 0, 0x10, 0x1F4, 22.0f, 4.0f, 13.0f};
ActorData D_8080092C_chstarspinnerctrl = {448, 823, 0xFFFF, 1, NULL, func_8080003C_chstarspinnerctrl, func_80105834, _chpowerhut_entrypoint_2,
    0, 0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0x1C, 0, func_80800018_chstarspinnerctrl,
    func_80107C2C, {{-32768, 1026}}, func_80800184_chstarspinnerctrl, 0, 0};
ActorData D_80800974_chstarspinnerctrl = {671, 824, 0x77A, 1, NULL, func_808003B8_chstarspinnerctrl, func_80105834, func_8080044C_chstarspinnerctrl,
    0x7D0, 0, 0.0f, 0, 0, {{0, 3072}}, NULL, func_80108ED0, 0, 0, func_80800374_chstarspinnerctrl,
    func_80107C2C, {{-32768, 17408}}, func_808004CC_chstarspinnerctrl, 0, 0};
s32 D_808009BC_chstarspinnerctrl[17] = {0x1D09DC, 0x190003, 0xB002C, 145, 0, 0xB90000, 0x20FFFF, 0xFF1B0027, 0xFF95FFB0,
    56, 0x2200EE, 0x13A037A, 0x38F0015, 0x3A00C2, 0x2B0238, 0x2990016, 0x2000000};
s32 D_80800A00_chstarspinnerctrl[20] = {0x1D09E2, 0x1BFDA9, 0xFE5F002E, 0x12C0000, 0x1AD0028, 0x2D027D, 0xAFFF4, 0x2B0000,
    0x10005A, 31, 0xFFFF6000, 0x16118A, 0x220019, 0x19000C, 0xC0015, 204, 0x2B0119,
    0x14C0004, 0x660007, 0x40000};
s32 D_80800A50_chstarspinnerctrl[18] = {0x1D09DD, 0x2E0000, 150, 45, 0xFA000A, 65521, 0, 0xF0000, 0x20C0C0, 0xC0C00016,
    0x80022, 0x9900B3, 0xD900E6, 0x150000, 0x99001E, 0x4F004F, 0x2B0133, 0x1990000};
s32 D_80800A98_chstarspinnerctrl[4] = {0x130413, 0xA014C, 0x104E2, 0x9C40000};
s32 D_80800AA8_chstarspinnerctrl[6] = {0x13048D, 0xA00CC, 0x104E2, 0x9C40000, 0, 0};

ActorData* chstarspinnerctrl_entrypoint_0()
{
    return &D_8080092C_chstarspinnerctrl;
}
ActorData* chstarspinnerctrl_entrypoint_1()
{
    return &D_80800974_chstarspinnerctrl;
}

void func_80800018_chstarspinnerctrl(Actor* this)
{
    _chpowerhut_entrypoint_0(this, &D_80800918_chstarspinnerctrl);
}

void func_8080003C_chstarspinnerctrl(Actor* this)
{
    s32 color[3];

    _chpowerhut_entrypoint_1(this, &D_80800918_chstarspinnerctrl);
    switch (this->unk70_10) {
        case 1:
            break;

        case 3:
            if (HUT_MEM(this)->hut.state == 2) {
                func_800BF744(2, 0);
                func_800BF744(1, 1);
            }
            if (HUT_MEM(this)->hut.state == 3) {
                HUT_MEM(this)->fade = ml_map_f(HUT_MEM(this)->hut.unk14, 0.0f, 1.0f, 0.3f, 1.0f);
                func_800F3214(color, D_80800900_chstarspinnerctrl, D_8080090C_chstarspinnerctrl, HUT_MEM(this)->fade);
                func_800C8F08(color, NULL);
                func_808002B4_chstarspinnerctrl(this);
            }
            if (_chpowerhut_entrypoint_4(this, 10.75f, &D_80800918_chstarspinnerctrl)) {
                flag_setValueTrue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
            }
            break;
    }
    func_8080069C_chstarspinnerctrl(this);
}

s32 func_80800184_chstarspinnerctrl(Actor* this, s32 msg, s32 arg2)
{
    s32 done;

    if (msg == 0x95) {
        done = flag_getValue(FLAG_0EA_MAGIC_POWER_STAR_SPINNER) || _glcutDll_entrypoint_20();
        func_800BF744(2, !done);
        func_800BF744(1, done);
        HUT_MEM(this)->fade = ml_map_f(HUT_MEM(this)->hut.unk14, 0.0f, 1.0f, 0.3f, 1.0f);
        if (!done) {
            func_808002B4_chstarspinnerctrl(this);
            func_800C8F08(D_80800900_chstarspinnerctrl, NULL);
        } else {
            flag_setValueTrue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
        }
        _chpowerhut_entrypoint_3(this, msg, arg2, &D_80800918_chstarspinnerctrl);
        func_80103110(this, 1);
        return TRUE;
    }
    return _chpowerhut_entrypoint_3(this, msg, arg2, &D_80800918_chstarspinnerctrl);
}

void func_808002B4_chstarspinnerctrl(Actor* this)
{
    _glid_entrypoint_0(func_800BEA88(0), 1, _chstarspinnerctrl_entrypoint_2, this->unk0);
}

void chstarspinnerctrl_entrypoint_2(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4)
{
    f32 fade;

    fade = HUT_MEM(func_80106790(arg4))->fade;
    for (; count > 0; count--, src++, dst++) {
        func_800F2FD0(dst->v.cn, src->v.cn, fade);
    }
}

void func_80800374_chstarspinnerctrl(Actor* this)
{
    if (flag_getValue(FLAG2_679_UNK)) {
        actor_disableCollision(this);
        this->unk64_20 = TRUE;
    }
}

void func_808003B8_chstarspinnerctrl(Actor* this)
{
    f32 pos[3];

    if (this->unk64_20 && !func_8001210C(3)) {
        ml_vec3f_copy(pos, this->position);
        ml_translateAngleDist(pos, this->rotation[1], 40.0f);
        pos[1] += 30.0f;
        func_800BBCB8(pos, pos, 0.8f, 1, D_808009BC_chstarspinnerctrl);
    }
}

void func_8080044C_chstarspinnerctrl(Actor* this, s32 arg1)
{
    func_800DF744(1, this->unk64_20 ? FALSE : TRUE);
    func_800DF744(2, this->unk64_20 ? TRUE : FALSE);
    func_80101808(this, func_801015D0);
}

s32 func_808004CC_chstarspinnerctrl(Actor* this, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x40:
            actor_disableCollision(this);
            this->unk64_20 = TRUE;
            flag_setValueTrue(FLAG2_679_UNK);
            func_80800554_chstarspinnerctrl(this);
            func_800FC660(0xE);
            _subaddiedialog_entrypoint_11(this->unk0, 0x10F4, 4, this->position, 0x22);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800554_chstarspinnerctrl(Actor* this)
{
    func_800BBCB8(this->position, NULL, 1.0f, 8, D_80800A50_chstarspinnerctrl);
    func_800BBCB8(this->position, NULL, 1.0f, 0xC, D_80800A00_chstarspinnerctrl);
    func_800C4AF0(this->position, D_80800A98_chstarspinnerctrl);
    func_800C4AF0(this->position, D_80800AA8_chstarspinnerctrl);
    func_800E1610(0, 10.0f, 0.9f, this->position);
    func_80018820(0, 2.0f, 0.25f);
}

s32 chstarspinnerctrl_entrypoint_3(Actor* this, f32 position[3])
{
    s32 light;

    if (!flag_getValue(FLAG_0EA_MAGIC_POWER_STAR_SPINNER) && !_glcutDll_entrypoint_20()) {
        return 0;
    }
    light = func_800C8A98();
    func_800C8D4C(light, D_808008E0_chstarspinnerctrl);
    func_800C8E84(light, D_808008F4_chstarspinnerctrl);
    func_800C8CB8(light, position);
    func_800C8F64(light, 9);
    return light;
}

void func_8080069C_chstarspinnerctrl(Actor* this)
{
    Actor* other;
    s32 iter;
    s32 color[3];
    f32 fade;

    switch (this->unk70_10) {
        case 1:
        case 2:
            ml_vec3i_copy_dupe(color, D_808008E8_chstarspinnerctrl);
            break;

        case 3:
            fade = HUT_MEM(this)->hut.unk14;
            func_800F3214(color, D_808008E8_chstarspinnerctrl, D_808008F4_chstarspinnerctrl, fade);
            break;

        case 4:
        case 5:
            ml_vec3i_copy_dupe(color, D_808008F4_chstarspinnerctrl);
            break;
    }
    for (other = _subaddiefind_entrypoint_2(0x336, (s32)&iter); other != NULL; other = _subaddiefind_entrypoint_3(0x336, &iter)) {
        _subaddiefade_entrypoint_11(other, color);
    }
}

s32 chstarspinnerctrl_entrypoint_4(Actor* this, f32 position[3], s32 light)
{
    Actor* ctrl;
    s32 done;

    done = flag_getValue(FLAG_0EA_MAGIC_POWER_STAR_SPINNER) || _glcutDll_entrypoint_20();
    if (this->unk3C == NULL) {
        return 0;
    }
    ctrl = func_80106790(this->unk3C);
    if (done && !light) {
        light = chstarspinnerctrl_entrypoint_3(this, position);
        if (light) {
            func_800C8E84(light, D_808008E8_chstarspinnerctrl);
        }
    }
    if (!light) {
        return 0;
    }
    func_800C8CB8(light, position);
    switch (ctrl->unk70_10) {
        case 1:
        case 2:
            func_800C8B84(light);
            light = 0;
            break;

        case 3:
            func_800C8E84(light, D_808008F4_chstarspinnerctrl);
            break;

        case 4:
        case 5:
            func_800C8E84(light, D_808008F4_chstarspinnerctrl);
            break;
    }
    return light;
}
