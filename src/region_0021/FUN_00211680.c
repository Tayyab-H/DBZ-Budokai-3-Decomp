#include "m2c_prelude.h"

typedef struct { u8 d[8512]; } S8512;
extern S8512 D_00568C90[];
M2C_UNK FUN_0020bbd0();

void FUN_00211680(void *arg0)
{
  FUN_0020bbd0(&D_00568C90[*(s16 *)((s8 *)arg0 + 0x66)], 1);
}
