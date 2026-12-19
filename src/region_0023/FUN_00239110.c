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

void FUN_00239110(void *arg0)
{
  s32 temp_a0;
  s32 new_var[2];
  s32 temp_a0_3;
  s32 var_s2;
  s8 *new_var2[2];
  new_var2[0] = D_0046FDFC;
  new_var2[1] = ((s8 *) arg0) + 0x30;
  ;
  if ((((*((s8 *) (((s8 *) D_00470570) + 0x8975))) != 1) && (FUN_0021c2a0(4) != 0)) && ((*((s32 *) (((s8 *) (*((void **) new_var2[1]))) + 8))) >= 2))
  {
    set_render_dispatch_mode(1);
    temp_a0 = *((s32 *) (((s8 *) new_var2[0]) + 0xE84));
    D_00470704 = temp_a0;
    D_00470708 = 0;
    D_0047070C = 0x04010000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x04010000);
    D_00470238 = 0;
    var_s2 = 0;
    new_var[0] = 0;
    do
    {
      new_var[1] = *((s32 *) (((s8 *) (((s8 *) (*((void **) new_var2[1]))) + new_var[0])) + 0xC));
      if (new_var[1] != 0)
      {
        render_record_if_active(new_var[1]);
      }
      var_s2 += 1;
      new_var[0] += 4;
    }
    while (var_s2 < 3);
    temp_a0_3 = *((s32 *) (((s8 *) (*((void **) new_var2[1]))) + 0x18));
    if (temp_a0_3 != 0)
    {
      render_record_if_active(temp_a0_3);
    }
    set_render_dispatch_mode(0);
  }
}





