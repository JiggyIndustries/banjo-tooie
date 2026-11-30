#include "core2/fx/weather_snow.h"

extern Struct_80127128 D_80127128;

Gfx D_8011A690[] = {
	gsDPPipeSync(),
	gsDPPipelineMode(G_PM_1PRIMITIVE),
	gsDPSetCycleType(G_CYC_2CYCLE),
	gsSPEndDisplayList(),
};

Gfx D_8011A6B0[] = {
	gsDPSetRenderMode(G_RM_OPA_SURF, G_RM_OPA_SURF2 | Z_CMP),
	gsSPEndDisplayList(),
	gsDPSetRenderMode(G_RM_PASS, AA_EN | Z_CMP | IM_RD | CVG_DST_CLAMP | ZMODE_OPA | ALPHA_CVG_SEL | GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM)),
	gsSPEndDisplayList(),
	gsDPSetRenderMode(G_RM_PASS, Z_CMP | IM_RD | CVG_DST_FULL | FORCE_BL | ZMODE_OPA | GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA)),
	gsSPEndDisplayList(),
};

void func_800B8FE0(void)
{
	D_80127128.unk4 = 0;
}

void func_800B8FEC(void)
{
	if (D_80127128.unk0 != NULL) {
		heap_free(D_80127128.unk0->unk1C);
		heap_free(D_80127128.unk0);
		D_80127128.unk0 = NULL;
		D_80127128.unk4 = 0;
	}
}

void func_800B9038(void)
{
	func_800B8FEC();
	D_80127128.unk0 = heap_alloc(sizeof(Struct_80127128_0));
	D_80127128.unk0->unk0[0] = D_80127128.unk0->unk0[1] = D_80127128.unk0->unk0[2] = 0.0f;
	D_80127128.unk0->unkC[0] = D_80127128.unk0->unkC[1] = D_80127128.unk0->unkC[2] = 0.0f;
	D_80127128.unkC = 0;
	D_80127128.unk0->unk1C = heap_alloc(100 * sizeof(Struct_80127128_1));
	D_80127128.unk0->unk18 = 0;
}

void func_800B90C8(void)
{
	if (D_80127128.unk0 != NULL) {
		D_80127128.unk0->unk18 = 1;
	}
}

void func_800B90E8(void)
{
	if (D_80127128.unk0 != NULL) {
		D_80127128.unk0->unk18 = 2;
	}
}

void func_800B9108(s32 index)
{
	D_80127128.unk4 = D_80127128.unk4 - 1;
	if (index < D_80127128.unk4) {
		aligned4_memcpy(D_80127128.unk0->unk1C + index, D_80127128.unk0->unk1C + D_80127128.unk4, sizeof(Struct_80127128_1));
	}
}

void func_800B9170(void)
{
	f32 dt;
	s32 i;
	s32 j;
	s32 axis;
	Struct_80127128_1* entry;
	f32 dist;
	f32 pos[3];
	f32 spread;
	s32 k;
	Struct_80127128_1* new;

	if (D_80127128.unk0 != NULL) {
		if (func_800A5490()) {
			D_80127128.unk4 = 0;
			return;
		}
		dt = time_getDelta();
		axis = (globalTimer_getTime() & 1) * 2;
		activePlayer_getCoords(D_80127128.unk10);
		D_80127128.unk0->unkC[0] = D_80127128.unk10[0] - D_80127128.unk0->unk0[0];
		D_80127128.unk0->unkC[1] = D_80127128.unk10[1] - D_80127128.unk0->unk0[1];
		D_80127128.unk0->unkC[2] = D_80127128.unk10[2] - D_80127128.unk0->unk0[2];
		D_80127128.unk0->unk0[0] = D_80127128.unk10[0];
		D_80127128.unk0->unk0[1] = D_80127128.unk10[1];
		D_80127128.unk0->unk0[2] = D_80127128.unk10[2];
		D_80127128.unk1C = D_80127128.unk10[1] - 300.0f;
		for (i = 0; i < D_80127128.unk4; i++) {
			entry = D_80127128.unk0->unk1C + i;
			for (j = 0; j < 3; j++) {
				entry->unk0[j] += entry->unkC[j] * dt;
			}
			entry->unkC[axis] += rand_f() * 30.0f - 15.0f;
		}
		D_80127128.unkC++;
		if (D_80127128.unkC < D_80127128.unk4) {
			entry = &D_80127128.unk0->unk1C[D_80127128.unkC];
			if (ml_vec3f_distance(entry->unk0, D_80127128.unk10) > 1300.0f) {
				func_800B9108(D_80127128.unkC);
			}
		} else {
			D_80127128.unkC = 0;
		}
		if (D_80127128.unk0->unk18 == 1) {
			if (D_80127128.unk4 < 100) {
				new = D_80127128.unk0->unk1C + D_80127128.unk4;
				D_80127128.unk4++;
				dist = rand_fBounded(100.0f, 1300.0f);
				ml_vec3f_assign_value(pos, 0.0f, rand_f() * 200.0f + 200.0f, -dist);
				if (ml_vec3f_magnitude_sq(D_80127128.unk0->unkC) < 25.0f) {
					spread = 100.0f;
				} else {
					spread = 70.0f;
				}
				ml_vec3f_yaw_rotate_copy(pos, pos, viewport_getYaw() + rand_fBounded(-spread, spread));
				ml_vec3f_add(pos, D_80127128.unk10);
				if (dist < 650.0f) {
					for (k = 0; k < 5 && viewport_isPointPlane_3f(pos[0], pos[1] - 10.0f, pos[2]); k++) {
						pos[1] += 200.0f;
					}
				}
				ml_vec3f_copy(new->unk0, pos);
				ml_vec3f_assign_value(new->unkC, 0.0f, rand_fBounded(-150.0f, -50.0f), 0.0f);
			}
		}
	}
}

void func_800B956C(void)
{
	GraphicsBuffers* gfx;
	ModelBin* model;
	VertexList *vtx;
	Gfx* g;
	Struct_80127128_1* entry;

	if (D_80127128.unk0 != NULL && D_80127128.unk4 != 0) {
		gfx = graphics_getGraphicsBuffer();
		model = asset_load(ASSET_9F4_MODEL_WEATHER_UNKNOWN);
		viewport_getPositionAndRotation(D_80127128.unk20, D_80127128.unk2C);
		D_80127128.unk54 = (Gfx*)((u8*)model + model->unkC + 8);
		vtx = (VertexList *) ((u8*)model + model->unk10);
		D_80127128.unk50 = func_800B2354(vtx);
		g = gfx->gfx;
		gSPSegment(g++, 0x01, osVirtualToPhysical((u8*)vtx + 0x18));
		gSPSegment(g++, 0x02, osVirtualToPhysical((u8*)model + model->unk8 + 0x10));
		gSPSetGeometryMode(g++, G_ZBUFFER);
		gSPDisplayList(g++, OS_K0_TO_PHYSICAL(D_8011A690));
		gSPSegment(g++, 0x03, osVirtualToPhysical(D_8011A6B0));
		gfx->gfx = g;
		D_80127128.unk58 = (Struct_80127128_2*)((u8*)model + model->unk4);
		for (entry = D_80127128.unk0->unk1C; entry < D_80127128.unk0->unk1C + D_80127128.unk4; entry++) {
			if (!func_800B97A4(&gfx->gfx, &gfx->mtx, entry->unk0) && entry->unk0[1] < D_80127128.unk1C) {
				func_800B9108(entry - D_80127128.unk0->unk1C);
				entry--;
			}
		}
	}
}

s32 func_800B97A4(Gfx** gfx, Mtx** mtx, f32 pos[3])
{
	ml_getdiff_vec3f(D_80127128.unk38, pos, D_80127128.unk20);
	if ((-17000.0f < D_80127128.unk38[0]) && (D_80127128.unk38[0] < 17000.0f)
		&& (-200.0f < pos[1])
		&& (-17000.0f < D_80127128.unk38[2]) && (D_80127128.unk38[2] < 17000.0f)
		&& func_800E3E8C(pos, D_80127128.unk50)) {
		mlMtx_set_translation(pos[0], pos[1], pos[2]);
		mlMtxApply(*mtx);
		mlMtx_apply_vec3f_restricted(D_80127128.unk44, D_80127128.unk58->unkC);
		mlMtx_set_translation(D_80127128.unk44[0], D_80127128.unk44[1], D_80127128.unk44[2]);
		mlMtxRotYaw(D_80127128.unk2C[1]);
		mlMtxRotPitch(D_80127128.unk2C[0]);
		mlMtxTranslate(-D_80127128.unk58->unkC[0], -D_80127128.unk58->unkC[1], -D_80127128.unk58->unkC[2]);
		mlMtxApply(*mtx);
		gSPMatrix((*gfx)++, (*mtx)++, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
		gSPDisplayList((*gfx)++, osVirtualToPhysical(D_80127128.unk54));
		gSPPopMatrix((*gfx)++, G_MTX_MODELVIEW);
		return TRUE;
	}
	return FALSE;
}
