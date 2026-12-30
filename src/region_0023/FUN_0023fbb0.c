#include "m2c_prelude.h"
void FUN_0023d680(void);
void collect_and_render_records_for_node(u8 *);
void set_render_runtime_float_pair_00470718(f32, f32);
extern u8 *D_00470570;
extern f32 D_00470690;
extern f32 D_00470694;
extern u8 D_0058BF70[];

typedef struct {f32 second, first;} FloatPair;
void FUN_0023fbb0(void)
{
  s32 var_s0; u8 *var_s1; u8 *temp_a0;
  FloatPair pair; pair.first=D_00470690; pair.second=D_00470694; set_render_runtime_float_pair_00470718(*(f32 *)((u8 *)&pair + 4), *(f32 *)((u8 *)&pair + 0));
  FUN_0023d680();
  set_render_runtime_float_pair_00470718(0.0f, 0.0f);
  var_s0 = 0;
  if (0 < (*((s32 *) (D_00470570 + 0x88D8))))
  {
    var_s1 = D_0058BF70;
    do
    {
      if ((*((s16 *) (D_00470570 + 0x8944))) == 0)
      {
        temp_a0 = *((u8 **) (var_s1 + 0x26C));
        if (temp_a0 != 0)
        {
          collect_and_render_records_for_node(temp_a0);
        }
      }
      var_s0 += 1;
      var_s1 += 0x64;
    }
    while (var_s0 < (*((s32 *) (D_00470570 + 0x88D8))));
  }
}

