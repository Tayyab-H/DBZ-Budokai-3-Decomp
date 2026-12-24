#include "m2c_prelude.h"
void sample_transform_channel_type10(void *, u8 *, s32, f32);
void sample_transform_channel_type9_or_29(void *, u8 *, s32, f32);
void dispatch_transform_channel_sample(void *arg0, u8 *arg1, s32 arg2, f32 frame) {
 s32 offset = arg2 << 4;
 u8 *p = (u8 *)(*(s32 *)(arg1 + 0x14) + offset);
 s32 c = *(volatile s32 *)(p + 0xC);
 s32 d = *(volatile s32 *)(p + 0xC);
 switch (*(s32 *)p) {
 case 10: sample_transform_channel_type10(arg0,p,c,frame); break;
 case 41: case 9: sample_transform_channel_type9_or_29(arg0,p,d,frame); break;
 }
}
