#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
struct tcb_record {
    char name[16];
    u32 match_mask, match_value;
    volatile u32 priority;
    void (*frame_callback)(tcb_record *);
    void (*retire_callback)(tcb_record *);
    tcb_record *previous, *next;
    u32 rest[5];
    char payload[1];
};

typedef struct { u8 bytes[0x64]; } FileRequestSlot;

M2C_UNK FUN_00280730();
M2C_UNK dispatch_registered_resource_format();
M2C_UNK memset_001258f8();
void release_file_request(FileRequestSlot *, s32);
M2C_UNK release_pool_block();
extern M2C_UNK D_00280A00[];

void FUN_00280ab0(tcb_record *task)
{
  u8 *arg0 = (u8 *) task;
  M2C_UNK *var_v1;
  f32 var_f0;
  s8 *new_var;
  s8 *new_var3;
  u8 *temp_s0;
  s64 temp_s1;
  u8 *temp_a0;
  u8 *temp_a3;
  s8 *new_var2;
  u8 *temp_s2;
  u8 *temp_s3;
  u8 *temp_t0;
  temp_s3 = arg0 + 0x30;
  temp_s0 = (s8 *) temp_s3;
  if ((*((s16 *) (((s8 *) (*((u8 **) (((s8 *) arg0) + 0x30)))) + 4))) == 3)
  {
    temp_a0 = *((u8 **) (temp_s0 + 4));
    new_var2 = ((s8 *) arg0) + 0x30;
    if (temp_a0 != ((void *) 0))
    {
      release_pool_block(temp_a0);
    }
    new_var = (s8 *) temp_s3;
    *((u8 **) (new_var + 4)) = (u8 *) (*((u8 **) (((s8 *) (*((u8 **) new_var2))) + 0x54)));
    *((u8 **) (((s8 *) (*((u8 **) new_var2))) + 0x54)) = (void *) 0;
    release_file_request(*((FileRequestSlot **) new_var2), 0);
    *((u8 **) (((s8 *) arg0) + 0x30)) = (void *) 0;
    dispatch_registered_resource_format(*((u8 **) (new_var + 4)));
    temp_a3 = (temp_t0 = *((u8 **) (new_var + 4)));
    temp_s2 = *((u8 **) (new_var + 8));
    temp_s0 = temp_t0 + *(s32 *)((u8 *)((*((s32 *) (temp_t0 + 0x14))) + (s32)temp_t0) + (-*((s32 *) (temp_t0 + 0x18))) * 4);
    temp_s1 = ((*((u16 *) (new_var + 0xE))) & 1) != 0;
    memset_001258f8(temp_s2, 0, 0x60);
    *((s32 *) (((s8 *) temp_s2) + 4)) = 3;
    *((u8 **) (((s8 *) temp_s2) + 0x10)) = (u8 *) (*((u8 **) (new_var + 4)));
    *((s32 *) (((s8 *) temp_s2) + 0x14)) = (s32) ((s16) temp_s1 + 0x7FFF) + 1;
    *((s16 *) (((s8 *) temp_s2) + 0x18)) = 0;
    *((s16 *) (((s8 *) temp_s2) + 0x1A)) = 0;
    if (temp_s1 != 0)
    {
      var_f0 = 560.0f;
    }
    else
    {
      var_f0 = 48.0f;
    }
    *((f32 *) (((s8 *) temp_s2) + 0x20)) = var_f0;
    *((s32 *) (((s8 *) temp_s2) + 0x24)) = 0x43620000;
    *((s32 *) (((s8 *) temp_s2) + 0x28)) = 0x457A0000;
    *((s32 *) (((s8 *) temp_s2) + 0x2C)) = 0x3F800000;
    *((s32 *) (((s8 *) temp_s2) + 0x34)) = 0xC3300000;
    *((s32 *) (((s8 *) temp_s2) + 0x3C)) = 0x43300000;
    *((s32 *) (((s8 *) temp_s2) + 0x30)) = 0xC3100000;
    *((s32 *) (((s8 *) temp_s2) + 0x38)) = 0x43100000;
    *((s32 *) ((new_var3 = (s8 *) temp_s2) + 0x44)) = 0;
    *((s32 *) (((s8 *) temp_s2) + 0x40)) = 0;
    *((f32 *) (new_var3 + 0x48)) = (f32) (*((s16 *) (((s8 *) temp_s0) + 0x10)));
    *((f32 *) (((s8 *) temp_s2) + 0x4C)) = (f32) (*((s16 *) (((s8 *) temp_s0) + 0x12)));
    *((s32 *) (((s8 *) temp_s2) + 0x50)) = 0x3F800000;
    *((s32 *) (new_var3 + 0x54)) = 0x3F800000;
    *((s32 *) (new_var3 + 0x58)) = 0x3F800000;
    *((s32 *) (new_var3 + 0x5C)) = 0;
    FUN_00280730(temp_s3, 0x3F800000);
    var_v1 = &(*D_00280A00);
    if ((&(*D_00280A00)) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}



