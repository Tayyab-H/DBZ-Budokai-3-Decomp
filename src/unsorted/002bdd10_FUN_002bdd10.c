#include "m2c_prelude.h"

typedef struct Root Root;
typedef struct OrderedResourceDescriptorRoot OrderedResourceDescriptorRoot;
typedef struct OrderedResourceRecord OrderedResourceRecord;
typedef struct MotionQuaternion MotionQuaternion;
void FUN_00208f70(Root *);
void FUN_00209390(void *);
OrderedResourceRecord *create_ordered_resource_record_with_children(OrderedResourceDescriptorRoot *, u32, s32);
void motion_matrix_to_quaternion(MotionQuaternion *, const f32 *);
s32 pop_vu_register_states(u32);
s32 push_vu_register_state(const void *);
void select_character_transform_matrix_with_vu_save(void *, s32, f32 [16]);
extern u8 *D_0046FE44;
extern OrderedResourceDescriptorRoot *D_005BD188[];

void FUN_002bdd10(u8 *arg0)
{
  s8 *new_var;
  f32 sp40[16] __attribute__((aligned(16)));
  const u8 *temp_v1;
  u8 **temp_s0;
  u8 *temp_a0;
  u8 *temp_a0_2;
  u8 *temp_a0_3;
  u8 *temp_s1;
  u8 *temp_v0;
  temp_s1 = D_0046FE44;
  if ((*((s16 *) (((s8 *) temp_s1) + 0x100))) == 1)
  {
    temp_s0 = *((u8 ***) (((s8 *) arg0) + 0xB8));
    if ((!((*((s32 *) (((s8 *) temp_s1) + 0x2C))) & 1)) && ((*((s16 *) (((s8 *) temp_s1) + 0x36))) == 0xE))
    {
      new_var = (s8 *) temp_s1;
      push_vu_register_state(0);
      select_character_transform_matrix_with_vu_save(*(void **)(*temp_s0 + 0x4c), *(s32 *)(new_var + 0x78), sp40);
      {
        u8 *vu_ptr0 = (u8 *) (&sp40);
        /* VU0 macro code */
asm {
lqc2 vf28, 0(vu_ptr0)
lqc2 vf29, 0x10(vu_ptr0)
lqc2 vf30, 0x20(vu_ptr0)
lqc2 vf31, 0x30(vu_ptr0)
}
      }
      motion_matrix_to_quaternion((MotionQuaternion *)(temp_s1 + 0x50), 0);
      {
        u8 *vu_ptr0 = (u8 *) (temp_s1 + 0x60);
        /* VU0 macro code */
asm volatile {
sqc2 vf31, 0(vu_ptr0)
}
      }
      temp_v1 = *(const u8 **)(new_var + 0x20);
      temp_v0 = temp_s1 + 0x60;
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(temp_v0)
lqc2 vf2, 0(temp_v1)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(temp_v0)
}
      pop_vu_register_states(1);
      if ((*((s32 *) (((s8 *) arg0) + 0xD8))) == 5)
      {
        if ((*((u8 **) (new_var + 0x74))) == ((void *) 0))
        {
          *((u8 **) (new_var + 0x74)) = (u8 *)create_ordered_resource_record_with_children(*D_005BD188, 0x400040, 0);
        }
      }
      else
      {
        temp_a0 = *((u8 **) (new_var + 0x74));
        if (temp_a0 != ((void *) 0))
        {
          FUN_00209390(temp_a0);
        }
      }
      temp_a0_2 = *((u8 **) (new_var + 0x70));
      if (temp_a0_2 != ((void *) 0))
      {
        FUN_00208f70((Root *)temp_a0_2);
        if ((*((s32 *) (((s8 *) (*((u8 **) (new_var + 0x70)))) + 0x38))) < 0)
        {
          *((u8 **) (new_var + 0x70)) = (void *) 0;
        }
      }
      temp_a0_3 = *((u8 **) (new_var + 0x74));
      if (temp_a0_3 != ((void *) 0))
      {
        FUN_00208f70((Root *)temp_a0_3);
        if ((*((s32 *) (((s8 *) (*((u8 **) (new_var + 0x74)))) + 0x38))) < 0)
        {
          *((u8 **) (new_var + 0x74)) = (void *) 0;
        }
      }
    }
  }
}
