#include "gc/water.h"

void gcwater_entrypoint_0(void) {
    s32 found = FALSE;
    void* ptr;

    if ((ptr = mapModel_getModelBin(1)) != NULL) {
        if ((ptr = func_800B2720(ptr)) != NULL) {
            found = func_800AAD80(ptr);
        }
    }
    if (!found) {
        if ((ptr = mapModel_getModelBin(0)) != NULL) {
            if ((ptr = func_800B2720(ptr)) != NULL) {
                found = func_800AAD80(ptr);
            }
        }
    }
    flag_setValue(FLAG2_6B5_MAP_HAS_WATER, found ? TRUE : FALSE);
}
