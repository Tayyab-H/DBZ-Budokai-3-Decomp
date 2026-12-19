#include "wheel_position.h"
extern f32 FUN_0012e750(s32);
extern f32 FUN_0012e700(s32);
/* The input-row owner 002F84A0 passes a full 0x1C record and the side flag;
   angles use one turn per 65536 and the exact linked trig functions return f32. */
void FUN_002f8860(WheelPosition *row,s32 right) {
    s16 angle=(s16)((u32)row->val&0xffffu);
    if(angle>-0x4000 && angle<0x4000) {
        f32 radius;
        if(right) {
            radius=194.0f;row->x=578.0f-194.0f*FUN_0012e750(row->val);
        } else {
            radius=194.0f;row->x=22.0f+194.0f*FUN_0012e750(row->val);
        }
        row->y=224.0f+radius*FUN_0012e700(row->val);
    } else if(angle<0) {
        if(right) row->x=578.0f+(f32)(-((s16)(angle+0x4000)>>6));
        else row->x=22.0f+(f32)((s16)(angle+0x4000)>>6);
        row->y=30.0f;
    } else {
        if(right) row->x=578.0f+(f32)((s16)(angle-0x4000)>>6);
        else row->x=22.0f+(f32)(-((s16)(angle-0x4000)>>6));
        row->y=418.0f;
    }
}
