#include "m2c_prelude.h"

extern s32 D_0047065C;
extern void *D_00520C40[];

void FUN_00208320(void *arg0, void *arg1)
{
  s8 *new_var;
  void **temp_a2;
  void *temp_a2_2;
  temp_a2 = *((void ***) (((s8 *) arg1) + 4));
  if (temp_a2 == ((void *) 0))
  {
    *((void **) (((s8 *) arg0) + 0x30)) = (void *) (*((void **) (((s8 *) arg1) + 0)));
  }
  else
  {
    new_var = (s8 *) arg1;
    *temp_a2 = *((void **) (new_var + 0));
  }
  temp_a2_2 = *((void **) (new_var + 0));
  if (temp_a2_2 == ((void *) 0))
  {
    *((void ***) (((s8 *) arg0) + 0x34)) = (void **) (*((void ***) (new_var + 4)));
  }
  else
  {
    *((void ***) (((s8 *) temp_a2_2) + 4)) = (void **) (*((void ***) (new_var + 4)));
  }
  D_00520C40[D_0047065C] = arg1;
  D_0047065C += 1;
  if (D_0047065C >= 0x100)
  {
    D_0047065C = 0;
  }
  *((s32 *) (((s8 *) arg0) + 0x38)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0x38))) - 1);
}

