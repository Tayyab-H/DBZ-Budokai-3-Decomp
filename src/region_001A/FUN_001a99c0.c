#include "m2c_prelude.h"

s32 match_character_script_input_button_mask(s32 a0, s32 a1, s32 a2);
extern s32 D_0047056C;

typedef struct { u8 pad[0x64]; s16 a; s16 b; } Ent;
#define ENT(p) ((Ent *)(p))
#define IDX(p) (*(s32 *)((p) + 0x58))

s32 FUN_001a99c0(s32 arg0, s16 *arg1, s32 arg2)
{
  s32 v = 0;
  Ent *e;
  if (arg2 != 0 && ((Ent *)((IDX(arg0) << 2) + arg0))->b == 1)
    v = 1;
  arg2 = arg1[0];
  switch (arg2)
  {
    case 1:
      e = (Ent *)((IDX(arg0) << 2) + arg0);
      if (e->a != 1) return 0;
      if (D_0047056C != 0 && e->b > 12) return 0;
      break;
    case 2:
      e = (Ent *)((IDX(arg0) << 2) + arg0);
      if (e->a != -1) return 0;
      if (D_0047056C != 0 && e->b > 12) return 0;
      break;
    default:
      v = 0;
      break;
  }
  return match_character_script_input_button_mask(arg0, arg1[1], v);
}
