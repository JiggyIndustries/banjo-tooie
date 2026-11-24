#include "gl/globaldata.h"

typedef void (*GlobalDataQuery)(s32 *, void **);
// TU-NOTE: .data is defined here in C. The tables hold pointers to functions of this file, and
// IDO's assembler schedules some of them differently unless the tables are in the same unit.
extern void func_800DABF0();
extern void func_800D21B0();

GlobalDataFunc D_80800230_glglobaldata[2] = {func_800DABF0, func_800D21B0};
GlobalDataQuery D_80800238_glglobaldata[2] = {0, 0};

void glglobaldata_entrypoint_0(void)
{
    s32 i;
    s32 offset;
    s32 size;
    u8* ptr;

    offset = 1;
    for (i = 0; i < 2; i++) {
        D_80800230_glglobaldata[i](&size, &ptr);
        offset += size;
    }
}

s32 glglobaldata_entrypoint_1(u8* buffer)
{
    return buffer[0] == 8;
}

void glglobaldata_entrypoint_2(u8* buffer)
{
    s32 i;
    s32 offset;
    s32 size;
    u8* ptr;

    offset = 1;
    for (i = 0; i < 2; i++) {
        D_80800230_glglobaldata[i](&size, &ptr);
        rare_memcpy(ptr, buffer + offset, size);
        offset += size;
    }
}

void func_80800124_glglobaldata(u8* buffer, s32* offset)
{
    buffer[*offset] = 8;
    *offset += 1;
}

void glglobaldata_entrypoint_3(u8* buffer)
{
    s32 i;
    s32 offset;
    s32 size;
    u8* ptr;

    glglobaldata_entrypoint_4(buffer);
    offset = 0;
    func_80800124_glglobaldata(buffer, &offset);
    for (i = 0; i < 2; i++) {
        D_80800230_glglobaldata[i](&size, &ptr);
        rare_memcpy(buffer + offset, ptr, size);
        offset += size;
    }
    _glcrc_entrypoint_0(buffer, 0x80);
}

void glglobaldata_entrypoint_4(u8* buffer)
{
    s32 i;

    for (i = 0; i < 0x80; i++) {
        buffer[i] = 0;
    }
}
