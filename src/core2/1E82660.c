#include "core2/1E82660.h"

typedef struct {
	s16 unk0;
	s16 unk2;
	u8 unk4[4];
	s16 unk8[8];
	s32 unk18[8];
	View *unk38[8];
	Unk8010FB34 *unk58[8];
} UNKD_801276D0;
UNKD_801276D0 D_801276D0;
u8 D_80127748[0x8];
// D_80127750
s16 gColorImageWidth;
// D_80127752
s16 gColorImageHeight;
// D_80127754
u16 *sColorImageTarget;

void func_800A8D70(s32 arg0, s32 arg1)
{
	s32 i;

	_gcstatusDll_entrypoint_1(arg0);
	if (_gcsectionDll_entrypoint_3(_gcsectionDll_entrypoint_2(arg0), 0x20)) {
		D_801276D0.unk2 = _gcstatusDll_entrypoint_11();
	} else {
		D_801276D0.unk2 = 1;
	}
	for (i = 0; i < D_801276D0.unk2; i++) {
		func_800A877C(i);
	}
	for (i = 0; i < 8; i++) {
		D_801276D0.unk8[i] = -1;
	}
	for (i = 0; i < 4; i++) {
		D_801276D0.unk4[i] = 0;
	}
	for (i = 0; i < 8; i++) {
		D_801276D0.unk38[i] = NULL;
	}
	for (i = 0; i < 8; i++) {
		D_801276D0.unk18[i] = 0;
	}
	D_801276D0.unk0 = 0;
}

void func_800A8E9C(void)
{
	s32 i;
	Unk8010FB34 *temp_a0;

	for (i = 0; i < 8; i++) {
		temp_a0 = D_801276D0.unk58[i];
		if (temp_a0 != NULL) {
			func_8010FC38(temp_a0);
		}
	}
}
void func_800A8EF0(GraphicsBuffers *arg0, s32 arg1)
{
	s32 var_s0;
	for (var_s0 = 0; var_s0 < 8; var_s0++)
	{
		if ((D_801276D0.unk58[var_s0] != 0) && (arg1 == D_801276D0.unk18[var_s0]))
		{
			func_8010FAEC(arg0, D_801276D0.unk58[var_s0]);
		}
	}
}

void func_800A8F68(void)
{
	s32 var_s0;
	for (var_s0 = 0; var_s0 < 8; var_s0++)
	{
		func_800A91F4(var_s0);
	}
	while (D_801276D0.unk2 != 0)
	{
		func_800A87FC(D_801276D0.unk2 - 1);
		D_801276D0.unk2 -= 1;
	}
}

s32 func_800A8FDC(void)
{
	func_800A877C(D_801276D0.unk2);
	return D_801276D0.unk2++;
}

s32 func_800A9010(void)
{
	s32 index;
	for (index = 0; index < 4; index++)
	{
		if (D_801276D0.unk4[index] == 0)
		{
			return index;
		}
	}
	return -1;
}

// Bind `slot` to a quadrant (-1 = first free) and viewport (-1 = quadrant); creates its
// view object and camera instance. Returns the quadrant, or -1 if none is free.
s32 func_800A907C(s32 slot, s32 quadrant, s32 viewport)
{
    quadrant = quadrant == -1 ? func_800A9010() : quadrant;
    if (quadrant == -1)
        return -1;
    if (D_801276D0.unk38[slot])
        return D_801276D0.unk8[slot];
    if (viewport == -1)
        viewport = quadrant;
    if (viewport >= D_801276D0.unk2)
        viewport = D_801276D0.unk2 - 1;
    D_801276D0.unk0++;
    D_801276D0.unk8[slot] = quadrant;
    D_801276D0.unk4[quadrant]++;
    D_801276D0.unk38[slot] = view_new();
    D_801276D0.unk58[slot] =
        func_8010FB34(D_801276D0.unk38[slot], slot);
    D_801276D0.unk18[slot] = viewport;
    if (D_801276D0.unk4[quadrant] == 1)
        func_800A88C4(viewport, D_801276D0.unk38[slot]);
    return quadrant;
}

void func_800A91A8(s32 charIndex)
{
	s16 temp_a0;

	if (charIndex >= 0) {
		temp_a0 = D_801276D0.unk8[charIndex];
		if (temp_a0 != -1) {
			func_800A88C4(temp_a0, D_801276D0.unk38[charIndex]);
		}
	}
}

void func_800A91F4(s32 charIndex)
{
	if (charIndex >= 0)
	{
		if (D_801276D0.unk8[charIndex] != -1)
		{
			func_8010FBD4(D_801276D0.unk58[charIndex]);
			D_801276D0.unk58[charIndex] = 0;

			if (func_800A8984(D_801276D0.unk8[charIndex]) == D_801276D0.unk38[charIndex])
			{
				func_800A8948(D_801276D0.unk8[charIndex]);
			}
			view_free(D_801276D0.unk38[charIndex]);
			D_801276D0.unk38[charIndex] = NULL;
			D_801276D0.unk4[D_801276D0.unk8[charIndex]]--;
			D_801276D0.unk8[charIndex] = -1;
			D_801276D0.unk0--;
		}
	}
}

void func_800A92A8(s32 arg0, s32 arg1)
{
	s32 i;
	Unk8010FB34 *temp_a0;

	for (i = 0; i < 8; i++)
	{
		temp_a0 = D_801276D0.unk58[i];
		if (temp_a0 != NULL)
		{
			func_8010FE00(temp_a0, arg0, arg1);
		}
	}
}

void func_800A9318(s32 arg0)
{
	s32 i;
	Unk8010FB34 *temp_a0;

	for (i = 0; i < 8; i++)
	{
		temp_a0 = D_801276D0.unk58[i];
		if (temp_a0 != NULL)
		{
			func_8010FE34(temp_a0, arg0);
		}
	}
}

void func_800A9378(void)
{
	s32 i;

	for (i = 0; i < 8; i++)
	{
		if (D_801276D0.unk58[i] != 0 && func_800A9420(i) != 0)
		{
			func_80110164(D_801276D0.unk58[i]);
		}
	}
}
Unk8010FB34 *func_800A93E4(s32 arg0)
{
    return D_801276D0.unk58[arg0];
}

View *func_800A93F8(s32 arg0)
{
	return D_801276D0.unk38[arg0];
}

s32 func_800A940C(s32 arg0)
{
	return D_801276D0.unk18[arg0];
}

s32 func_800A9420(s32 arg0)
{
	return D_801276D0.unk38[arg0] == func_800A8984(D_801276D0.unk18[arg0]);
}

s32 func_800A9460(void) {
	return D_801276D0.unk0;
}

s32 func_800A946C(void) {
	return D_801276D0.unk2;
}

s32 func_800A9478(s32 arg0)
{
	s32 i;
	s32 found = -1;

	for (i = 0; i < 8; i++) {
		if (func_800F6438(i) && arg0 == D_801276D0.unk18[i]) {
			if (func_800A9420(i)) {
				return i;
			}
			found = i;
		}
	}
	return found;
}

void func_800A9514(f32 arg0[3], f32 arg1[3])
{
	f32 pos[3];
	s32 i;
	f32 dist;
	f32 min = 3.4028235e+38f;
	View *ptr;

	for (i = 0; i < 8; i++) {
		ptr = D_801276D0.unk38[i];
		if (ptr != NULL) {
			view_getPosition_vec3f(ptr, pos);
			dist = ml_vec3f_distance_sq(pos, arg1);
			if (dist < min) {
				min = dist;
				ml_vec3f_copy(arg0, pos);
			}
		}
	}
}

void func_800A95C4(void)
{
	s32 i;
	View *prev;

	for (i = 0; i < 8; i++) {
		if (D_801276D0.unk38[i] != NULL) {
			prev = D_801276D0.unk38[i];
			D_801276D0.unk38[i] = view_defrag(prev);
			if (D_801276D0.unk38[i] != prev && func_800A8984(D_801276D0.unk18[i]) == prev) {
				func_800A88C4(D_801276D0.unk18[i], D_801276D0.unk38[i]);
			}
		}
		if (D_801276D0.unk58[i] != 0) {
			D_801276D0.unk58[i] = func_80110068(D_801276D0.unk58[i], D_801276D0.unk38[i]);
		}
	}
}

s32 func_800A965C(void) {
	return 4 - D_801276D0.unk2;
}

s32 func_800A9670(s32* arg0) {
	s32 index;
	s32 count = 0;
	for (index = 0; index < 4; index++)
	{
		if (D_801276D0.unk4[index] == 0)
		{
			arg0[count] = index;
			count++;
		}
	}
	return count;
}

s32 func_800A96F0(s32 arg0)
{
	s32 var_s0;
	for (var_s0 = 0; var_s0 < 8; var_s0++)
	{
		if (arg0 == D_801276D0.unk8[var_s0])
		{
			return var_s0;
		}
	}
	return -1;
}

s32 func_800A9768(s32 arg0)
{
	s32 index;
	for (index = 0; index < 8; index++)
	{
		if (arg0 == D_801276D0.unk8[index])
		{
			return D_801276D0.unk18[index];
		}
	}
	return -1;
}

// func_800A9800
void colorImage_resetTarget(void)
{
	colorImage_setTarget(0, 0, 0);
}

// Draws the frame into image, width by height (304x228 when 0), instead of the frame buffer.
// func_800A9828
void colorImage_setTarget(u16 *image, s32 width, s32 height) 
{
    sColorImageTarget = image;
    if (width != 0) 
    {
        gColorImageWidth = (s16) width;
    } 
    else 
    {
        gColorImageWidth = 0x130;
    }
    if (height != 0) 
    {
        gColorImageHeight = (s16) height;
    } 
    else 
    {
        gColorImageHeight = 0xE4;
    }
    func_800E7F60();
    func_800A8D00(gColorImageWidth, gColorImageHeight);
}

// func_800A989C
u16 *colorImage_getTarget(void)
{
	u16 *var_v0;

	if (sColorImageTarget != 0)
	{
		var_v0 = sColorImageTarget;
	}
	else
	{
		var_v0 = framebuffer_getCurrent();

	}
	return var_v0;
}