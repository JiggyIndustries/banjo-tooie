#include "core2/vpdefrag.h"

struct VpModule *func_800F9F90(Struct_800F9F90* arg0, Struct_800F9F90_Info* arg1)
{
    Struct_800F9F90_Entry* entry;
    Struct_800F9F90_Entry* end;

    entry = arg0->unk8;
    end = entry + arg1->unk2C;
    for (; entry < end; entry++)
    {
        if (entry->unk4 != NULL)
        {
            entry->unk4 = defrag(entry->unk4);
        }
    }
    return defrag(arg0);
}
