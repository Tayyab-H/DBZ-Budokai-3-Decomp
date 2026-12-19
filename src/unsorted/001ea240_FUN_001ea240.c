#include "m2c_prelude.h"

M2C_UNK FUN_001abcc0();
M2C_UNK memcpy_00125740();
extern s32 D_00470570;
extern s32 D_004705D8;
extern void *D_004705DC;
extern void *D_004B42C0[];

void FUN_001ea240(void *arg0)
{
  s8 *new_var;
  s8 temp_a0;
  void *temp_s0;
  if ((*((s32 *) (((s8 *) arg0) + 0x38))) & 1)
  {
    temp_a0 = *((s8 *) (((s8 *) arg0) + 0x35));
    new_var = (s8 *) arg0;
    if ((temp_a0 >= 0) && (temp_a0 < 4))
    {
      *((s8 *) (((s8 *) (D_00470570 + (temp_a0 * 0x2020))) + 0x2836)) = 0;
      FUN_001abcc0((D_00470570 + ((*((s8 *) (new_var + 0x35))) * 0x2020)) + 0x1B90);
    }
  }
  if (D_004705D8 < 0x20)
  {
    temp_s0 = D_004B42C0[D_004705D8];
    D_004705D8 += 1;
    memcpy_00125740(temp_s0, arg0, 0x40);
    *((void **) (((s8 *) temp_s0) + 0x3C)) = (void *) D_004705DC;
    D_004705DC = temp_s0;
  }
}


