#include "su/baddiemarker.h"

Prop* B_808001E0_subaddiemarker[40];

s32 subaddiemarker_entrypoint_0(Actor *arg0, PropId propId, MarkerRecord* record, s32 arg3)
{
    s32 count;
    s32 i;

    count = _gccubesearch_entrypoint_9(propId, B_808001E0_subaddiemarker, 40);
    for (i = 0; i < count; i++) {
        record->value = _gspropmarker_entrypoint_3(B_808001E0_subaddiemarker[i]);
        record->rotation = B_808001E0_subaddiemarker[i]->FlagOrRotation;
        record->type = B_808001E0_subaddiemarker[i]->unk6_7;
        ml_vec3s_to_vec3f(record->position, B_808001E0_subaddiemarker[i]->position);
        record++;
    }
    return count;
}

s32 subaddiemarker_entrypoint_1(Actor *arg0, PropId propId, s32 type, MarkerRecord* record, s32 arg4)
{
    s32 count;
    s32 found;
    s32 i;

    count = _gccubesearch_entrypoint_9(propId, B_808001E0_subaddiemarker, 40);
    found = 0;
    for (i = 0; i < count; i++) {
        if (type == B_808001E0_subaddiemarker[i]->unk6_7) {
            record->value = _gspropmarker_entrypoint_3(B_808001E0_subaddiemarker[i]);
            record->rotation = B_808001E0_subaddiemarker[i]->FlagOrRotation;
            record->type = B_808001E0_subaddiemarker[i]->unk6_7;
            ml_vec3s_to_vec3f(record->position, B_808001E0_subaddiemarker[i]->position);
            record++;
            found++;
        }
    }
    return found;
}
