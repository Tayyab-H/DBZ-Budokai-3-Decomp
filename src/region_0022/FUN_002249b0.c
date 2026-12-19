#include "m2c_prelude.h"

u8 * FUN_0021c3e0();
extern u8 *D_0046FDFC;
extern u8 *D_00470570;
typedef struct { u8 pad0[0x12]; u16 flags; u8 pad14[0xB8 - 0x14]; } Ent;
extern Ent D_00492FC0[];
extern s8 D_0058BB34[];
extern s32 D_0058BB38[];

unsigned int FUN_002249b0(void)
{
  s32 var_s3;
  s16 temp_a0_2;
  s16 temp_a1;
  int new_var2;
  s32 temp_a0_3;
  u16 temp_a0;
  u32 var_v0;
  s32 var_s2;
  unsigned int new_var;
  s32 var_s0;
  s8 *new_var4;
  var_s3 = 0;
  if ((*((s32 *) (((s8 *) D_0046FDFC) + 0xE30))) & 2)
  {
    new_var4 = D_0058BB34;
    return 0;
  }
  temp_a1 = *((s16 *) (((s8 *) D_0046FDFC) + 0xE40));
  if (temp_a1 != (-1))
  {
    temp_a0 = D_00492FC0[temp_a1].flags;
    if ((temp_a0 & 0x502) == 0x502)
    {
      if ((*D_0058BB38) == 0)
      {
        var_s3 = 1;
      }
      *D_0058BB38 ^= 1;
    }
    if ((temp_a0 & 8) && ((*D_0058BB38) == 0))
    {
      *D_0058BB38 = 1;
      var_s3 = 1;
      *D_0058BB34 = 0;
    }
  }
  else
  {
    var_s2 = 0;
    new_var2 = 0U;
    new_var = 0;
    var_s0 = 0;
    ;
    if ((0 < (((*((s32 *) (((s8 *) D_00470570) + 0x88D8))) - 1) + 1)) != new_var2)
    {
      do
      {
        temp_a0_2 = *((s16 *) (((s8 *) FUN_0021c3e0(var_s0)) + 0x1A));
        if (temp_a0_2 != (-1))
        {
          var_v0 = D_00492FC0[temp_a0_2].flags;
        }
        else
        {
          var_v0 = 0;
        }
        temp_a0_3 = var_v0 & 0xFFFF;
        if ((temp_a0_3 & 0x502) == 0x502)
        {
          var_s2 = 1;
        }
        if (temp_a0_3 & 8)
        {
          new_var = 1;
          var_v0 = temp_a0_3;
          *D_0058BB34 = var_v0;
          *D_0058BB34 = 0;
        }
        var_s0 += 1;
        var_s3 = 0;
      }
      while (var_s0 < (*((s32 *) (((s8 *) D_00470570) + (0x88D8 & 0xFFFFFFFFFFFFFFFF)))));
    }
    if (var_s2 != 0)
    {
      if ((*D_0058BB38) == 0)
      {
        var_s3 = 1;
      }
      *D_0058BB38 ^= 1;
    }
    else
    {
      {
      }
      if ((new_var != 0) && ((*D_0058BB38) == 0))
      {
        var_s2 = (*D_0058BB38 = 1);
      }
    }
  }
  return temp_a0_3 = (new_var = var_s3);
  *new_var4 = 0;
}









