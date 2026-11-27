#ifndef __CORE2_1E96E60_H__
#define __CORE2_1E96E60_H__
#include "common.h"
#include "core2/1EC8070.h"
#include "core2/1EC2FD0.h"

struct Cube;
struct file_s;

void func_800BD570(void);
void func_800BD594(GraphicsBuffers*);
void func_800BD5DC(void);
void func_800BD600(void);
void cube_positionToIndices(s32[3], f32[3]);
void cube_volumeToIndices(s32[3], s32[3], f32[3], f32[3], f32);
s32 func_800BD948(struct Cube *);
s32 func_800BD97C(s32[3]);
struct Cube *cubeList_getCubeAtPosition(s32[3]);
struct Cube *func_800BDB9C(s32);
struct Cube *cubeList_GetCubeAtPosition_s32(s32[3]);
struct Cube *func_800BDC44(void);
s32 func_800BDC5C(void);
void func_800BDC68(struct file_s *);
void func_800BDC90(struct file_s *);
void func_800BDCB8(void);
void func_800BDCDC(void);
void func_800BDD00(void);
struct Cube **func_800BDD24(s32[3]);
struct Cube **func_800BE3F8(f32*);
struct Cube **func_800BE444(f32[3]);
void func_800BE4C4(void);
void func_800BE52C(struct Cube **, struct Cube **);
void func_800BE554(s32[3], s32[3]);
void func_800BE58C(s32[3], s32[3]);
u8* func_800BE5C4(struct Cube *);

#endif
