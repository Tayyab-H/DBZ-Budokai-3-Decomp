#include "m2c_prelude.h"
typedef struct Obj_001FA810_a0_28_e Obj_001FA810_a0_28_e;
typedef struct Obj_001FA810_a0_2C_e Obj_001FA810_a0_2C_e;
typedef struct RelocateResourceBlock RelocateResourceBlock;

/* 0x34 bytes; used by 4 functions; e.g. arg:001FA460:arg0, arg:001FA600:arg0, arg:001FA810:arg0 */
struct RelocateResourceBlock {
    s8 unk_0; /* 0x0 */
    u8 pad_1[0x3];
    s32 unk_4; /* 0x4 */
    s8 * unk_8; /* 0x8 */
    s32 unk_C; /* 0xc */
    s32 unk_10; /* 0x10 */
    u8 pad_14[0x8];
    s8 * unk_1C; /* 0x1c */
    s8 * unk_20; /* 0x20 */
    s8 * unk_24; /* 0x24 */
    Obj_001FA810_a0_28_e * unk_28; /* 0x28 */
    Obj_001FA810_a0_2C_e * unk_2C; /* 0x2c */
    s8 * unk_30; /* 0x30 */
};
typedef char dbz_size_check_RelocateResourceBlock[1 - 2 * (sizeof(RelocateResourceBlock) != 0x34)];


/* Warning: missing "jr $ra" in last block of dispatch_amb_resource_entries (.L001FA5D8). */

M2C_UNK dispatch_registered_resource_format();
s32 get_resource_header_entry();
M2C_UNK relocate_mta_resource_block();
s32 strncmp_00127e88();
extern M2C_UNK D_00469948[];
extern M2C_UNK D_00469950[];
extern M2C_UNK D_00469958[];
extern M2C_UNK D_00469960[];
extern M2C_UNK D_00469968[];
extern M2C_UNK D_00469970[];

void dispatch_amb_resource_entries(RelocateResourceBlock *arg0)
{
  s32 new_var[2];
  s32 var_s2;
  dispatch_registered_resource_format();
  var_s2 = 0;
  if (0 < arg0->unk_10)
  {
    do
    {
      new_var[1] = get_resource_header_entry(arg0, var_s2);
      new_var[0] = new_var[1] + 1;
      if (new_var[1] != 0)
      {
        if (strncmp_00127e88(new_var[0], &(*D_00469948), 3) == 0)
        {
          dispatch_registered_resource_format(new_var[1]);
        }
        else
        {
          if (strncmp_00127e88(new_var[0], &(*D_00469950), 3) == 0)
          {
            dispatch_registered_resource_format(new_var[1]);
          }
          else
          {
            if (strncmp_00127e88(new_var[0], &(*D_00469958), 3) == 0)
            {
              dispatch_registered_resource_format(new_var[1]);
            }
            else
            {
              if (strncmp_00127e88(new_var[0], &(*D_00469960), 3) == 0)
              {
                dispatch_registered_resource_format(new_var[1]);
              }
              else
              {
                if (strncmp_00127e88(new_var[0], &(*D_00469968), 3) == 0)
                {
                  relocate_mta_resource_block(new_var[1]);
                }
                else
                {
                  if (strncmp_00127e88(new_var[0], &(*D_00469970), 3) == 0)
                  {
                    dispatch_registered_resource_format(new_var[1]);
                  }
                }
              }
            }
          }
        }
      }
      var_s2 += 1;
    }
    while (var_s2 < arg0->unk_10);
  }
}

