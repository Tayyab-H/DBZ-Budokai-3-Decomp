#include "m2c_prelude.h"

M2C_UNK adjust_gs_display_origin();
extern s16 D_004E05DC[];

void FUN_002e1bb0(void)
{
  s16 *p = D_004E05DC;
  adjust_gs_display_origin(((0, p))[15], p[16]);
}

