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

void __gztrace_readOverlay(struct Overlay* ovl);

TraceOverlay B_80800A70_gztrace;
char B_80800AA8_gztrace[0x108];
char D_80800A30_gztrace[64] = "-------------------------------------------------------------";

// func_80800000_gztrace
s32 __gztrace_isValidAddress(u32 addr)
{
    if (addr < 0x80000000 || addr > 0x80800000 || (addr & 3)) {
        return FALSE;
    }
    return TRUE;
}

// func_80800038_gztrace
void __gztrace_strcpy(char* dst, char* src)
{
    while ((*dst++ = *src++) != '\0') {
    }
}

// func_80800068_gztrace
void __gztrace_strcat(char* dst, char* src)
{
    char* p = dst;

    while (*p++) {
    }
    p--;
    while ((*p++ = *src++) != '\0') {
    }
}

// func_808000B8_gztrace
s32 __gztrace_strlen(char* str)
{
    s32 len;

    len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

// Copies src into dst at a width of n + m + 1: padded with spaces, or its first n and last m characters
// around c.
// func_808000E8_gztrace
void __gztrace_fitString(char* dst, char* src, s32 n, char c, s32 m)
{
    s32 i;
    s32 j;
    s32 len;
    s32 total;

    len = __gztrace_strlen(src);
    total = n + m + 1;
    if (len <= total) {
        __gztrace_strcpy(dst, src);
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

// Writes the last n bytes of val as lowercase hex at dst; returns the end.
// func_80800290_gztrace
char* __gztrace_writeHex(u32 val, s32 n, char* dst)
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
// func_808003D0_gztrace
void __gztrace_readOverlay(struct Overlay* ovl)
{
    // Matching: the always-true empty if below is needed.
    B_80800A70_gztrace.unk0 = (s16)ovl->fields.overlay_index;
    B_80800A70_gztrace.unkC = (s16)ovl->header.num_entrypoints;
    B_80800A70_gztrace.unk4 = ovl;
    B_80800A70_gztrace.unk18 = &ovl->fields.text_start;
    B_80800A70_gztrace.unk8 = ovl->data;
    B_80800A70_gztrace.unk1C = (char*)ovl->data + ((s16)ovl->header.num_entrypoints * 4);
    B_80800A70_gztrace.unk10 = (((u32)B_80800A70_gztrace.unk1C + ovl->header.name_length) + 3) & ~3U;
    B_80800A70_gztrace.unk14 = B_80800A70_gztrace.unk10 + ((s16)ovl->header.num_relocs * 2);
    B_80800A70_gztrace.unk14 += 3;
    B_80800A70_gztrace.unk14 = B_80800A70_gztrace.unk14 & ~3U;
    (&B_80800A70_gztrace.unk20)[0] = B_80800A70_gztrace.unk14 + ((s16)ovl->header.unkC * 4);
    B_80800A70_gztrace.unk20 += 15;
    B_80800A70_gztrace.unk20 = B_80800A70_gztrace.unk20 & ~15U;
    if ((ovl && ovl) != 0) {
    }
    B_80800A70_gztrace.unk24 = B_80800A70_gztrace.unk20 + ((s16)ovl->header.text_size * 16);
    B_80800A70_gztrace.unk28 = B_80800A70_gztrace.unk24 + ((s16)ovl->header.rodata_size * 16);
    B_80800A70_gztrace.unk2C = B_80800A70_gztrace.unk28 + ((s16)ovl->header.data_size * 16);
    B_80800A70_gztrace.unk30 = B_80800A70_gztrace.unk2C + (ovl->header.bss_size * 16);
}

// Steps one frame up: reads the function's ra restore and stack adjust up to its jr ra, then decodes the
// call at ra - 8 (a jal gives its target, a jalr 0). FALSE when neither.
// func_808004B0_gztrace
s32 __gztrace_unwind(u32** sp, u32** pc, s32* target, s32* callsite, u32* ra)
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
                ra = *(u32**)((u8 *) stack + (s16)op);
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

// func_808005C4_gztrace
void __gztrace_printFrames(u32* pc, u32* sp, u32* ra, s32 mode, s32 quiet)
{
    s32 target;
    s32 callsite;
    s32 i;
    s32 func;
    s32 site;
    struct Overlay* ovl;

    i = 0;
    for (; i < 16 && __gztrace_unwind(&sp, &pc, &target, &callsite, ra); i++) {
        func = target;
        site = callsite;
        ovl = func_80081AA4((Syscall*)((target != 0) ? target : callsite));
        if (ovl != NULL) {
            __gztrace_readOverlay(ovl);
            __gztrace_fitString(B_80800AA8_gztrace, B_80800A70_gztrace.unk1C, 13, '~', 2);
            if (mode == 0) {
                if (func != 0 && (func < (s32)overlay_syscalls || func > (s32)&overlay_syscalls_end)) {
                    func -= B_80800A70_gztrace.unk20;
                }
                site -= B_80800A70_gztrace.unk20;
            }
        } else {
            __gztrace_fitString(B_80800AA8_gztrace, "core", 13, '~', 2);
        }
        switch (mode) {
            case 0:
                __gztrace_strcat(B_80800AA8_gztrace, " (********,********) ");
                __gztrace_writeHex(sp[0], 4, &B_80800AA8_gztrace[0x12]);
                __gztrace_writeHex(sp[1], 4, &B_80800AA8_gztrace[0x1B]);
                break;
            case 1:
                __gztrace_strcat(B_80800AA8_gztrace, " SP: ********    PC: ");
                __gztrace_writeHex((u32)sp, 4, &B_80800AA8_gztrace[0x15]);
                break;
        }
        if (target != 0) {
            __gztrace_writeHex(func, 4, &B_80800AA8_gztrace[0x25]);
        } else {
            __gztrace_strcat(&B_80800AA8_gztrace[0x25], " (*f)() ");
        }
        __gztrace_strcat(&B_80800AA8_gztrace[0x2D], "-********");
        __gztrace_writeHex(site, 4, &B_80800AA8_gztrace[0x2E]);
        B_80800AA8_gztrace[0x36] = '\0';
        if (!quiet) {
            console_printf("%s\n", B_80800AA8_gztrace);
        }
    }
}

void gztrace_entrypoint_0(void) {
}

// Prints up to 16 frames of the thread's call stack, skipping depth first. Mode 0 gives overlay offsets and two
// stack words a frame, mode 1 absolute addresses and the SP.
void gztrace_entrypoint_1(OSThread *thread, s32 depth, s32 mode, s32 quiet)
{
    u32* ra;
    u32* pc;
    u32* sp;
    s32 target;
    s32 callsite;

    pc = (u32*)thread->context.pc;
    sp = (u32*)(u32)thread->context.sp;
    ra = (u32*)(u32)thread->context.ra;
    console_printf("Stack trace: %s\n\nSP = %08X, PC = %08X, RA = %08X\n\n", (mode == 0) ? "Work-Station" : "N64", sp, pc, ra);
    if (!__gztrace_isValidAddress((u32)pc)) {
        pc = ra;
        ra = NULL;
        if (!__gztrace_isValidAddress((u32)pc)) {
            console_printf("Unable to trace, invalid PC,RA!\n");
            return;
        }
    }
    while (depth--) {
        __gztrace_unwind(&sp, &pc, &target, &callsite, ra);
        ra = NULL;
    }
    __gztrace_printFrames(pc, sp, ra, mode, quiet);
}
