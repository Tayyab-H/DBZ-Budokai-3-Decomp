#include "m2c_prelude.h"

M2C_UNK memcpy_00125740();
extern s32 D_004706AC;
extern s32 D_004706B4;
extern s32 D_004706B8;
extern s32 D_004706BC;
extern u8 *D_004706C0;

void enqueue_render_graph_record(s32 arg0, s32 arg1)
{
  u8 *var_a2;
  s32 temp_a2;
  s32 var_a3;
  *((s32 *) (D_004706AC + (D_004706B4 * 4))) = arg0;
  temp_a2 = D_004706B4 + 1;
  D_004706B4 = temp_a2;
  if (temp_a2 == D_004706B8)
  {
    D_004706B4 = 0;
  }
  if ((arg1 != 0) && ((var_a3 = 0, (0 < D_004706BC) != 0)))
  {
    var_a2 = D_004706C0;
    loop_5:
    if ((*(s32 *)var_a2) == arg0)
    {
      memcpy_00125740(D_004706C0 + (var_a3 * 8), D_004706C0 + ((var_a3 + 1) * 8), (D_004706BC - var_a3) * 8, var_a3);
      D_004706BC -= 1;
      return;
    }

    var_a3 += 1;
    var_a2 += 8;
    if (var_a3 >= D_004706BC)
    {
    }
    else
    {
      goto loop_5;
    }
  }
}

