#include "su/expressjoint.h"

// TU-NOTE: the overlay .data is defined here in C, values taken from the ROM.
// D_80801820 = D_80801818 + 0x8 and D_80801824 = D_80801818 + 0xC are linker
// symbols (undefined_syms.us.txt). The externs D_80801830 (s16[]) and D_80801838
// (s32[]) are declared as arrays over the objects defined below.
u32 D_80800A60_suexpressjoint[27] = {
    0x0, 0x0,        0x0,        0x0, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x408F0A3D, 0x3F7D70A4, 0x0, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x3FF851EC, 0x3F07AE14, 0x0, 0x0, 0x0, 0x3F333333, 0x3F6147AE, 0x3F800000};
u32 D_80800ACC_suexpressjoint[27] = {
    0x0, 0x0,        0x0,        0x0, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0xBF9D70A4, 0x3F000000, 0x0, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x3EC7AE14, 0x3F000000, 0x0, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000};
u32 D_80800B38_suexpressjoint[27] = {
    0x0, 0x0, 0x0,        0x0, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0,        0x0, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x3F47AE14, 0x0, 0x0, 0x0, 0x3F47AE14, 0x3F800000, 0x3F800000};
u32 D_80800BA4_suexpressjoint[6] = {0x2A010000, (u32) &D_80800A60_suexpressjoint,
                                    0x2B010000, (u32) &D_80800ACC_suexpressjoint,
                                    0x2C010000, (u32) &D_80800B38_suexpressjoint};
u32 D_80800BBC_suexpressjoint[3] = {0x64000000, 0x640000, 0x6400};
u32 D_80800BC8_suexpressjoint[36] = {
    0x0, 0x0, 0x0, 0x0,        0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0xC0700000, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0xC0B8F5C3, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x0,        0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000};
u32 D_80800C58_suexpressjoint[36] = {
    0x0, 0x0, 0x0, 0x0,        0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x41C8B852, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x4178A3D7, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0xC117D70A, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000};
u32 D_80800CE8_suexpressjoint[4] = {0x12010000, (u32) &D_80800BC8_suexpressjoint, 0x35000000,
                                    (u32) &D_80800C58_suexpressjoint};
u32 D_80800CF8_suexpressjoint[5] = {0x64000000, 0x640000, 0x6400, 0x64, 0x323200};
u32 D_80800D0C_suexpressjoint[18] = {
    0x0, 0x0, 0x0, 0x41F00000, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0xC1600000, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000};
u32 D_80800D54_suexpressjoint[2] = {0x2B000000, (u32) &D_80800D0C_suexpressjoint};
u32 D_80800D5C_suexpressjoint[3] = {0x64000000, 0x640000, 0x320000};
u32 D_80800D68_suexpressjoint[36] = {
    0x0, 0x0, 0x0, 0x40A00000, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0xC1700000, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x0,        0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x0,        0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000};
u32 D_80800DF8_suexpressjoint[36] = {
    0x0, 0x0, 0x0, 0xC0A00000, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x41F00000, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x0,        0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x0,        0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000};
u32 D_80800E88_suexpressjoint[36] = {
    0x0, 0x0, 0x0, 0x0,        0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x0,        0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x0,        0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0xC1F00000, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000};
u32 D_80800F18_suexpressjoint[6] = {0x2A010000, (u32) &D_80800D68_suexpressjoint,
                                    0x4A010000, (u32) &D_80800DF8_suexpressjoint,
                                    0x4F010000, (u32) &D_80800E88_suexpressjoint};
u32 D_80800F30_suexpressjoint[24] = {
    0x64000000, 0x320000,   0x640000,   0x6400, 0x32,       0x64,       0x0,        0x0,
    0x0,        0x41A00000, 0x0,        0x0,    0x40400000, 0x40400000, 0x40400000, 0x0,
    0x0,        0x0,        0xC1F00000, 0x0,    0x0,        0x40800000, 0x40800000, 0x40800000};
u32 D_80800F90_suexpressjoint[2] = {0x3010000, (u32) &D_80800E88_suexpressjoint};
u32 D_80800F98_suexpressjoint[2] = {0x64000000, 0x640000};
u32 D_80800FA0_suexpressjoint[4] = {0x2A010000, (u32) &D_80800D68_suexpressjoint, 0x4A010000,
                                    (u32) &D_80800DF8_suexpressjoint};
u32 D_80800FB0_suexpressjoint[3] = {0x64000000, 0x320000, 0x640000};
u32 D_80800FBC_suexpressjoint[18] = {
    0x0, 0x0, 0x0, 0xC1C347AE, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0xC11C7AE1, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000};
u32 D_80801004_suexpressjoint[18] = {
    0x0, 0x0, 0x0, 0x0,        0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0xC005C28F, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000};
u32 D_8080104C_suexpressjoint[18] = {
    0x0, 0x0, 0x0, 0xC1B80000, 0x0, 0x0, 0x3F19999A, 0x3F19999A, 0x3F19999A,
    0x0, 0x0, 0x0, 0xC17EB852, 0x0, 0x0, 0x3F19999A, 0x3F19999A, 0x3F19999A};
u32 D_80801094_suexpressjoint[6] = {0x52000000, (u32) &D_80800FBC_suexpressjoint,
                                    0x51010000, (u32) &D_80801004_suexpressjoint,
                                    0x53000000, (u32) &D_8080104C_suexpressjoint};
u32 D_808010AC_suexpressjoint[2] = {0x64000000, 0x640000};
u32 D_808010B4_suexpressjoint[9] = {0x0, 0x0,        0x0,        0x0,       0x0,
                                    0x0, 0x3F800000, 0x3F800000, 0x3F800000};
u32 D_808010D8_suexpressjoint[9] = {0x0, 0x0,        0x0,        0x0,       0x0,
                                    0x0, 0x3F800000, 0x3F800000, 0x3F800000};
u32 D_808010FC_suexpressjoint[4] = {0x12000000, (u32) &D_808010B4_suexpressjoint, 0x2A000000,
                                    (u32) &D_808010D8_suexpressjoint};
u32 D_8080110C_suexpressjoint[3] = {0x64000000, 0x64000000, 0x64000000};
u32 D_80801118_suexpressjoint[36] = {
    0x0, 0x0, 0x0, 0x0,        0x0, 0x0,        0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x40000000, 0x0, 0x40400000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x40000000, 0x0, 0xC0400000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x40800000, 0x0, 0x0,        0x3F800000, 0x3F800000, 0x3F800000};
u32 D_808011A8_suexpressjoint[2] = {0x12010000, (u32) &D_80801118_suexpressjoint};
u32 D_808011B0_suexpressjoint[5] = {0x1E000000, 0x640028, 0x506432, 0x3232, 0x32001E};
u32 D_808011C4_suexpressjoint[36] = {
    0x0, 0x0, 0x0, 0x0,        0x0, 0x0,        0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x40000000, 0x0, 0x40400000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x40000000, 0x0, 0xC0400000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x40800000, 0x0, 0x0,        0x3F800000, 0x3F800000, 0x3F800000};
u32 D_80801254_suexpressjoint[2] = {0x12010000, (u32) &D_808011C4_suexpressjoint};
u32 D_8080125C_suexpressjoint[3] = {0x32000000, 0x640032, 0x6432};
u32 D_80801268_suexpressjoint[36] = {
    0x0, 0x0, 0x0, 0x0,        0x0, 0x0,        0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x40000000, 0x0, 0x40400000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x40000000, 0x0, 0xC0400000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x40800000, 0x0, 0x0,        0x3F800000, 0x3F800000, 0x3F800000};
u32 D_808012F8_suexpressjoint[2] = {0x12010000, (u32) &D_80801268_suexpressjoint};
u32 D_80801300_suexpressjoint[3] = {0x32000000, 0x640032, 0x6432};
u32 D_8080130C_suexpressjoint[36] = {
    0x0, 0x0, 0x0, 0x0,        0x0, 0x0,        0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x40000000, 0x0, 0x40400000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x40000000, 0x0, 0xC0400000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x40800000, 0x0, 0x0,        0x3F800000, 0x3F800000, 0x3F800000};
u32 D_8080139C_suexpressjoint[36] = {
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000};
u32 D_8080142C_suexpressjoint[4] = {0x29010000, (u32) &D_8080130C_suexpressjoint, 0x2A000000,
                                    (u32) &D_8080139C_suexpressjoint};
u32 D_8080143C_suexpressjoint[3] = {0x64000000, 0x640032, 0x6432};
u32 D_80801448_suexpressjoint[36] = {
    0x0, 0x0, 0x0, 0x41200000, 0x0, 0x0,        0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x41A00000, 0x0, 0x40400000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x42200000, 0x0, 0xC0400000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x41F00000, 0x0, 0x0,        0x3F800000, 0x3F800000, 0x3F800000};
u32 D_808014D8_suexpressjoint[2] = {0x2A030000, (u32) &D_80801448_suexpressjoint};
u32 D_808014E0_suexpressjoint[3] = {0x32000000, 0x640032, 0x6432};
u32 D_808014EC_suexpressjoint[36] = {
    0x0, 0x0, 0x0, 0x0,        0x0, 0x0,        0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x40000000, 0x0, 0x40400000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x40000000, 0x0, 0xC0400000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x40800000, 0x0, 0x0,        0x3F800000, 0x3F800000, 0x3F800000};
u32 D_8080157C_suexpressjoint[2] = {0x12010000, (u32) &D_808014EC_suexpressjoint};
u32 D_80801584_suexpressjoint[3] = {0x32000000, 0x640032, 0x6432};
u32 D_80801590_suexpressjoint[36] = {
    0x0, 0x0, 0x0, 0x40A00000, 0x0, 0xC0400000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x41100000, 0x0, 0x40C00000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x41100000, 0x0, 0xC0C00000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x41200000, 0x0, 0x0,        0x3F800000, 0x3F800000, 0x3F800000};
u32 D_80801620_suexpressjoint[2] = {0x12010000, (u32) &D_80801590_suexpressjoint};
u32 D_80801628_suexpressjoint[3] = {0x64000000, 0x640000, 0x6400};
u32 D_80801634_suexpressjoint[36] = {
    0x0, 0x0, 0x0, 0x40A00000, 0x0, 0xC0400000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x41100000, 0x0, 0x40C00000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x41100000, 0x0, 0xC0C00000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x41200000, 0x0, 0x0,        0x3F800000, 0x3F800000, 0x3F800000};
u32 D_808016C4_suexpressjoint[2] = {0x12010000, (u32) &D_80801634_suexpressjoint};
u32 D_808016CC_suexpressjoint[4] = {0x64000000, 0x320000, 0x3200, 0x320000};
u32 D_808016DC_suexpressjoint[36] = {
    0x0, 0x0, 0x0, 0x40400000, 0x0, 0xC0000000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x40800000, 0x0, 0x40400000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x40800000, 0x0, 0xC0400000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x40A00000, 0x0, 0x0,        0x3F800000, 0x3F800000, 0x3F800000};
u32 D_8080176C_suexpressjoint[36] = {
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x3F800000, 0x3F800000, 0x3F800000};
u32 D_808017FC_suexpressjoint[4] = {0x12010000, (u32) &D_808016DC_suexpressjoint, 0x2A000000,
                                    (u32) &D_8080176C_suexpressjoint};
u32 D_8080180C_suexpressjoint[3] = {0x64000000, 0x640000, 0x6400};
ExpressJointInfo D_80801818_suexpressjoint[1] = {{D_80800F18_suexpressjoint, D_80800F30_suexpressjoint, 12, 0, 3, 4}};
static u32 D_80801818_suexpressjoint_rest[2] = {(u32) &D_80800F18_suexpressjoint,
                                                (u32) &D_80800F30_suexpressjoint};
s16 D_80801830_suexpressjoint[4] = {0xD, 0x3, 0x400, 0x0};
s32 D_80801838_suexpressjoint[82] = {(u32) &D_80800F18_suexpressjoint,
                                     (u32) &D_80800F30_suexpressjoint,
                                     0xE0003,
                                     0x4000000,
                                     (u32) &D_80800CE8_suexpressjoint,
                                     (u32) &D_80800CF8_suexpressjoint,
                                     0x100002,
                                     0x4000000,
                                     (u32) &D_80800CE8_suexpressjoint,
                                     (u32) &D_80800CF8_suexpressjoint,
                                     0x770002,
                                     0x4000000,
                                     (u32) &D_80800D54_suexpressjoint,
                                     (u32) &D_80800D5C_suexpressjoint,
                                     0x3A0101,
                                     0x2000000,
                                     (u32) &D_80800BA4_suexpressjoint,
                                     (u32) &D_80800BBC_suexpressjoint,
                                     0x420103,
                                     0x3000000,
                                     (u32) &D_80800FA0_suexpressjoint,
                                     (u32) &D_80800FB0_suexpressjoint,
                                     0x5B0002,
                                     0x3000000,
                                     (u32) &D_80800F90_suexpressjoint,
                                     (u32) &D_80800F98_suexpressjoint,
                                     0x5C0001,
                                     0x2000000,
                                     (u32) &D_80801094_suexpressjoint,
                                     (u32) &D_808010AC_suexpressjoint,
                                     0x750003,
                                     0x2000000,
                                     (u32) &D_80801094_suexpressjoint,
                                     (u32) &D_808010AC_suexpressjoint,
                                     0x760003,
                                     0x2000000,
                                     (u32) &D_808011A8_suexpressjoint,
                                     (u32) &D_808011B0_suexpressjoint,
                                     0x790001,
                                     0x4000000,
                                     (u32) &D_80801254_suexpressjoint,
                                     (u32) &D_8080125C_suexpressjoint,
                                     0x7A0001,
                                     0x4000000,
                                     (u32) &D_808012F8_suexpressjoint,
                                     (u32) &D_80801300_suexpressjoint,
                                     0x7E0001,
                                     0x4000000,
                                     (u32) &D_808010FC_suexpressjoint,
                                     (u32) &D_8080110C_suexpressjoint,
                                     0x7F0002,
                                     0x1000000,
                                     (u32) &D_8080142C_suexpressjoint,
                                     (u32) &D_8080143C_suexpressjoint,
                                     0x800002,
                                     0x4000000,
                                     (u32) &D_808010FC_suexpressjoint,
                                     (u32) &D_8080110C_suexpressjoint,
                                     0xAB0002,
                                     0x1000000,
                                     (u32) &D_808014D8_suexpressjoint,
                                     (u32) &D_808014E0_suexpressjoint,
                                     0x220001,
                                     0x4000000,
                                     (u32) &D_8080157C_suexpressjoint,
                                     (u32) &D_80801584_suexpressjoint,
                                     0xAE0001,
                                     0x4000000,
                                     (u32) &D_80801620_suexpressjoint,
                                     (u32) &D_80801628_suexpressjoint,
                                     0x400001,
                                     0x4000000,
                                     (u32) &D_808016C4_suexpressjoint,
                                     (u32) &D_808016CC_suexpressjoint,
                                     0x6F0001,
                                     0x4000000,
                                     (u32) &D_808017FC_suexpressjoint,
                                     (u32) &D_8080180C_suexpressjoint,
                                     0xAF0002,
                                     0x4000000,
                                     0x0,
                                     0x0};

s32 func_80800000_suexpressjoint(s32 id)
{
    s32 i;

    for (i = 0; i < 22; i++) {
        if (id == D_80801818_suexpressjoint[i].id) {
            return i;
        }
    }
    return -1;
}

s32 suexpressjoint_entrypoint_0(s16 id)
{
    s32 index;
    s32 count;

    index = func_80800000_suexpressjoint(id);
    if (index == -1) {
        return 0;
    }
    count = D_80801818_suexpressjoint[index].shapeCount;
    return count + 0x20;
}

void suexpressjoint_entrypoint_1(ExpressJoint* joint, s16 id)
{
    joint->id = id;
    joint->index = func_80800000_suexpressjoint(joint->id);
}

void suexpressjoint_entrypoint_2(ExpressJoint* joint, s16 id)
{
    u8* levels;
    s32 i;

    levels = joint->levels;
    suexpressjoint_entrypoint_1(joint, id);
    joint->amount = 0;
    for (i = 0; i < D_80801818_suexpressjoint[joint->index].shapeCount; i++) {
        *levels++ = D_80801818_suexpressjoint[joint->index].presets[D_80801818_suexpressjoint[joint->index].defaultPreset][i];
    }
}

void suexpressjoint_entrypoint_3(Actor* actor, ExpressJoint* joint, s32 arg2)
{
    f32 target[4];
    s32 preset;
    s32 pad;
    u8* levels;
    s32 i;
    f32 step;

    joint->total = 0.0f;
    levels = joint->levels;
    preset = D_80801818_suexpressjoint[joint->index].defaultPreset;
    if (arg2 && func_800D52F4() == joint->id) {
        preset = func_800D52A4() - 1;
        if (preset < 0) {
            preset = D_80801818_suexpressjoint[joint->index].defaultPreset;
        }
        if (func_800D5298()) {
            joint->timer = 0.05f;
        }
        if (joint->timer > 0.0f) {
            joint->timer -= time_getDelta();
        } else if (joint->timer < 0.0f) {
            preset = D_80801818_suexpressjoint[joint->index].defaultPreset;
            joint->timer = 0.0f;
        }
        step = (100 - joint->amount) * 0.2f;
        if (step < 2.0f) {
            step = 2.0f;
        }
        joint->amount = func_800F15F8(joint->amount, 100.0f, step);
    } else {
        joint->amount -= joint->amount * 0.2f;
    }
    for (i = 0; i < D_80801818_suexpressjoint[joint->index].shapeCount; i++) {
        target[i] = D_80801818_suexpressjoint[joint->index].presets[preset][i];
        *levels += (target[i] - *levels) * 0.15f;
        joint->weights[i] = *levels * 0.01f;
        joint->total += joint->weights[i];
        levels++;
    }
    if (joint->total != 0.0f) {
        for (i = 0; i < D_80801818_suexpressjoint[joint->index].shapeCount; i++) {
            joint->weights[i] /= joint->total;
        }
    }
}

void suexpressjoint_entrypoint_4(ExpressJoint* joint, Actor* actor)
{
    Unkfunc_800E0960_1* model;
    f32 amount;
    s32 j;
    f32 pos[3];
    f32 rot[3];
    f32 scale[3];
    s32 c;
    s32 k;

    amount = joint->amount * 0.01f;
    model = (Unkfunc_800E0960_1*)func_800AE6BC(func_801040A8(actor));
    for (j = 0; j < D_80801818_suexpressjoint[joint->index].boneCount; j++) {
        for (c = 0; c < 3; c++) {
            rot[c] = 0.0f;
            pos[c] = 0.0f;
            scale[c] = 0.0f;
            for (k = 0; k < D_80801818_suexpressjoint[joint->index].shapeCount; k++) {
                rot[c] += D_80801818_suexpressjoint[joint->index].bones[j].shapes[k][0][c] * joint->weights[k];
                pos[c] += D_80801818_suexpressjoint[joint->index].bones[j].shapes[k][1][c] * joint->weights[k];
                scale[c] += D_80801818_suexpressjoint[joint->index].bones[j].shapes[k][2][c] * joint->weights[k];
            }
        }
        if (D_80801818_suexpressjoint[joint->index].bones[j].flags & 1) {
            func_800E0AFC(model, D_80801818_suexpressjoint[joint->index].bones[j].id, amount, pos[0], pos[1], pos[2]);
        } else {
            func_800E0AFC(model, D_80801818_suexpressjoint[joint->index].bones[j].id, -amount, pos[0], pos[1], pos[2]);
        }
        if (D_80801818_suexpressjoint[joint->index].bones[j].flags & 2) {
            func_800E0C20(model, D_80801818_suexpressjoint[joint->index].bones[j].id, amount, rot[0], rot[1], rot[2]);
        } else {
            func_800E0C20(model, D_80801818_suexpressjoint[joint->index].bones[j].id, -amount, rot[0], rot[1], rot[2]);
        }
        if (D_80801818_suexpressjoint[joint->index].bones[j].flags & 4) {
            func_800E0B8C(model, D_80801818_suexpressjoint[joint->index].bones[j].id, amount, scale[0], scale[1], scale[2]);
        } else {
            func_800E0B8C(model, D_80801818_suexpressjoint[joint->index].bones[j].id, -amount, scale[0], scale[1], scale[2]);
        }
    }
}
