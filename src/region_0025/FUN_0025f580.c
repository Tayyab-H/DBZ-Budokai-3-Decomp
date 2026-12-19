#include "m2c_prelude.h"

M2C_UNK FUN_0020efb0();
extern s8 D_004703F4;
extern u8 *D_00470570;
extern void FUN_0025f4b0();

static inline f32 getspd(void)
{
  if (D_00470570 != 0) return *((f32 *) (D_00470570 + 0x88F0));
  else if (D_004703F4 == 3) return 1.2f;
  else return 1.0f;
}

s32 FUN_0025f580(u8 *arg0, u8 *arg1)
{
  u8 *temp_v0;
  s32 temp_a1;
  f32 var_f0;
  f32 var_f1;
  f32 temp_f1;
  s32 var_v0;
  temp_v0 = *((u8 **) (arg1 + 0x2C));
  temp_a1 = *((s32 *) (temp_v0 + 0));
  *((s8 *) (arg0 + 0x2A)) = (s8) (*((s32 *) (temp_v0 + 4)));
  if (D_00470570 != 0)
  {
    var_f0 = *((f32 *) (D_00470570 + 0x88F0));
  }
  else
  {
    var_f0 = (D_004703F4 != 3) ? (1.0f) : (1.2f);
  }
  *((f32 *) (arg0 + 0x2C)) = -var_f0;
  *((f32 *) (arg0 + 0x30)) = (f32) temp_a1;
  *((void **) (arg0 + 0x10)) = (void *) (&FUN_0025f4b0);
  var_v0 = (D_00470570 != 0) ? *((s32 *) (D_00470570 + 0x88EC)) : 0;
  if (var_v0 == 0)
  {
    if ((*((f32 *) (arg0 + 0x30))) != (-1.0f))
    {
      var_f1 = (D_00470570 != 0) ? (*((f32 *) (D_00470570 + 0x88F0))) : ((D_004703F4 != 3) ? (1.0f) : (1.2f));
      temp_f1 = (*((f32 *) (arg0 + 0x2C)) = (*((f32 *) (arg0 + 0x2C))) + var_f1);
      if (!(temp_f1 < (*((f32 *) (arg0 + 0x30)))))
      {
        *((void **) (arg0 + 0x10)) = (void *) 0;
        return 1;
      }
    }
    FUN_0020efb0(*((s8 *) (arg0 + 0x2A)));
  }
  return 3;
}


