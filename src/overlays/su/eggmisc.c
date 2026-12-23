#include "su/eggmisc.h"

s32 sueggmisc_entrypoint_0(Unk80132ED0* marker)
{
    if (!marker->unk18_16) {
        return FALSE;
    }
    switch ((s32)marker->unk24_22) {
        case MARKER_16D_PROXIMITY_EGG:
        case MARKER_26C_NORMAL_EGG:
        case MARKER_26D_FIRE_EGG:
        case MARKER_26E_ICE_EGG:
            return TRUE;
        case MARKER_26F_GRENADE_EGG:
        case MARKER_270_CLOCKWORK_EGG:
            return marker->unk24_22 == actor_getActorData(actorList_getFromMarker(marker))->unk0;
    }
    return FALSE;
}

void sueggmisc_entrypoint_1(Actor* arg0)
{
    s32 egg;

    egg = _egg_getTypeFromPropId(arg0->unk6C_9);
    sueggmisc_entrypoint_2(arg0->position, egg);
    func_800F7664(character_getActiveIndex(), _egg_getInventoryId(egg), 1);
    actor_mark_delete(arg0);
}

void sueggmisc_entrypoint_2(f32* position, s32 egg)
{
    _fxsparkle_entrypoint_1(position, _gcegg_entrypoint_4(egg));
    func_800FC660(_gcegg_entrypoint_3(egg));
}

void sueggmisc_entrypoint_3(void)
{
    flag_setValueTrue(FLAG3_A31_HOMING_EGGS_DISABLED);
}
