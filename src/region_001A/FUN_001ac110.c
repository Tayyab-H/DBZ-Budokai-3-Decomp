#include "m2c_prelude.h"
typedef struct Context { u8 pad[0x88D8]; s32 count; } Context;
extern Context *D_00470570;
extern M2C_UNK D_00492FC0[];
s32 FUN_001ac110(void)
{
  s32 count;
  Context *ctx;
  s32 var_a3;
  u8 *new_var;
  s32 var_t5;
  u8 *base;
  s32 temp_t4;
  s32 var_v0;
  s32 var_t3;
  s32 var_t2;
  s32 var_t1;
  var_v0 = 0;
  ctx = D_00470570;
  var_a3 = 0;
  count = ctx->count;
  base = ((u8 *) ctx) + 0x830;
  if (0 < count)
  {
    new_var = base;
    do
    {
      if ((-1) < (*((s16 *) (new_var + 0x13A4))))
      {
        var_v0++;
      }
      var_a3++;
      new_var += 0x2020;
    }
    while (var_a3 < ctx->count);
  }
  var_t3 = 0;
  ;
  loop_6:
  var_t2 = 0;

  loop_7:
  temp_t4 = (var_t2 & 1) | ((var_t3 & 3) * 2);

  var_t5 = -1;
  var_t1 = 0;
  if (0 < ctx->count)
  {
    new_var = base;
    loop_9:
    if (temp_t4 == (*((s16 *) (new_var + 0x13A4))))
    {
      var_t5 = var_t1;
    }
    else
    {
      var_t1++;
      new_var += 0x2020;
      if (var_t1 < ctx->count)
      {
        goto loop_9;
      }
    }

  }
  if (((var_t5 >= 0) || (var_v0 <= 0)) && ((*((u16 *) ((((u8 *) D_00492FC0) + (temp_t4 * 0xB8)) + 0xE))) & 8))
  {
    return 1;
  }
  var_t2++;
  if (var_t2 < 2)
  {
    goto loop_7;
  }
  var_t3++;
  if (var_t3 < 4)
  {
    goto loop_6;
  }
  return 0;
}


