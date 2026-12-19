#include "m2c_prelude.h"

M2C_UNK set_audio_route_enabled();
extern u8 *D_00470570;
extern f32 D_004E0610[];
extern f32 D_004E0614[];

void initialize_character_audio_resource_requests(void)
{
  u8 *var_s3;
  s8 *new_var;
  M2C_UNK saved_reg_s2;
  M2C_UNK var_s2;
  s32 var_s1;
  u8 *temp_s0;
  var_s2 = saved_reg_s2;
  var_s1 = 0;
  temp_s0 = D_00470570;
  var_s3 = temp_s0 + 0x5C4;
  do
  {
    *((s32 *) (var_s3 + 8)) = -1;
    *((s32 *) (((s8 *) var_s3) + 0xC)) = 0;
    *((s16 *) (((s8 *) var_s3) + 0x16)) = -1;
    *((s32 *) (((s8 *) var_s3) + 0)) = 0x3F800000;
    *((s32 *) (((s8 *) var_s3) + 0x18)) = 0xBF800000;
    switch (var_s1)
    {
      case 0:

      case 1:
        var_s2 = 0;
        *((f32 *) (((s8 *) var_s3) + 4)) = (f32) (*D_004E0610);
        *((s32 *) (((s8 *) var_s3) + 8)) = var_s1;
        *((s16 *) (((s8 *) var_s3) + 0x14)) = 0x69;
        break;

      case 2:

      case 3:

      case 4:
        new_var = (s8 *) var_s3;
        var_s2 = 1;
        *((f32 *) (new_var + 4)) = (f32) (*D_004E0614);
        *((s32 *) (new_var + 8)) = -1;
        *((s16 *) (new_var + 0x14)) = -1;
        *((s32 *) (new_var + 0x1C)) = 0;
        break;

    }

    set_audio_route_enabled(var_s1, var_s2);
    var_s1 += 1;
    var_s3 += 0x20;
  }
  while (var_s1 < 5);
  *((s32 *) (((s8 *) temp_s0) + 0x66C)) = -1;
  *((s32 *) (((s8 *) temp_s0) + 0x670)) = 0;
  *((s16 *) (((s8 *) temp_s0) + 0x678)) = -1;
  *((s16 *) (((s8 *) temp_s0) + 0x67A)) = -1;
  *((s32 *) (((s8 *) temp_s0) + 0x664)) = 0x3F800000;
  *((s32 *) (((s8 *) temp_s0) + 0x67C)) = 0xBF800000;
  *((f32 *) (((s8 *) temp_s0) + 0x668)) = (f32) (*D_004E0614);
  *((s32 *) (((s8 *) temp_s0) + 0x66C)) = -1;
  *((s32 *) (((s8 *) temp_s0) + 0x680)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0x684)) = -1;
}


