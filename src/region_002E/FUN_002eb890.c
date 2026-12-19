#include "m2c_prelude.h"
f32 FUN_0012e700(s32);
f32 FUN_0012e750(s32);
M2C_UNK FUN_001363d0();
M2C_UNK FUN_00136870();
M2C_UNK append_vu_transform_packet();
M2C_UNK flush_render_packet_batch();
typedef struct { f32 x,y,z,w; } Vec;
extern Vec D_00457E80, D_00457E90, D_00457EA0;
void FUN_002eb890(u8 *arg0)
{
 Vec sp110;
 Vec spA0[7];
 Vec sp90;
 Vec sp80;
 s32 var_s4;
 s32 var_s3;
 Vec *var_s2;
 Vec *var_s1;
 s32 var_s0;
 u8 *p;
 f32 temp_f20;
 var_s4 = 0xC000;
 sp110 = D_00457E80;
 sp110.x = *(f32 *)(arg0+0x44);
 sp110.y = *(f32 *)(arg0+0x48);
 sp90 = D_00457E90;
 sp80 = D_00457EA0;
 FUN_00136870(2,0x900,&sp90,-1,0x44,5);
 append_vu_transform_packet(&sp110);
 var_s2 = spA0;
 var_s3 = 0;
 var_s1 = var_s2;
 do {
  p = arg0 + var_s3 + 0x58;
  temp_f20 = (*(f32 *)(arg0+0x4c) * (f32)(u32)*p)/20.0f;
  var_s1->x = *(f32 *)(arg0+0x44) + temp_f20 * FUN_0012e750(var_s4);
  temp_f20 = (*(f32 *)(arg0+0x4c) * (f32)(u32)*p)/20.0f;
  var_s1->y = *(f32 *)(arg0+0x48) + temp_f20 * FUN_0012e700(var_s4);
  var_s1->z = 1.0f;
  var_s1->w = 1.0f;
  append_vu_transform_packet(var_s1);
  var_s3++;
  var_s4 += 0x2492;
  var_s1++;
 } while (var_s3 < 7);
 append_vu_transform_packet(spA0);
 flush_render_packet_batch();
 FUN_001363d0(1,0x100,&sp80,0x44);
 var_s0 = 0;
 do {
  append_vu_transform_packet(var_s2);
  var_s0++;
  var_s2++;
 } while(var_s0 < 7);
 append_vu_transform_packet(spA0);
 flush_render_packet_batch();
}
