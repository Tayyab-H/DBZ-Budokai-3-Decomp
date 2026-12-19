#include "m2c_prelude.h"
s32 query_render_animation_mask(s32, void *, f32);
extern f32 D_004703BC;
extern u8 *D_00470900;
extern void FUN_002b2e40();
void FUN_002b3ba0(u8 *arg0)
{
  u8 *entry = D_00470900 + ((*((s32 *) (arg0 + 0x30))) * 0x1C8);
  u8 *state = entry + 0x48;
  if (query_render_animation_mask(*((s32 *) ((*((u8 **) ((*((u8 **) (D_00470900 + 0x10))) + 0x1C))) + ((*((s32 *) (entry + 0x150))) * 4))), D_00470900, ((f32) (*((s32 *) (entry + 0x158)))) * D_004703BC) == 0xFF)
  {
    void *callback;
    *((s32 *) (state + 0xC)) = 6;
    if (((void *) FUN_002b2e40) == 0)
    {
      callback = (void *) 0;
    }
    else
    {
      callback = (void *) FUN_002b2e40;
    }
    *((void **) (arg0 + 0x1C)) = callback;
  }
}


