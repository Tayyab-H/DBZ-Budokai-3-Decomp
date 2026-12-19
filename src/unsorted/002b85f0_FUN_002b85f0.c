#include "m2c_prelude.h"
void FUN_00143d60(s32,s32,s32,s32);
void FUN_00143f20(s32,s32,f32);
void FUN_002b5fd0(s64,s32);
void FUN_002b7690(void *);
void FUN_002c0490(s32,s16);
void cleanup_audio_routes(s32);
void flush_render_queue_records(void);
s32 request_audio_resource_on_route(s32,s32,s32);
void set_audio_route_gain(s32,f32);
void set_audio_route_state(s32,s32);
void set_resource_translation_context(s32,s32);
extern s32 D_0047010C,D_00470238,D_00470704,D_00470708,D_0047070C;
extern u8 *D_0047090C;
extern u8 D_00492FCE[];
extern u16 D_00492FD2[], D_00493032[];
extern s8 D_004B4B63[];
#define D_004B4B63 (*D_004B4B63)
extern f32 D_004E0614[],D_004E0618[];
#define D_004E0614 (*D_004E0614)
#define D_004E0618 (*D_004E0618)
extern s16 D_005C9F02[];
#define D_005C9F02 (*D_005C9F02)
typedef struct { s32 a[2]; } Small;
extern Small D_00470110;
typedef void (*Callback)(void *);
typedef struct { s32 a[12]; } Table;
extern Table D_00455370;
extern void FUN_002b8410(void *), FUN_002b8540(void *);
typedef struct { u8 pad[0x54]; s32 handle54, handle58; u8 field5c, field5d, field5e, field5f, field60, field61; u8 pad62[6]; s32 field68; } State;
#define PF_0x54 handle54
#define PF_0x58 handle58
#define PF_0x5C field5c
#define PF_0x5D field5d
#define PF_0x5E field5e
#define PF_0x5F field5f
#define PF_0x61 field61
#define PF_0x68 field68
#define F_p(t,o) (p->PF_##o)
#define F_arg0(t,o) (*(t *)(arg0+(o)))
#define F_D_0047090C(t,o) (*(t *)(D_0047090C+(o)))
#define F(p,t,o) F_##p(t,o)
void FUN_002b85f0(u8 *arg0) {
 Small small;
 Table large;
 State *p;
 s32 offset, flags, count, old, base, resource;
 Callback cb;
 p=F(arg0,State *,0x30);
 if (*(u16 *)(D_00492FCE+D_004B4B63*0xB8)&1)
   FUN_002b5fd0((s64)0x40041<<32,3);
 offset=D_004B4B63*0xB8;
 flags=*(u16 *)(D_00492FCE+offset);
 if(flags&0x4000) {
   FUN_00143f20(0,0,D_004E0614);
   if(!(D_004E0614<=0.0f)) FUN_00143d60(0,0,3,0);
   F(p,u8,0x61)=9;
   D_005C9F02=F(p,u8,0x5E);
   D_0047010C=F(p,u8,0x5E);
   F(p,s32,0x68)=0x41A00000;
   cleanup_audio_routes(F(p,s32,0x58));
   cb=FUN_002b8540;
   if(!FUN_002b8540) cb=0;
   F(arg0,Callback,0x1C)=cb;
 } else if(flags&0x1000) {
   FUN_00143f20(0,0,D_004E0614);
   if(!(D_004E0614<=0.0f)) FUN_00143d60(0,0,5,0);
   F(p,u8,0x61)=10;
   F(p,s32,0x68)=0x41A00000;
   cleanup_audio_routes(F(p,s32,0x58));
   cb=FUN_002b8410;
   F(arg0,Callback,0x1C)=cb == 0 ? 0 : cb;
 } else {
   flags=*(u16 *)((u8 *)D_00492FD2+offset)|*(u16 *)((u8 *)D_00493032+offset);
   if(flags&0xF0) {
     count=F(p,u8,0x5F);
     if(count>1) {
       old=F(p,u8,0x5E);
       if(flags&0x10) {
         if(old==0) F(p,u8,0x5E)=count-1;
         else F(p,u8,0x5E)=old-1;
       } else if(flags&0x40) {
         if(old==count-1) F(p,u8,0x5E)=0;
         else F(p,u8,0x5E)=old+1;
       } else if(count>=6 && (flags&0xA0)) {
         if(old<6) {
           F(p,u8,0x5E)=old+6;
           count=F(p,u8,0x5F)-1;
           if(count<F(p,u8,0x5E)) F(p,u8,0x5E)=count;
         } else F(p,u8,0x5E)=old-6;
       }
       if(old!=F(p,u8,0x5E)) {
         FUN_00143f20(0,0,D_004E0614);
         if(!(D_004E0614<=0.0f)) FUN_00143d60(0,0,2,0);
         small=D_00470110;
         large=D_00455370;
         base=0;
         if(F(p,u8,0x5D)<3) resource=small.a[F(p,u8,0x5E)];
         else {base=3;resource=large.a[F(p,u8,0x5E)];}
         F(p,s32,0x58)=request_audio_resource_on_route(1,resource|0x20000,0);
         set_audio_route_gain(F(p,s32,0x58),D_004E0618);
         set_audio_route_state(F(p,s32,0x58),0);
         F(p,u8,0x5C)=F(p,u8,0x5E)+base+1;
         FUN_002c0490(F(p,s32,0x54),(s16)(F(p,u8,0x5E)+3));
       }
     }
   }
 }
 resource=F(D_0047090C,s32,0xC);
 D_00470704=resource;D_0047070C=0x1000;D_00470708=0;
 set_resource_translation_context(resource,0x1000);
 D_00470238=0;
 FUN_002b7690(p);
 flush_render_queue_records();
}

