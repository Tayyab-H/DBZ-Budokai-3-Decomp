#include "m2c_prelude.h"

M2C_UNK release_file_work_reference();
extern u8 *D_0047097C;

void FUN_00305910(void)
{
  int var_s2;
  u8 *temp_s0;
  u8 *temp_v1;
  u8 *var_a1;
  s32 *var_s1;
  temp_s0 = D_0047097C;
  *((s32 *) (((s8 *) temp_s0) + 0xDC)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0xE0)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0xE4)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0xE8)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0xEC)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0xF0)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0xF8)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0x108)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0xFC)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0x10C)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0x110)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0x118)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0x11C)) = 0;
  release_file_work_reference(*((s32 *) (((s8 *) temp_s0) + 0x24)));
  release_file_work_reference(*((s32 *) (((s8 *) temp_s0) + 0x28)));
  *((s32 *) (((s8 *) temp_s0) + 0xD4)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0xD8)) = 0;
  release_file_work_reference(*((s32 *) (((s8 *) temp_s0) + 0x44)));
  *((s32 *) (((s8 *) temp_s0) + 0xF4)) = 0;
  var_s2 = 0;
  var_s1 = (s32 *) temp_s0;
  do
  {
    release_file_work_reference(*((s32 *) (((s8 *) var_s1) + 0xA8)));
    var_s2 += 1;
    *((s32 *) (((s8 *) var_s1) + 0x150)) = 0;
    var_s1 += 1;
  }
  while (var_s2 < 2);
  release_file_work_reference(*((s32 *) (((s8 *) temp_s0) + 0xB0)));
  *((s32 *) (((s8 *) temp_s0) + 0x158)) = 0;
  release_file_work_reference(*((s32 *) (((s8 *) temp_s0) + 0xB4)));
  *((s32 *) (((s8 *) temp_s0) + 0x15C)) = 0;
  release_file_work_reference(*((s32 *) (((s8 *) temp_s0) + 0xB8)));
  *((s32 *) (((s8 *) temp_s0) + 0x160)) = 0;
  var_s2 = 0;
  var_a1 = temp_s0;
  do
  {
    *((s32 *) (((s8 *) var_a1) + 0x24)) = 0;
    *((s32 *) (((s8 *) var_a1) + 0x28)) = 0;
    *((s32 *) (((s8 *) var_a1) + 0x2C)) = 0;
    var_s2 += 7;
    *((s32 *) (((s8 *) var_a1) + 0x30)) = 0;
    *((s32 *) (((s8 *) var_a1) + 0x34)) = 0;
    *((s32 *) (((s8 *) var_a1) + 0x38)) = 0;
    *((s32 *) (((s8 *) var_a1) + 0x3C)) = 0;
    var_a1 += 0x1C;
  }
  while (var_s2 < 0x25);
  temp_v1 = (u8 *) (var_s2 << 2);
  temp_v1 += (u32) temp_s0;
  *((s32 *) (((s8 *) temp_v1) + 0x24)) = 0;
  *((s32 *) (((s8 *) temp_v1) + 0x28)) = 0;
}




