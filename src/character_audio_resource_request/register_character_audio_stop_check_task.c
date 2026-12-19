#include "m2c_prelude.h"

s32 register_tcb(void *fn, s32 a, s32 b, s32 c, s32 d, void *e);
extern s32 D_00470670;
extern void FUN_00218880();
extern char D_0046A3C8[];

void register_character_audio_stop_check_task(void)
{
  D_00470670 = register_tcb(&FUN_00218880, 0, 0x9F00, 0x20, 0x800001, D_0046A3C8);
}
