#include "m2c_prelude.h"

M2C_UNK FUN_00143d60();
void FUN_00143f20(s32, s32, f32);
u8 *register_tcb(void (*)(), s32, s32, s32, s32, void *);
s32 sprintf_00127488(char *, const char *, ...);
extern char D_0046EB40[];
extern u8 *D_00470900;
extern f32 D_004E0614[];
extern void FUN_002b2c20();
extern void FUN_002b4680();

void FUN_002b47d0(u8 *arg0)
{
  char sp40[16];
  s32 temp_a3;
  s32 temp_v1;
  M2C_UNK *callback;
  char *format;
  s32 *temp_s2;
  u8 *temp_s1;
  u8 **temp_s0;
  u8 *temp_a1;
  temp_a3 = *((s32 *) (arg0 + 0x30));
  temp_a1 = D_00470900 + (temp_a3 * 0x1C8);
  temp_s1 = temp_a1 + 0x48;
  temp_s2 = (s32 *) (arg0 + 0x30);
  if ((*((s32 *) (temp_a1 + 0x54))) == 3)
  {
    callback = (M2C_UNK *)FUN_002b4680;
    *((M2C_UNK **) (arg0 + 0x1C)) = callback == 0 ? 0 : callback;
    format = D_0046EB40;
    temp_a3 = *temp_s2;
    temp_s0 = (u8 **) ((D_00470900 + (temp_a3 * 8)) + 0x1C);
    sprintf_00127488(sp40, format, temp_a3);
    *temp_s0 = register_tcb(&FUN_002b2c20, 0, *((s32 *) (D_00470900 + 0x38)), 0x200, 0x400, sp40);
    *((s32 *) ((*temp_s0) + 0x30)) = *temp_s2;
    temp_v1 = *((s32 *) (temp_s1 + 0x10));
    switch (temp_v1)
    {
      case 0:
        *((s32 *) (temp_s1 + 0xD8)) = 0x15;
        *((s32 *) (temp_s1 + 0xE0)) = 0;
        break;

      case 1:
        *((s32 *) (temp_s1 + 0xD8)) = 0x13;
        *((s32 *) (temp_s1 + 0xE0)) = 0;
        break;

      case 2:
        *((s32 *) (temp_s1 + 0xD8)) = 0x15;
        *((s32 *) (temp_s1 + 0xE0)) = 0;
        break;

    }

    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 0x15, 0);
    }
    *((s32 *) (temp_s1 + 0x114)) = 1;
  }
}


