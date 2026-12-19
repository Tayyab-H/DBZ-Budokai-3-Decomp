#include "m2c_prelude.h"
M2C_UNK FUN_0020f870();
M2C_UNK set_record_word_0x38_to_minus_one();
typedef struct { char pad[0x46]; s16 value; } Inner;
typedef struct { char pad[0x10]; s32 field; char pad2[0xc]; Inner inner; } Object;
void FUN_00212600(Object *arg0)
{
  Inner *p = &arg0->inner;
  s32 temp_a0 = arg0->field;
  if (temp_a0 != 0) {
    set_record_word_0x38_to_minus_one(temp_a0);
    arg0->field = 0;
  }
  FUN_0020f870(p->value);
}
