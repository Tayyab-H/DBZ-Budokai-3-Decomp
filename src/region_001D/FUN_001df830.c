#include "m2c_prelude.h"

typedef struct { u8 pad[0x15]; u8 kind; u8 pad2[0x12]; } Entry;
typedef struct { s32 a; s32 b; s32 c[2]; } Msg;
void FUN_00226030(s32, Msg *);
void evaluate_character_animation_condition(void *, s32);
extern Entry D_004E0660[];

void FUN_001df830(u8 *arg0, s32 arg1)
{
  Msg m;
  s8 v;
  switch (((u8 *)D_004E0660)[arg1 * 0x28 + 0x15])
  {
    case 6:
      *(s16 *)(arg0 + 0x1FE6) = arg1;
      v = *(s8 *)(arg0 + 0x1FC3);
      if (v < 4)
        *(s8 *)(arg0 + 0x1FC3) = v + 1;
      break;
    case 11:
      *(s16 *)(arg0 + 0x1FE8) = arg1;
      v = *(s8 *)(arg0 + 0x1FC8);
      if (v < 4)
        *(s8 *)(arg0 + 0x1FC8) = v + 1;
      break;
  }
  m.a = *(s32 *)(arg0 + 0x1350);
  m.b = arg1;
  FUN_00226030(0x31, &m);
  evaluate_character_animation_condition(arg0, 2);
}
