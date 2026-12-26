#include "m2c_prelude.h"
#include "vu_matrix_state.h"
typedef union {u128 align;f32 value[4];} Vector;
extern u64 D_0044B7D0[];
extern u32 D_0046FD18;
extern u8 *D_00470648;
extern Vector *D_0047064C;
extern f32 D_00495718[],D_00495758[];
extern u64 update_render_value_pair_a(u32,u64);
extern void update_render_state_words(u32,u32,u32,u32,u32);
extern void queue_zbuf_register_update(u32,u32);
extern void update_render_state_token_pair(u32,u32);
extern void apply_quaternion_transform_to_vu_matrix(const void *,const void *);
extern void set_global_float_quad(f32,f32,f32,f32);
extern void process_transform_matrix_descriptor(void *);
void FUN_00202fa0(u8 *arg)
{
 u8 *config;u8 *node;u8 *end;u32 mask;u32 previous;
 Vector scaled;
 end=arg+0x44;config=*(u8 **)(arg+0x14);node=*(u8 **)(arg+0x3c);previous=D_0046FD18;mask=0;
 if(*(u32 *)(config+8)&1){mask|=0x20000800;update_render_value_pair_a(0,D_0044B7D0[*(s32 *)(config+0xb0)]);}
 if(*(u32 *)(config+8)&2)mask|=0x1000;
 if(mask)update_render_state_words(mask,0,0,mask,0);
 queue_zbuf_register_update(0,(*(u32 *)(config+8)&0x02000000)?1:0);
 if(!(*(u32 *)(config+8)&0x01000000))update_render_state_token_pair(0,(D_0046FD18&0xfff9ffff)|0x20000);
 push_vu_register_state(0);
 update_render_state_words(0x80000000,0,0,0,0);
 update_render_state_words(0x700,0,0,0x300,0);
 while(node!=end){
   if(!(*(u32 *)(node+0xc)&1)){
      f32 *color;
      apply_quaternion_transform_to_vu_matrix(node+0x30,node+0x10);
      {
        u8 *scale=node+0x50;
        /* VU0 macro code */
        asm volatile {
          lqc2 vf1,0(scale)
          vmulx.xyz vf28,vf28,vf1x
          vmuly.xyz vf29,vf29,vf1y
          vmulz.xyz vf30,vf30,vf1z
        }
      }
      if(D_0047064C) {
        Vector *other=D_0047064C;
        Vector *dest=&scaled;
        u8 *src=node+0x60;
        /* VU0 macro code */
        asm volatile {
          lqc2 vf1,0(src)
          lqc2 vf2,0(other)
          vmul.xyzw vf1,vf1,vf2
          sqc2 vf1,0(dest)
        }
        color=scaled.value;
      } else color=(f32 *)(node+0x60);
      set_global_float_quad(color[0],color[1],color[2],color[3]);
      *D_00495718=*(f32 *)(node+0x70);
      *D_00495758=*(f32 *)(node+0x74);
      *(u32 *)(D_00470648+8)=*(u32 *)(config+0x5c);
      process_transform_matrix_descriptor(D_00470648);
      copy_vu_matrix_stack_top_or_load(0);
   }
   node=*(u8 **)node;
 }
 set_global_float_quad(1.0f,1.0f,1.0f,1.0f);
 update_render_state_words(0,0x80000000,0,0,0);
 update_render_state_words(0,0x700,0,0,0);
 discard_vu_matrix_states(1);
 *D_00495718=0.0f;*D_00495758=0.0f;
 update_render_state_token_pair(0,previous);
 if(mask)update_render_state_words(0,mask,0,0,0);
}
