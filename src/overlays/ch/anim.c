#include "ch/anim.h"

void chanim_entrypoint_0(s32 arg0, s32 arg1)
{
    AnimData* data;

    data = actor_getAdditionalMem(actorList_getFromMarker(*(Unk80132ED0**)&arg0), 0);
    data->unk4[arg1] = 0;
}

void chanim_entrypoint_1(Unk80132ED0 *arg0, s32 arg1, s32 arg2)
{
    AnimData* data;

    data = actor_getAdditionalMem(actorList_getFromMarker(*(Unk80132ED0**)&arg0), 0);
    data->unk4[arg1] = arg2;
}

void chanim_entrypoint_2(s32 arg0, s32 arg1, s32 arg2)
{
    Actor* actor;
    AnimData* data;

    actor = actorList_getFromMarker(*(Unk80132ED0**)&arg0);
    data = actor_getAdditionalMem(actor, 0);
    data->unk4[arg1] = rand_iBounded(0, arg2 + 1);
}

void chanim_entrypoint_3(s16* arg0, f32 arg1, Unk80132ED0* arg2, s32 arg3)
{
    _anseq_entrypoint_2(arg0, arg1, _chanim_entrypoint_0, *(s32*)&arg2, arg3);
}

void chanim_entrypoint_4(s16* arg0, f32 arg1, Unk80132ED0* arg2, s32 arg3, s32 arg4)
{
    _anseq_entrypoint_3(arg0, arg1, _chanim_entrypoint_1, *(s32*)&arg2, arg3, arg4);
}

void chanim_entrypoint_5(s16* arg0, f32 arg1, Unk80132ED0* arg2, s32 arg3, s32 arg4)
{
    _anseq_entrypoint_3(arg0, arg1, _chanim_entrypoint_2, *(s32*)&arg2, arg3, arg4);
}

void chanim_entrypoint_6(Actor* arg0)
{
    AnimData* data;

    data = actor_getAdditionalMem(arg0, 0);
    if (data->seq != 0) {
        _anseq_entrypoint_5(data->seq);
    }
    data->seq = 0;
}

void chanim_entrypoint_7(Actor* arg0, s32 arg1)
{
    s32 i;
    AnimData* data;

    actor_reallocAdditionalMem(arg0, 0, sizeof(AnimData));
    data = actor_getAdditionalMem(arg0, 0);
    data->seq = 0;
    data->unkF8 = 0;
    data->unkF4 = arg1;
    for (i = 0; i < 0x3C; i++) {
        data->unk4[i] = 0;
    }
    if (data->unkF4 != 0) {
        data->seq = _anseq_entrypoint_6();
    }
}

void chanim_entrypoint_8(Actor* arg0)
{
    AnimData* data;

    if (func_80104248(arg0)) {
        data = actor_getAdditionalMem(arg0, 0);
        if (data->seq != 0) {
            func_800DF758(data->unk4);
        }
    }
}

void chanim_entrypoint_9(Actor* arg0)
{
    s32 state;
    AnimData* data;
    s16* seq;

    data = actor_getAdditionalMem(arg0, 0);
    if (func_80104248(arg0) && data->seq != 0) {
        seq = _anseq_entrypoint_9(data->seq);
        state = func_801022E4(arg0);
        if (state != data->unkF8) {
            data->unkF8 = state;
            _anseq_entrypoint_0(seq);
            if (data->unkF4 != 0) {
                _inantab_entrypoint_4(data->unkF4, arg0->unk0, seq, state);
            }
        }
        _anseq_entrypoint_8(seq, func_80104248(arg0));
    }
}
