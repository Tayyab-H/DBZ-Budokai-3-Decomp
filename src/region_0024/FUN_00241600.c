#include "m2c_prelude.h"

s32 FUN_00240f40(s32 a, s32 b);
void FUN_00241d60(s32 a);
void FUN_00243600(s32 a);
s32 create_ordered_resource_record_for_descriptor(s32 a, s32 b, s32 c);
void set_record_word_0x38_to_minus_one(s32 a);
extern u8 *D_0046FE44;

void FUN_00241600(s32 arg0)
{
  u8 *base = D_0046FE44;
  s32 *p = (s32 *)(base + (arg0 << 7));
  s32 a, b, c;
  a = FUN_00240f40(arg0, 0);
  b = FUN_00240f40(arg0, 1);
  c = FUN_00240f40(arg0, 2);
  if (p[16] != 0) set_record_word_0x38_to_minus_one(p[16]);
  if (p[17] != 0) set_record_word_0x38_to_minus_one(p[17]);
  if (p[18] != 0) set_record_word_0x38_to_minus_one(p[18]);
  FUN_00243600(arg0);
  FUN_00241d60(arg0);
  p[16] = create_ordered_resource_record_for_descriptor(a, 0x400008, 0);
  p[17] = create_ordered_resource_record_for_descriptor(b, 0x400008, 0);
  p[18] = create_ordered_resource_record_for_descriptor(c, 0x400008, 0);
}
