#include "m2c_prelude.h"
extern u8 D_001A4570[], D_001A45E0[], D_001A45F0[], D_001A4660[], D_001A46D0[], D_001A4740[], D_001A47B0[], D_001A47D0[], D_001A47F0[], D_001A4810[];
extern u8 D_00427340[], D_00427380[], D_004273A0[], D_004273E0[], D_00427410[];
extern s32 D_00470268, D_004702A0;
extern u8 *D_0047CAA4[];
#define D_0047CAA4 D_0047CAA4[0]
extern void FUN_001a4830();
s32 FUN_001a4cf0(u8 **arg0, s32 unused, s32 arg2) {
 u8 *var_t0;
 u8 *var_t0_2;
 s32 temp_a1, temp_a1_2, temp_a2, temp_a3, temp_v0, var_v1;
 D_0047CAA4 = 0;
 temp_v0 = (arg2 & 0x03C00000) >> 22;
 D_004702A0 = 0;
 var_v1 = -1;
 *arg0 = 0;
 switch(temp_v0) {
 case 1:
 temp_a2 = arg2 & 7;
 if(temp_a2 == 5 && D_00470268 == 1) var_v1 = 0;
 if(temp_a2 == 1 && D_00470268 == 1) var_v1 = 1;
 D_004702A0 = 1;
 if(var_v1 != -1) {
 *arg0 = D_00427380 + var_v1 * 16;
 D_0047CAA4 = D_001A45E0;
 return var_v1 + 0x40000000;
 }
 return -1;
 case 2:
 temp_a1 = arg2 & 7;
 if(temp_a1 == 0) var_v1 = 0;
 if(temp_a1 == 1) var_v1 = 1;
 if(temp_a1 == 5) var_v1 = 2;
 if(temp_a1 == 4) var_v1 = 3;
 D_004702A0 = 1;
 if(var_v1 != -1) {
 *arg0 = D_004273A0 + var_v1 * 16;
 D_0047CAA4 = 0;
 return var_v1 + 0x40000020;
 }
 return -1;
 case 3:
 temp_a1_2 = arg2 & 7;
 if(!(arg2 & 0x80000000)) {
 if(temp_a1_2 == 5) var_v1 = 0;
 if(temp_a1_2 == 4) var_v1 = 1;
 if(temp_a1_2 == 6) var_v1 = 2;
 }
 D_004702A0 = 1;
 if(var_v1 != -1) {
 *arg0 = D_004273E0 + var_v1 * 16;
 D_0047CAA4 = D_001A4570;
 return var_v1 + 0x40000030;
 }
 return -1;
 case 5:
 if((arg2 & 0x2008) == 0x2008) {
 if((arg2 & 7) == 5) var_v1 = 0;
 if(var_v1 != -1) {
 *arg0 = D_00427410 + var_v1 * 16;
 D_0047CAA4 = (u8 *)FUN_001a4830;
 return var_v1 + 0x40000040;
 }
 return -1;
 }
 goto fail;
 case 6: var_t0 = D_001A4810; goto group1;
 case 7: var_t0 = D_001A47F0; goto group1;
 case 8: var_t0 = D_001A47D0; goto group1;
 case 9: var_t0 = D_001A47B0;
 group1:
 temp_a3 = arg2 & 7;
 if(temp_a3 == 5 && (arg2 & 0x20) && D_00470268 == 1)
 var_v1 = (arg2 & 0x80) ? 3 : 1;
 else if(temp_a3 == 6 && (arg2 & 0x20))
 var_v1 = (arg2 & 0x80) ? 2 : 0;
 if(var_v1 != -1) {
 *arg0 = D_00427340 + var_v1 * 16;
 D_0047CAA4 = var_t0;
 return var_v1 + 0x40000010;
 }
 goto fail;
 case 10: var_t0_2 = D_001A4740; goto group2;
 case 11: var_t0_2 = D_001A46D0; goto group2;
 case 12: var_t0_2 = D_001A4660; goto group2;
 case 13: var_t0_2 = D_001A45F0;
 group2:
 temp_a3 = arg2 & 7;
 if(temp_a3 == 5 && (arg2 & 0x20) && D_00470268 == 1)
 var_v1 = (arg2 & 0x80) ? 3 : 1;
 else if(temp_a3 == 6 && (arg2 & 0x20))
 var_v1 = (arg2 & 0x80) ? 2 : 0;
 D_0047CAA4 = var_t0_2;
 if(var_v1 != -1) {
 *arg0 = D_00427340 + var_v1 * 16;
 return var_v1 + 0x40000010;
 }
 goto fail;
 default:
 fail:
 *arg0 = 0;
 return 0;
 }
}
