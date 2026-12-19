#include "m2c_prelude.h"

typedef struct { f32 a; s32 b; s32 c; s32 d; } S;
M2C_UNK insert_character_state_record_by_unsigned_key();
M2C_UNK retire_tcb_record();
extern s32 D_00469478[];
extern u8 *D_00470570;

void FUN_001d6b90(u8 *arg0)
{
  unsigned int new_var;
  S s;
  s32 idx = *((s32 *) (arg0 + 0x3C));
  u8 *p = arg0 + 0x30;
  s32 v;
  f32 t;
  new_var = *((s32 *) (arg0 + 0x30));
  t = 0.85f * (1.0f - ((*((f32 *) (arg0 + 0x34))) / (*((f32 *) (arg0 + 0x38)))));
  v = D_00469478[idx];
  s.c = v;
  s.b = 0x3000;
  s.d = v;
  s.a = t;
  insert_character_state_record_by_unsigned_key(new_var, &s, D_00469478, idx);
  if ((*((s32 *) (D_00470570 + 0x88EC))) == 0)
  {
    t = (*((f32 *) (p + 4)) = (*((f32 *) (p + 4))) + (*((f32 *) (D_00470570 + 0x88F0))));
    if (!(t < (*((f32 *) (p + 8)))))
    {
      retire_tcb_record(arg0);
    }
  }
}

