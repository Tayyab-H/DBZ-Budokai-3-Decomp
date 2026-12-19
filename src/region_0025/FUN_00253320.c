#include "m2c_prelude.h"

void render_record_if_active(void);

f32 FUN_00253320(u8 *arg0, u8 *arg1, f32 fparg0, f32 fparg1)
{
  f32 var_f12 = fparg0;
  f32 var_f13 = fparg1;
  u32 flags = *((u32 *) (arg1 + 0x30));
  f32 out;
  *((u32 *) (arg0 + 8)) = 1;
  if (flags & 0x20)
  {
    var_f12 *= *((f32 *) (arg1 + 0x28));
  }
  if (flags & 0x40)
  {
    var_f13 *= *((f32 *) (arg1 + 0x2C));
  }
  switch (flags & 3)
  {
    case 0:
      *((u32 *) (arg0 + 0x30)) = 0;
      *((f32 *) (arg0 + 0x38)) = var_f12;
      out = var_f12;
      if (flags & 0x10)
    {
      out += *((f32 *) (arg1 + 0x20));
    }
      break;

    case 1:
      out = -var_f12;
      *((f32 *) (arg0 + 0x30)) = out;
      *((u32 *) (arg0 + 0x38)) = 0;
      if (flags & 0x10)
    {
      out -= *((f32 *) (arg1 + 0x20));
    }
      break;

    case 2:
      var_f12 *= 0.5f;
      *((f32 *) (arg0 + 0x30)) = -var_f12;
      *((f32 *) (arg0 + 0x38)) = var_f12;
      out = var_f12;
      if (flags & 0x10)
    {
      out += *((f32 *) (arg1 + 0x20));
    }
      break;

  }

  switch (flags & 0xC)
  {
    case 0:
      *((u32 *) (arg0 + 0x34)) = 0;
      *((f32 *) (arg0 + 0x3C)) = var_f13;
      break;

    case 4:
      *((f32 *) (arg0 + 0x34)) = -var_f13;
      *((f32 *) (arg0 + 0x3C)) = 0.0f;
      break;

    case 8:
      var_f13 *= 0.5f;
      *((f32 *) (arg0 + 0x34)) = -var_f13;
      *((f32 *) (arg0 + 0x3C)) = var_f13;
      break;

  }

  render_record_if_active();
  return out;
}

