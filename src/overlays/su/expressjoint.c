#include "su/expressjoint.h"

f32 D_80800A60_suexpressjoint[3][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 4.47f, 0.99f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 1.94f, 0.53f}, {0.0f, 0.0f, 0.0f}, {0.7f, 0.88f, 1.0f}}};
f32 D_80800ACC_suexpressjoint[3][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, -1.23f, 0.5f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.39f, 0.5f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
f32 D_80800B38_suexpressjoint[3][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.78f}, {0.0f, 0.0f, 0.0f}, {0.78f, 1.0f, 1.0f}}};
ExpressJointBone D_80800BA4_suexpressjoint[3] = {
    {42, 1, D_80800A60_suexpressjoint},
    {43, 1, D_80800ACC_suexpressjoint},
    {44, 1, D_80800B38_suexpressjoint}};
u8 D_80800BBC_suexpressjoint[3][4] = {{100, 0, 0, 0}, {0, 100, 0, 0}, {0, 0, 100, 0}};
f32 D_80800BC8_suexpressjoint[4][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {-3.75f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {-5.78f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
f32 D_80800C58_suexpressjoint[4][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {25.09f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {15.54f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {-9.49f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
ExpressJointBone D_80800CE8_suexpressjoint[2] = {
    {18, 1, D_80800BC8_suexpressjoint},
    {53, 0, D_80800C58_suexpressjoint}};
u8 D_80800CF8_suexpressjoint[5][4] = {
    {100, 0, 0, 0}, {0, 100, 0, 0}, {0, 0, 100, 0}, {0, 0, 0, 100}, {0, 50, 50, 0}};
f32 D_80800D0C_suexpressjoint[2][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {30.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {-14.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
ExpressJointBone D_80800D54_suexpressjoint[1] = {{43, 0, D_80800D0C_suexpressjoint}};
u8 D_80800D5C_suexpressjoint[3][4] = {{100, 0, 0, 0}, {0, 100, 0, 0}, {0, 50, 0, 0}};
f32 D_80800D68_suexpressjoint[4][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {5.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {-15.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
f32 D_80800DF8_suexpressjoint[4][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {-5.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {30.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
f32 D_80800E88_suexpressjoint[4][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {-30.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
ExpressJointBone D_80800F18_suexpressjoint[3] = {
    {42, 1, D_80800D68_suexpressjoint},
    {74, 1, D_80800DF8_suexpressjoint},
    {79, 1, D_80800E88_suexpressjoint}};
u8 D_80800F30_suexpressjoint[6][4] = {
    {100, 0, 0, 0}, {0, 50, 0, 0}, {0, 100, 0, 0}, {0, 0, 100, 0}, {0, 0, 0, 50}, {0, 0, 0, 100}};
f32 D_80800F48_suexpressjoint[2][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {20.0f, 0.0f, 0.0f}, {3.0f, 3.0f, 3.0f}},
    {{0.0f, 0.0f, 0.0f}, {-30.0f, 0.0f, 0.0f}, {4.0f, 4.0f, 4.0f}}};
ExpressJointBone D_80800F90_suexpressjoint[1] = {{3, 1, D_80800E88_suexpressjoint}};
u8 D_80800F98_suexpressjoint[2][4] = {{100, 0, 0, 0}, {0, 100, 0, 0}};
ExpressJointBone D_80800FA0_suexpressjoint[2] = {
    {42, 1, D_80800D68_suexpressjoint},
    {74, 1, D_80800DF8_suexpressjoint}};
u8 D_80800FB0_suexpressjoint[3][4] = {{100, 0, 0, 0}, {0, 50, 0, 0}, {0, 100, 0, 0}};
f32 D_80800FBC_suexpressjoint[2][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {-24.41f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {-9.78f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
f32 D_80801004_suexpressjoint[2][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {-2.09f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
f32 D_8080104C_suexpressjoint[2][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {-23.0f, 0.0f, 0.0f}, {0.6f, 0.6f, 0.6f}},
    {{0.0f, 0.0f, 0.0f}, {-15.92f, 0.0f, 0.0f}, {0.6f, 0.6f, 0.6f}}};
ExpressJointBone D_80801094_suexpressjoint[3] = {
    {82, 0, D_80800FBC_suexpressjoint},
    {81, 1, D_80801004_suexpressjoint},
    {83, 0, D_8080104C_suexpressjoint}};
u8 D_808010AC_suexpressjoint[2][4] = {{100, 0, 0, 0}, {0, 100, 0, 0}};
f32 D_808010B4_suexpressjoint[1][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
f32 D_808010D8_suexpressjoint[1][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
ExpressJointBone D_808010FC_suexpressjoint[2] = {
    {18, 0, D_808010B4_suexpressjoint},
    {42, 0, D_808010D8_suexpressjoint}};
u8 D_8080110C_suexpressjoint[3][4] = {{100, 0, 0, 0}, {100, 0, 0, 0}, {100, 0, 0, 0}};
f32 D_80801118_suexpressjoint[4][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {2.0f, 0.0f, 3.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {2.0f, 0.0f, -3.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {4.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
ExpressJointBone D_808011A8_suexpressjoint[1] = {{18, 1, D_80801118_suexpressjoint}};
u8 D_808011B0_suexpressjoint[5][4] = {
    {30, 0, 0, 0}, {0, 100, 0, 40}, {0, 80, 100, 50}, {0, 0, 50, 50}, {0, 50, 0, 30}};
f32 D_808011C4_suexpressjoint[4][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {2.0f, 0.0f, 3.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {2.0f, 0.0f, -3.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {4.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
ExpressJointBone D_80801254_suexpressjoint[1] = {{18, 1, D_808011C4_suexpressjoint}};
u8 D_8080125C_suexpressjoint[3][4] = {{50, 0, 0, 0}, {0, 100, 0, 50}, {0, 0, 100, 50}};
f32 D_80801268_suexpressjoint[4][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {2.0f, 0.0f, 3.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {2.0f, 0.0f, -3.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {4.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
ExpressJointBone D_808012F8_suexpressjoint[1] = {{18, 1, D_80801268_suexpressjoint}};
u8 D_80801300_suexpressjoint[3][4] = {{50, 0, 0, 0}, {0, 100, 0, 50}, {0, 0, 100, 50}};
f32 D_8080130C_suexpressjoint[4][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {2.0f, 0.0f, 3.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {2.0f, 0.0f, -3.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {4.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
f32 D_8080139C_suexpressjoint[4][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
ExpressJointBone D_8080142C_suexpressjoint[2] = {
    {41, 1, D_8080130C_suexpressjoint},
    {42, 0, D_8080139C_suexpressjoint}};
u8 D_8080143C_suexpressjoint[3][4] = {{100, 0, 0, 0}, {0, 100, 0, 50}, {0, 0, 100, 50}};
f32 D_80801448_suexpressjoint[4][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {10.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {20.0f, 0.0f, 3.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {40.0f, 0.0f, -3.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {30.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
ExpressJointBone D_808014D8_suexpressjoint[1] = {{42, 3, D_80801448_suexpressjoint}};
u8 D_808014E0_suexpressjoint[3][4] = {{50, 0, 0, 0}, {0, 100, 0, 50}, {0, 0, 100, 50}};
f32 D_808014EC_suexpressjoint[4][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {2.0f, 0.0f, 3.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {2.0f, 0.0f, -3.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {4.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
ExpressJointBone D_8080157C_suexpressjoint[1] = {{18, 1, D_808014EC_suexpressjoint}};
u8 D_80801584_suexpressjoint[3][4] = {{50, 0, 0, 0}, {0, 100, 0, 50}, {0, 0, 100, 50}};
f32 D_80801590_suexpressjoint[4][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {5.0f, 0.0f, -3.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {9.0f, 0.0f, 6.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {9.0f, 0.0f, -6.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {10.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
ExpressJointBone D_80801620_suexpressjoint[1] = {{18, 1, D_80801590_suexpressjoint}};
u8 D_80801628_suexpressjoint[3][4] = {{100, 0, 0, 0}, {0, 100, 0, 0}, {0, 0, 100, 0}};
f32 D_80801634_suexpressjoint[4][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {5.0f, 0.0f, -3.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {9.0f, 0.0f, 6.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {9.0f, 0.0f, -6.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {10.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
ExpressJointBone D_808016C4_suexpressjoint[1] = {{18, 1, D_80801634_suexpressjoint}};
u8 D_808016CC_suexpressjoint[4][4] = {{100, 0, 0, 0}, {0, 50, 0, 0}, {0, 0, 50, 0}, {0, 50, 0, 0}};
f32 D_808016DC_suexpressjoint[4][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {3.0f, 0.0f, -2.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {4.0f, 0.0f, 3.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {4.0f, 0.0f, -3.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {5.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
f32 D_8080176C_suexpressjoint[4][3][3] = {
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
ExpressJointBone D_808017FC_suexpressjoint[2] = {
    {18, 1, D_808016DC_suexpressjoint},
    {42, 0, D_8080176C_suexpressjoint}};
u8 D_8080180C_suexpressjoint[3][4] = {{100, 0, 0, 0}, {0, 100, 0, 0}, {0, 0, 100, 0}};
ExpressJointInfo D_80801818_suexpressjoint[22] = {
    {D_80800F18_suexpressjoint, D_80800F30_suexpressjoint, 12, 0, 3, 4},
    {D_80800F18_suexpressjoint, D_80800F30_suexpressjoint, 13, 0, 3, 4},
    {D_80800F18_suexpressjoint, D_80800F30_suexpressjoint, 14, 0, 3, 4},
    {D_80800CE8_suexpressjoint, D_80800CF8_suexpressjoint, 16, 0, 2, 4},
    {D_80800CE8_suexpressjoint, D_80800CF8_suexpressjoint, 119, 0, 2, 4},
    {D_80800D54_suexpressjoint, D_80800D5C_suexpressjoint, 58, 1, 1, 2},
    {D_80800BA4_suexpressjoint, D_80800BBC_suexpressjoint, 66, 1, 3, 3},
    {D_80800FA0_suexpressjoint, D_80800FB0_suexpressjoint, 91, 0, 2, 3},
    {D_80800F90_suexpressjoint, D_80800F98_suexpressjoint, 92, 0, 1, 2},
    {D_80801094_suexpressjoint, D_808010AC_suexpressjoint, 117, 0, 3, 2},
    {D_80801094_suexpressjoint, D_808010AC_suexpressjoint, 118, 0, 3, 2},
    {D_808011A8_suexpressjoint, D_808011B0_suexpressjoint, 121, 0, 1, 4},
    {D_80801254_suexpressjoint, D_8080125C_suexpressjoint, 122, 0, 1, 4},
    {D_808012F8_suexpressjoint, D_80801300_suexpressjoint, 126, 0, 1, 4},
    {D_808010FC_suexpressjoint, D_8080110C_suexpressjoint, 127, 0, 2, 1},
    {D_8080142C_suexpressjoint, D_8080143C_suexpressjoint, 128, 0, 2, 4},
    {D_808010FC_suexpressjoint, D_8080110C_suexpressjoint, 171, 0, 2, 1},
    {D_808014D8_suexpressjoint, D_808014E0_suexpressjoint, 34, 0, 1, 4},
    {D_8080157C_suexpressjoint, D_80801584_suexpressjoint, 174, 0, 1, 4},
    {D_80801620_suexpressjoint, D_80801628_suexpressjoint, 64, 0, 1, 4},
    {D_808016C4_suexpressjoint, D_808016CC_suexpressjoint, 111, 0, 1, 4},
    {D_808017FC_suexpressjoint, D_8080180C_suexpressjoint, 175, 0, 2, 4}};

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

void suexpressjoint_entrypoint_3(Unk80132ED0 *actor, ExpressJoint* joint, s32 arg2)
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
    model = func_800AE6BC(func_801040A8(actor));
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
