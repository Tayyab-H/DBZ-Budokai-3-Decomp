#include "m2c_prelude.h"
u8 *allocate_pool_block(s32,u32,const char *,s32);
typedef struct Aux Aux;
typedef struct Res Res;
Res *load_character_auxiliary_resource_set(Aux *);
void *memset_001258f8(void *,s32,u32);
u32 motion_object_storage_size(void *,u32);
u8 *queue_file_read_by_id(s32,s32,s32);
u32 resource_descriptor_storage_size(void *);
extern u8 D_00447445[], D_00447448[], D_00447450[], D_00447452[];
extern const char D_00469040[];
typedef struct { s32 pad[4]; s32 size; s32 rest[3]; } Descriptor;
typedef struct { s32 file; void *aux; void *head; } ModelRow;
static inline s32 model_index(s8 code,s32 variant,s32 offset) { if(code != -1) return code+variant* *(s8*)(D_00447445+offset); return -1; }
u8 *get_or_allocate_character_model_resource(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  s32 spAC;
  struct 
  {
    s32 pad[4];
    s32 size;
    s32 rest[7];
  } spD0;
  Descriptor spB0;
  s32 temp_a0;
  s32 temp_s3;
  s32 temp_s6;
  s32 temp_s7;
  u8 *temp_v0_3;
  s32 temp_v0_5;
  s32 offsets[2];
  s32 var_a0;
  s32 var_v0_2;
  s32 index;
  u8 *previous;
  s8 temp_v1;
  u8 *temp_v0_2;
  u8 *temp_v0_4;
  u8 *var_s1;
  u8 *var_v0;
  temp_s6 = arg1 * 8;
  offsets[0] = arg0 * 0x60;
  spAC = arg1;
  temp_v1 = *((s8 *) ((D_00447452 + offsets[0]) + temp_s6));
  if (model_index(temp_v1,arg2,offsets[0])>=0) {
      var_a0=model_index(temp_v1,arg2,offsets[0]);
      var_s1=(u8 *)((ModelRow *)*(u8**)(D_00447448+offsets[0])+var_a0);
  } else var_s1=0;
  if (!var_s1)
  {
    return 0;
  }
  var_v0 = *((u8 **) (var_s1 + 8));
  if (var_v0)
  {
    loop:
    if ((*((s32 *) (var_v0 + 0x78))) == arg3)
    {
      *((s32 *) (var_v0 + 0x7c)) += 1;
      return var_v0;
    }

    var_v0 = *((u8 **) (var_v0 + 0x84));
    if (!var_v0)
    {
      goto allocate;
    }
    goto loop;
  }
  allocate:
  spD0.size = 0x80;

  spB0.size = 0x80;
  temp_s3 = (resource_descriptor_storage_size(&spD0) + 15) & (~15);
  temp_s7 = motion_object_storage_size(&spB0, 2);
  temp_s7 = ((temp_s7 + 15) & (~15)) + (temp_s3 + 0x90);
  temp_v0_2 = allocate_pool_block(temp_s7, 1, D_00469040, 0xaf);
  memset_001258f8(temp_v0_2, 0, temp_s7);
  *((u8 **) (temp_v0_2 + 0x48)) = temp_v0_2 + 0x90;
  *((u8 **) (temp_v0_2 + 0x4c)) = ((u8 *) (temp_s3 + ((s32) temp_v0_2))) + 0x90;
  *((u8 **) (temp_v0_2 + 0x54)) = var_s1;
  *((s32 *) (temp_v0_2 + 0x70)) = 0;
  *((s32 *) (temp_v0_2 + 0x74)) = 0;
  *((s32 *) (temp_v0_2 + 0x50)) = *((s16 *) ((D_00447450 + offsets[0]) + temp_s6));
  *((s32 *) (temp_v0_2 + 0x78)) = arg3;
  *((s32 *) (temp_v0_2 + 0x7c)) = 1;
  *((s32 *) (temp_v0_2 + 0x80)) = 0;
  *((u8 **) (temp_v0_2 + 0x84)) = *((u8 **) (var_s1 + 8));
  previous = *((u8 **) (temp_v0_2 + 0x84));
  if (previous)
  {
    *((u8 **) (previous + 0x80)) = temp_v0_2;
  }
  *((u8 **) (var_s1 + 8)) = temp_v0_2;
  temp_a0 = *((s32 *) var_s1);
  if (temp_a0 != (-1))
  {
    temp_v0_3 = queue_file_read_by_id(temp_a0, 0, 1);
    *((u8 **) (temp_v0_2 + 0x6c)) = temp_v0_3;
    *((u8 **) (temp_v0_2 + 0x70)) = temp_v0_3;
  }
  *((u8 **) (temp_v0_2 + 0x58)) = (u8 *)load_character_auxiliary_resource_set(*((Aux **) (var_s1 + 4)));
  temp_v0_4 = *((u8 **) (temp_v0_2 + 0x58));
  if (temp_v0_4)
  {
    temp_v0_5 = *((s32 *) (temp_v0_4 + 0x3c));
    if (temp_v0_5)
    {
      *((s32 *) (temp_v0_2 + 0x70)) = temp_v0_5;
    }
  }
  *((s32 *) (temp_v0_2 + 0x60)) = ((arg2 + 1) << 8) + ((((arg0 + 1) << 16) + 0x01000000) + ((spAC + 1) << 12));
  return temp_v0_2;
}





