#include "m2c_prelude.h"

s32 FUN_0021c2a0();
M2C_UNK FUN_0022c550();
M2C_UNK set_resource_translation_context();
extern void *D_0046FDFC;
extern s32 D_00470238;
extern void *D_00470570;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_00259920(void *arg0)
{
  s32 temp_a0;
  void *temp_s0;
  unsigned short new_var;
  void *temp_s1;
  s8 *new_var2;
  temp_s0 = *((void **) (((s8 *) arg0) + 0x30));
  new_var2 = (s8 *) temp_s0;
  new_var2 = new_var2 + 0x18;
  temp_s1 = D_0046FDFC;
  ;
  if (((FUN_0021c2a0(0x80000000) == 0) || (FUN_0021c2a0(1) == 0)) || ((*((s16 *) (((s8 *) D_00470570) + 0x8944))) != 0))
  {
    return;
  }
  temp_a0 = *((s32 *) (((s8 *) temp_s1) + 0xE84));
  D_00470704 = temp_a0;
  D_0047070C = 0x04010000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x04010000);
  D_00470238 = (D_00470238 = 0);
  D_00470238 = 0;
  FUN_0022c550(*((s32 *) new_var2));
}








