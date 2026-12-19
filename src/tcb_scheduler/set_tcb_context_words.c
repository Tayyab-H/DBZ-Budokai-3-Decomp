#include "m2c_prelude.h"

extern s32 D_0047036C;
extern s32 D_00470370;

void set_tcb_context_words(s32 arg0, s32 arg1)
{
  D_0047036C = (unsigned int) arg0;
  D_00470370 = (D_0047036C != 0) ? (arg1) : (0);
}

