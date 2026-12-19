#include "m2c_prelude.h"

M2C_UNK FUN_002f0870();
M2C_UNK FUN_002f0b00();
s32 build_render_node_from_source(s32, float);
M2C_UNK dispatch_registered_resource_format();
M2C_UNK release_file_request();
M2C_UNK relocate_resource_graph();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_0047096C;
extern void FUN_002f21b0();

void FUN_002f2350(u8 *arg0)
{
  M2C_UNK *var_v1;
  s32 temp_a0;
  s8 *temp_s0;
  u8 *temp_s0_2;
  s8 *new_var;
  u8 *temp_s1;
  temp_s0 = D_0047096C;
  temp_s1 = *((u8 **) (((s8 *) arg0) + 0x30));
  if ((*((s32 *) (((s8 *) temp_s0) + 0x14))) == 0)
  {
    if ((*((s16 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 8)))) + 4))) == 3)
    {
      *((s32 *) (((s8 *) temp_s0) + 0xC)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 0)))) + 0x54)));
      *((s32 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 0)))) + 0x54)) = 0;
      release_file_request(*((u8 **) (((s8 *) temp_s0) + 0)), 0);
      *((s32 *) (((s8 *) temp_s0) + 0)) = 0;
      new_var = (s8 *) temp_s0;
      *((s32 *) (new_var + 0x10)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (new_var + 4)))) + 0x54)));
      *((s32 *) (((s8 *) (*((u8 **) (new_var + 4)))) + 0x54)) = 0;
      release_file_request(*((u8 **) (new_var + 4)), 0);
      *((u8 **) (new_var + 4)) = (void *) 0;
      *((s32 *) (new_var + 0x14)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (new_var + 8)))) + 0x54)));
      *((s32 *) (((s8 *) (*((u8 **) (new_var + 8)))) + 0x54)) = 0;
      release_file_request(*((u8 **) (new_var + 8)), 0);
      *((u8 **) (new_var + 8)) = (void *) 0;
      relocate_resource_graph(*((s32 *) (new_var + 0xC)));
      dispatch_registered_resource_format(*((s32 *) (new_var + 0x10)));
      dispatch_registered_resource_format(*((s32 *) (new_var + 0x14)));
      goto block_3;
    }
  }
  else
  {
    block_3:
    temp_s0_2 = D_0047096C;

    temp_a0 = *((s32 *) (((s8 *) temp_s0_2) + 0x10));
    D_00470704 = temp_a0;
    D_0047070C = 0x5000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x5000);
    D_00470238 = 0;
    *((s32 *) (((s8 *) temp_s1) + 0)) = build_render_node_from_source(*(*((s32 **) (((s8 *) (*((u8 **) (((s8 *) temp_s0_2) + 0xC)))) + 0x14))), 0.0f);
    *((s8 *) (((s8 *) temp_s1) + 0x170)) = 1;
    *((s32 *) (((s8 *) temp_s1) + 0x118)) = 0x41F00000;
    var_v1 = temp_s1;
    *((s16 *) (((s8 *) var_v1) + 0x124)) = 0x21;
    FUN_002f0b00(temp_s1);
    FUN_002f0870(temp_s1);
    var_v1 = &FUN_002f21b0;
    if ((&FUN_002f21b0) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((M2C_UNK **) (arg0 + 0x1C)) = var_v1;
  }
}







