#include "m2c_prelude.h"

void FUN_0020f370(s32 a0, f32 a1, f32 a2, f32 a3, f32 a4);
void *register_tcb(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, void *a5);
extern u8 D_0046B0E0[];
extern s8 D_004703F4;
extern void *D_00470570;
extern void FUN_0025e1a0();

typedef struct {
  s32 f0;
  f32 f4;
  f32 f8;
  f32 fC;
  f32 f10;
  f32 f14;
  s32 f18;
} TCB;

s32 FUN_0025e270(void *arg0, void *arg1)
{
  TCB *t;
  f32 var_f0;
  void *temp_v0;
  s32 temp_s2;
  s32 temp_s1;
  s32 temp_s0;
  u8 *data;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  temp_s2 = *((s32 *) (((s8 *) temp_v0) + 0x18));
  temp_s0 = *((s32 *) (((s8 *) temp_v0) + 4));
  temp_s1 = *((s32 *) temp_v0);
  t = (TCB *) temp_v0;
  FUN_0020f370(t->f18, t->f14, t->f10, t->fC, t->f8);
  temp_v0 = register_tcb(&FUN_0025e1a0, 0, temp_s1, 0x400, 0x800002, D_0046B0E0);
  data = (u8 *)temp_v0 + 0x30;
  *(s32 *)data = temp_s2;
  if (D_00470570 != 0)
  {
    var_f0 = *((f32 *) (((s8 *) D_00470570) + 0x88F0));
  }
  else
  {
    var_f0 = (D_004703F4 != 3) ? 1.0f : 1.2f;
  }
  *(f32 *)(data + 4) = -var_f0;
  *(f32 *)(data + 8) = (f32) temp_s0;
  return 1;
}

