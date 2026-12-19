#include "m2c_prelude.h"

M2C_UNK FUN_0012f2c0();
f32 FUN_001b04d0();
u8 *allocate_scene_render_state_record();
s32 get_current_collision_scene_record_plus_10(void);
M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
M2C_UNK render_scene_resource_with_callback();
M2C_UNK set_render_source_vector();
M2C_UNK set_scene_render_source_addresses();
extern M2C_UNK D_001F9DF0[];
extern u8 *D_00470570;

void update_character_scene_render_fades(void)
{
  u8 *new_var;
  u8 *var_s5;
  f32 temp_f0;
  s32 var_s7;
  u8 *temp_s2;
  u8 *temp_s4;
  u8 *temp_s6;
  s32 var_s3;
  u8 *new_var2;
  u8 *var_s1;
  f32 *fade;
  temp_s6 = D_00470570;
  new_var = temp_s6;
  var_s5 = temp_s6 + 0x830;
  if (((*((s8 *) (temp_s6 + 0x8975))) != 1) && ((*((f32 *) (temp_s6 + 0x8930))) < 1.0f))
  {
    if ((*((s32 *) (temp_s6 + 0x88D8))) < 3)
    {
      set_render_source_vector(get_current_collision_scene_record_plus_10());
      set_scene_render_source_addresses(temp_s6, new_var + 0x60);
      var_s7 = 0;
      if (0 < (*((s32 *) (new_var + 0x88D8))))
      {
        outer_loop:
        {
          push_vu_register_state(var_s5);
          var_s3 = 0;
          var_s1 = var_s5;
          fade = (f32 *) (new_var + 0x8930);
          inner_loop:
          {
            temp_s4 = var_s1 + 0x650;
            if ((((*((s8 *) (var_s1 + 0xCBC))) == 0) && ((*((s8 *) (temp_s4 + 0x66D))) == 0)) && ((*((s8 *) (temp_s4 + 0x66E))) == 0))
            {
              new_var2 = allocate_scene_render_state_record(*((s32 *) (temp_s4 + 0x530)));
              temp_s2 = new_var2;
              temp_f0 = (1.0f - (*fade)) * FUN_001b04d0(temp_s4);
              *((f32 *) (temp_s2 + 0xEC)) = temp_f0;
              if (!(temp_f0 <= 0.0f))
              {
                render_scene_resource_with_callback(temp_s2, D_001F9DF0);
              }
            }
            var_s3++;
            var_s1 += 0x680;
          }

          if (var_s3 < 2)
          {
            goto inner_loop;
          }
          pop_vu_register_states(1);
          var_s7++;
          var_s5 += 0x2020;
        }

        if (var_s7 < (*((s32 *) (new_var + 0x88D8))))
        {
          goto outer_loop;
        }
      }
    }
    FUN_0012f2c0();
  }
}


