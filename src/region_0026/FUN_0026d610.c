#include "m2c_prelude.h"

void release_file_work_reference(s32);
typedef struct { s32 n; s32 a[64]; } S;
extern S D_0058F5D0;
extern s32 D_0058F5D4[];

void FUN_0026d610(s32 arg0)
{
  s32 i;
  for (i = 0; i < D_0058F5D0.n; i++)
  {
    if (D_0058F5D0.a[i] == arg0)
    {
      release_file_work_reference(arg0);
      return;
    }
  }
  D_0058F5D4[D_0058F5D0.n] = arg0;
  D_0058F5D0.n++;
}
