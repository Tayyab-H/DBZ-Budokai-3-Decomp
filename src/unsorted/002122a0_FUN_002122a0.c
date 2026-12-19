#include "m2c_prelude.h"
#include <stdint.h>
#include "vu_matrix_state.h"
extern s32 D_00470238;
extern u8 *D_00470570;
void set_resource_translation_context(u8 *, s32);
void set_descriptor_context_pointer(void *);
void FUN_0020d290(void *,void *,s32,float);
void FUN_00209d70(const void *);
void dispatch_descriptor_record_phase_callbacks(u8 *);
void FUN_00209c50(void);

void FUN_002122a0(void *task)
{
 u8 *arg0 = (u8 *)task;
 float sp50[4] __attribute__((aligned(16)));
 float sp40[4] __attribute__((aligned(16)));
 s16 index;
 u8 *context;
 void *descriptor;
 s32 flags;
 u8 *record;
 u8 *base;
 u8 *matrix;
 u8 *p, *q, *r;
 record = arg0 + 0x20;
 index = *(s16 *)(arg0 + 0x1c);
 base = (u8 *)((uintptr_t)D_00470570 + (uintptr_t)(index * 0x2020) + 0x830u);
 if (*(u8 **)(arg0 + 0x10)) {
 D_00470238 = 0;
 context = *(u8 **)(record + 0x20);
 if (context) set_resource_translation_context(context, *(s32 *)(record + 0x28));
 descriptor = *(void **)(record + 0x24);
 if (descriptor) set_descriptor_context_pointer(descriptor);
 push_vu_register_state(0);
 flags = *(s32 *)(record + 0x2c);
 if (flags & 1) {
 if (flags & 0x40)
 FUN_0020d290(&sp50, *(u8 **)(base + 0x1354), *(s32 *)(record + 0x3c), *(float *)(record + 8));
 else
 FUN_0020d290(&sp50, base, *(s32 *)(record + 0x3c), *(float *)(record + 8));
 matrix = D_00470570 + 0x60;
 /* VU0 macro code */
 asm volatile {
 lqc2 vf28, 0(matrix)
 lqc2 vf29, 0x10(matrix)
 lqc2 vf30, 0x20(matrix)
 lqc2 vf31, 0x30(matrix)
 }
 {
 u8 *p = *(u8 **)(D_00470570 + 0x264);
 u8 *r = (u8 *)&sp40;
 u8 *q = (u8 *)&sp50;
 /* VU0 macro code */
 asm {
 lqc2 vf1, 0(p)
 lqc2 vf2, 0(q)
 vsub.xyz vf1, vf1, vf2
 sqc2 vf1, 0(r)
 }
 }
 FUN_00209d70(&sp40);
 copy_vu_matrix_stack_top_or_load(0);
 {
 u8 *p = (u8 *)&sp50;
 /* VU0 macro code */
 asm {
 lqc2 vf1, 0(p)
 vmulax.xyzw acc, vf28, vf1x
 vmadday.xyzw acc, vf29, vf1y
 vmaddaz.xyzw acc, vf30, vf1z
 vmaddw.xyzw vf31, vf31, vf0w
 }
 }
 } else {
 matrix = D_00470570 + 0x60;
 /* VU0 macro code */
 asm volatile {
 lqc2 vf28, 0(matrix)
 lqc2 vf29, 0x10(matrix)
 lqc2 vf30, 0x20(matrix)
 lqc2 vf31, 0x30(matrix)
 }
 {
 r = (u8 *)&sp40;
 q = (u8 *)((uintptr_t)base + (uintptr_t)*(u32 *)(record + 0x3c) * 16u + 0x650u);
 p = *(u8 **)(D_00470570 + 0x264);
 /* VU0 macro code */
 asm {
 lqc2 vf1, 0(p)
 lqc2 vf2, 0(q)
 vsub.xyz vf1, vf1, vf2
 sqc2 vf1, 0(r)
 }
 }
 FUN_00209d70(&sp40);
 copy_vu_matrix_stack_top_or_load(0);
 {
 u8 *p = (u8 *)((uintptr_t)base + (uintptr_t)*(u32 *)(record + 0x3c) * 16u + 0x650u);
 /* VU0 macro code */
 asm {
 lqc2 vf1, 0(p)
 vmulax.xyzw acc, vf28, vf1x
 vmadday.xyzw acc, vf29, vf1y
 vmaddaz.xyzw acc, vf30, vf1z
 vmaddw.xyzw vf31, vf31, vf0w
 }
 }
 }
 dispatch_descriptor_record_phase_callbacks(*(u8 **)(arg0 + 0x10));
 FUN_00209c50();
 pop_vu_register_states(1);
 }
}
