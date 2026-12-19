#include "m2c_prelude.h"

struct Rec
{
  u8 pad0[0x2C];
  f32 f2c;
  u8 pad1[0x40 - 0x30];
  f32 f40;
  f32 f44;
};

extern struct Rec D_0047CA40;

f32 FUN_00133fa0(struct Rec *arg0, f32 fparg0)
{
  struct Rec *var_a0;
  var_a0 = arg0;
  if (var_a0 == ((u8 *) 0))
  {
    var_a0 = &D_0047CA40;
  }
  if (!(fparg0 <= 0.0f))
  {
    return var_a0->f44 + (var_a0->f40 / fparg0);
  }
  return var_a0->f2c;
}

