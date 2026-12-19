#include "m2c_prelude.h"
M2C_UNK FUN_0020e870();
M2C_UNK FUN_0020e8f0();
void retire_tcb_record(unsigned int);
extern s8 D_004703F4;
extern u8 *D_00470570;

void FUN_0025df20(u8 *arg0)
{
  u8 *p = arg0 + 0x30;
  s32 busy;
  f32 step;
  f32 t;
  s32 temp_a1;
  s32 temp_a3;
  u8 *new_var;
  if (D_00470570 != 0)
  {
    busy = *((s32 *) (D_00470570 + 0x88EC));
  }
  else
  {
    busy = 0;
  }
  if (busy == 0)
  {
    if ((*((f32 *) (p + 8))) != (-1.0f))
    {
      if (D_00470570 != 0)
      {
        step = *((f32 *) (D_00470570 + 0x88F0));
      }
      else
      {
        step = (D_004703F4 != 3) ? (1.0f) : (1.2f);
      }
      t = (*((f32 *) (p + 4))) + step;
      *((f32 *) (p + 4)) = (*((f32 *) (p + 4))) + step;
      if (!(t < (*((f32 *) (p + 8)))))
      {
        retire_tcb_record((unsigned int) arg0);
      }
    }
    temp_a3 = *((s32 *) (p + 0x18));
    new_var = D_00470570 + 0x8934;
    temp_a1 = *((s32 *) (new_var + ((*((s32 *) (p + 0x10))) * 4)));
    if (temp_a3 == 1)
    {
      FUN_0020e870(*((s32 *) p), (temp_a1 + (temp_a3 * 0x680)) + 0x650, *((s32 *) (p + 0x14)), temp_a3);
      return;
    }
    FUN_0020e8f0(*((s32 *) p), temp_a1, *((s32 *) (p + 0x14)), temp_a3);
  }
}

