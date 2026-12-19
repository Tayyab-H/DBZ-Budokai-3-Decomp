#include "m2c_prelude.h"
s32 FUN_0021c3d0(s32);
void FUN_0021c400(s32);
u8 *FUN_0021c430(s32);
u8 *FUN_0021c620(s32);
u8 *FUN_0021c660(s32);
void build_render_record_from_timeline(s32, void *, f32);
void load_default_render_state_record(s32);
void pop_render_state_record(void);
void push_render_state_record(s32);
void set_resource_translation_context(s32,s32);
extern u8 *D_0046FDFC;
extern s32 D_00470238,D_00470704,D_00470708,D_0047070C;
extern f32 D_00470710;
typedef struct {void *p; u8 pad[96];} Record;
extern Record D_0058C1CC[];
void FUN_0023e260(s32 arg0) {
 u8 *base,*a,*b,*c;
 s32 obj,mode,old,state,flags,context;
 f32 goal,value,x,step;
 base=D_0046FDFC;
 obj=FUN_0021c3d0(arg0);
 a=FUN_0021c660(obj);
 b=FUN_0021c430(obj);
 c=FUN_0021c620(obj);
 FUN_0021c400(obj);
 context=*(s32 *)(base+0xE84);
 D_00470704=context;
 D_0047070C=0x04010000;
 D_00470708=0;
 state=-1;
 set_resource_translation_context(context,0x04010000);
 D_00470238=0;
 mode=*(s32 *)(a+0x18);
 switch(mode) {case 0: goal=0.0f; break; case 1: goal=50.0f; break; case 2:goal=100.0f;break;}
 flags=*(s32 *)c;
 if(flags&0x80) {*(f32 *)(c+0x2C)=goal;state=1;value=goal;}
 else if(flags&0x2000) {state=3;value=*(f32 *)(c+0x2C)+D_00470710;*(f32 *)(c+0x2C)=value;}
 else {
 old=*(s32 *)(b+0x18);
 if(old<mode) {
 state=1;
 switch(old) {case 0:*(f32 *)(c+0x2C)=0.0f;break;case 1:*(f32 *)(c+0x2C)=50.0f;break;case 2:*(f32 *)(c+0x2C)=100.0f;break;}
 } else if(old>mode) {
 state=2;
 switch(old) {case 0:*(f32 *)(c+0x2C)=0.0f;break;case 1:*(f32 *)(c+0x2C)=50.0f;break;case 2:*(f32 *)(c+0x2C)=100.0f;break;}
 }
 x=*(f32 *)(c+0x2C);
 if(x<goal) {
 state=1;
 step=x+D_00470710;
 *(f32 *)(c+0x2C)=step;
 if(!(step<=goal)) *(f32 *)(c+0x2C)=goal;
 value=*(f32 *)(c+0x2C);
 } else if(!(x<=goal)) {
 state=2;
 step=x-D_00470710;
 *(f32 *)(c+0x2C)=step;
 if(step<goal) *(f32 *)(c+0x2C)=goal;
 value=100.0f-*(f32 *)(c+0x2C);
 }
 }
 if(state!=-1) {
 push_render_state_record(0);
 load_default_render_state_record(0);
 build_render_record_from_timeline((*(s32 **)(*(u8 **)(base+0xE88)+0x1C))[state+0x2C+arg0*4],D_0058C1CC[arg0].p,value);
 pop_render_state_record();
 }
 *(s32 *)((u8 *)D_0058C1CC[arg0].p+4)|=0x18;
}
