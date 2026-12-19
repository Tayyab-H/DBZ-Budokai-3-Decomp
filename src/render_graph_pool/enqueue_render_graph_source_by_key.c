#include "m2c_prelude.h"

s32 build_render_node_from_source(s32 arg0, f32 arg1);
M2C_UNK memset_001258f8();
extern s32 D_004706F4;
extern s32 D_004706F8;
extern s32 D_00470700;
extern u32 *D_0058BB64[4];

u8 *enqueue_render_graph_source_by_key(s32 arg0, s32 arg1, s32 arg2, u32 arg3)
{
  s32 temp_v1;
  u32 *var_a0;
  u8 *temp_s0;
  temp_v1 = D_004706F8;
  temp_v1 = temp_v1 + 1;
  temp_s0 = (unsigned char *) (*((s32 *) (D_004706F4 + (D_004706F8 * 4))));
  D_004706F8 = temp_v1;
  if (temp_v1 == D_00470700)
  {
    D_004706F8 = 0;
  }
  memset_001258f8(temp_s0, 0, 0x20);
  *((s32 *) (((s8 *) temp_s0) + 0x18)) = build_render_node_from_source(arg0, 0.0f);
  *((u32 *) (((s8 *) temp_s0) + 0)) = arg3;
  *((s32 *) (((s8 *) temp_s0) + 4)) = arg1;
  *((s32 *) (((s8 *) temp_s0) + 8)) = arg2;
  var_a0 = D_0058BB64[0];
  if (((u32) (*var_a0)) <= arg3)
  {
    do
    {
      var_a0 = *((u32 **) (((s8 *) var_a0) + 0x14));
    }
    while (arg3 >= ((u32) (*var_a0)));
  }
  *((u8 **) (((s8 *) temp_s0) + 0x10)) = (u8 *) (*((u8 **) (((s8 *) var_a0) + 0x10)));
  *((u8 **) (((s8 *) (*((u8 **) (((s8 *) var_a0) + 0x10)))) + 0x14)) = temp_s0;
  *((u8 **) (((s8 *) var_a0) + 0x10)) = temp_s0;
  *((u32 **) (((s8 *) temp_s0) + 0x14)) = var_a0;
  return temp_s0;
}

