#include "m2c_prelude.h"

M2C_UNK FUN_002c0490();
M2C_UNK FUN_002e4d60();
s32 acquire_render_record_node(s32, float);
s32 build_render_node_from_source(s32, float);
M2C_UNK collect_render_node_graph();
s32 get_audio_route_state();
M2C_UNK set_resource_translation_context();
extern u8 D_0046F4B8[];
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u16 D_00492FCE[];
extern u16 D_0049302E[];
extern u16 D_00493086[];
extern u16 D_004930E6[];
extern void FUN_002e5c20(u8 *);
typedef struct Obj { u8 pad[0x1C]; void (*cb)(u8 *); u8 pad2[0x10]; u8 *s1; } Obj;

void FUN_002e6280(Obj *arg0)
{
  M2C_UNK *var_v1;
  s32 temp_a0_2;
  short new_var2;
  s8 *new_var;
  s32 temp_a0_3;
  long temp_a0_4;
  s32 temp_a0_5;
  u16 var_s0;
  u8 temp_a0;
  u8 *temp_s1;
  temp_s1 = arg0->s1;
  temp_a0 = *((u8 *) (((s8 *) temp_s1) + 0xCD));
  var_s0 = 0;
  if (temp_a0 & 1)
  {
    var_s0 |= (u16) ((*D_00492FCE) | (*D_0049302E));
  }
  if (temp_a0 & 2)
  {
    var_s0 |= (u16) ((*D_00493086) | (*D_004930E6));
  }
  FUN_002e4d60(temp_s1);
  if ((get_audio_route_state(*((s32 *) (((s8 *) temp_s1) + 0x110))) != 5) && (!((var_s0 & 0xFFFF) & (0x50A0 & 0xFFFFFFFFu))))
  {
    return;
  }
  {
    *((s16 *) (((s8 *) (*((u8 **) (((s8 *) temp_s1) + 0x114)))) + 0x34)) = (s16) (*((s16 *) (((s8 *) temp_s1) + 0xF0)));
    *((s8 *) (((s8 *) temp_s1) + 0xCE)) = 0;
    temp_a0_2 = *((s32 *) (((s8 *) temp_s1) + 4));
    D_00470704 = temp_a0_2;
    D_0047070C = 0x7000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0_2, 0x7000);
    D_00470238 = 0;
    new_var = (s8 *) temp_s1;
    temp_a0_3 = *((s32 *) (new_var + 0x14));
    if (temp_a0_3 != 0)
    {
      collect_render_node_graph(temp_a0_3, 0);
    }
    *((s32 *) (new_var + 0x14)) = build_render_node_from_source(*((s32 *) ((*((u8 **) ((*((u8 **) new_var)) + 0x14))) + 0x14)), 0.0f);
    FUN_002c0490(*((s32 *) (new_var + 8)), -1);
    *((s8 *) (new_var + 0xF4)) = 2;
    temp_a0_4 = *((s32 *) (new_var + 4));
    D_00470704 = temp_a0_4;
    D_0047070C = 0x7000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0_4, 0x7000);
    D_00470238 = 0;
    temp_a0_5 = *((s32 *) (new_var + 0x20));
    if (temp_a0_5 != 0)
    {
      collect_render_node_graph(temp_a0_5, 0);
    }
    *((s32 *) (((s8 *) temp_s1) + 0x20)) = acquire_render_record_node((*((s32 **) ((*((u8 **) new_var)) + 0x1C)))[D_0046F4B8[*((s16 *) (new_var + 0xF0))]], 0.0f);
    {
      void (*fp)(u8 *) = FUN_002e5c20;
      arg0->cb = (fp == 0) ? 0 : fp;
    }
  }
}






