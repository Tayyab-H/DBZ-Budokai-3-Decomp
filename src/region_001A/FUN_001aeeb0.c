#include "m2c_prelude.h"

typedef struct { void *a; void *b; s32 c; s32 d; void *e; void *f; } Arg;
void dispatch_character_action_callback(s32, Arg *);
s32 get_collision_state_word_51cd10(s32);
extern void (*D_004682E8[])(void);
extern u8 *D_00470570;
extern void FUN_001b0660();
extern void FUN_001b06d0();

void FUN_001aeeb0(void)
{
  Arg s;
  u8 *p = D_00470570;
  *(s32 *)(p + 0x88F8) = 1;
  *(s32 *)(p + 0x890C) = 0;
  *(s32 *)(p + 0x8910) = 0;
  p[0x14ED] = 1;
  p[0x350D] = 1;
  s.a = p + 0x830;
  s.b = p + 0x2850;
  s.c = get_collision_state_word_51cd10(1);
  s.d = 8;
  s.e = (void *)FUN_001b06d0;
  s.f = (void *)FUN_001b0660;
  dispatch_character_action_callback(4, &s);
  if (*(s16 *)(p + 0x8948) < 0) {
    *(s16 *)(p + 0x8944) = 0;
    D_004682E8[0]();
  }
}
