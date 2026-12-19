#include "m2c_prelude.h"
extern s32 D_00452940[3][10];
s32 FUN_002537e0(s32 arg0, s32 arg1) {
 switch (arg0) {
 case 0: arg0 = 0; break;
 case 1: arg0 = 1; break;
 case 2: arg0 = 2; break;
 default: return -1;
 }
 switch (arg1) {
 case 0: arg1 = 0; break;
 case 1: arg1 = 1; break;
 case 2: arg1 = 2; break;
 case 4: arg1 = 3; break;
 case 8: case 9: case 10: case 11: case 12: case 14: arg1 = 4; break;
 case 3: arg1 = 5; break;
 case 5: arg1 = 6; break;
 case 6: arg1 = 7; break;
 case 7: arg1 = 8; break;
 case 15: arg1 = 9; break;
 default: return -1;
 }
 return D_00452940[arg0][arg1];
}
