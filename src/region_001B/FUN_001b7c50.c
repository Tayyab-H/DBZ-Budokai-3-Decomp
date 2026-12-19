#include "m2c_prelude.h"

void update_character_contact_query_state(u8 *a, s32 b);

void FUN_001b7c50(u8 *arg0)
{
  update_character_contact_query_state(arg0, 0);
  if (*(s8 *)(arg0 + 0x1FF9) == 0)
  {
    *(f32 *)(arg0 + 0x44) = *(f32 *)(arg0 + 0x1844);
  }
  if (*(f32 *)(arg0 + 0xCB8) < 3.0f)
  {
    f32 f;
    if (*(s16 *)(arg0 + 0xCB4) != 0)
    {
      f = -0.4f;
    }
    else
    {
      f = 0.4f;
    }
    *(f32 *)(arg0 + 0x17BC) = f;
  }
  else
  {
    *(s32 *)(arg0 + 0x17BC) = 0;
  }
}
