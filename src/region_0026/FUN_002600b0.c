#include "m2c_prelude.h"

s32 FUN_0020a720(s32 arg0);

s32 FUN_002600b0(void *arg0, void *arg1)
{
  void *data;
  f32 x;
  f32 y;
  f32 z;
  f32 w;
  s32 index;
  s32 flags;
  s32 handle;
  int new_var;
  s32 dest;
  data = *((void **) (((u8 *) arg1) + 0x2C));
  index = *((s32 *) (((u8 *) data) + 0x14));
  x = *((f32 *) (((u8 *) data) + 0xC));
  flags = *((s32 *) (((u8 *) data) + 0x10));
  y = *((f32 *) (((u8 *) data) + 8));
  z = *((f32 *) (((u8 *) data) + 4));
  handle = *((s32 *) (((u8 *) data) + 0x18));
  w = *((f32 *) (((u8 *) data) + 0));
  dest = FUN_0020a720(handle);
  if (flags & 1)
  {
    new_var = index * 16;
    *((f32 *) ((new_var + dest) + 0x60)) = x;
    *((f32 *) (((index * 16) + dest) + 0x64)) = y;
    *((f32 *) (((index * 16) + dest) + 0x68)) = z;
    *((f32 *) (((index * 16) + dest) + 0x6C)) = w;
  }
  if (flags & 2)
  {
    new_var = index * 16;
    *((f32 *) ((new_var + dest) + 0xA0)) = x;
    *((f32 *) ((new_var + dest) + 0xA4)) = y;
    *((f32 *) (((index * 16) + dest) + 0xA8)) = z;
    *((f32 *) (((index * 16) + dest) + 0xAC)) = w;
  }
  return 1;
}

