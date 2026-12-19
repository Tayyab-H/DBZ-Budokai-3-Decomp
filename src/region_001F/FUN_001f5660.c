#include "m2c_prelude.h"
typedef struct { float x,y,z,w; } Vec4;
void FUN_00209950(s32, void *, s32);
void FUN_00209b50(s32, void *, s32);
void build_half_angle_quaternion(void *, void *, void *);
s32 create_ordered_resource_record_with_children(s32, s32, s32);
s32 get_resource_header_entry(s32,s32);
void *memset_001258f8(void *,s32,s32);
M2C_UNK normalize_vector3_in_place();
u8 *register_priority_ordered_record(u32,void *,s32,void (*)(),void (*)());
extern Vec4 D_0044B550, D_0044B560;
extern u8 D_00469818[];
extern s32 D_0051CD0C[],D_0051CD20[];
extern void FUN_001f2150(),FUN_001f22a0();

static inline void neg(Vec4 *p) {
 /* VU0 macro code */
 asm volatile {
 lqc2 vf1, 0(p)
 vsub.xyz vf1, vf0, vf1
 sqc2 vf1, 0(p)
 }
}
static inline void add(Vec4 *r, Vec4 *p) {
 /* VU0 macro code */
 asm volatile {
 lqc2 vf1, 0(p)
 lqc2 vf2, 0(r)
 vadd.xyz vf1, vf1, vf2
 sqc2 vf1, 0(p)
 }
}
static inline void copydir(Vec4 *dst, Vec4 *src) {
 /* VU0 macro code */
 asm volatile {
 lqc2 vf1, 0(src)
 sqc2 vf1, 0(dst)
 }
}
static inline void initq(Vec4 *p) {
 /* VU0 macro code */
 asm volatile {
 sqc2 vf0, 0(p)
 }
}
void FUN_001f5660(s32 arg0, Vec4 *pos, Vec4 *dir, s32 flags)
{
 s32 res = *D_0051CD0C;
 s32 id;
 s32 e;
 s32 rec;
 Vec4 a,b,v,q;
 u8 *o;
 id=2;
 if(flags & 4) id+=0x100;
 rec=0;
 id+=*D_0051CD20 << 7;
 e=get_resource_header_entry(res,id);
 if(e) rec=create_ordered_resource_record_with_children(e,0x02000001,0);
 if(rec) {
  FUN_00209b50(rec,pos,0);
  a=D_0044B550;
  b=D_0044B560;
  copydir(&v,dir);
  neg(&v);
  v.y=0.0f;
  normalize_vector3_in_place(&v);
  {
   u8 *p=(u8 *)&v;
   u8 *r=(u8 *)&a;
   /* VU0 macro code */
   asm {
    lqc2 vf1, 0(p)
    lqc2 vf2, 0(r)
    vadd.xyz vf1, vf1, vf2
    sqc2 vf1, 0(p)
   }
  }
  normalize_vector3_in_place(&v);
  initq(&q);
  build_half_angle_quaternion(&q,&b,&v);
  FUN_00209950(rec,&q,0);
  o=register_priority_ordered_record(0x85000000,D_00469818,0,FUN_001f2150,FUN_001f22a0);
  *(s32 *)(o+0x20)&=~0x800;
  *(s32 *)(o+0x20)|=0x800;
  memset_001258f8(o+0x30,0,0x80);
  *(s32 *)(o+0x38)=rec;
  { s32 *p=(s32 *)(o+0x30);
    p[1]=get_resource_header_entry(res,0x280);
    p[0]=flags&2;
  }
 }
}
