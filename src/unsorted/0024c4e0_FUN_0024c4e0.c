#include "m2c_prelude.h"
u8 *FUN_0020b020(s32,s32,s32);
s32 FUN_0020ad30(s32,s32,s32);
u8 *FUN_0020ae80(s32,s32,s32);
void set_resource_translation_context(const void *,u32);
void set_descriptor_context_pointer(void *);
s32 push_vu_register_state(const void *);
void FUN_00209d70(const void *);
void copy_vu_matrix_stack_top_or_load(void *);
void dispatch_descriptor_record_phase_callbacks(void *);
s32 pop_vu_register_states(u32);
void FUN_00209c50(void);
extern u8 * volatile D_00470570;
typedef struct { u8 pad[0x10]; u8 position[0x10]; u8 pad2[0x24]; u8 *descriptor; } Object;
void FUN_0024c4e0(Object *arg0)
{
  u128 sp50;
  u8 *params;
  s32 resource;
  u8 *temp_s1;
  u8 *descriptor;
  u8 *matrix;
  u8 *out;
  u8 *pos;
  params = *((u8 **) (((u8 *) arg0) + 0xC));
  resource = *((s32 *) ((*((u8 **) (((u8 *) arg0) + 8))) + 0x1350));
  temp_s1 = FUN_0020b020(resource, *((s16 *) (params + 0x20)), *((s16 *) (params + 0x22)));
  set_resource_translation_context(temp_s1, FUN_0020ad30(resource, *((s16 *) (params + 0x20)), *((s16 *) (params + 0x22))));
  descriptor = FUN_0020ae80(resource, *((s16 *) (params + 0x5A)), *((s16 *) (params + 0x60)));
  if (descriptor)
  {
    set_descriptor_context_pointer(descriptor);
  }
  if (arg0->descriptor)
  {
    push_vu_register_state(0);
    matrix = D_00470570 + 0x60;
    /* VU0 macro code */
asm volatile {
lqc2 vf28, 0(matrix)
lqc2 vf29, 0x10(matrix)
lqc2 vf30, 0x20(matrix)
lqc2 vf31, 0x30(matrix)
}
    pos = ((u8 *) arg0) + 0x10;
    out = (u8 *)&sp50;
    matrix = *((u8 **) (D_00470570 + 0x264));
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(matrix)
lqc2 vf2, 0(pos)
vsub.xyz vf1, vf1, vf2
sqc2 vf1, 0(out)
}
    FUN_00209d70(&sp50);
    copy_vu_matrix_stack_top_or_load(0);
    matrix = arg0->position;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(matrix)
vmulax.xyzw ACC, vf28, vf1x
vmadday.xyzw ACC, vf29, vf1y
vmaddaz.xyzw ACC, vf30, vf1z
vmaddw.xyzw vf31, vf31, vf0w
}
    dispatch_descriptor_record_phase_callbacks(arg0->descriptor);
    pop_vu_register_states(1);
    FUN_00209c50();
  }
}
