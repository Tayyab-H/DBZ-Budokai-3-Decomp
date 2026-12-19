#include "m2c_prelude.h"

void FUN_00209c50(void);
void FUN_00209d20(s32);
void dispatch_descriptor_record_phase_callbacks(s32);
void pop_vu_register_states(s32);
void push_vu_register_state(s32);
void set_descriptor_context_pointer(s32);
void set_resource_translation_context(s32, s32);
void transform_vectors_with_vu_matrix(void *);
extern s32 D_00470238;
extern s32 D_00470570;
typedef struct { u8 pad[0x40]; float m[4][4]; u8 rest[0x2140 - 0x80]; } E;
extern E D_00568C90[];

void FUN_00211af0(u8 *arg0)
{
  u8 *s0 = arg0 + 0x20;
  E *e = &D_00568C90[*((s16 *) (arg0 + 0x66))];
  if ((*((s32 *) (arg0 + 0x10))) != 0)
  {
    D_00470238 = 0;
    if ((*((s32 *) (s0 + 0x20))) != 0)
    {
      set_resource_translation_context(*((s32 *) (s0 + 0x20)), *((s32 *) (s0 + 0x28)));
    }
    if ((*((s32 *) (s0 + 0x24))) != 0)
    {
      set_descriptor_context_pointer(*((s32 *) (s0 + 0x24)));
    }
    push_vu_register_state(D_00470570 + 0x60);
    transform_vectors_with_vu_matrix(e->m);
    FUN_00209d20(0);
    {
      u8 *vu_ptr0 = (u8 *) e->m;
      /* VU0 macro code */
      asm {
        lqc2 vf28, 0(vu_ptr0)
        lqc2 vf29, 0x10(vu_ptr0)
        lqc2 vf30, 0x20(vu_ptr0)
        lqc2 vf31, 0x30(vu_ptr0)
      }
    }
    dispatch_descriptor_record_phase_callbacks(*((s32 *) (arg0 + 0x10)));
    pop_vu_register_states(1);
    FUN_00209c50();
  }
}

