#include "m2c_prelude.h"
M2C_UNK FUN_002800f0();
s32 FUN_003105a0();
s32 acquire_render_record_node(s32, float);
M2C_UNK begin_fade_decrement_with_callbacks();
s32 build_render_node_from_source(s32, float);
M2C_UNK dispatch_registered_resource_format();
s32 register_tcb(void *, s32, s32, s32, s32, void *);
M2C_UNK release_file_request();
M2C_UNK relocate_resource_graph();
M2C_UNK set_resource_translation_context();
extern M2C_UNK D_0027F890[];
extern M2C_UNK D_0027F8A0[];
extern M2C_UNK D_0046B700[];
extern M2C_UNK D_0046B710[];
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern u8 *D_00470818;
extern void FUN_0027feb0();

void FUN_002802e0(u8 *arg0)
{
  M2C_UNK *var_v1;
  u8 *state;
  u8 *new_var;
  u8 *render;
  s32 resource;
  s16 status;
  u8 *new_var2;
  render = *((u8 **) (arg0 + 0x38));
  new_var2 = D_00470818;
  new_var = new_var2;
  state = new_var;
  status = *((s16 *) ((*((u8 **) (state + 4))) + 4));
  if (status != 3)
  {
    return;
  }
  if (FUN_003105a0(status) != 1)
  {
    return;
  }
  {
    *((s32 *) (state + 8)) = *((s32 *) ((*((u8 **) (state + 0))) + 0x54));
    *((s32 *) ((*((u8 **) (state + 0))) + 0x54)) = 0;
    release_file_request(*((u8 **) (state + 0)), 0);
    *((u8 **) (state + 0)) = 0;
    *((s32 *) (state + 0xC)) = *((s32 *) ((*((u8 **) (state + 4))) + 0x54));
    *((s32 *) ((*((u8 **) (state + 4))) + 0x54)) = 0;
    release_file_request(*((u8 **) (state + 4)), 0);
    *((u8 **) (state + 4)) = 0;
    relocate_resource_graph(*((s32 *) (state + 8)));
    dispatch_registered_resource_format(*((s32 *) (state + 0xC)));
    begin_fade_decrement_with_callbacks(-1, 0, 0);
    *((s32 *) (state + 0x10)) = register_tcb(D_0027F8A0, 0, 0x1001, 8, 2, D_0046B700);
    *((s32 *) (state + 0x18)) = register_tcb(D_0027F890, 0, 0x3000, 8, 2, D_0046B710);
    state = D_00470818;
    resource = *((s32 *) (state + 0xC));
    D_00470704 = resource;
    D_0047070C = 0x2000;
    D_00470708 = 0;
    set_resource_translation_context(resource, 0x2000);
    D_00470238 = 0;
    *((s32 *) (render + 0xC)) = acquire_render_record_node(*(*((s32 **) ((*((u8 **) (state + 8))) + 0x1C))), 0.0f);
    *((s32 *) (render + 0x10)) = build_render_node_from_source(*(*((s32 **) ((*((u8 **) (state + 8))) + 0x14))), 0.0f);
    FUN_002800f0(arg0);
    var_v1 = &FUN_0027feb0;
    if ((&FUN_0027feb0) == ((void *) 0))
    {
      var_v1 = 0;
    }
    *(((M2C_UNK **) arg0) + 7) = var_v1;
  }
}


