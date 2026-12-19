#include "m2c_prelude.h"

f32 FUN_002b06a0();
s32 acquire_render_record_node(s32, f32);
M2C_UNK release_file_request();
M2C_UNK relocate_resource_graph(u8 *);
M2C_UNK set_render_record_value(s32, s32, f32);
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_004708D0;
extern void FUN_002a7cb0();

void FUN_002a7f70(u8 *arg0)
{
  M2C_UNK *var_v1;
  s32 temp_a0;
  s8 *new_var;
  u8 *temp_a1;
  u8 *temp_s0;
  temp_s0 = D_004708D0;
  new_var = (s8 *) temp_s0;
  if ((*((f32 *) (new_var + 0x98))) == 0.0f)
  {
    *((f32 *) (new_var + 0x98)) = (f32) ((*((f32 *) (new_var + 0x98))) + FUN_002b06a0());
    return;
  }
  temp_a1 = *((u8 **) (new_var + 0x6C));
  if (((*((s16 *) (((s8 *) (*((u8 **) (new_var + 0x6C)))) + 4))) == 3) && ((*((s16 *) (((s8 *) (*((u8 **) (new_var + 0x70)))) + 4))) == 3))
  {
    *((u8 **) (new_var + 0x74)) = (u8 *) (*((u8 **) (((s8 *) temp_a1) + 0x54)));
    *((s32 *) (new_var + 0x78)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (new_var + 0x70)))) + 0x54)));
    relocate_resource_graph(*((u8 **) (new_var + 0x74)));
    *((u8 **) (((s8 *) (*((u8 **) (new_var + 0x6C)))) + 0x54)) = (void *) 0;
    *((s32 *) (((s8 *) (*((u8 **) (new_var + 0x70)))) + 0x54)) = 0;
    release_file_request(*((u8 **) (new_var + 0x6C)), 0);
    release_file_request(*((u8 **) (new_var + 0x70)), 0);
    *((u8 **) (new_var + 0x6C)) = (void *) 0;
    *((u8 **) (new_var + 0x70)) = (void *) 0;
    temp_a0 = *((s32 *) (new_var + 0x78));
    D_00470704 = temp_a0;
    D_0047070C = 0x870000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x870000);
    D_00470238 = 0;
    *((s32 *) (new_var + 0x88)) = acquire_render_record_node(*((s32 *) (((s8 *) (*((u8 **) (((s8 *) (*((u8 **) (new_var + 0x74)))) + 0x1C)))) + 0x30)), 0.0f);
    *((s32 *) (new_var + 0x8C)) = acquire_render_record_node(*((s32 *) (((s8 *) (*((u8 **) (((s8 *) (*((u8 **) (new_var + 0x74)))) + 0x1C)))) + 0x34)), 0.0f);
    *((s32 *) (new_var + 0x7C)) = 0;
    *((f32 *) (new_var + 0x98)) = 0.0f;
    set_render_record_value(*((s32 *) (new_var + 0x88)), 1, 0.0f);
    set_render_record_value(*((s32 *) (new_var + 0x8C)), 1, 0.0f);
    var_v1 = &FUN_002a7cb0;
    if ((&FUN_002a7cb0) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}

