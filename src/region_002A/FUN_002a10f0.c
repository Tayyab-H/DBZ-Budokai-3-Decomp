#include "m2c_prelude.h"
extern void *D_004708CC;
void FUN_002a10f0(s32 arg0, s32 arg1)
{
  u8 *new_var2;
  f32 temp_f0;
  f32 temp_f1;
  s32 *index;
  s8 *out;
  void **entry;
  u8 *data;
  u8 *value;
  s32 first;
  u8 *new_var;
  u32 table;
  out = (*((u8 **) ((*((u8 **) (((u8 *) D_004708CC) + 0x44))) + (arg0 * 4)))) + (arg1 * 0xE0);
  entry = (void **) ((*((u8 **) (((u8 *) D_004708CC) + 0x50))) + (arg1 * 8));
  index = (s32 *) out;
  if ((entry == 0) || ((data = *entry) == 0))
  {
    return;
  }
  {
    new_var2 = (new_var = data + 0x18);
    first = *((s32 *) new_var2);
    table = *((s32 *) (data + 0x14));
    value = data + (*((s32 *) ((u8 *)(table + (u32)data) + (((*index) - first) * 4))));
    temp_f1 = (f32) (*((s16 *) (value + 0x10)));
    temp_f0 = (f32) (*((s16 *) (value + 0x12)));
    *((f32 *) (out + 0x20)) = temp_f1;
    *((f32 *) (out + 0x24)) = temp_f0;
    *((s32 *) (out + 0x28)) = 0;
    *((s32 *) (out + 0x2C)) = 0x3F800000;
    *((s32 *) (out + 0x80)) = 0;
    *((s32 *) (out + 0x84)) = 0;
    *((f32 *) (out + 0x88)) = temp_f1;
    *((f32 *) (out + 0x8C)) = 1.0f;
    *((f32 *) (out + 0x8C)) = temp_f0;
    *((s32 *) (out + 0xD0)) = 0;
    *((s32 *) (out + 0xD4)) = 0;
    *((f32 *) (out + 0xD8)) = temp_f1;
    *((f32 *) (out + 0xDC)) = 1.0f;
    *((f32 *) (out + 0xDC)) = temp_f0;
  }
}

