#include "m2c_prelude.h"
void FUN_002a21f0(f32 *, f32);
f32 FUN_002b06a0(void);
extern s32 D_004700B0;
extern f32 D_004708DC;
static inline void clear(void *dest, u32 n)
{
    u8 *p;
    p = dest;
    if (p) {
        while (n--) {
            *p++ = 0;
        }
    }
}

s32 FUN_002a5030(u8 *arg0, u8 *arg1)
{
  f32 duration;
  f32 start;
  f32 e;
  f32 d;
  f32 c;
  f32 b;
  f32 a;
  f32 t;
  f32 x;
  u8 *params = *((u8 **) (arg1 + 0x2C));
  start = *((f32 *) (params + 0x14));
  duration = *((f32 *) (params + 0x18));
  e = *((f32 *) (params + 0x10));
  d = *((f32 *) (params + 0xC));
  c = *((f32 *) (params + 8));
  b = *((f32 *) (params + 4));
  a = *((f32 *) params);
  if (!(start < 0.0f))
  {
    x = D_004708DC - (((f32) D_004700B0) * FUN_002b06a0());
    D_004708DC = x;
    if (x < 0.0f)
    {
      D_004708DC = 0.0f;
      *((s32 *) (arg0 + 0x10)) = 0;
      return 1;
    }
    if (x < start)
    {
      t = 1.0f;
    }
    else
    {
      t = 1.0f - ((x - start) / duration);
    }
  }
  else
  {
    if (D_004708DC < 0.0f)
    {
      t = 1.0f;
      D_004708DC = 0.0f;
    }
    else
    {
      t = 1.0f - (D_004708DC / duration);
    }
  }
  if (t <= 0.0f)
  {
    return 3;
  }
  e *= t;
  d *= t;
  c *= t;
  b *= t;
  {
    f32 out[4] = {0};
    out[0] = e;
    out[1] = d;
    out[2] = c;
    out[3] = b;
    FUN_002a21f0(out, a);
  }
  return 3;
}
