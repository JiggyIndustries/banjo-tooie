#include "ch/idgoldhorde.h"

void func_8080015C_chidgoldhorde(Actor* arg0);
void func_8080000C_chidgoldhorde(Actor* arg0);

ActorData D_808001F0_chidgoldhorde = {MARKER_158_GENERIC, PROP_1BD_ID_GOLD_HORDE, 0, 1, NULL, func_8080015C_chidgoldhorde, func_80102EC0, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0xC, 0, func_8080000C_chidgoldhorde,
    actor_new, {{-32768, 8706}}, NULL, NULL};

ActorData* chidgoldhorde_entrypoint_0(void)
{
    return &D_808001F0_chidgoldhorde;
}

void func_8080000C_chidgoldhorde(Actor* arg0)
{
    GoldHordeMem* mem;
    GlIdMake *id;

    mem = actor_getAdditionalMem(arg0, 0);
    id = func_800BEA88(0);
    mem->id = arg0->unk74_7;
    mem->count = _glidmake_entrypoint_3(id, mem->id);
    mem->chance = arg0->rotation[1] * 0.0027777778f;
    arg0->unk64_16 = 0;
}

void chidgoldhorde_entrypoint_1(s16 arg0[3], s32 arg1, Unk80132ED0* arg2, s8 arg3[3])
{
    GoldHordeMem* mem;
    s32 i;
    f32 pos[3];
    f32 offset[3];

    mem = actor_getAdditionalMem(actorList_getFromMarker(arg2), 0);
    if (mem->current++ == mem->target) {
        ml_vec3s_to_vec3f(pos, arg0);
        for (i = 0; i < 3; i++) {
            offset[i] = arg3[i] * 0.39370078f;
        }
        ml_vec3f_add(pos, offset);
        _fxsparkle_entrypoint_1(pos, 9);
    }
}

void func_8080015C_chidgoldhorde(Actor* arg0)
{
    GoldHordeMem* mem;
    GlIdMake *id;

    mem = actor_getAdditionalMem(arg0, 0);
    if (rand_f() < mem->chance) {
        id = func_800BEA88(0);
        mem->current = 0;
        mem->target = rand_iBounded(0, mem->count);
        _glid_entrypoint_3(id, mem->id, (GlIdNormalFunc) _chidgoldhorde_entrypoint_1, arg0->unk0);
    }
}
