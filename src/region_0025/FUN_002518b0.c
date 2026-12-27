#include "m2c_prelude.h"
typedef union {u128 align;f32 value[4];} Vector;
typedef struct {u8 *owner_position;Vector *vector;u8 reserved08[0x18];s16 kind,argument;u8 reserved24[8];} Event;
typedef struct {Vector position;u8 *owner;s16 group,command;} ModeCommand;
extern Vector D_004502B0[];
extern u8 *D_0046FE4C,*D_0046FE54;
extern void *memset_001258f8(void*,s32,u32);
extern void FUN_0020d780(void*);
extern void FUN_002183f0(s32,void*);
extern void FUN_0025bd40(ModeCommand*);
extern void *FUN_0020b020(s32,s32,s32);
extern void *create_ordered_resource_record_with_children(void*,u32,s32);
extern f32 normalize_vector3_in_place(f32*);
extern void build_half_angle_quaternion(void*,const void*,const void*);
extern void FUN_00209850(void*,const void*);
void FUN_002518b0(u8 *arg)
{
 Event event;
 ModeCommand command;
 Vector initial,direction,axis,quat;
 s32 side;
 s16 flags;
 axis=*D_004502B0;
 side=*(s32 *)(*(u8 **)(arg+8)+0x1350);
 flags=*(s16 *)(D_0046FE54+0x60);
 if(flags&0x20){
   memset_001258f8(&event,0,0x2c);
   FUN_0020d780(&initial);
   event.owner_position=arg+0x20;event.argument=0;event.vector=&initial;event.kind=0x18;
   FUN_002183f0(1,&event);
   return;
 }
 if(!(flags&0x40)){
   void *source;
   *(s16 *)(D_0046FE54+0x62)=(s16)side;
   memset_001258f8(&event,0,0x2c);
   FUN_0020d780(&initial);
   event.vector=&initial;event.argument=0;event.kind=0x18;event.owner_position=D_0046FE4C;
   FUN_002183f0(1,&event);
   {
     u8 *src=D_0046FE4C;
     Vector *dst=&command.position;
     /* VU0 macro code */
     asm volatile {lqc2 vf1,0(src)
     sqc2 vf1,0(dst)}
   }
   command.owner=*(u8 **)(arg+8);command.group=7;command.command=0x1a;
   FUN_0025bd40(&command);
   source=FUN_0020b020(side,7,0x19);
   *(void **)(D_0046FE54+0x5c)=create_ordered_resource_record_with_children(source,side?0x04000020:0x04000010,0);
   {
     Vector *dst=&direction;
     u8 *src=arg+0x30;
     /* VU0 macro code */
     asm volatile {lqc2 vf1,0(src)
     sqc2 vf1,0(dst)}
   }
   normalize_vector3_in_place(direction.value);
   build_half_angle_quaternion(&quat,&axis,&direction);
   FUN_00209850(*(void **)(D_0046FE54+0x5c),&quat);
   *(s16 *)(D_0046FE54+0x60)|=0x40;
 }
}
