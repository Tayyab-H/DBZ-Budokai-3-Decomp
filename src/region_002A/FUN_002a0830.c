#include "m2c_prelude.h"

s32 acquire_render_record_node(s32, float);
s32 build_render_node_from_source(s32, float);
M2C_UNK set_render_record_value(s32, s32, float);
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_004708CC;

void FUN_002a0830(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  u8 *temp_s1;
  long long new_var2;
  s32 *temp_a2;
  s32 temp_a0;
  s8 *new_var;
  s32 temp_a0_2;
  s32 temp_a1;
  s32 temp_a1_2;
  s32 temp_a3;
  s32 temp_s1_2;
  s32 temp_s4;
  u8 *temp_s0;
      if ((*((s32 *) (((s8 *) D_004708CC) + 0))) == 0 ||
      (*((s32 *) (((s8 *) D_004708CC) + 0xC))) == 0)
      return;
    {
      temp_a3 = *((s32 *) (((s8 *) D_004708CC) + 0x4C));
      temp_a2 = (int *) (temp_a3 + (arg0 * 4));
      temp_a0_2 = arg1 * 0x2C;
      temp_s0 = (unsigned char *) ((*((s32 *) (((s8 *) D_004708CC) + 0x58))) + (arg1 * 0x30));
      temp_s1 = (unsigned char *) ((*temp_a2) + temp_a0_2);
      *((s32 *) (((s8 *) temp_s1) + 0)) = arg2;
      *((s32 *) (((s8 *) temp_s1) + 4)) = arg3;
      new_var = (s8 *) temp_s0;
      *((s32 *) (((s8 *) temp_s1) + 0x24)) = 0;
      *((s32 *) (((s8 *) temp_s1) + 0x28)) = 0;
      if (arg2 >= 0)
      {
        temp_s4 = *((s32 *) (((s8 *) temp_s0) + 0x20));
        temp_a1 = *((s32 *) (new_var + 0x1C));
        temp_a0 = *((s32 *) (new_var + 0x18));
        D_00470704 = temp_a0;
        D_0047070C = temp_a1;
        D_00470708 = temp_s4;
        set_resource_translation_context(temp_a0, temp_a1, temp_a2, temp_a3);
        D_00470238 = temp_s4;
        *((s32 *) (temp_s1 + 0x1C)) = acquire_render_record_node(*((s32 *) ((*((s32 *) (((s8 *) (*((u8 **) (new_var + 0x14)))) + 0x1C))) + (arg2 * 4))), 0);
        set_render_record_value(*((s32 *) (((s8 *) temp_s1) + 0x1C)), 1, 0);
      }
      if (arg3 >= 0)
      {
        temp_s1_2 = *((s32 *) (new_var + 0x20));
        temp_a1_2 = *((s32 *) (new_var + 0x1C));
        temp_a0_2 = *((s32 *) (new_var + 0x18));
        D_00470704 = temp_a0_2;
        D_0047070C = temp_a1_2;
        D_00470708 = temp_s1_2;
        set_resource_translation_context(temp_a0_2, temp_a1_2);
        D_00470238 = temp_s1_2;
        if ((*((s32 *) (new_var + 0x10))) == 0)
        {
          *((s32 *) (new_var + 0x10)) = build_render_node_from_source(new_var2 = *((s32 *) ((*((s32 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 0x14)))) + 0x14))) + (arg3 * 4))), 0);
        }
        set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0x10)), 1, 0);
      }
    }
    return;
}





