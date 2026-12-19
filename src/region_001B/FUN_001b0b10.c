#include "m2c_prelude.h"
#include "character_animation_action_abi.h"
f32 query_collision_height(s32, f32, f32);
M2C_UNK release_character_render_context_and_components();
M2C_UNK reset_character_audio_resource_requests();
M2C_UNK reset_character_audio_route_gains();
M2C_UNK reset_character_meta_control_state();
M2C_UNK reset_character_shot_control_runtime();
M2C_UNK update_character_resource_component_bindings();
extern u8 *D_00470570;

s32 FUN_001b0b10(s32 *arg0)
{
  u8 *new_var;
  u8 *p;
  u8 *a;
  u8 *v;
  s32 i;
  p = D_00470570;
  if (p == 0)
  {
    return 0;
  }
  if ((*arg0) != (*((s16 *) (p + 0x8946))))
  {
    return 0;
  }
  *((s32 *) (p + 0x8914)) = 0;
  reset_character_meta_control_state(0);
  *((s8 *) (p + 0x8AAD)) = 1;
  *((s8 *) (p + 0x8AAE)) = 0;
  *((s8 *) (p + 0x8AAF)) = 0;
  *((s16 *) (p + 0x894C)) = 0;
  *((s16 *) (p + 0x894E)) = 0;
  *((s16 *) (p + 0x8950)) = 0;
  *((s16 *) (p + 0x8952)) = 0;
  reset_character_audio_resource_requests(0);
  reset_character_audio_route_gains(0);
  v = p + 0x8960;
  /* VU0 macro code */
asm {
sqc2 vf0, 0(v)
}
  *((f32 *) (p + 0x8964)) = query_collision_height(0, *((f32 *) (p + 0x8960)), *((f32 *) (p + 0x8968)));
  a = *((u8 **) (p + 0x8934));
  if ((*((s8 *) (a + 0x1FF8))) == (-1))
  {
    *((s16 *) (p + 0x8950)) = 1;
    *((s8 *) (a + 0x1FF8)) = 2;
    FUN_001dd680(a, 0);
  }
  else
  {
    reset_character_shot_control_runtime(a);
  }
  i = 0;
  goto test;
  loop:
  {
    new_var = p + (((u32) i) * 0x2020);
    v = new_var;
    a = v + 0x830;
    if ((*((s8 *) (v + 0x2828))) != (-1))
    {
      *((s8 *) (a + 0x1FF8)) = 0;
    }
    *((s8 *) (a + 0xCBE)) = 0;
    *((s8 *) (a + 0x183F)) = -1;
    release_character_render_context_and_components(a, -1);
    i++;
  }

  test:
  if (i < (*((s32 *) (p + 0x88D8))))
  {
    goto loop;
  }

  update_character_resource_component_bindings(*((u8 **) (p + 0x8934)), -1, *((u8 **) (p + 0x8938)));
  update_character_resource_component_bindings(*((u8 **) (p + 0x8938)), -1, *((u8 **) (p + 0x8934)));
  return 0;
}
