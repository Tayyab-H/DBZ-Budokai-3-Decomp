#include "m2c_prelude.h"
extern void *memset_001258f8(void *, s32, u32);
extern s16 D_0046B560[];
extern u8 *D_00470900;
extern u8 D_004E0660[];
typedef struct CopyData {
 s32 count;
 struct { f32 a,b,c,d; } v;
 struct { f32 e,f,g; } w;
} CopyData;
void FUN_002b4af0(s32 arg0, s32 arg1, CopyData *arg2)
{
 s32 index;
 u8 *s0;
 u8 *p;
 s32 sum;
 s32 i;
 s32 count;
 s32 n;
 arg1 = D_0046B560[arg1];
 index = arg1;
 if (index >= 0) {
  s0 = D_00470900 + (arg0 >> 1) * 0x1C8 + 0x48;
  if (*(s32 *)(s0 + 0x1C) != index) {
   *(s32 *)(s0 + 0x1C) = index;
   memset_001258f8(s0 + 0x48, 0, 0x70);
   p = s0 + 0xB8;
   sum = 0;
   ((CopyData *)p)->count = arg2->count;
   ((CopyData *)p)->v = arg2->v;
   ((CopyData *)p)->w = arg2->w;
   count = *(s32 *)p;
   i = 0;
   if (0 < count) {
    do {
     if (i >= 8) break;
     n = *(s32 *)(p + 4);
     i++;
     p += 4;
     sum += D_004E0660[n * 40 + 8] & 7;
    } while (i < count);
   }
   if (sum < 7) *(s32 *)(s0 + 0x20) = sum + 1;
   else *(s32 *)(s0 + 0x20) = 7;
  }
 }
}
