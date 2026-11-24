#include "gz/reg.h"

typedef struct {
    /* 0x00 */ u32 mask;
    /* 0x04 */ u32 value;
    /* 0x08 */ char* name;
} RegEntry;

typedef struct {
    u32 mask;
    u32 value;
    char *name;
} RegisterBitName;

// TU-NOTE: the overlay data is defined here in C; IDO places the string literals in .rodata where the original has them.
// Bit-name tables: {mask, value, name}, terminated by a zero mask.
// RDP DPC_STATUS bit names
RegisterBitName D_80800EA0_gzreg[12] = {
    0x1,   0x1,   "DPC_STATUS_XBUS_DMEM_DMA", 0x2,   0x2,   "DPC_STATUS_FREEZE",
    0x4,   0x4,   "DPC_STATUS_FLUSH",         0x8,   0x8,   "DPC_STATUS_START_GCLK",
    0x10,  0x10,  "DPC_STATUS_TMEM_BUSY",     0x20,  0x20,  "DPC_STATUS_PIPE_BUSY",
    0x40,  0x40,  "DPC_STATUS_CMD_BUSY",      0x80,  0x80,  "DPC_STATUS_CBUF_READY",
    0x100, 0x100, "DPC_STATUS_DMA_BUSY",      0x200, 0x200, "DPC_STATUS_END_VALID",
    0x400, 0x400, "DPC_STATUS_START_VALID",   0x0,   0x0,   ""};
// RSP SP_STATUS bit names
RegisterBitName D_80800F30_gzreg[16] = {
    0x1,    0x1,    "SP_STATUS_HALT",       0x2,    0x2,    "SP_STATUS_BROKE",
    0x4,    0x4,    "SP_STATUS_DMA_BUSY",   0x8,    0x8,    "SP_STATUS_DMA_FULL",
    0x10,   0x10,   "SP_STATUS_IO_FULL",    0x20,   0x20,   "SP_STATUS_SSTEP",
    0x40,   0x40,   "SP_STATUS_INTR_BREAK", 0x80,   0x80,   "SP_STATUS_YIELD",
    0x100,  0x100,  "SP_STATUS_YIELDED",    0x200,  0x200,  "SP_STATUS_TASKDONE",
    0x400,  0x400,  "SP_STATUS_SIG3",       0x800,  0x800,  "SP_STATUS_SIG4",
    0x1000, 0x1000, "SP_STATUS_SIG5",       0x2000, 0x2000, "SP_STATUS_SIG6",
    0x4000, 0x4000, "SP_STATUS_SIG7",       0x0,    0x0,    ""};
// Cause bit names
u32 D_80800FF0_gzreg[84] = {
    0x80000000, 0x80000000, (u32) "BD",
    0x8000,     0x8000,     (u32) "IP8",
    0x4000,     0x4000,     (u32) "IP7",
    0x2000,     0x2000,     (u32) "IP6",
    0x1000,     0x1000,     (u32) "IP5",
    0x800,      0x800,      (u32) "IP4",
    0x400,      0x400,      (u32) "IP3",
    0x200,      0x200,      (u32) "IP2",
    0x100,      0x100,      (u32) "IP1",
    0x7C,       0x0,        (u32) "Interrupt",
    0x7C,       0x4,        (u32) "TLB modification exception",
    0x7C,       0x8,        (u32) "TLB exception on load or instruction fetch",
    0x7C,       0xC,        (u32) "TLB exception on store",
    0x7C,       0x10,       (u32) "Address error on load or instruction fetch",
    0x7C,       0x14,       (u32) "Address error on store",
    0x7C,       0x18,       (u32) "Bus error exception on instruction fetch",
    0x7C,       0x1C,       (u32) "Bus error exception on data reference",
    0x7C,       0x20,       (u32) "System call exception",
    0x7C,       0x24,       (u32) "Breakpoint exception",
    0x7C,       0x28,       (u32) "Reserved instruction exception",
    0x7C,       0x2C,       (u32) "Coprocessor unusable exception",
    0x7C,       0x30,       (u32) "Arithmetic overflow exception",
    0x7C,       0x34,       (u32) "Trap exception",
    0x7C,       0x38,       (u32) "Virtual coherency exception on intruction fetch",
    0x7C,       0x3C,       (u32) "Floating point exception (see fpcsr)",
    0x7C,       0x5C,       (u32) "Watchpoint exception",
    0x7C,       0x7C,       (u32) "Virtual coherency exception on data reference",
    0x0,        0x0,        (u32) ""};
// SR bit names
u32 D_80801140_gzreg[93] = {
    0x80000000,  0x80000000,  (u32) "CU3", 0x40000000,  0x40000000,  (u32) "CU2", 0x20000000,
    0x20000000,  (u32) "CU1", 0x10000000,  0x10000000,  (u32) "CU0", 0x8000000,   0x8000000,
    (u32) "RP",  0x4000000,   0x4000000,   (u32) "FR",  0x2000000,   0x2000000,   (u32) "RE",
    0x400000,    0x400000,    (u32) "BEV", 0x200000,    0x200000,    (u32) "TS",  0x100000,
    0x100000,    (u32) "SR",  0x40000,     0x40000,     (u32) "CH",  0x20000,     0x20000,
    (u32) "CE",  0x10000,     0x10000,     (u32) "DE",  0x8000,      0x8000,      (u32) "IM8",
    0x4000,      0x4000,      (u32) "IM7", 0x2000,      0x2000,      (u32) "IM6", 0x1000,
    0x1000,      (u32) "IM5", 0x800,       0x800,       (u32) "IM4", 0x400,       0x400,
    (u32) "IM3", 0x200,       0x200,       (u32) "IM2", 0x100,       0x100,       (u32) "IM1",
    0x80,        0x80,        (u32) "KX",  0x40,        0x40,        (u32) "SX",  0x20,
    0x20,        (u32) "UX",  0x18,        0x10,        (u32) "USR", 0x18,        0x8,
    (u32) "SUP", 0x18,        0x0,         (u32) "KER", 0x4,         0x4,         (u32) "ERL",
    0x2,         0x2,         (u32) "EXL", 0x1,         0x1,         (u32) "IE",  0x0,
    0x0,         (u32) ""};
// FPCSR bit names
u32 D_808012B4_gzreg[71] = {0x1000000, 0x1000000, (u32) "FS",
                            0x800000,  0x800000,  (u32) "C",
                            0x20000,   0x20000,   (u32) "Unimplemented operation",
                            0x10000,   0x10000,   (u32) "Invalid operation",
                            0x8000,    0x8000,    (u32) "Division by zero",
                            0x4000,    0x4000,    (u32) "Overflow",
                            0x2000,    0x2000,    (u32) "Underflow",
                            0x1000,    0x1000,    (u32) "Inexact operation",
                            0x800,     0x800,     (u32) "EV",
                            0x400,     0x400,     (u32) "EZ",
                            0x200,     0x200,     (u32) "EO",
                            0x100,     0x100,     (u32) "EU",
                            0x80,      0x80,      (u32) "EI",
                            0x40,      0x40,      (u32) "FV",
                            0x20,      0x20,      (u32) "FZ",
                            0x10,      0x10,      (u32) "FO",
                            0x8,       0x8,       (u32) "FU",
                            0x4,       0x4,       (u32) "FI",
                            0x3,       0x0,       (u32) "RN",
                            0x3,       0x1,       (u32) "RZ",
                            0x3,       0x2,       (u32) "RP",
                            0x3,       0x3,       (u32) "RM",
                            0x0,       0x0,       (u32) "",
                            0x0,       0x0};

void func_80800000_gzreg(u32 val, char* name, RegEntry* entry)
{
    s32 first;

    first = TRUE;
    func_8001D37C("%s: x%08X ", name, val);
    func_8001D37C("<");
    while (entry->mask != 0) {
        if ((entry->mask & val) == entry->value) {
            if (first) {
                first = FALSE;
            } else {
                func_8001D37C(",");
            }
            func_8001D37C("%s", entry->name);
        }
        entry++;
    }
    func_8001D37C(">\n");
}

void func_808000CC_gzreg(char* buf, f32 val)
{
    switch (func_800F21C4(val)) {
        case 0:
            sprintf(buf, "S.NaN");
            break;
        case 1:
            sprintf(buf, "Q.NaN");
            break;
        case 2:
            sprintf(buf, "+ve INF");
            break;
        case 3:
            sprintf(buf, "-ve INF");
            break;
        case 4:
        case 5:
        case 8:
        case 9:
            sprintf(buf, "%.6e", val);
            break;
        case 6:
        case 7:
            sprintf(buf, "%d", *(s32*)&val);
            break;
    }
}

void gzreg_entrypoint_0(OSThread* thread)
{
    __OSThreadContext* ctx = &thread->context;
    s32 pad;
    char buf0[16];
    char buf1[16];
    char buf2[16];

    func_8001D37C("pc:x%08X\n", thread->context.pc);
    func_80800000_gzreg(ctx->cause, "cause", D_80800FF0_gzreg);
    func_8001D37C("\n");
    func_8001D37C("at:x%08X v0:x%08X v1:x%08X a0:x%08X\n", (u32)ctx->at, (u32)ctx->v0, (u32)ctx->v1, (u32)ctx->a0);
    func_8001D37C("a1:x%08X a2:x%08X a3:x%08X t0:x%08X\n", (u32)ctx->a1, (u32)ctx->a2, (u32)ctx->a3, (u32)ctx->t0);
    func_8001D37C("t1:x%08X t2:x%08X t3:x%08X t4:x%08X\n", (u32)ctx->t1, (u32)ctx->t2, (u32)ctx->t3, (u32)ctx->t4);
    func_8001D37C("t5:x%08X t6:x%08X t7:x%08X s0:x%08X\n", (u32)ctx->t5, (u32)ctx->t6, (u32)ctx->t7, (u32)ctx->s0);
    func_8001D37C("s1:x%08X s2:x%08X s3:x%08X s4:x%08X\n", (u32)ctx->s1, (u32)ctx->s2, (u32)ctx->s3, (u32)ctx->s4);
    func_8001D37C("s5:x%08X s6:x%08X s7:x%08X t8:x%08X\n", (u32)ctx->s5, (u32)ctx->s6, (u32)ctx->s7, (u32)ctx->t8);
    func_8001D37C("t9:x%08X gp:x%08X sp:x%08X s8:x%08X\n", (u32)ctx->t9, (u32)ctx->gp, (u32)ctx->sp, (u32)ctx->s8);
    func_8001D37C("ra:x%08X %s          badvaddr:x%08X\n", (u32)ctx->ra, "          ", ctx->badvaddr);
    func_8001D37C("\n");
    func_80800000_gzreg(ctx->fpcsr, "fpcsr", D_808012B4_gzreg);
    func_8001D37C("\n");
    func_808000CC_gzreg(buf0, ctx->fp0.f.f_even);
    func_808000CC_gzreg(buf1, ctx->fp2.f.f_even);
    func_808000CC_gzreg(buf2, ctx->fp4.f.f_even);
    func_8001D37C("f0  %-13s f2  %-13s f4  %-13s\n", buf0, buf1, buf2);
    func_808000CC_gzreg(buf0, ctx->fp6.f.f_even);
    func_808000CC_gzreg(buf1, ctx->fp8.f.f_even);
    func_808000CC_gzreg(buf2, ctx->fp10.f.f_even);
    func_8001D37C("f6  %-13s f8  %-13s f10 %-13s\n", buf0, buf1, buf2);
    func_808000CC_gzreg(buf0, ctx->fp12.f.f_even);
    func_808000CC_gzreg(buf1, ctx->fp14.f.f_even);
    func_808000CC_gzreg(buf2, ctx->fp16.f.f_even);
    func_8001D37C("f12 %-13s f14 %-13s f16 %-13s\n", buf0, buf1, buf2);
    func_808000CC_gzreg(buf0, ctx->fp18.f.f_even);
    func_808000CC_gzreg(buf1, ctx->fp20.f.f_even);
    func_808000CC_gzreg(buf2, ctx->fp22.f.f_even);
    func_8001D37C("f18 %-13s f20 %-13s f22 %-13s\n", buf0, buf1, buf2);
    func_808000CC_gzreg(buf0, ctx->fp24.f.f_even);
    func_808000CC_gzreg(buf1, ctx->fp26.f.f_even);
    func_808000CC_gzreg(buf2, ctx->fp28.f.f_even);
    func_8001D37C("f24 %-13s f26 %-13s f28 %-13s\n", buf0, buf1, buf2);
    func_808000CC_gzreg(buf0, ctx->fp30.f.f_even);
    func_8001D37C("f30 %-13s\n", buf0);
    func_8001D37C("\n");
    func_80800000_gzreg(ctx->sr, "sr", D_80801140_gzreg);
}

void gzreg_entrypoint_1(void)
{
    func_8001D37C("RDP current = 0x%08X   (0x%016llx) \n", IO_READ(DPC_CURRENT_REG) + K0BASE, *(u64*)(IO_READ(DPC_CURRENT_REG) + K0BASE));
    func_8001D37C("RDP start   = 0x%08X   (0x%016llx) \n", IO_READ(DPC_START_REG) + K0BASE, *(u64*)(IO_READ(DPC_START_REG) + K0BASE));
    func_8001D37C("RDP end     = 0x%08X   (0x%016llx) \n", IO_READ(DPC_END_REG) + K0BASE, *(u64*)(IO_READ(DPC_END_REG) + K0BASE));
    func_80800000_gzreg(IO_READ(DPC_STATUS_REG), "\nRDP status:", D_80800EA0_gzreg);
    func_80800000_gzreg(IO_READ(SP_STATUS_REG), "\nRSP status:", D_80800F30_gzreg);
    func_8001D37C("\nFree memory was %d bytes.\n", heap_bytes_free());
}

u32 gzreg_entrypoint_2(OSThread* thread)
{
    return thread->context.pc;
}
