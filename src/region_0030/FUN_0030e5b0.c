#include "m2c_prelude.h"
typedef struct tcb_record tcb_record;


M2C_UNK build_render_node_from_source(s32, float);
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern float D_00470710;
extern void FUN_0030e4d0();

void FUN_0030e5b0(tcb_record *record)
{
  u8 *arg0 = (u8 *)record;
  M2C_UNK *var_v1;
  s32 temp_a0;
  u8 *temp_s0;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0x34));
  temp_s0 = arg0 + 0x30;
  D_00470704 = temp_a0;
  D_0047070C = 0x3000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x3000);
  D_00470238 = 0;
  *((s32 *) (((s16 *) temp_s0) + 4)) = build_render_node_from_source(*(*((s32 **) (((s8 *) (*((u8 **) temp_s0))) + 0x14))), 0.0f);
  var_v1 = &FUN_0030e4d0;
  *((s32 *) (((s8 *) temp_s0) + 0xC)) = 0;
  if ((&FUN_0030e4d0) == ((void *) 0))
  {
    var_v1 = (void *) 0;
  }
  *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
}
