#include "ba/sub.h"

s16 D_80800C10_basub[10] = {19, SFX_413_EXPLOSION_1, 22, 32767, 1, 300, 5500, 17, 0, 0};
s16 D_80800C24_basub[6] = {19, SFX_529_SUB_SHOOT, 22, 32767, 17, 0};
s16 D_80800C30_basub[16] = {518, 19, SFX_528_UNKNOWN, 27, 22, 22000, 10, 256, 17, 0, 0, 0, 0, 0, 0, 0};

s32 basub_entrypoint_0(void) 
{
    return 0x6C;
}

void func_80800008_basub(PlayerState *self, s32 arg1)
{
    switch (arg1) {
        case 1:
            if (self->sub->unk5D == 2) {
                self->sub->unk5E = 0;
                self->sub->unk54 = self->sub->unk60 - self->sub->unk64;
            }
            break;
        case 2:
            if (self->sub->unk5D == 1) {
                self->sub->unk5C = self->sub->unk5F - 1;
            } else {
                self->sub->unk5C--;
            }
            self->sub->unk54 += self->sub->unk64;
            func_80800834_basub(self);
            break;
    }
    self->sub->unk5D = arg1;
}

void func_808000CC_basub(PlayerState *self)
{
    self->sub->unk58 = 0.0f;
    self->sub->unk5E = 0;
    self->sub->unk54 = 0.0f;
    self->sub->unk5D = 0;
    func_80800008_basub(self, 1);
}

void func_80800110_basub(PlayerState *self)
{
    f32 dt;

    dt = time_getDelta();
    if (self->sub->unk58 > 0.0f) {
        self->sub->unk58 -= dt;
        if (self->sub->unk58 <= 0.0f) {
            self->sub->unk5E = 0;
        }
    }
    switch (self->sub->unk5D) {
        case 1:
            if (self->sub->unk54 > 0.0f) {
                self->sub->unk54 -= dt;
            }
            if (self->sub->unk54 <= 0 && self->sub->unk5E) {
                func_80800008_basub(self, 2);
            }
            break;
        case 2:
            self->sub->unk54 -= dt;
            if (self->sub->unk54 <= 0) {
                if (self->sub->unk5C) {
                    if (self->sub->unk5E) {
                        func_80800008_basub(self, 2);
                    } else {
                        func_80800008_basub(self, 1);
                    }
                } else {
                    func_80800008_basub(self, 1);
                }
            }
            break;
    }
}

void func_80800254_basub(PlayerState *self, Unk80132ED0 *torpedo)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        if (self->sub->unk2C[i] == NULL) {
            self->sub->unk2C[i] = torpedo;
            self->sub->unk28++;
            return;
        }
    }
}

void func_80800358_basub(PlayerState *self, Unk80132ED0 *torpedo)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        if (torpedo == self->sub->unk2C[i]) {
            self->sub->unk2C[i] = NULL;
            self->sub->unk28--;
            return;
        }
    }
}

void func_80800458_basub(PlayerState *self, s32 arg1)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        if (self->sub->unk2C[i] != NULL) {
            event_sendToActorByMarker(self->sub->unk2C[i], arg1, self->unk184);
        }
    }
}

void func_808004C8_basub(PlayerState *self)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        self->sub->unk2C[i] = NULL;
    }
    self->sub->unk28 = 0;
}

void basub_entrypoint_1(PlayerState *arg0)
{
    func_80800458_basub(arg0, EVENT_05_EXPLODE);
}

f32 basub_entrypoint_2(PlayerState *self)
{
    if (self->sub->unk4 > 0.0f) {
        return self->sub->unk0;
    }
    return 0.0f;
}

void basub_entrypoint_3(PlayerState *self, f32 arg1, f32 arg2)
{
    if (self->sub->unk4 > 0.0f) {
        return;
    }
    self->sub->unk0 = arg1;
    self->sub->unk4 = arg2;
    self->sub->unk8 = self->sub->unk4;
}

void basub_entrypoint_4(s32 arg0)
{
    _chping_entrypoint_0(character_getPlayerState(arg0)->unk184);
}

void basub_entrypoint_5(PlayerState *self)
{
    if (self->sub->unk1C == 0.0f) {
        self->sub->unk1C = 3.0f;
        func_8009DB04(self, SFX_52A_SUB_PING, 1.0f, 0x7FFF);
        _chbaddiesetup_entrypoint_1(_basub_entrypoint_4, self->unk184);
    }
}

void basub_entrypoint_6(Unk80132ED0 *marker, s32 msg, s32 arg2)
{
    f32 pos[3];
    PlayerState *self;

    self = character_getPlayerState(arg2);
    switch (msg) {
        case 5:
            func_8008F880(marker, pos);
            func_8010D930(6, -1, pos, D_80800C10_basub);
            break;
        case 0x78:
            break;
    }
    func_80800358_basub(self, marker);
}

void basub_entrypoint_7(s32 arg0, s32 arg1)
{
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    s32 sp40;
    s32 sp3C;
    PlayerState *self;

    self = character_getPlayerState(arg0);
    sp40 = func_80092CDC(self, sp50, 5);
    sp3C = func_80092EB0(self);
    if (sp40 && sp3C) {
        func_800F3BD0(self, 5, sp5C);
        func_800EEC30(sp44, -bapitch_get(self), yaw_get(self), self->sub->unk68);
    } else {
        _baeggfire_entrypoint_3(self, sp5C, sp44);
        ml_vec3f_set_length(sp44, 100.0f);
        ml_vec3f_sum(sp50, sp5C, sp44);
        ml_vec3f_set_length(sp44, self->sub->unk68);
        _baeggcursor_entrypoint_8(self);
    }
    self->sub->unk5E--;
    func_80800254_basub(self, _chtorpedo_entrypoint_0(sp50, sp5C, sp44, _basub_entrypoint_6, self->unk184, player_getWaterHeight(self)));
}

void basub_entrypoint_8(PlayerState *self, f32 arg1)
{
    if (self->sub->unk28 + self->sub->unk5E < 10) {
        self->sub->unk5E++;
        self->sub->unk58 = 0.35f;
    }
}

void func_80800834_basub(PlayerState *self)
{
    f32 sp24;
    f32 pos[3];

    sp24 = 0.0f;
    player_getCoords(self, pos);
    func_8010D930(0xB, -1, pos, D_80800C24_basub);
    _chbaddiesetup_entrypoint_2(_basub_entrypoint_7, self->unk184, *(s32*)&sp24);
}

void basub_entrypoint_9(PlayerState *self)
{
    func_80800458_basub(self, EVENT_2C_REMOVE);
    sfxsource_freeSfxsourceByIndex(self->sub->unkC);
    self->sub->unkC = 0;
    _bawobble_entrypoint_2(self);
}

void basub_entrypoint_10(PlayerState *self)
{
    _bawobble_entrypoint_3(self);
    func_808000CC_basub(self);
    self->sub->unk0 = 0.0f;
    self->sub->unk4 = self->sub->unk8 = 0.0f;
    self->sub->unkC = func_8009D454(self, 0, D_80800C30_basub);
    self->sub->unk10 = 1.0f;
    self->sub->unk14 = self->sub->unk18 = 0;
    self->sub->unk1C = 0.0f;
    self->sub->unk20 = 0.0f;
    self->sub->unk24 = 0.0f;
    func_808004C8_basub(self);
    basub_entrypoint_15(self, 0);
}

void basub_entrypoint_11(PlayerState *self, f32 arg1)
{
    self->sub->unk10 = arg1;
}

void basub_entrypoint_12(PlayerState *self, f32 arg1)
{
    self->sub->unk18 = arg1;
}

void basub_entrypoint_13(PlayerState *self, f32 arg1)
{
    self->sub->unk24 = arg1;
}

void basub_entrypoint_14(PlayerState *self)
{
    f32 dt;
    f32 step;
    f32 pos[3];
    Unkfunc_800E0960_1 *sp40;

    dt = time_getDelta();
    sp40 = func_80092AD8(self);
    func_800E0AF0(sp40, 1.0f);
    ml_timer_update(&self->sub->unk4, dt);
    step = (dt < self->sub->unk1C) ? dt : self->sub->unk1C;
    self->sub->unk1C -= step;
    self->sub->unk20 += self->sub->unk24 * dt;
    func_800E0AFC(sp40, 0x2A, 1.0f, 0.0f, 0.0f, self->sub->unk20);
    self->sub->unk14 = func_800F15F8(self->sub->unk14, self->sub->unk18, 450.0f * dt);
    func_800E0AFC(sp40, 0x41, 1.0f, self->sub->unk14, 0.0f, 0.0f);
    func_800E0AFC(sp40, 0x43, 1.0f, self->sub->unk14, 0.0f, 0.0f);
    player_getCoords(self, pos);
    sfxsource_set_position(self->sub->unkC, pos);
    func_800C33DC(self->sub->unkC, 0);
    func_800C368C(self->sub->unkC, 0);
    sfxsource_setPitch(self->sub->unkC, self->sub->unk10);
    func_800C3BDC(self->sub->unkC);
    func_80800110_basub(self);
}

void basub_entrypoint_15(PlayerState *self, s32 arg1)
{
    if (arg1) {
        self->sub->unk68 = 3000.0f;
        self->sub->unk5F = 6;
        self->sub->unk60 = 0.8f;
        self->sub->unk64 = 0.28f;
    } else {
        self->sub->unk68 = 1500.0f;
        self->sub->unk5F = 3;
        self->sub->unk60 = 0.8f;
        self->sub->unk64 = 0.28f;
    }
}
