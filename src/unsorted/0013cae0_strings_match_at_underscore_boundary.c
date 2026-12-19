#include "m2c_prelude.h"
s32 strlen_00127ba0();
s32 strings_match_at_underscore_boundary(volatile s8 *arg0, volatile s8 *arg1)
{
  volatile s8 *new_var;
  s32 j;
  s32 i;
  i = strlen_00127ba0(arg0) - 1;
  new_var = arg0;
  j = strlen_00127ba0(arg1) - 1;
  goto test;
  loop:
  if (new_var[i] == arg1[j])
  {
    --i;
    --j;
  }
  else
  {
    return 0;
  }

  if ((new_var[i] == 95) && (j < 0))
  {
    return 1;
  }
  if ((arg0[j] == 95) && (i < 0))
  {
    return 1;
  }
  if ((arg0[i] == 95) && (arg1[j] == 95))
  {
    return 1;
  }
  test:
  if ((i >= 0) && (j >= 0))
  {
    goto loop;
  }

  if (i == j)
  {
    return 1;
  }
  return 0;
}

