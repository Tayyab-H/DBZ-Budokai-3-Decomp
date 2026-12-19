#include "m2c_prelude.h"

void dispatch_character_action_callback(s32, void *);
void dispatch_character_audio_fade_mode(s32);
extern void FUN_001b07c0();
extern void FUN_001b0700();
extern u8 *D_00470570;

typedef struct {
  void *a;
  void *b;
  s32 c;
  s32 d;
  void *e;
  void *f;
} Args;

typedef struct {
  s32 mask;
  s32 pad;
  s16 arr[4];
} Mask;

void FUN_001af010(void)
{
  Mask m;
  Args args;
  u8 *s0 = D_00470570;
  s32 i;
  s16 *p;
  *(s32 *)(s0 + 0x88F8) = 0;
  *(s32 *)(s0 + 0x890C) = 0;
  *(s32 *)(s0 + 0x8910) = 0;
  m.mask = 0;
  i = 0;
  if (i < *(s32 *)(s0 + 0x88D8)) {
  p = (s16 *)&m;
  do {
    m.mask |= 1 << i;
    p[4] = 0;
    p++;
    i++;
  } while (i < *(s32 *)(s0 + 0x88D8));
  }
  args.a = s0 + 0x830;
  args.b = s0 + 0x2850;
  args.c = *(s32 *)(s0 + 0x8AA0);
  args.d = *(s32 *)(s0 + 0x7F4);
  args.e = (void *)FUN_001b07c0;
  args.f = (void *)FUN_001b0700;
  dispatch_character_action_callback(4, &args);
  dispatch_character_audio_fade_mode(*(s16 *)(s0 + 0x7E6));
}
