#include "m2c_prelude.h"
s32 FUN_001c7570(s32, s32);
typedef struct SceneActionAsset SceneActionAsset;
s32 FUN_00253600(const SceneActionAsset *, s32);
extern const s32 D_00450070[];
extern u8 *D_0046FDFC;
s32 FUN_0023f610(u32 arg0)
{
  u8 *var_a1;
  u8 *new_var;
  s32 var_s0;
  s32 var_s5;
  unsigned int var_s5_2;
  s32 var_s4_2;
  int var_s4;
  s32 var_v0;
  u8 *temp_s1;
  const s32 *scan;
  var_s0 = 0;
  var_s5 = 0;
  var_a1 = ((u8 **)(D_0046FDFC + 0xEC0))[arg0];
  temp_s1 = *(*((u8 ***) (((s8 *) var_a1) + 8)));
  new_var = temp_s1;
  new_var = new_var + 4;
  if (0 < (*((s8 *) (temp_s1 + 0xD))))
  {
    var_s4 = 0;
    do
    {
      if (FUN_001c7570((s32)arg0, *((s16 *) ((*((s32 *) (temp_s1 + 8))) + var_s4))) != 0)
      {
        var_s0 += FUN_00253600((const SceneActionAsset *)var_a1, *((s16 *) ((*((s32 *) (temp_s1 + 8))) + var_s4)));
      }
      var_s5 += 1;
      var_s4 += 2;
    }
    while (var_s5 < (*((s8 *) (temp_s1 + 0xD))));
  }
  var_s4_2 = 0;
  if (var_s4_2 < *((s8 *) (temp_s1 + 0xC)))
  {
    var_s5_2 = 0;
    do
    {
      if (FUN_001c7570((s32)arg0, *((s16 *) ((*((s32 *) new_var)) + var_s5_2))) != 0)
      {
        var_v0 = FUN_00253600((const SceneActionAsset *)var_a1, *((s16 *) ((*((s32 *) new_var)) + var_s5_2)));
        if ((var_v0 == 0) && ((*D_00450070) != 0))
        {
          s32 id = *((s16 *) ((*(u8 **)new_var) + var_s5_2));
          scan = D_00450070;
          do
          {
            if ((*scan) == id)
            {
              var_v0 = 1;
              break;
            }
            scan++;
          }
          while ((*scan) != 0);
        }
        var_s0 += var_v0;
      }
      var_s4_2 += 1;
      var_s5_2 += 2;
    }
    while (var_s4_2 < *((s8 *) (temp_s1 + 0xC)));
  }
  return var_s0;
}
