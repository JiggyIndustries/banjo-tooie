#include "gz/trace.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ struct Overlay* unk4;
    /* 0x08 */ u8* unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ void* unk18;
    /* 0x1C */ char* unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34;
} TraceOverlay;

extern Syscall overlay_syscalls[];
extern s32 overlay_syscalls_end;

void func_808003D0_gztrace(struct Overlay* ovl);

TraceOverlay B_80800A70_gztrace;
char B_80800AA8_gztrace[0x108];
// TU-NOTE: the .data of this overlay is defined here in C; the values come from the ROM.
u32 D_80800A30_gztrace[16] = {
    0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D,
    0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D000000};

s32 func_80800000_gztrace(u32 addr)
{
    if (addr < 0x80000000 || addr > 0x80800000 || (addr & 3)) {
        return FALSE;
    }
    return TRUE;
}

void func_80800038_gztrace(char* dst, char* src)
{
    while ((*dst++ = *src++) != '\0') {
    }
}

void func_80800068_gztrace(char* dst, char* src)
{
    char* p = dst;

    while (*p++) {
    }
    p--;
    while ((*p++ = *src++) != '\0') {
    }
}

s32 func_808000B8_gztrace(char* str)
{
    s32 len;

    len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

void func_808000E8_gztrace(char* dst, char* src, s32 n, char c, s32 m)
{
    s32 i;
    s32 j;
    s32 len;
    s32 total;

    len = func_808000B8_gztrace(src);
    total = n + m + 1;
    if (len <= total) {
        func_80800038_gztrace(dst, src);
        for (i = len; i < total; i++) {
            dst[i] = ' ';
        }
    } else {
        for (i = 0; i < n; i++) {
            dst[i] = src[i];
        }
        dst[i++] = c;
        j = len - m;
        while (i < total) {
            dst[i++] = src[j++];
        }
    }
    dst[total] = '\0';
}

char* func_80800290_gztrace(u32 val, s32 n, char* dst)
{
    s32 i;
    char* out;
    u8* bytes;

    out = dst;
    bytes = (u8*)&val;
    for (i = 4 - n; i < 4; i++) {
        *out = (bytes[i] >> 4) + '0';
        if (*out > '9') {
            *out += 0x27;
        }
        out++;
        *out = (bytes[i] & 0xF) + '0';
        if (*out > '9') {
            *out += 0x27;
        }
        out++;
    }
    return out;
}

// Fills B_80800A70_gztrace with the section pointers of a trace header.
void func_808003D0_gztrace(struct Overlay* ovl)
{
    // Matching: the temporary index variable and the always-true empty if below are needed.
    int block_index;
    B_80800A70_gztrace.unk0 = (s16)ovl->fields.overlay_index;
    B_80800A70_gztrace.unkC = (s16)ovl->header.num_entrypoints;
    B_80800A70_gztrace.unk4 = ovl;
    B_80800A70_gztrace.unk18 = &ovl->fields.text_start;
    B_80800A70_gztrace.unk8 = ovl->data;
    B_80800A70_gztrace.unk1C = (char*)ovl->data + ((s16)ovl->header.num_entrypoints * 4);
    B_80800A70_gztrace.unk10 = (((u32)B_80800A70_gztrace.unk1C + ovl->header.name_length) + 3) & ~3U;
    B_80800A70_gztrace.unk14 = B_80800A70_gztrace.unk10 + ((s16)ovl->header.num_relocs * 2);
    B_80800A70_gztrace.unk14 += 3;
    B_80800A70_gztrace.unk14 = (u32)B_80800A70_gztrace.unk14 & ~3U;
    block_index = 0;
    (&B_80800A70_gztrace.unk20)[block_index] = B_80800A70_gztrace.unk14 + ((s16)ovl->header.unkC * 4);
    B_80800A70_gztrace.unk20 += 15;
    B_80800A70_gztrace.unk20 = (u32)B_80800A70_gztrace.unk20 & ~15U;
    if ((ovl && ovl) != 0) {
    }
    B_80800A70_gztrace.unk24 = B_80800A70_gztrace.unk20 + ((s16)ovl->header.text_size * 16);
    B_80800A70_gztrace.unk28 = B_80800A70_gztrace.unk24 + ((s16)ovl->header.rodata_size * 16);
    B_80800A70_gztrace.unk2C = B_80800A70_gztrace.unk28 + ((s16)ovl->header.data_size * 16);
    B_80800A70_gztrace.unk30 = B_80800A70_gztrace.unk2C + (ovl->header.bss_size * 16);
}

s32 func_808004B0_gztrace(u32** sp, u32** pc, s32* target, s32* callsite, u32* ra)
{
    u32* inst;
    s32 done;
    u32 op;
    u32* stack;

    stack = *sp;
    inst = *pc;
    *callsite = (s32)*pc - 8;
    done = FALSE;
    do {
        op = *inst++;
        switch (op >> 16) {
            case 0x8FBF:
                ra = *(u32**)((s32)stack + (s16)op);
                break;
            case 0x27BD:
                stack += (s16)op >> 2;
                break;
            case 0x3E0:
                done = TRUE;
                break;
        }
    } while (!done);
    op = *inst;
    if ((op >> 16) == 0x27BD) {
        stack += (s16)op >> 2;
    }
    *pc = ra;
    *sp = stack;
    if (ra != NULL) {
        op = ra[-2];
        switch (op >> 26) {
            case 3:
                *target = ((op - 0x0C000000) << 2) + 0x80000000;
                return TRUE;
            case 0:
                if ((op & 0x3F) == 9) {
                    *target = 0;
                    return TRUE;
                }
                break;
            default:
                return FALSE;
        }
    }
    return FALSE;
}

void func_808005C4_gztrace(u32* pc, u32* sp, u32* ra, s32 mode, s32 quiet)
{
    s32 target;
    s32 callsite;
    s32 i;
    s32 func;
    s32 site;
    struct Overlay* ovl;

    i = 0;
    for (; i < 16 && func_808004B0_gztrace(&sp, &pc, &target, &callsite, ra); i++) {
        func = target;
        site = callsite;
        ovl = func_80081AA4((Syscall*)((target != 0) ? target : callsite));
        if (ovl != NULL) {
            func_808003D0_gztrace(ovl);
            func_808000E8_gztrace(B_80800AA8_gztrace, B_80800A70_gztrace.unk1C, 13, '~', 2);
            if (mode == 0) {
                if (func != 0 && (func < (s32)overlay_syscalls || func > (s32)&overlay_syscalls_end)) {
                    func -= B_80800A70_gztrace.unk20;
                }
                site -= B_80800A70_gztrace.unk20;
            }
        } else {
            func_808000E8_gztrace(B_80800AA8_gztrace, "core", 13, '~', 2);
        }
        switch (mode) {
            case 0:
                func_80800068_gztrace(B_80800AA8_gztrace, " (********,********) ");
                func_80800290_gztrace(sp[0], 4, &B_80800AA8_gztrace[0x12]);
                func_80800290_gztrace(sp[1], 4, &B_80800AA8_gztrace[0x1B]);
                break;
            case 1:
                func_80800068_gztrace(B_80800AA8_gztrace, " SP: ********    PC: ");
                func_80800290_gztrace((u32)sp, 4, &B_80800AA8_gztrace[0x15]);
                break;
        }
        if (target != 0) {
            func_80800290_gztrace(func, 4, &B_80800AA8_gztrace[0x25]);
        } else {
            func_80800068_gztrace(&B_80800AA8_gztrace[0x25], " (*f)() ");
        }
        func_80800068_gztrace(&B_80800AA8_gztrace[0x2D], "-********");
        func_80800290_gztrace(site, 4, &B_80800AA8_gztrace[0x2E]);
        B_80800AA8_gztrace[0x36] = '\0';
        if (!quiet) {
            func_8001D37C("%s\n", B_80800AA8_gztrace);
        }
    }
}

void gztrace_entrypoint_0(void) {
}

void gztrace_entrypoint_1(OSThread* thread, s32 depth, s32 mode, s32 quiet)
{
    u32* ra;
    u32* pc;
    u32* sp;
    s32 target;
    s32 callsite;

    pc = (u32*)thread->context.pc;
    sp = (u32*)(u32)thread->context.sp;
    ra = (u32*)(u32)thread->context.ra;
    func_8001D37C("Stack trace: %s\n\nSP = %08X, PC = %08X, RA = %08X\n\n", (mode == 0) ? "Work-Station" : "N64", sp, pc, ra);
    if (!func_80800000_gztrace((u32)pc)) {
        pc = ra;
        ra = NULL;
        if (!func_80800000_gztrace((u32)pc)) {
            func_8001D37C("Unable to trace, invalid PC,RA!\n");
            return;
        }
    }
    while (depth--) {
        func_808004B0_gztrace(&sp, &pc, &target, &callsite, ra);
        ra = NULL;
    }
    func_808005C4_gztrace(pc, sp, ra, mode, quiet);
}
