#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
extern void *D_00470958;

void FUN_002eb380(void)
{
  s8 *new_var2[2];
  s32 temp_a0;
  s32 var_s1;
  new_var2[0] = D_00470958;
  new_var2[1] = (s8 *) new_var2[0];
  if (new_var2[0] != ((void *) 0))
  {
    var_s1 = 0;
    do
    {
      temp_a0 = *((s32 *) (new_var2[1] + 4));
      if (temp_a0 != 0)
      {
        collect_render_node_graph(temp_a0, 1);
        *((s32 *) (new_var2[1] + 4)) = 0;
      }
      var_s1 += 1;
      new_var2[0] += 4;
      new_var2[1] = (s8 *) new_var2[0];
    }
    while (var_s1 < 2);
  }
}


