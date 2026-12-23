#include "core2/map/gsworld.h"
#include "id/world.h"
#include "gs/propprop.h"

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ ActorMarker* marker;
    /* 0x10 */ u16* unk10;
} Unk80132DD0Entry;

typedef struct {
    /* 0x00 */ void (*unk0)(ActorMarker*, ActorMarker*);
    /* 0x04 */ ActorMarker* unk4;
    /* 0x08 */ Unk80132DD0Entry entries[8];
} Unk80132DD0;


extern Vector* D_80127EF0[3];
GsWorldState D_80132DC0;
Unk80132DD0 D_80132DD0;

void func_800E9F20(s32 arg0, s32 arg1)
{
    GraphicsBuffers* gfx;

    gfx = graphics_getGraphicsBuffer();
    if (D_80132DC0.unkC == 0)
    {
        viewport_setRenderPerspectiveMatrix(gfx);
        return;
    }
    func_800BE9B0();
    func_800BFD6C(gfx, arg0);
    viewport_setRenderPerspectiveMatrix(gfx);
    func_800D2A44(&gfx->gfx);
    func_800BC8F8(gfx);
    mapModel_opa_draw(gfx);
    func_800BD594(gfx);
    func_800EB51C(1, gfx);
    func_800EB51C(5, gfx);
    character_drawAll(gfx);
    func_800EB51C(0, gfx);
    func_800B525C(gfx);
    if (func_800BF3E4())
    {
        mapModel_xlu_draw(gfx);
    }
    func_800B7BB0();
    func_800F50D0(gfx);
    func_800EB51C(2, gfx);
    func_800B52EC(gfx);
    func_800BC948(gfx);
    func_800EB51C(6, gfx);
    if (D_80127EF0[1] != NULL)
    {
        _sufade_entrypoint_1(gfx);
    }
    func_800A8EF0(gfx, arg0);
    func_800F51CC();
}

// Get World Section
MapId map_getCurrent(void) 
{
	return D_80132DC0.map;
}

s32 func_800EA068(s32 arg0)
{
    return _gcsectionDll_entrypoint_3(D_80132DC0.unk4, arg0);
}

// func_800EA090
s32 map_getCurrentExit(void)
{
    return D_80132DC0.unk8;
}

s32 func_800EA09C(void) {
    return D_80132DC0.unk0;
}

void func_800EA0A8(void)
{
    _gsworldDll_entrypoint_1(&D_80132DC0);
}

void func_800EA0CC(s32 map, s32 arg1, s32 arg2)
{
    _cothemedll_entrypoint_0(map);
    AnimTextureListCache_init();
    func_800BF8BC(map);
    func_800C0064(map);
    _gsworldDll_entrypoint_2(&D_80132DC0, map, arg1, arg2);
}

void func_800EA124(void)
{
    _gsworldDll_entrypoint_4(&D_80132DC0);
}

void func_800EA148(s32 arg0)
{
    _gsworldDll_entrypoint_3(&D_80132DC0, arg0);
}

s32 func_800EA170(void)
{
    func_800C718C();
    func_800D8744();
    func_800FA2C0();
    if (getGameMode() != 4)
    {
        func_800B7E38();
    }
    if (D_80132DC0.unkA == 0)
    {
        return 1;
    }
    else
    {
        func_800FFBE4();
        func_800EE718();
        if (D_80127EF0[2] != NULL)
        {
            _idworld_entrypoint_5();
        }
        func_800E97C0();
        func_8010D7EC();
        func_800EE748();
        func_800F84FC();
        func_800BF710();
        pem_updateAll();
        animCache_update();
        func_800E1804();
        func_800A8E9C();
        hudtimer_updateAirMeter();
        func_800CE628();
        func_800D2574();
        if (func_800EA09C() == 2)
        {
            func_800A1450();
            itemscore_timeScores_update();
        }
        func_800C57F0();
        if (D_80127EF0[0] != NULL)
        {
            _sulights_entrypoint_9();
        }
        func_800BFCC4(1);
        func_8001B50C();
        func_800D6E54(1);
        func_800ABA9C();
        func_800BFF70();
        func_800B50F0();
        AnimTextureListCache_update();
        func_800E8A68();
        func_800D5270();
        func_800C0438();
        func_800FFD10(1);
        func_800C7494();
        func_80100534();
        func_80100C74();
        func_800FFBEC();
        func_800BF7E0();
        func_800C8A08();
        inventory_relocate();
    }
    return 1;
}

void func_800EA334(s32 arg0)
{
    D_80132DC0.unkA = arg0;
}

s32 func_800EA340(void)
{
    return D_80132DC0.unkA;
}

// func_800EA34C
void gsworld_setEnableDraw(s32 enable)
{
    D_80132DC0.unkC = enable;
}

// func_800EA358
s32 gsworld_getEnableDraw(void)
{
    return D_80132DC0.unkC;
}

u16 func_800EA364(void)
{
    return D_80132DC0.unkE;
}

void func_800EA370(void)
{
    func_800EA3A0();
}

void func_800EA390(void) {
}

void func_800EA398(void) {
}

void func_800EA3A0(void)
{
    s32 i;

    for (i = 0; i < 8; i++)
    {
        ml_vec3f_clear(D_80132DD0.entries[i].position);
        D_80132DD0.entries[i].marker = NULL;
        D_80132DD0.entries[i].unk10 = NULL;
    }
}

void func_800EA400(s32 index, ActorMarker* marker, f32 position[3], u16* arg3)
{
    ml_vec3f_copy(D_80132DD0.entries[index].position, position);
    D_80132DD0.entries[index].marker = marker;
    D_80132DD0.entries[index].unk10 = arg3;
}

void func_800EA45C(void)
{
    Actor* actor;
    f32 position[3];
    s32 i;

    for (i = 0; i < 8; i++)
    {
        if (D_80132DD0.entries[i].marker != NULL)
        {
            actor = actorList_getFromMarker(D_80132DD0.entries[i].marker);
            character_getCoords(i, position);
            func_800D8B80(actor->unk80, i, actor->position, actor->rotation, actor->scale, NULL, D_80132DD0.entries[i].unk10, (Unk800D89C8VtxList*)func_80103C94(actor), D_80132DD0.entries[i].position);
        }
    }
}

void func_800EA51C(void)
{
    Actor* actor;
    f32 position[3];
    s32 i;

    for (i = 0; i < 8; i++)
    {
        if (D_80132DD0.entries[i].marker != NULL)
        {
            actor = actorList_getFromMarker(D_80132DD0.entries[i].marker);
            character_getCoords(i, position);
            if (func_800D89C8(actor->unk80, i, actor->position, actor->rotation, actor->scale, NULL, (Unk800D89C8VtxList*)func_80103C94(actor), position, position))
            {
                position[1] -= 10.0f;
                func_800F8418(i, position);
            }
            D_80132DD0.entries[i].marker = NULL;
        }
    }
}

void func_800EA600(void (*arg0)(ActorMarker*, ActorMarker*), ActorMarker* arg1)
{
    D_80132DD0.unk0 = arg0;
    D_80132DD0.unk4 = arg1;
}

void func_800EA614(void)
{
    D_80132DD0.unk0 = NULL;
    D_80132DD0.unk4 = NULL;
}

CollisionTri *func_800EA628(Cube *cube, f32* arg1, f32* arg2, f32* arg3, s32 arg4)
{
    CollisionTri *result;
    PropPropRecord* obj;
    s32 id;
    PropPropRecord* end;
    ModelBin *model;
    CollisionList *collision;
    f32 scale;
    f32 position[3];
    f32 rotation[3];
    CollisionTri *hit;
    ActorMarker* marker;
    Unk800CD6B4* table;
    Actor* actor;
    s32 pad;
    s32 index;
    s32 pad2[2];

    result = NULL;
    obj = func_800E9E88(cube);
    end = func_800E9EB4(cube);
    for (; obj < end; obj++)
    {
        if (obj->unkA_4)
        {
            if (!obj->unkA_0)
            {
                if (obj->unkA_1)
                {
                    id = _gsproplookup_entrypoint_0((PropLookupKey *) obj);
                    if ((model = func_800BFC54(id)) != NULL || (func_800CB854(NULL) == 1 && (model = func_800BFC34(id)) != NULL))
                    {
                        collision = func_800B2720(model);
                        if (collision != NULL)
                        {
                            obj->unkA_3 = TRUE;
                            position[0] = obj->position[0];
                            position[1] = obj->position[1];
                            position[2] = obj->position[2];
                            rotation[0] = 0.0f;
                            rotation[1] = obj->unk2 * 2.0f;
                            rotation[2] = obj->unk3 * 2.0f;
                            scale = obj->unkA * 0.01f;
                            if (func_800AAEF4(position, func_800B2354(modelbin_getVtxList(model)) * scale, arg1, arg2))
                            {
                                hit = func_800AB868(collision, modelbin_getVtxList(model), position, rotation, scale, arg1, arg2, arg3, arg4);
                                if (hit != NULL)
                                {
                                    result = hit;
                                }
                            }
                        }
                        if (model != NULL)
                        {
                            func_800BFC74(id);
                        }
                    }
                }
            }
            else
            {
                marker = obj->marker;
                if (obj->unkA_3 && marker->unk18_16)
                {
                    if (marker->unkC != 0 && (table = marker->unkC())->unk0 != NULL)
                    {
                        hit = table->unk0(marker, arg1, arg2, arg3, arg4);
                        if (hit != NULL)
                        {
                            result = hit;
                        }
                    }
                    else
                    {
                        actor = actorList_getFromMarker(marker);
                        if (!actor->unk64_17 && !func_800EB350(actor, arg1, arg2))
                        {
                            if (func_800CB854(NULL) == 1)
                            {
                                actor_setupModel(actor);
                            }
                            if ((model = func_80103AA0(marker)) != NULL)
                            {
                                if ((collision = func_800B2720(model)) != NULL)
                                {
                                    hit = func_800AB868(collision, actor_getCurrentVertexList(actor, model), actor->position, actor->rotation, actor->scale, arg1, arg2, arg3, arg4);
                                    if (hit != NULL && D_80132DD0.unk0 != NULL)
                                    {
                                        D_80132DD0.unk0(marker, D_80132DD0.unk4);
                                    }
                                    if (hit != NULL && func_800CB854(&index) == 1)
                                    {
                                        actor_getModel(marker);
                                        if (actor->unk80 != 0)
                                        {
                                            func_800EA400(index, marker, arg2, hit->vertex);
                                        }
                                    }
                                    if (hit != NULL)
                                    {
                                        result = hit;
                                    }
                                }
                                if (model != NULL)
                                {
                                    func_800D62E4(marker->unk14);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}

CollisionTri *func_800EAA2C(Cube *cube, f32* arg1, f32* arg2, f32 arg3, f32 *arg4, s32 arg5, s32 arg6)
{
    CollisionTri *result;
    PropPropRecord* obj;
    s32 id;
    PropPropRecord* end;
    ModelBin *model;
    CollisionList *collision;
    CollisionTri *hit;
    f32 position[3];
    f32 rotation[3];
    ActorMarker* marker;
    Unk800CD6B4* table;
    Actor* actor;
    s32 pad[2];

    result = NULL;
    obj = func_800E9E88(cube);
    end = func_800E9EB4(cube);
    for (; obj < end; obj++)
    {
        if (!obj->unkA_4)
        {
            continue;
        }
        if (!obj->unkA_0)
        {
            if (!obj->unkA_1)
            {
                continue;
            }
            id = _gsproplookup_entrypoint_0((PropLookupKey *) obj);
            model = func_800BFC54(id);
            if ((collision = func_800B2720(model)) != NULL)
            {
                position[0] = obj->position[0];
                position[1] = obj->position[1];
                position[2] = obj->position[2];
                rotation[0] = 0.0f;
                rotation[1] = obj->unk2 * 2.0f;
                rotation[2] = obj->unk3 * 2.0f;
                hit = func_800AC848(collision, modelbin_getVtxList(model), position, rotation, obj->unkA * 0.01f, arg1, arg2, arg3, arg4, arg5, arg6);
                if (hit != NULL && D_80132DD0.unk0 != NULL)
                {
                    D_80132DD0.unk0(obj->marker, D_80132DD0.unk4);
                }
                if (hit != NULL)
                {
                    result = hit;
                }
            }
            if (model != NULL)
            {
                func_800BFC74(id);
            }
            continue;
        }
        marker = obj->marker;
        if (!obj->unkA_3 || !marker->unk18_16)
        {
            continue;
        }
        actor = actorList_getFromMarker(marker);
        if (actor->unk64_17)
        {
            continue;
        }
        if (marker->unkC != 0 && (table = marker->unkC())->unk4 != NULL)
        {
            hit = table->unk4(marker, arg1, arg2, arg3, arg4, arg5, arg6);
            if (hit != NULL)
            {
                result = hit;
            }
            continue;
        }
        func_80103328(actor);
        if (actor->unk68_0 * actor->scale <= ml_vec3f_distance(arg2, actor->position) - arg3)
        {
            continue;
        }
        if (func_800CB854(NULL) == 1)
        {
            actor_setupModel(actor);
        }
        model = func_80103AA0(marker);
        if ((collision = func_800B2720(model)) != NULL)
        {
            hit = func_800AC848(collision, actor_getCurrentVertexList(actor, model), actor->position, actor->rotation, actor->scale, arg1, arg2, arg3, arg4, arg5, arg6);
            if (hit != NULL)
            {
                result = hit;
            }
        }
        if (model != NULL)
        {
            func_800D62E4(marker->unk14);
        }
    }
    return result;
}

CollisionTri *func_800EADFC(Cube *cube, f32* arg1, f32 arg2, f32* arg3, s32 arg4)
{
    CollisionTri *result;
    PropPropRecord* obj;
    s32 pad;
    PropPropRecord* end;
    ModelBin *model;
    CollisionList *collision;
    CollisionTri *hit;
    f32 position[3];
    f32 rotation[3];
    ActorMarker* marker;
    Unk800CD6B4* table;
    Actor* actor;

    result = NULL;
    obj = func_800E9E88(cube);
    end = func_800E9EB4(cube);
    for (; obj < end; obj++)
    {
        if (!obj->unkA_4)
        {
            continue;
        }
        if (!obj->unkA_0)
        {
            if (obj->unkA_1)
            {
                model = func_800BFC54(_gsproplookup_entrypoint_0((PropLookupKey *) obj));
                if ((collision = func_800B2720(model)) != NULL)
                {
                    position[0] = obj->position[0];
                    position[1] = obj->position[1];
                    position[2] = obj->position[2];
                    rotation[0] = 0.0f;
                    rotation[1] = obj->unk2 * 2.0f;
                    rotation[2] = obj->unk3 * 2.0f;
                    hit = func_800AD1AC(collision, modelbin_getVtxList(model), position, rotation, obj->unkA * 0.01f, arg1, arg2, arg3, arg4);
                    if (hit != NULL)
                    {
                        result = hit;
                    }
                }
            }
        }
        else
        {
            marker = obj->marker;
            if (obj->unkA_3 && marker->unk18_16)
            {
                actor = actorList_getFromMarker(marker);
                if (!actor->unk64_17)
                {
                    if (marker->unkC != 0 && (table = marker->unkC())->unk8 != NULL)
                    {
                        hit = table->unk8(marker, arg1, arg2, arg3, arg4);
                        if (hit != NULL)
                        {
                            result = hit;
                        }
                    }
                    else
                    {
                        func_80103328(actor);
                        if (!(actor->unk68_0 * actor->scale <= ml_vec3f_distance(arg1, actor->position) - arg2))
                        {
                            if (func_800CB854(NULL) == 1)
                            {
                                actor_setupModel(actor);
                            }
                            model = func_80103AA0(marker);
                            if ((collision = func_800B2720(model)) != NULL)
                            {
                                hit = func_800AD1AC(collision, actor_getCurrentVertexList(actor, model), actor->position, actor->rotation, actor->scale, arg1, arg2, arg3, arg4);
                                if (hit != NULL)
                                {
                                    result = hit;
                                }
                            }
                            if (model != NULL)
                            {
                                func_800D62E4(marker->unk14);
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}

int func_800EB15C(ActorMarker* arg0)
{
	if (arg0->unk18_0)
	{
		return 0;
	}
	if (!arg0->unk24_22)
	{
		return 1;
	}
	if (!game_isMultiplayer())
	{
		if (!func_800F6774(character_getActiveIndex()))
		{
			if ((arg0->unk18_16) && (func_80102F74(actorList_getFromMarker(arg0), 0x88000000)))
			{
				return 1;
			}
			return 0;
		}
	}
	return 1;
}

// func_800EB210
void marker_callCollisionFunc(ActorMarker* arg0, ActorMarker* arg1, s32 arg2)
{
	CallbackTable* temp_v0;

	if (func_800EB15C(arg0) != 0)
	{
		temp_v0 = func_800EC3C4(arg0);
		switch (arg2)
		{
		case 0:
			if (temp_v0->collisionFunc != 0)
			{
				temp_v0->collisionFunc(arg0, arg1);
				return;
			}
			break;
		case 1:
			if (temp_v0->collision2Func != 0)
			{
				temp_v0->collision2Func(arg0, arg1);
				return;
			}
			break;
		case 2:
			if (temp_v0->dieFunc != 0)
			{
				temp_v0->dieFunc(arg0, arg1);
			}
			break;
		}
	}
}

void func_800EB2DC(ActorMarker* arg0, ActorMarker* arg1, s32 arg2)
{
	CallbackTable* table;

	if (func_800EB15C(arg0) && arg0->unk28_9)
	{
		table = func_800EC3C4(arg0);
		if (arg0 != NULL && table->damageFunc != NULL)
		{
			table->damageFunc(arg0, arg1, arg2);
		}
	}
}

s32 func_800EB350(Actor* actor, f32 arg1[3], f32 arg2[3])
{
	func_80103328(actor);
	return !func_800AAEF4(actor->position, actor->unk68_0 * actor->scale * 1.1f, arg1, arg2);
}
