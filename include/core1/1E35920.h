#ifndef __CORE1_1E35920_H__
#define __CORE1_1E35920_H__

#include "common.h"

void func_8001DDF0(void);
void func_8001E010(void);
void cic_send_challenge(u8* challenge, OSMesgQueue* mq);
void cic_read_response(OSMesgQueue* mq);
void func_8001E170(u8* response);
u8 func_8001E204(void);
s32 rom_read_word(uintptr_t, u32*);

#endif
