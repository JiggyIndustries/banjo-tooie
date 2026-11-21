#ifndef __CORE2_1EAF950_H__
#define __CORE2_1EAF950_H__

#include <common.h>
typedef struct {
	u8 pad[0x8];
	s16 unk8;
	s16 unkA;
} ImageStruct;
ImageStruct *asset_load(s32 a0);
void *func_800D7520(s32);

#endif
