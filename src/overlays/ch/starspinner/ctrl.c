#include "ch/starspinner/ctrl.h"

typedef struct {
    /* 0x00 */ PowerHutMem hut;
    /* 0x18 */ f32 fade;
} StarSpinnerCtrlMem;

#define HUT_MEM(a) ((StarSpinnerCtrlMem*)actor_getAdditionalMem(a, 0))

void func_808002B4_chstarspinnerctrl(Actor* this);
void func_80800554_chstarspinnerctrl(Actor* this);
void func_8080069C_chstarspinnerctrl(Actor* this);

extern void _chpowerhut_entrypoint_2(Actor *, GraphicsBuffers *);

void func_8080003C_chstarspinnerctrl(Actor* this);
void func_80800018_chstarspinnerctrl(Actor* this);
s32 func_80800184_chstarspinnerctrl(Actor* this, s32 msg, s32 arg2);
void func_808003B8_chstarspinnerctrl(Actor* this);
void func_8080044C_chstarspinnerctrl(Actor* this, GraphicsBuffers *arg1);
void func_80800374_chstarspinnerctrl(Actor* this);
s32 func_808004CC_chstarspinnerctrl(Actor* this, s32 msg, s32 arg2);

f32 D_808008E0_chstarspinnerctrl[2] = {4e+02f, 9e+02f};
s32 D_808008E8_chstarspinnerctrl[3] = {64, 64, 64};
s32 D_808008F4_chstarspinnerctrl[3] = {255, 255, 255};
s32 D_80800900_chstarspinnerctrl[3] = {96, 96, 96};
s32 D_8080090C_chstarspinnerctrl[3] = {255, 255, 255};
PowerHutConfig D_80800918_chstarspinnerctrl = {FLAG_0EA_MUMBO_MAGIC_POWER_STAR_SPINNER, 0, 0x10, 0x1F4, 22.0f, 4.0f, 13.0f};
ActorData D_8080092C_chstarspinnerctrl = {MARKER_1C0_WW_STAR_SPINNER_POWER_CONTROLLER, PROP_337_WW_STAR_SPINNER_POWER_CONTROLLER, 0xFFFF, 1, NULL, func_8080003C_chstarspinnerctrl, func_80105834, _chpowerhut_entrypoint_2,
    0, 0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0x1C, 0, func_80800018_chstarspinnerctrl,
    actor_new, {{-32768, 1026}}, func_80800184_chstarspinnerctrl, NULL};
ActorData D_80800974_chstarspinnerctrl = {MARKER_29F_WW_STAR_SPINNER_BREAKABLE_UNKNOWN, PROP_338_WW_STAR_SPINNER_BREAKABLE_UNKNOWN, ASSET_77A_MODEL_WW_STAR_SPINNER_UNKNOWN, 1, NULL, func_808003B8_chstarspinnerctrl, func_80105834, func_8080044C_chstarspinnerctrl,
    0x7D0, 0, 0.0f, 0, 0, {{0, 3072}}, NULL, func_80108ED0, 0, 0, func_80800374_chstarspinnerctrl,
    actor_new, {{-32768, 17408}}, func_808004CC_chstarspinnerctrl, NULL};
s16 D_808009BC_chstarspinnerctrl[34] = {
    29, ASSET_9DC_SPRITE_SMOKE_2, 25, 3, 11, 44, 0, 145, 0, 0, 185, 0, 32, -1, -229, 39, -107, -80, 0, 56, 34, 238, 314,
    890, 911, 21, 58, 194, 43, 568, 665, 22, 512, 0
};
s16 D_80800A00_chstarspinnerctrl[40] = {
    29, ASSET_9E2_SPRITE_GOLD_SPARKLE, 27, -599, -417, 46, 300, 0, 429, 40, 45, 637, 10, -12, 43, 0, 16, 90, 0, 31, -1,
    24576, 22, 4490, 34, 25, 25, 12, 12, 21, 0, 204, 43, 281, 332, 4, 102, 7, 4, 0
};
s16 D_80800A50_chstarspinnerctrl[36] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 46, 0, 0, 150, 0, 45, 250, 10, 0, -15, 0, 0, 15, 0, 32, -16192, -16192, 22, 8, 34,
    153, 179, 217, 230, 21, 0, 153, 30, 79, 79, 43, 307, 409, 0
};
s16 D_80800A98_chstarspinnerctrl[8] = {19, SFX_413_EXPLOSION_1, 10, 332, 1, 1250, 2500, 0};
s16 D_80800AA8_chstarspinnerctrl[12] = {19, SFX_48D_GLASS_BREAKING_7, 10, 204, 1, 1250, 2500, 0, 0, 0, 0, 0};

ActorData* chstarspinnerctrl_entrypoint_0(void)
{
    return &D_8080092C_chstarspinnerctrl;
}
ActorData* chstarspinnerctrl_entrypoint_1(void)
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
                flag_setValueTrue(WW_STAR_SPINNER_SPECIFIC_FLAG_0_POWERED);
            }
            break;
    }
    func_8080069C_chstarspinnerctrl(this);
}

s32 func_80800184_chstarspinnerctrl(Actor* this, s32 msg, s32 arg2)
{
    s32 done;

    if (msg == EVENT_95_ACTOR_SPAWNED) {
        done = flag_getValue(FLAG_0EA_MUMBO_MAGIC_POWER_STAR_SPINNER) || _glcutDll_entrypoint_20();
        func_800BF744(2, !done);
        func_800BF744(1, done);
        HUT_MEM(this)->fade = ml_map_f(HUT_MEM(this)->hut.unk14, 0.0f, 1.0f, 0.3f, 1.0f);
        if (!done) {
            func_808002B4_chstarspinnerctrl(this);
            func_800C8F08(D_80800900_chstarspinnerctrl, NULL);
        } else {
            flag_setValueTrue(WW_STAR_SPINNER_SPECIFIC_FLAG_0_POWERED);
        }
        _chpowerhut_entrypoint_3(this, msg, arg2, &D_80800918_chstarspinnerctrl);
        func_80103110(this, 1);
        return TRUE;
    }
    return _chpowerhut_entrypoint_3(this, msg, arg2, &D_80800918_chstarspinnerctrl);
}

void func_808002B4_chstarspinnerctrl(Actor* this)
{
    _glid_entrypoint_0(func_800BEA88(0), 1, (GlIdRunFunc) _chstarspinnerctrl_entrypoint_2, this->unk0);
}

void chstarspinnerctrl_entrypoint_2(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4)
{
    f32 fade;

    fade = HUT_MEM(actorList_getFromMarker(arg4))->fade;
    for (; count > 0; count--, src++, dst++) {
        func_800F2FD0(dst->v.cn, src->v.cn, fade);
    }
}

void func_80800374_chstarspinnerctrl(Actor* this)
{
    if (flag_getValue(FLAG2_679_WW_STAR_SPINNER_BREAKABLE_BROKEN)) {
        actor_disableCollision(this);
        this->unk64_20 = TRUE;
    }
}

void func_808003B8_chstarspinnerctrl(Actor* this)
{
    f32 pos[3];

    if (this->unk64_20 && !globalTimer_getTimeMasked(3)) {
        ml_vec3f_copy(pos, this->position);
        ml_translateAngleDist(pos, this->rotation[1], 40.0f);
        pos[1] += 30.0f;
        func_800BBCB8(pos, pos, 0.8f, 1, D_808009BC_chstarspinnerctrl);
    }
}

void func_8080044C_chstarspinnerctrl(Actor* this, GraphicsBuffers *arg1)
{
    modelRender_setAppendageVisibility(1, this->unk64_20 ? FALSE : TRUE);
    modelRender_setAppendageVisibility(2, this->unk64_20 ? TRUE : FALSE);
    actor_drawWithPreDraw(this, actor_predrawMethod);
}

s32 func_808004CC_chstarspinnerctrl(Actor* this, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            actor_disableCollision(this);
            this->unk64_20 = TRUE;
            flag_setValueTrue(FLAG2_679_WW_STAR_SPINNER_BREAKABLE_BROKEN);
            func_80800554_chstarspinnerctrl(this);
            func_800FC660(0xE);
            _subaddiedialog_entrypoint_11(this->unk0, ASSET_10F4_DIALOG_GRUNTY_WW_STAR_SPINNER_VANDAL, 4, this->position, ZOOMBOX_SPRITE_22_GRUNTY);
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
    sfx_playCommandList(this->position, D_80800A98_chstarspinnerctrl);
    sfx_playCommandList(this->position, D_80800AA8_chstarspinnerctrl);
    func_800E1610(0, 10.0f, 0.9f, this->position);
    func_80018820(0, 2.0f, 0.25f);
}

s32 chstarspinnerctrl_entrypoint_3(Actor* this, f32 position[3])
{
    s32 light;

    if (!flag_getValue(FLAG_0EA_MUMBO_MAGIC_POWER_STAR_SPINNER) && !_glcutDll_entrypoint_20()) {
        return 0;
    }
    light = light_createNew();
    func_800C8D4C(light, D_808008E0_chstarspinnerctrl);
    light_setColors(light, D_808008F4_chstarspinnerctrl);
    light_setPosition(light, position);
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
    for (other = _subaddiefind_entrypoint_2(PROP_336_STAR_SPINNER_STAR, &iter); other != NULL; other = _subaddiefind_entrypoint_3(PROP_336_STAR_SPINNER_STAR, &iter)) {
        _subaddiefade_entrypoint_11(other, color);
    }
}

s32 chstarspinnerctrl_entrypoint_4(Actor* this, f32 position[3], s32 light)
{
    Actor* ctrl;
    s32 done;

    done = flag_getValue(FLAG_0EA_MUMBO_MAGIC_POWER_STAR_SPINNER) || _glcutDll_entrypoint_20();
    if (this->unk3C == NULL) {
        return 0;
    }
    ctrl = actorList_getFromMarker(this->unk3C);
    if (done && !light) {
        light = chstarspinnerctrl_entrypoint_3(this, position);
        if (light) {
            light_setColors(light, D_808008E8_chstarspinnerctrl);
        }
    }
    if (!light) {
        return 0;
    }
    light_setPosition(light, position);
    switch (ctrl->unk70_10) {
        case 1:
        case 2:
            func_800C8B84(light);
            light = 0;
            break;

        case 3:
            light_setColors(light, D_808008F4_chstarspinnerctrl);
            break;

        case 4:
        case 5:
            light_setColors(light, D_808008F4_chstarspinnerctrl);
            break;
    }
    return light;
}
