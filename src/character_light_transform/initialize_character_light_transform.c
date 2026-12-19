#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of initialize_character_light_transform (.L00237AC0). */

s32 * allocate_pool_block();
u8 * allocate_transform_record();
M2C_UNK memset_001258f8();
extern u8 D_00447454[];
extern void (*D_0046A760[])(s32 *, void *);
extern M2C_UNK D_0046A798[];

s32 *initialize_character_light_transform(u8 *arg0)
{
  struct { s32 a[12]; } st;
  s32 var_s1;
  s8 *new_var;
  s32 *temp_v0;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_v1;
  u16 temp_v1_2;
  temp_v0 = allocate_pool_block(0x38, 1, &(*D_0046A798), 0x108);
  memset_001258f8(temp_v0, 0, 0x38);
  *((s32 *) (((s8 *) temp_v0) + 0x1C)) = 0x3F800000;
  *((s32 *) (((s8 *) temp_v0) + 0)) = (int) allocate_transform_record();
  *((s16 *) (((s8 *) (*((s32 *) (((s8 *) temp_v0) + 0)))) + 0x30)) = 0;
  temp_a0 = *((s32 *) (((s8 *) temp_v0) + 0));
  *((u16 *) (((s8 *) temp_a0) + 0x32)) = (u16) ((*((u16 *) (((s8 *) temp_a0) + 0x32))) | 3);
  *((s32 *) (((s8 *) temp_v0) + 4)) = -1;
  if (arg0 == ((void *) 0))
  {
    return temp_v0;
  }
  *((s32 **) (((s8 *) arg0) + 0x1C)) = temp_v0;
  temp_v1 = *((s32 *) (((s8 *) arg0) + 0x18));
  if (temp_v0 != ((void *) 0))
  {
    *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
    new_var = (s8 *) temp_v0;
    if ((temp_v1 >= 0) && (temp_v1 < 6))
    {
      temp_v0[2] = 0x100 << temp_v1;
      temp_v1_2 = *(u16 *) &temp_v0[2];
      temp_a0_2 = *((s32 *) (((s8 *) temp_v0) + 0));
      if (temp_v1_2 & 0x30)
      {
        *((u16 *) (((s8 *) temp_a0_2) + 0x32)) = (u16) ((*((u16 *) (((s8 *) temp_a0_2) + 0x32))) & 0xFFCF);
      }
      *((u16 *) (((s8 *) temp_a0_2) + 0x32)) = (u16) ((*((u16 *) (((s8 *) temp_a0_2) + 0x32))) | temp_v1_2);
    }
  }
  if (arg0 != ((void *) 0))
  {
    var_s1 = *((s16 *) (((*((s32 *) (((s8 *) arg0) + 0x10))) * 8) + ((D_00447454) + ((*((s32 *) (((s8 *) arg0) + 0xC))) * 0x60))));
  }
  else
  {
    var_s1 = 0;
  }
  memset_001258f8(&st, 0, 0x30);
  switch (var_s1)
  {
    case 1:

    case 5:
      var_s1 = 0;

    case 0:
      st.a[8] = 1;
      break;

    case 2:

    case 3:
      st.a[4] = 0;
      break;

  }

  st.a[0] = var_s1;
  if (((temp_v0 != ((void *) 0)) && (st.a[0] >= 0)) && (st.a[0] < 6))
  {
    *((s32 *) (((s8 *) temp_v0) + 0x28)) = 0;
    D_0046A760[st.a[0]](temp_v0, &st);
  }
  return temp_v0;
}

