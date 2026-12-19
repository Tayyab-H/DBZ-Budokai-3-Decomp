#include "m2c_prelude.h"
s32 FUN_0021c2a0();
s32 FUN_0021c3d0(s32);
u8 *FUN_0021c400();
u8 *FUN_0021c430();
M2C_UNK FUN_0023b3c0();
s8 FUN_002537e0();
f32 FUN_00253a50();
M2C_UNK memset_001258f8();
M2C_UNK prepare_and_render_timeline_record(s32, f32);
M2C_UNK set_resource_translation_context();
extern u8 *D_0046FDFC;
extern s32 D_00470238;
extern u8 *D_00470570;
extern s32 D_00470704, D_00470708, D_0047070C;
typedef struct {
 f32 x,y,z;
 f32 a,b,c,d,e;
 u8 pad[16];
 s32 flags;
 s32 unused;
 s8 index;
 u8 tail[7];
} Render;
void FUN_0023b4c0(void) {
 Render r;
 f32 var_f21, var_f20;
 s16 temp_a0;
 u8 *var_s4;
 s32 var_s3;
 u8 *var_s2;
 s32 var_s1;
 s32 temp_a0_2;
 u8 *temp_v0;
 var_s4 = D_0046FDFC;
 if ((FUN_0021c2a0(0x80000000) != 0) && ((temp_a0 = *(s16 *)(var_s4+0xE52), temp_a0 == 0) || temp_a0 == 2)) {
  temp_a0_2 = *(s32 *)(var_s4+0xE64);
  D_00470704 = temp_a0_2;
  D_0047070C = 0x04001000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0_2, 0x04001000);
  D_00470238 = 0;
  prepare_and_render_timeline_record(*(s32 *)(*(u8 **)(*(u8 **)(var_s4+0xE6C)+0x1C)+0xB8), 0.0f);
  memset_001258f8(&r, 0, 0x40);
  r.y = 404.0f;
  r.x = 0.0f;
  r.a = 1.0f;
  r.b = 1.0f;
  r.c = 1.0f;
  r.d = 1.0f;
  r.e = 1.0f;
  r.z = 0.0f;
  var_s3=0;
  if (0 < *(s32 *)(D_00470570+0x88D8)) {
   do {
    var_s2=FUN_0021c430(FUN_0021c3d0(var_s3));
    temp_v0=FUN_0021c400(FUN_0021c3d0(var_s3));
    if (var_s3 & 1) var_f20=323.0f;
    else var_f20=23.0f;
    r.x=var_f20;
    var_f21=0.0f;
    var_s1=0;
    if (*(s16 *)(temp_v0+0x4E)==-2) {
     do {
      r.x=var_f20+var_f21;
      r.index=FUN_002537e0(*(s16 *)(var_s2+0x46),*(s16 *)(var_s2+0x86));
      if (r.index != -1) {
       r.flags=0x10000;
       var_f21+=FUN_00253a50(*(s32 *)(var_s4+0xEC0),&r);
      }
      var_s1+=1;
      var_s2+=2;
     } while(var_s1<0x20);
    } else FUN_0023b3c0(var_s3);
    var_s3+=1;
    var_s4+=4;
   } while(var_s3<*(s32 *)(D_00470570+0x88D8));
  }
 }
}
