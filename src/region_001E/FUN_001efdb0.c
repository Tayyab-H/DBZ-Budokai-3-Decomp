#include "m2c_prelude.h"

u32 advance_pseudorandom_state(s32);
void *memcpy_00125740(void *, const void *, u32);
extern const u8 D_004696F0[8];

void FUN_001efdb0(u8 *arg0, u8 *arg1)
{
  f32 temp_f1;
  f32 temp_f1_2;
  s8 new_var2;
  f32 temp_f1_3;
  f32 var_v1;
  s8 *new_var;
  f32 var_v1_2;
  f32 var_v1_3;
  s32 var_a0_2;
  u8 *var_s2_2;
  u8 *var_s1_2;
  s32 var_s0_2;
  s32 var_s2;
  s8 temp_v0;
  s8 temp_v0_2;
  u8 *temp_s0;
  u8 *var_a2;
  u8 *var_a1;
  s32 var_a0;
  u8 *var_a1_2;
  u8 *var_a2_2;
  u8 *var_s0;
  u8 *var_s1;
  u8 *new_var3;
  temp_s0 = arg1 + 0x2BA9C;
  memcpy_00125740(arg0, D_004696F0, 8);
  *((s128 *) (((s8 *) arg0) + 0x30)) = (s128) (*((s128 *) (((s8 *) arg1) + 0x80)));
  *((s128 *) (((s8 *) arg0) + 0x40)) = (s128) (*((s128 *) (((s8 *) arg1) + 0x90)));
  *((s32 *) (((s8 *) arg0) + 0x50)) = (s32) (*((s32 *) (((s8 *) arg1) + 0xA0)));
  *((s32 *) (((s8 *) arg0) + 0x54)) = advance_pseudorandom_state(0x20);
  *((s32 *) (((s8 *) arg0) + 0x58)) = advance_pseudorandom_state(0x20);
  *((s32 *) (((s8 *) arg0) + 0x5C)) = advance_pseudorandom_state(0x20);
  var_a2 = temp_s0 + 8;
  var_a1 = arg0 + 0x6A;
  var_a0 = 4;
  ;
  *(s16 *) (arg0 + 0x60) = *(s16 *) temp_s0;
  *((s16 *) (((s8 *) arg0) + 0x62)) = (s16) (*((s16 *) (((s8 *) temp_s0) + 2)));
  *((s16 *) (((s8 *) arg0) + 0x64)) = (s16) (*((s16 *) (((s8 *) temp_s0) + 4)));
  *((s16 *) (((s8 *) arg0) + 0x66)) = (s16) (*((s16 *) (((s8 *) temp_s0) + 0x2C)));
  *((s8 *) (((s8 *) arg0) + 0x68)) = (s8) (*((s8 *) (((s8 *) temp_s0) + 6)));
  var_s0 = (s8 *) temp_s0;
  *((s8 *) (((s8 *) arg0) + 0x69)) = (s8) (*((s8 *) (var_s0 + 7)));
  {
    typedef struct { s8 bytes[8]; } DescriptorPairTable __attribute__((aligned(1)));
    *(DescriptorPairTable *) var_a1 = *(const DescriptorPairTable *) var_a2;
  }
  var_a2 = temp_s0 + 0x12;
  var_a1 = arg0 + 0x74;
  var_a0 = 4;
  *((s8 *) (((s8 *) arg0) + 0x72)) = (s8) (*((s8 *) (((s8 *) temp_s0) + 0x10)));
  *((s8 *) (((s8 *) arg0) + 0x73)) = (s8) (*((s8 *) (((s8 *) temp_s0) + 0x11)));
  {
    typedef struct { s8 bytes[8]; } DescriptorPairTable __attribute__((aligned(1)));
    *(DescriptorPairTable *) var_a1 = *(const DescriptorPairTable *) var_a2;
  }
  *((s16 *) (((s8 *) arg0) + 0x7C)) = (s16) (*((s16 *) (((s8 *) temp_s0) + 0x1E)));
  *((s16 *) (((s8 *) arg0) + 0x7E)) = (s16) (*((s16 *) (((s8 *) temp_s0) + 0x20)));
  *((s16 *) (((s8 *) arg0) + 0x80)) = (s16) (*((s32 *) (((s8 *) temp_s0) + 0x24)));
  temp_f1_3 = 2.1474836e9f;
  *((s16 *) (((s8 *) arg0) + 0x82)) = (s16) (*((s32 *) (((s8 *) temp_s0) + 0x28)));
  *((s8 *) (((s8 *) arg0) + 0x85)) = (s8) (*((s32 *) (((s8 *) temp_s0) + 0x30)));
  *(u8 *) (arg0 + 0x86) = (u8) (u32) (255.0f * (*(f32 *) (temp_s0 + 0x34)));
  *(u8 *) (arg0 + 0x87) = (u8) (u32) (255.0f * (*(f32 *) (temp_s0 + 0x38)));
  *(u8 *) (arg0 + 0x88) = (u8) (u32) (255.0f * (*(f32 *) (temp_s0 + 0x3C)));
  *((s8 *) (((s8 *) arg0) + 0x89)) = (s8) (*((s8 *) (((s8 *) temp_s0) + 0x40)));
  *((s8 *) (((s8 *) arg0) + 0x8A)) = (s8) (*((s8 *) (((s8 *) temp_s0) + 0x41)));
  *((s8 *) (((s8 *) arg0) + 0x8B)) = (s8) (*((s8 *) (((s8 *) temp_s0) + 0x42)));
  *((s8 *) (((s8 *) arg0) + 0x8C)) = (s8) (*((s8 *) (((s8 *) arg1) + 0xAB)));
  *((s8 *) (((s8 *) arg0) + 0xA0)) = (s8) (*((s8 *) (((s8 *) arg1) + 0xA4)));
  *((s16 *) (((s8 *) arg0) + 0xA4)) = (s16) (*((s32 *) (((s8 *) arg1) + 0xAC)));
  *((s32 *) (((s8 *) arg0) + 0x98)) = (s32) (*((s32 *) (((s8 *) arg1) + 0x2AFA8)));
  *((s32 *) (((s8 *) arg0) + 0x9C)) = (s32) (*((s32 *) (((s8 *) arg1) + 0xB0)));
  *((s8 *) (((s8 *) arg0) + 0xA1)) = (s8) (*((s8 *) (((s8 *) arg1) + 0xA5)));
  *((s8 *) (((s8 *) arg0) + 0xA2)) = (s8) (*((s8 *) (((s8 *) arg1) + 0xA6)));
  *((s8 *) (((s8 *) arg0) + 0xA3)) = (s8) (*((s8 *) (((s8 *) arg1) + 0xA7)));
  *((s64 *) (((s8 *) arg0) + 0x90)) = (s64) (*((s64 *) (((s8 *) arg1) + 0xB8)));
  memcpy_00125740(arg0 + 0xA6, arg1 + 0x2B456, 0x630);
  memcpy_00125740(arg0 + 0x8A0, arg1 + 0x2B240, 0x216);
  var_s2 = 0;
  var_s1 = arg1;
  var_s0 = arg0;
  *((s16 *) (((s8 *) arg0) + 0xAB6)) = (s16) (*((s16 *) (((s8 *) arg1) + 0x2B240)));
  do
  {
    memcpy_00125740(var_s0 + 0xAB8, var_s1 + 0x1330, 0xE);
    var_s2 += 1;
    var_s1 += 0x1210;
    var_s0 += 0xE;
  }
  while (var_s2 < 0x26);
  var_s0_2 = 0;
  var_s2_2 = arg1;
  var_s1_2 = arg0;
  do
  {
    *(s8 *) (var_s1_2 + 0x6D8) = *(s8 *) (var_s2_2 + 0x1327);
    memcpy_00125740(var_s1_2 + 0x6D9, var_s2_2 + 0x1328, 7);
    var_s0_2 += 1;
    *(s32 *) (var_s1_2 + 0x6E0) = *(s32 *) (var_s2_2 + 0x1340);
    var_s2_2 += 0x1210;
    var_s1_2 += 0xC;
  }
  while (var_s0_2 < 0x26);
  memcpy_00125740(arg0 + 0xCD8, arg1 + 0xC0, 0x80);
  memcpy_00125740(arg0 + 0xD60, arg1 + 0x140, 0x1210);
  memcpy_00125740(arg0 + 0x1F70, arg1 + 0x2560, 0x1210);
  memcpy_00125740(arg0 + 0x3180, arg1 + 0x3770, 0x1210);
  memcpy_00125740(arg0 + 0x4390, arg1 + 0x4980, 0x1210);
  memcpy_00125740(arg0 + 0x55A0, arg1 + 0x7FB0, 0x1210);
  memcpy_00125740(arg0 + 0x67B0, arg1 + 0xB5E0, 0x1210);
  memcpy_00125740(arg0 + 0x79C0, arg1 + 0xC7F0, 0x1210);
  memcpy_00125740(arg0 + 0x8BD0, arg1 + 0xDA00, 0x1210);
  memcpy_00125740(arg0 + 0x9DE0, arg1 + 0xEC10, 0x1210);
  memcpy_00125740(arg0 + 0xAFF0, arg1 + 0x13450, 0x1210);
  memcpy_00125740(arg0 + 0xC200, arg1 + 0x26760, 0x1210);
  *((s64 *) (((s8 *) arg0) + 0xD410)) = (s64) (*((s64 *) (((s8 *) arg1) + 0x2AFA0)));
  *((s32 *) (((s8 *) arg0) + 0xD418)) = (s32) (*((s32 *) (((s8 *) arg1) + 0x2AFAC)));
  *((s8 *) (((s8 *) arg0) + 0xD41C)) = (s8) (*((s8 *) (((s8 *) arg1) + 0x2AFB0)));
  memcpy_00125740(arg0 + 0xD41D, arg1 + 0x2AFD9, 0x260);
}
