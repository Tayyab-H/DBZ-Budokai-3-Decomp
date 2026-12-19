#include "m2c_prelude.h"

M2C_UNK FUN_0020a7f0();
extern void FUN_00260320();

typedef struct {
    u8 pad0[0x14];
    void *cb;
    u8 pad1[0x10];
    s8 val;
} Obj;

s32 FUN_00260370(Obj *arg0, void *arg1)
{
  long new_var2;
  void *temp_v1;
  temp_v1 = *((void **) (((s8 *) arg1) + 0x2C));
  if ((*((s32 *) (((s8 *) temp_v1) + 0))) != 0)
  {
    arg0->val = (new_var2 = (s8) (*((s32 *) (((s8 *) temp_v1) + 4))));
    arg0->cb = (void *) FUN_00260320;
  }
  else
  {
    if (arg0->cb == (void *) FUN_00260320)
    {
      FUN_0020a7f0(arg0->val);
      arg0->cb = (void *) 0;
    }
  }
  return 1;
}

