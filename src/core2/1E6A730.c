#include "core2/1E6A730.h"

void func_80090F38(u8 *player);

s32 D_80117DB0[8] = {0x2CFFF1, 65521, 0xF0032, 0xF011A, 0, 0, 0, 0};

s32 func_80090E40(void)
{
	return 0x18;
}

void func_80090E48(PlayerState* self)
{
	f32 pos[3];

	if (!self->unk30->unkD || activePlayer_getTransformation() != TRANSFORM_1_BK) {
		func_80092E5C(self, (s32)pos);
	} else {
		func_80092DE4(self, (s32)pos);
	}
	func_800BABB8(func_8009FBB0(self, pos, 0.0f), NULL, NULL, 1.0f, D_80117DB0);
	if (self->unk30->unkF && self->unk30->unk0 == 0.0f) {
		self->unk30->unk0 = 0.12f;
		func_8009DF94(self, 0x3ED, rand_fBounded(0.5f, 0.7f), 6000);
	}
}

// Rolls the next burst: 1, 1-4 or 6-15 bubbles after a random delay.
void func_80090F38(u8 *player)
{
    f32 roll;

    *(f32 *) (*(u8 **) (player + 0x30) + 8) = 0.0f;
    roll = rand_f();
    if (roll < 0.5f) {
        *(f32 *) (*(u8 **) (player + 0x30) + 4) = rand_fBounded(0.6f, 0.7f);
        *(s8 *) (*(u8 **) (player + 0x30) + 0xC) = 1;
        return;
    }
    if (roll < 0.7f) {
        *(f32 *) (*(u8 **) (player + 0x30) + 4) = rand_fBounded(0.7, 1.0f);
        *(s8 *) (*(u8 **) (player + 0x30) + 0xC) = rand_iBounded(1, 4);
        return;
    }
    *(f32 *) (*(u8 **) (player + 0x30) + 4) = rand_fBounded(2.3f, 2.6f);
    *(s8 *) (*(u8 **) (player + 0x30) + 0xC) = rand_iBounded(6, 0xF);
}

void func_80091030(PlayerState* self)
{
	self->unk30->unk8 = 0.0f;
	self->unk30->unk4 = 0.0f;
	self->unk30->unkC = 1;
}

void func_80091054(PlayerState* self)
{

}

void func_8009105C(PlayerState* self)
{
	self->unk30->unkC = 0;
	self->unk30->unk4 = 2.0f;
	self->unk30->unkE = 0;
	self->unk30->unk10 = 0.0f;
	self->unk30->unk14 = 0.0f;
	self->unk30->unkF = 1;
	func_800910BC(self, 1);
}

void func_800910BC(PlayerState* self, s32 arg1)
{
	if (self->unk30->unkE == 4) {
		self->unk30->unk4 = 0.0f;
		self->unk30->unkC = 0;
		self->unk30->unk10 = self->unk30->unk14 = 0.0f;
	}
	self->unk30->unkE = arg1;
}

void func_80091104(PlayerState* self, s32 arg1)
{
	self->unk30->unkF = arg1;
}

void func_80091110(PlayerState* self)
{
	f32 dt;

	timer_reachedZero(&self->unk30->unk0);
	if (func_800F40EC(self) == 2 && self->unk30->unkE != 4) {
		dt = time_getDelta();
		if (self->unk30->unkC) {
			self->unk30->unk8 -= dt;
			if (self->unk30->unk8 < 0.0f) {
				self->unk30->unk8 = rand_fBounded(0.066f, 0.1f);
				self->unk30->unkC--;
				func_80090E48(self);
			}
		}
		self->unk30->unk4 -= dt;
		if (!(0.0f < self->unk30->unk4)) {
			if (self->unk30->unkE == 3) {
				func_80091030(self);
			} else {
				func_80090F38(self);
			}
			if (self->unk30->unkE == 2) {
				self->unk30->unkD = 1;
			} else if (0.5f <= rand_f()) {
				self->unk30->unkD = 0;
			} else {
				self->unk30->unkD = 1;
			}
		}
	}
}

void func_80091290(PlayerState* self, f32 arg1, s32 arg2, s32 arg3)
{
	f32 scale;
	f32 pos[3];
	unkStruct800BA198* emitter;
	s32 n;
	f32 f;

	scale = ml_map_f(arg1, 5.0f, 20.0f, 4.0f, 0.7f);
	func_80092C90(self, pos, arg3);
	self->unk30->unk10 += arg1 * time_getDelta();
	n = self->unk30->unk10;
	self->unk30->unk10 -= n;
	emitter = (unkStruct800BA198*)func_8009FBB0(self, pos, 40.0f);
	func_800BA930(emitter, -60, -50, -60, 60, 100, 60);
	if (arg2) {
		func_800BA6B0((s32)emitter, -50, -70, -50, 50, 70, 50);
		f = 0.09f;
		func_800BA7C4(emitter, f, 0.1f);
		func_800BA7FC(emitter, 0.2f, 0.22f);
	} else {
		f = 0.09f;
		func_800BA7C4(emitter, f, f);
		f = 0.12f;
		func_800BA7FC(emitter, f, f);
	}
	func_800BA8F8(emitter, scale, scale);
	for (arg3 = 0; arg3 < n; arg3++) {
		func_800BA22C((s32)emitter, 1);
	}
	if (3.0f < arg1) {
		arg1 = ml_map_f(arg1, 3.0f, 60.0f, 3.0f, 8.0f);
	}
	self->unk30->unk14 += arg1 * time_getDelta();
	n = self->unk30->unk14;
	self->unk30->unk14 -= n;
}

void func_800914FC(PlayerState* self, f32 arg1, s32 arg2)
{
	func_80091290(self, arg1, arg2, 4);
}
