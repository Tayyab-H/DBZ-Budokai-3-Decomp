#include "m2c_prelude.h"

typedef struct { s32 a; s32 b; s32 c; } A60;
typedef struct { s32 pad[4]; s32 x10; s32 pad2; s16 x18; s16 pad3; s32 pad4[2]; } A30;

typedef struct { u8 pad[0xDD]; s8 v; u8 p2[2]; } E14x;
typedef struct { s8 b[20]; } E14r;
#define E14 E14r
void FUN_00226030(s32, A60 *);
void FUN_00243de0(s32, A30 *);
s32 count_character_animation_selector_matches(s32, s32);
void select_character_animation_variant(s8 *);

void select_character_animation_variant_for_meta_index(s8 *arg0, s32 arg1)
{
  A30 s30;
  A60 s60;
  f32 f;
  if (((s32 *)(arg0 + 0x1DB8))[arg1] != 0)
  {
    select_character_animation_variant(arg0 + 0x650);
    s60.a = *(s32 *)(arg0 + 0x1350);
    s60.b = arg1;
    if (**(s16 **)(arg0 + 0xBB0) != 0 && count_character_animation_selector_matches(0, 0x1B) > 0)
      f = 0.0f;
    else
      f = (f32)((*(E14 **)(arg0 + 0x1CF8))[*(s32 *)(arg0 + 0xBA4)].b[0xDD] * 1000);
    s60.c = f;
    FUN_00226030(8, &s60);
    s30.x10 = *(s32 *)(arg0 + 0x1350);
    s30.x18 = *(s32 *)(arg0 + 0xBA4);
    FUN_00243de0(1, &s30);
  }
}
