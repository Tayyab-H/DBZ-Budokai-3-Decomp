#include "m2c_prelude.h"

typedef struct {
  u8 pad0[0x6C];
  s32 f6C;
  u8 pad70[0x20];
  s16 f90;
  u8 pad92[8];
  s16 f9A;
  u8 pad9C[10];
  s16 fA6;
  u8 padA8[8];
} Buf;

void FUN_0020f5a0(Buf *b);
extern s32 D_00470570;

s32 FUN_0025fcf0(void *arg0, void *arg1)
{
  Buf b;
  s32 *v = *((s32 **) (((u8 *) arg1) + 0x2C));
  s32 i = v[2];
  s32 c = v[3];
  int new_var;
  s32 new_var3;
  s32 a = v[1];
  u8 *new_var2;
  s32 z = v[0];
  new_var = i * 4;
  new_var2 = (u8 *)(new_var + D_00470570);
  new_var3 = *((s32 *) (new_var2 + 0x8934));
  b.f90 = c;
  b.f6C = new_var3;
  b.f9A = a;
  b.fA6 = z;
  FUN_0020f5a0(&b);
  return 1;
}

