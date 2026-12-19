#include "m2c_prelude.h"

M2C_UNK FUN_002b5460();
s32 build_render_node_from_source(s32 arg0, f32 arg1);
M2C_UNK dispatch_registered_resource_format();
M2C_UNK release_file_request();
M2C_UNK relocate_resource_graph();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern void *D_00470908;
extern void FUN_002b5d20();

void FUN_002b5dc0(void *arg0)
{
  s8 *new_var3;
  s8 *new_var;
  s8 *new_var2;
  M2C_UNK *var_v1;
  s32 temp_a0;
  void *temp_s0;
  void *temp_s1;
  temp_s0 = *((void **) (((s8 *) arg0) + 0x30));
  temp_s1 = D_00470908;
  new_var = (s8 *) temp_s1;
  new_var2 = (s8 *) temp_s1;
  FUN_002b5460();
  if ((*((s32 *) (new_var2 + 0x18))) == 0)
  {
    if ((*((s16 *) (((s8 *) (*((void **) (new_var2 + 0x10)))) + 4))) == 3)
    {
      *((void **) (new_var2 + 0x14)) = (void *) (*((void **) (((s8 *) (*((void **) (new_var2 + 0xC)))) + 0x54)));
      *((void **) (((s8 *) (*((void **) (new_var2 + 0xC)))) + 0x54)) = (void *) 0;
      release_file_request(*((void **) (new_var2 + 0xC)), 0);
      *((void **) (new_var2 + 0xC)) = (void *) 0;
      *((s32 *) (new_var2 + 0x18)) = (s32) (*((s32 *) (((s8 *) (*((void **) (new_var2 + 0x10)))) + 0x54)));
      *((s32 *) (((s8 *) (*((void **) (new_var2 + 0x10)))) + 0x54)) = 0;
      release_file_request(*((void **) (new_var2 + 0x10)), 0);
      *((void **) (new_var2 + 0x10)) = (void *) 0;
      relocate_resource_graph(*((void **) (new_var + 0x14)));
      dispatch_registered_resource_format(*((s32 *) (new_var2 + 0x18)));
      goto block_3;
      D_00470708 = 0;
      D_00470238 = 0;
    }
  }
  else
  {
    block_3:
    temp_a0 = *((s32 *) (new_var2 + 0x18));

    D_00470704 = temp_a0;
    D_0047070C = 0xFF00;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0xFF00);
    new_var3 = (s8 *) arg0;
    new_var3 = new_var3 + 0x1C;
    D_00470238 = 0;
    *((s32 *) (((s8 *) temp_s0) + 0xC)) = build_render_node_from_source(*(*((s32 **) (((s8 *) (*((void **) (new_var2 + 0x14)))) + 0x14))), 0.0f);
    *((s32 *) (new_var2 + 0x28)) = 2;
    var_v1 = (M2C_UNK *) (&FUN_002b5d20);
    if ((&FUN_002b5d20) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((M2C_UNK **) new_var3) = var_v1;
  }
}





