#include "m2c_prelude.h"
s32 build_render_node_from_source(s32, float);
void *register_tcb(void *, void *, s32, s32, s32, void *);
M2C_UNK set_resource_translation_context(s32, s32);
extern u8 *D_0046FDFC;
extern u8 D_0046AF20[];
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern void FUN_00259b70();
extern void FUN_00259bb0();

s32 FUN_0025b1d0(s32 arg0, u8 *arg1)
{
  s32 index;
  u8 *context;
  u8 *entry;
  u8 *state;
  s32 new_var;
  s32 resource;
  new_var = *(*((s32 **) (arg1 + 0x2C)));
  context = D_0046FDFC;
  index = new_var;
  entry = register_tcb(&FUN_00259bb0, &FUN_00259b70, 0x3A30, 0x1000, 0x02000000, D_0046AF20);
  if (entry == 0)
  {
    return 1;
  }
  resource = *((s32 *) (context + 0xE60));
  D_00470704 = resource;
  D_0047070C = 0x04000000;
  D_00470708 = 0;
  set_resource_translation_context(resource, 0x04000000);
  D_00470238 = 0;
  state = entry + 0x30;
  *((s32 *) state) = 0;
  *((s32 *) (state + 4)) = build_render_node_from_source((*((s32 **) ((*((u8 **) (context + 0xE68))) + 0x14)))[index + 0x82], 0.0f);
  return 1;
}

