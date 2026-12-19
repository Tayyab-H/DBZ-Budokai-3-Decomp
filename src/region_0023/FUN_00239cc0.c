#include "m2c_prelude.h"

s32 FUN_0021c2a0();
M2C_UNK render_record_if_active();
M2C_UNK set_render_dispatch_mode();
M2C_UNK set_resource_translation_context();
extern void *D_0046FDFC;
extern s32 D_00470238;
extern void *D_00470570;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_00239cc0(void *arg0)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 new_var2[2];
  void *temp_s1;
  void **new_var;
  temp_s1 = D_0046FDFC;
  new_var = &(*((void **) (((s8 *) arg0) + 0x30)));
  if (((*((s8 *) (((s8 *) D_00470570) + 0x8975))) != 1) && (FUN_0021c2a0(8) != 0))
  {
    set_render_dispatch_mode(1);
    temp_a0 = *((s32 *) (((s8 *) temp_s1) + 0xE84));
    D_00470704 = temp_a0;
    D_0047070C = 0x04010000;
    D_00470708 = (D_00470708 = 0);
    set_resource_translation_context(temp_a0, 0x04010000);
    D_00470238 = 0;
    D_00470238 = 0;
    temp_a0_2 = *((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0x30)))) + 0x1C));
    if (temp_a0_2 != 0)
    {
      render_record_if_active(temp_a0_2);
    }
    new_var2[0] = 0;
    new_var2[1] = 0;
    do
    {
      temp_a0_3 = *((s32 *) (((s8 *) (((s8 *) (*new_var)) + new_var2[1])) + 0xC));
      if (temp_a0_3 != 0)
      {
        render_record_if_active(temp_a0_3);
      }
      new_var2[0] += 1;
      new_var2[1] += 4;
    }
    while (new_var2[0] < 4);
    set_render_dispatch_mode(0);
  }
}









