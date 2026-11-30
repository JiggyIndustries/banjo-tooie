#include "ba/modelappendages.h"

extern const f32 D_80125490[1];

typedef struct LocalModelParams {
    f32 blend_0, blend_1;
    u8 pad_8[5];
    u8 unk_0D, unk_0E, unk_0F, expression, unk_11, unk_12;
    u8 unk_13, unk_14, unk_15, unk_16, unk_17;
} LocalModelParams;
typedef struct LocalModelPlayer {
    u8 pad_0[offsetof(PlayerState, unk138)];
    LocalModelParams *params;
    u8 pad_13C[offsetof(PlayerState, unk184) - offsetof(PlayerState, unk138) - sizeof(LocalModelParams *)];
    s32 config;
} LocalModelPlayer;

u8 D_80119250[4] = {0x2, 0x1, 0x4, 0x3};
u8 D_80119254[12] = {0x3, 0x2, 0x1, 0x4, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0};

s32 func_800A06E0(void) 
{
    return sizeof(BaUnknown138);
}

void func_800A06E8(PlayerState *self) {
	func_800A0714(self, player_getCurrentModel(self));
}
// Applies the appearance parameters to the parts of the player model asset.
void func_800A0714(PlayerState* player, s32 model_id)
{
    s32 variant;
    func_800DF3E0();
    switch (model_id) {
        case 0x607:
        case 0x608:
        case 0x61F:
        case 0x992:
            if (!((LocalModelPlayer *)player)->params->unk_17) {
                modelRender_setAppendageVisibility(9, ((LocalModelPlayer *)player)->params->expression);
                modelRender_setAppendageVisibility(15, ((LocalModelPlayer *)player)->params->expression);
                modelRender_setAppendageVisibility(10, ((LocalModelPlayer *)player)->params->unk_0E);
                modelRender_setAppendageVisibility(16, ((LocalModelPlayer *)player)->params->unk_0E);
                modelRender_setAppendageVisibility(11, ((LocalModelPlayer *)player)->params->unk_0D);
                modelRender_setAppendageVisibility(17, ((LocalModelPlayer *)player)->params->unk_0D);
                variant = ((LocalModelPlayer *)player)->params->unk_0F;
                modelRender_setAppendageVisibility(34, variant);
                modelRender_setAppendageVisibility(38, variant);
                modelRender_setAppendageVisibility(35, variant);
                modelRender_setAppendageVisibility(39, variant);
                variant = ((LocalModelPlayer *)player)->params->unk_11 + 1;
                modelRender_setAppendageVisibility(42, variant);
                modelRender_setAppendageVisibility(46, variant);
                modelRender_setAppendageVisibility(43, variant);
                modelRender_setAppendageVisibility(47, variant);
            }
            modelRender_setAppendageVisibility(3, ((LocalModelPlayer *)player)->params->unk_12);
            modelRender_setAppendageVisibility(4, ((LocalModelPlayer *)player)->params->unk_12);
            modelRender_setAppendageVisibility(7, ((LocalModelPlayer *)player)->params->unk_12);
            modelRender_setAppendageVisibility(18, ((LocalModelPlayer *)player)->params->unk_12);
            variant = ml_mapNormal_f(((LocalModelPlayer *)player)->params->blend_0, 1.0f, 8.0f);
            modelRender_setAppendageVisibility(53, variant);
            modelRender_setAppendageVisibility(57, variant);
            variant = ml_mapNormal_f(((LocalModelPlayer *)player)->params->blend_1, 1.0f, 8.0f);
            modelRender_setAppendageVisibility(52, variant);
            modelRender_setAppendageVisibility(56, variant);

            break;
        case 0x61C:
        case 0x83A:
        case 0x993:
            if (((LocalModelPlayer *)player)->params->unk_15)
                modelRender_setAppendageVisibility(3, 2);
            else
                modelRender_setAppendageVisibility(3, 1);
            variant = ((LocalModelPlayer *)player)->params->unk_0F;
            modelRender_setAppendageVisibility(6, variant);
            modelRender_setAppendageVisibility(7, variant);
            variant = ((LocalModelPlayer *)player)->params->unk_11 + 1;
            modelRender_setAppendageVisibility(4, variant);
            modelRender_setAppendageVisibility(5, variant);
            modelRender_setAppendageVisibility(0x33, (s32) ml_mapNormal_f(((LocalModelPlayer *)player)->params->blend_0, 1.0f, 5.0f));
            modelRender_setAppendageVisibility(0x32, (s32) ml_mapNormal_f(((LocalModelPlayer *)player)->params->blend_1, 1.0f, 5.0f));
            break;
        case 0x665:
            modelRender_setAppendageVisibility(4, ((LocalModelPlayer *)player)->params->unk_13);
            modelRender_setAppendageVisibility(5, ((LocalModelPlayer *)player)->params->unk_14);
            modelRender_setAppendageVisibility(1, (s32) ml_mapNormal_f(((LocalModelPlayer *)player)->params->blend_1, 1.0f, 4.0f));
            break;
        case 0x60D:
            modelRender_setAppendageVisibility(1, (s32) ml_mapNormal_f(((LocalModelPlayer *)player)->params->blend_0, 1.0f, 4.0f));
            modelRender_setAppendageVisibility(2, (s32) ml_mapNormal_f(((LocalModelPlayer *)player)->params->blend_1, 1.0f, 4.0f));
            break;
        case 0x609:
            modelRender_setAppendageVisibility(0x33, (s32) ml_mapNormal_f(((LocalModelPlayer *)player)->params->blend_0, 1.0f, 4.0f));
            modelRender_setAppendageVisibility(0x32, (s32) ml_mapNormal_f(((LocalModelPlayer *)player)->params->blend_1, 1.0f, 4.0f));
            break;
        case 0x60B:
        case 0x60C:
        case 0x623:
        case 0x624:
        case 0x626:
        case 0x998:
            modelRender_setAppendageVisibility(0x33, (s32) ml_mapNormal_f(((LocalModelPlayer *)player)->params->blend_0, 1.0f, 5.0f));
            modelRender_setAppendageVisibility(0x32, (s32) ml_mapNormal_f(((LocalModelPlayer *)player)->params->blend_1, 1.0f, 5.0f));
            break;
        case 0x988:
            variant = D_80119250[func_800A940C(((LocalModelPlayer *)player)->config)];
            modelRender_setAppendageVisibility(5, variant);
            modelRender_setAppendageVisibility(4, variant);
            modelRender_setAppendageVisibility(3, ((LocalModelPlayer *)player)->params->unk_16);
            break;
        case 0x98D:
            modelRender_setAppendageVisibility(4, D_80119254[func_800A940C(((LocalModelPlayer *)player)->config)]);
            break;
        case 0x984:
        case 0x986:
            modelRender_setAppendageVisibility(1, ((LocalModelPlayer *)player)->params->unk_16);
    }
}

s32 func_800A0C20(PlayerState* self) {
    return self->unk138->unk10;
}

// func_800A0C2C
f32 player_getLeftEyelidHeight(PlayerState* self) {
    return self->unk138->unk0;
}

// func_800A0C38
f32 player_getRightEyelidHeight(PlayerState* self) {
    return self->unk138->unk4;
}

void func_800A0C44(PlayerState* self) {
    func_800A0CF4(self, 0);
    func_800A0CE8(self, 0);
    func_800A0CDC(self, 0);
    player_setLeftEyelidHeight(self, 0.0f);
    player_setRightEyelidHeight(self, 0.0f);
    func_800A0DB8(self, 1);
    func_800A0DD0(self, 0);
    func_800A0CD0(self, 1);
    func_800A0DC4(self, 0);
}

void func_800A0CD0(PlayerState* self, s32 arg1) {
    self->unk138->unk12 = arg1;
}

void func_800A0CDC(PlayerState* self, s32 arg1) {
    self->unk138->unkD = arg1;
}

void func_800A0CE8(PlayerState* self, s32 arg1) {
    self->unk138->unkE = arg1;
}

void func_800A0CF4(PlayerState* self, s32 arg1) 
{
    func_800A0D14(self, arg1, 0.0f);
}

void func_800A0D14(PlayerState* self, s32 arg1, f32 arg2) {
    self->unk138->unk8 = arg2;
    self->unk138->unkC = arg1;
    if (arg2 == 0.0f) {
        self->unk138->unk10 = arg1;
    }
}

void func_800A0D44(PlayerState* self, s32 arg1) {
    func_800A0D14(self, arg1, 0.2f);
}

void func_800A0D68(PlayerState* self, s32 arg1) {
    self->unk138->unk17 = arg1;
}

// func_800A0D74
void player_setLeftEyelidHeight(PlayerState* self, f32 arg1) {
    self->unk138->unk0 = arg1;
}

// func_800A0D84
void player_setRightEyelidHeight(PlayerState* self, f32 arg1) {
    self->unk138->unk4 = arg1;
}

void func_800A0D94(PlayerState* self, s32 arg1) {
    self->unk138->unk16 = arg1;
}

void func_800A0DA0(PlayerState* self, s32 arg1) {
    self->unk138->unk14 = arg1;
}

void func_800A0DAC(PlayerState* self, s32 arg1) {
    self->unk138->unk13 = arg1;
}

void func_800A0DB8(PlayerState* self, s32 arg1) {
    self->unk138->unkF = arg1;
}

void func_800A0DC4(PlayerState* self, s32 arg1) {
    self->unk138->unk15 = arg1;
}

void func_800A0DD0(PlayerState* self, s32 arg1) {
    self->unk138->unk11 = arg1;
}

void func_800A0DDC(PlayerState* self)
{
	if (self->unk138->unk8 != 0.0f)
	{
		self->unk138->unk8 -= time_getDelta();
		if (self->unk138->unk8 <= 0.0f)
		{
			self->unk138->unk10 = self->unk138->unkC;
		}
	}
}

s32 func_800A0E50(void) 
{
    return sizeof(BaUnknown150);
}

f32 func_800A0E58(PlayerState* self)
{
    return self->unk150->unk8;
}

void func_800A0E64(PlayerState* self)
{
	f32 sp3C[3];
	Emitter *temp_s0;
	f32 sp34;

	if (func_80096544(self) != 0)
	{
		func_8009DBF0(self, 0x409, rand_fBounded(D_80125490[0], 0.75f));
		player_getCoords(self, sp3C);
		sp34 = player_getWaterHeight(self);
		sp3C[1] = sp34;
		temp_s0 = _fxsplash_entrypoint_2(sp3C, 35.0f);
		_fxripple_entrypoint_0(3, sp3C);
		func_800BA930(temp_s0, -0x15E, 0x12C, -0x15E, 0x15E, 0x1F4, 0x15E);
		func_800BA22C(temp_s0, 0xA);
		func_800BA930(temp_s0, -0x96, 0x1F4, -0x96, 0x96, 0x320, 0x96);
		func_800BA22C(temp_s0, 0xA);
		_fxsplash25d_entrypoint_0(sp3C);
		sp3C[1] -= 30.0f;
		temp_s0 = _fxairbub_entrypoint_1(sp3C, 20.0f, sp34, 1.0f);
		func_800BA930(temp_s0, -0x3C, -0xFA, -0x3C, 0x3C, -0x96, 0x3C);
		func_800BA22C(temp_s0, 8);
	}
}

//Player_Is_Grounded
s32 player_isGrounded(PlayerState* self)
{
    return self->unk150->grounded;
}

s32 func_800A0FD8(PlayerState* self)
{
    return self->unk150->unk0;
}

s32 func_800A0FE4(PlayerState* self)
{
    return self->unk150->unk1;
}

void func_800A0FF0(PlayerState* self)
{
	self->unk150->grounded = 1;
	self->unk150->unk0 = 0;
	self->unk150->unk1 = 0;
	self->unk150->unk4 = 50.0f;
	self->unk150->unk8 = 70.0f;
	self->unk150->unkC = -1.0f;
}

void func_800A1040(PlayerState* self)
{
    self->unk150->unk4 = self->unk150->unkC;
    self->unk150->unk8 = self->unk150->unk10;
    self->unk150->unkC = -1.0f;
}

void func_800A106C(PlayerState* self, f32 arg1, f32 arg2)
{
    self->unk150->unkC = self->unk150->unk4;
    self->unk150->unk10 = self->unk150->unk8;
    self->unk150->unk4 = arg1;
    self->unk150->unk8 = arg2;
}

void func_800A10A0(PlayerState* self)
{
	f32 sp2C;
	s32 sp28;
	s32 sp24;

	sp28 = (s32)self->unk150->unk0;
	sp2C = player_getWaterHeight(self) - self->unk150->unk4;
	if (sp28 != 0)
	{
		self->unk150->unk0 = player_touchingWater(self) && player_getCoordVertical(self) < (sp2C + 2.0f);
	}
	else
	{
		self->unk150->unk0 = player_touchingWater(self) && player_getCoordVertical(self) < (sp2C - 2.0f);
	}
	if ((sp28 == 0) && (self->unk150->unk0 != 0) && (baphysics_get_vertical_velocity(self) < -40.0f))
	{
		func_800A0E64(self);
	}
	sp24 = player_movementGroup(self);
	if (func_800A0FD8(self) != 0)
	{
		self->unk150->unk1 = 1;
	}
	else if ((player_isStable(self) != 0) || (sp24 == 0xA) || (sp24 == 5))
	{
		self->unk150->unk1 = 0;
	}
	self->unk150->grounded = func_80096518(self);
}
