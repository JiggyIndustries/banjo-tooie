#include "nc/start.h"

s32 ncstart_entrypoint_0(s32 arg0, f32* position, f32* rotation)
{
    Prop* prop;
    s32 id;

    id = PROP_029_CAMERA_START;
    if (demo_isActive()) {
        if (arg0 > 0 && arg0 < 9) {
            id = arg0 + 0xAD;
        }
    } else {
        if (arg0 > 0 && arg0 < 0x29) {
            id = arg0 + 0x29;
        }
    }
    prop = _gccubesearch_entrypoint_14(id, NULL);
    if (prop != NULL) {
        _gspropctrl_entrypoint_11(prop, position);
        ml_vec3f_assign_value(rotation, 0.0f, ml_normalizeAngle_f(_gspropctrl_entrypoint_12(prop) - 180.0f), 0.0f);
        return TRUE;
    }
    return FALSE;
}
