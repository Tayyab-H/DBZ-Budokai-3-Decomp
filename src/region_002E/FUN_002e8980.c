#include "m2c_prelude.h"

M2C_UNK memcpy_00125740();
extern s64 D_004B4BEC[];

void FUN_002e8980(u8 *arg0, s64 arg1, s64 arg2)
{
  u8 *base;
  s32 var_s4;
  u8 *temp_s5;
  s8 *var_s3;
  u8 *var_s2;
  base = ((u8 *) D_004B4BEC) - 0xAC;
  if (((((((((*((s16 *) arg0)) != 0) && ((*((s8 *) (arg0 + 2))) == ((s16) arg1))) && ((*((s8 *) (arg0 + 3))) == ((s16) arg2))) && ((*((s64 *) (arg0 + 0x10))) == (*((s64 *) (base + 0x80))))) && ((*((s64 *) (arg0 + 0x18))) == (*((s64 *) (base + 0x88))))) && ((*((s64 *) (arg0 + 0x20))) == (*((s64 *) (base + 0x90))))) && ((*((s64 *) (arg0 + 0x28))) == (*((s64 *) (base + 0x98))))) && ((*((s32 *) (arg0 + 0x30))) == (*((s32 *) (base + 0xA0)))))
  {
    return;
  }
  *((s16 *) arg0) = 1;
  var_s4 = 0;
  var_s3 = (s8 *) base;
  *((s8 *) (arg0 + 2)) = 6;
  var_s2 = arg0;
  *((s8 *) (arg0 + 3)) = arg2;
  *((s128 *) (arg0 + 0x10)) = *((s128 *) (base + 0x80));
  *((s128 *) (arg0 + 0x20)) = *((s128 *) (base + 0x90));
  *((s32 *) (arg0 + 0x30)) = *((s32 *) (base + 0xA0));
  *((s64 *) (arg0 + 0x38)) = *((s64 *) (base + 0xB8));
  *((s16 *) (arg0 + 0x40)) = *((s32 *) (base + 0xAC));
  *((s16 *) (arg0 + 0x42)) = 0;
  do
  {
    memcpy_00125740(var_s2 + 0x44, var_s3 + 0x1330, 0xE);
    var_s4++;
    var_s3 += 0x1210;
    var_s2 += 0xE;
  }
  while (var_s4 < 0x26);
  var_s4 = 0;
  var_s3 = (s8 *) base;
  var_s2 = arg0;
  do
  {
    *((s8 *) (var_s2 + 0x258)) = *((s8 *) (var_s3 + 0x1327));
    temp_s5 = ((u8 *) var_s3) + 0x140;
    memcpy_00125740(var_s2 + 0x259, temp_s5 + 0x11E8, 7);
    var_s4++;
    var_s3 += 0x1210;
    *((s32 *) (var_s2 + 0x260)) = *((s32 *) (temp_s5 + 0x1200));
    var_s2 += 0xC;
  }
  while (var_s4 < 0x26);
  memcpy_00125740(arg0 + 0x446, base + 0x2AFD9, 0x260);
  memcpy_00125740(arg0 + 0x6A6, base + 0x2B5D6, 0x4B0);
}

