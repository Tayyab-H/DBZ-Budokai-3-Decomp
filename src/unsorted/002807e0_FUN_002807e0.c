#include "m2c_prelude.h"

void FUN_00280730(void *, void *);
void FUN_002807d0(void);
extern f32 D_004703BC;

void FUN_002807e0(u8 *arg0)
{
  f32 value;
  f32 start;
  f32 end;
  f32 ratio;
  u8 *obj;
  u8 *state;
  void (*callback)(void);
  state = arg0 + 0x30;
  obj = *((u8 **) (arg0 + 0x38));
  value = (*((f32 *) (arg0 + 0x44))) + D_004703BC;
  *((f32 *) (arg0 + 0x44)) = value;
  if (!(value <= 14.0f))
  {
    *((f32 *) (state + 0x14)) = 14.0f;
  }
  value = *((f32 *) (state + 0x14));
  if ((*((u16 *) (state + 0xE))) & 1)
  {
    start = 560.0f;
    end = 840.0f;
  }
  else
  {
    start = 48.0f;
    end = -240.0f;
  }
  ratio = value / 14.0f;
  *((f32 *) (obj + 0x20)) = start + (ratio * (end - start));
  *((f32 *)(obj + 0x5C)) = 1.0f - ratio;
  FUN_00280730(state, obj);
  if ((*((f32 *) (state + 0x14))) < 14.0f)
  {
    return;
  }
  {
    callback = FUN_002807d0;
    *((void (**)(void))(arg0 + 0x1C)) = callback == 0 ? 0 : callback;
  }
}


