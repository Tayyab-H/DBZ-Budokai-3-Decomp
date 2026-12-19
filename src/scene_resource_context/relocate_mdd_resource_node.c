#include "m2c_prelude.h"
typedef struct RelocateMddResource RelocateMddResource;

/* 0x50 bytes; used by 1 functions; e.g. arg:001FA6A0:arg0, lvar:001FA810:0xa0>0x0>0xbc, lvar:001FA810:0xa0>0x0>0xc4 */
struct RelocateMddResource {
    u8 pad_0[0x2c];
    s32 unk_2C; /* 0x2c */
    s32 unk_30; /* 0x30 */
    s32 unk_34; /* 0x34 */
    s32 unk_38; /* 0x38 */
    s32 unk_3C; /* 0x3c */
    s32 unk_40; /* 0x40 */
    s32 unk_44; /* 0x44 */
    s8 * unk_48; /* 0x48 */
    s8 * unk_4C; /* 0x4c */
};
typedef char dbz_size_check_RelocateMddResource[1 - 2 * (sizeof(RelocateMddResource) != 0x50)];


M2C_UNK func_1FA6A0();

void relocate_mdd_resource_node(RelocateMddResource *arg0, s32 arg1, s32 arg2)
{
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_v1;
  s32 temp_v1_2;
  s32 temp_v1_3;
  s32 temp_v1_4;
  s32 temp_v1_5;
  s32 var_a0;
  s32 var_a1;
  s32 var_a2;
  s32 *new_var[2];
  s8 *temp_v1_6;
  s8 *temp_v1_7;
  var_a2 = arg2;
  temp_v1 = arg0->unk_34;
  if (temp_v1 != 0)
  {
    arg0->unk_34 = arg1 + temp_v1;
  }
  temp_v1_2 = arg0->unk_38;
  if (temp_v1_2 != 0)
  {
    arg0->unk_38 = arg1 + temp_v1_2;
  }
  temp_v1_3 = arg0->unk_3C;
  if (temp_v1_3 != 0)
  {
    arg0->unk_3C = arg1 + temp_v1_3;
  }
  temp_v1_4 = arg0->unk_40;
  if (temp_v1_4 != 0)
  {
    var_a0 = arg1 + temp_v1_4;
    arg0->unk_40 = var_a0;
  }
  temp_v1_5 = arg0->unk_44;
  if (temp_v1_5 != 0)
  {
    arg0->unk_44 = arg1 + temp_v1_5;
  }
  temp_v1_6 = arg0->unk_48;
  if (temp_v1_6 != ((void *) 0))
  {
    arg0->unk_48 = (s8 *) (arg1 + (s32) temp_v1_6);
    var_a2 = 0;
    if (0 < arg0->unk_2C)
    {
      var_a1 = 0;
      do
      {
        var_a2 += 1;
        new_var[1] = &arg0->unk_48[var_a1];
        *new_var[1] = (s32) (arg1 + (*new_var[1]));
        var_a1 += 4;
      }
      while (var_a2 < arg0->unk_2C);
    }
  }
  temp_v1_7 = arg0->unk_4C;
  if (temp_v1_7 != ((void *) 0))
  {
    arg0->unk_4C = (s8 *) (arg1 + (s32) temp_v1_7);
    var_a0 = 0;
    if (0 < arg0->unk_30)
    {
      var_a2 = 0;
      do
      {
        var_a0 += 1;
        new_var[0] = &arg0->unk_4C[var_a2];
        *new_var[0] = (s32) (arg1 + (*new_var[0]));
        var_a2 += 4;
      }
      while (var_a0 < arg0->unk_30);
    }
  }
  temp_a0_2 = arg0->unk_38;
  if (temp_a0_2 != 0)
  {
    func_1FA6A0(temp_a0_2, arg1, var_a2);
  }
  temp_a0_3 = arg0->unk_3C;
  if (temp_a0_3 != 0)
  {
    func_1FA6A0(temp_a0_3, arg1);
  }
}

