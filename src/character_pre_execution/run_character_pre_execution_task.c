#include "m2c_prelude.h"

M2C_UNK consume_pending_character_animation_selection();
extern void (*D_00468530[])(u8 *);
extern M2C_UNK (*D_004685E4[64])(u8 *);
extern u8 *D_00470570;

void run_character_pre_execution_task(void)
{
  u8 *base;
  u8 *obj;
  s32 i;
  u8 *p;
  base = D_00470570;
  if (*(s32 *)(base + 0x88EC) == 0)
  {
    i = 0;
    if (0 < *(s32 *)(base + 0x88D8))
    {
      p = base;
      do
      {
        obj = *(u8 **)(p + 0x88DC);
        consume_pending_character_animation_selection(obj);
        D_00468530[*(s16 *)(obj + 0xCAC)](obj);
        if (*(s8 *)(obj + 0x133C) == 0)
          D_004685E4[0](obj);
        i++;
        p += 4;
      } while (i < *(s32 *)(base + 0x88D8));
    }
  }
}
