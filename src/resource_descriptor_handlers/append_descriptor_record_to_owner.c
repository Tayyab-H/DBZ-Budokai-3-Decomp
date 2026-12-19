#include "m2c_prelude.h"

extern s32 D_00470658;
extern M2C_UNK *D_00520C40[];

void append_descriptor_record_to_owner(u8 *arg0, s32 arg1)
{
  M2C_UNK *temp_a2;
  s8 *new_var;
  M2C_UNK *temp_v1;
  temp_a2 = D_00520C40[D_00470658];
  D_00470658 += 1;
  if (D_00470658 >= 0x100)
  {
    D_00470658 = 0;
  }
  *((s32 *) (((s8 *) temp_a2) + 8)) = arg1;
  if ((*((M2C_UNK **) (((s8 *) arg0) + 0x30))) == ((void *) 0))
  {
    new_var = (s8 *) arg0;
    *((M2C_UNK **) (new_var + 0x30)) = temp_a2;
    *((M2C_UNK **) (((s8 *) temp_a2) + 4)) = (void *) 0;
  }
  temp_v1 = *((M2C_UNK **) (new_var + 0x34));
  if (temp_v1 != ((void *) 0))
  {
    *((M2C_UNK **) (((s8 *) temp_a2) + 4)) = temp_v1;
    *(*((M2C_UNK **) (new_var + 0x34))) = (int) temp_a2;
  }
  *((M2C_UNK **) (new_var + 0x34)) = temp_a2;
  *((M2C_UNK **) (((s8 *) temp_a2) + 0)) = (void *) 0;
  *((s32 *) (new_var + 0x38)) = (s32) ((*((s32 *) (new_var + 0x38))) + 1);
}

