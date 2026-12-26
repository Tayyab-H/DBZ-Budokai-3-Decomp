#include "m2c_prelude.h"
#include "resource_translation_context.h"
#include "vu_matrix_state.h"
typedef union { u128 align; f32 lane[4]; } Vector;
extern u8 *D_00470570,*D_0046FE44,*D_0046FE48,*D_0046FDCC;
extern s32 D_00470238;
extern void FUN_00209c50(void);
extern void FUN_00209d70(const void *);
extern void FUN_00215500(s32);
extern s32 FUN_00241010(s32);
extern void set_descriptor_context_pointer(void *);
extern void dispatch_descriptor_record_phase_callbacks(u8 *);
void FUN_00242e10(void)
{
    Vector delta;
    s32 i;
    u8 *row,*resource;
    if(*(s8 *)(D_00470570+0x8975)==1) return;
    push_vu_register_state(0);
    i=0;
    goto test;
body:
    row=D_0046FE44+i*0x80;
    resource=D_0046FE48+i*0x1a4;
    if(FUN_00241010(i) && *(s8 *)(row+0x39) && !(*(u32 *)(row+0x2c)&1)) {
        u8 *matrix,*descriptor;
        D_00470238=0;
        if(*(u32 *)(row+0x2c)&0x80) {
            s32 other;
            if(i==0) other=1;else other=0;
            resource=D_0046FE48+other*0x1a4;
        }
        { u8 *header=*(u8 **)(resource+0x194); s32 slot=*(s32 *)(resource+0x19c); set_resource_translation_context(header,slot); }
        descriptor=*(u8 **)(resource+0x198);
        if(descriptor) set_descriptor_context_pointer(descriptor);
        matrix=D_00470570+0x60;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf28,0(matrix)
            lqc2 vf29,0x10(matrix)
            lqc2 vf30,0x20(matrix)
            lqc2 vf31,0x30(matrix)
        }
        {
            const Vector *position=*(const Vector **)(row+0x20);
            Vector *dest=&delta;
            const Vector *view=*(const Vector **)(D_00470570+0x264);
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1,0(view)
                lqc2 vf2,0(position)
                vsub.xyz vf1,vf1,vf2
                sqc2 vf1,0(dest)
            }
        }
        FUN_00209d70(&delta);
        copy_vu_matrix_stack_top_or_load(0);
        {
            const Vector *position=*(const Vector **)(row+0x20);
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1,0(position)
                vmulax.xyzw ACC,vf28,vf1x
                vmadday.xyzw ACC,vf29,vf1y
                vmaddaz.xyzw ACC,vf30,vf1z
                vmaddw.xyzw vf31,vf31,vf0w
            }
        }
        descriptor=*(u8 **)(row+0x40);
        if(descriptor) dispatch_descriptor_record_phase_callbacks(descriptor);
        descriptor=*(u8 **)(row+0x44);
        if(descriptor) dispatch_descriptor_record_phase_callbacks(descriptor);
        descriptor=*(u8 **)(row+0x48);
        if(descriptor) dispatch_descriptor_record_phase_callbacks(descriptor);
        copy_vu_matrix_stack_top_or_load(0);
        FUN_00209c50();
    }
    i++;
test:
    if(i<*(s16 *)(D_0046FE44+0x102)) goto body;
    discard_vu_matrix_states(1);
    if(*(u32 *)(D_0046FDCC+0x88)) FUN_00215500(4);
}

