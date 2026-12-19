#include "m2c_prelude.h"

typedef struct { s32 a; s32 b; s32 c; } Rule;
extern Rule D_004693C0[];

s32 lookup_character_animation_transition_rule(u8 *arg0, s32 arg1)
{
  Rule *r;
  s32 key;
  key = *(s32 *)(arg0 + 0x1CFC);
  r = D_004693C0;
  if (arg1 < 0)
    arg1 = *(s32 *)(arg0 + 0xBA4);
  for (; r->a != -1; r++)
  {
    if (key == r->a && arg1 >= r->b)
      return r->c;
  }
  return 0;
}
