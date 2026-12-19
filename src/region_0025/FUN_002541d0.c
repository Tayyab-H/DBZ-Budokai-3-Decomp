#include "m2c_prelude.h"

M2C_UNK FUN_00253490();

void FUN_002541d0(void *arg0)
{
  unsigned long new_var2;
  s32 var_t0;
  s8 *new_var;
  s32 *var_a3;
  s8 *temp_a2;
  s32 temp_a1;
  void *temp_v1;
  new_var = (s8 *) arg0;
  FUN_00253490(*((void **) (new_var + 0xC)));
  FUN_00253490(*((void **) (new_var + 8)));
  temp_v1 = *((void **) (((s8 *) (*((void **) (new_var + 8)))) + 8));
  if (temp_v1 != ((void *) 0))
  {
    temp_a1 = *((s32 *) (((s8 *) temp_v1) + 4));
    var_t0 = 0;
    if ((0 < temp_a1) != 0)
    {
      ;
      temp_a2 = *((s32 **) (((s8 *) temp_v1) + 8));
      var_a3 = temp_a2;
      loop_3:
      if ((*var_a3) == (-1))
      {
        *((void **) (new_var + 0x10)) = (void *) (temp_a2 + (var_t0 * 0x10));
        return;
      }

      var_t0 += 1;
      var_a3 += 4;
      if (var_t0 >= temp_a1)
      {
      }
      else
      {
        goto loop_3;
      }
    }
  }
}




