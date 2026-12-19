#include "m2c_prelude.h"
typedef struct { s8 data[34]; } Table;
typedef struct { float x,y,z,w; } Vec;
extern Table D_00456D10;
extern u8 *D_00470934;
void FUN_002c0470(s32, Vec *);
void FUN_002c0490(s32, s32);
void FUN_002d2e50(u32 arg0)
{
    Table table = D_00456D10;
    Vec v80, v70, v60, v50, v40, v30;
    u8 *p;
    switch(arg0) {
    case 0: case 1: case 2: case 3: case 4: case 5:
    case 6: case 7: case 8: case 9: case 10: case 11:
    case 12: case 13: case 14: case 15: case 16: case 17:
    case 18: case 19: case 24: case 25: case 26: case 27:
    case 28: case 29: case 32: case 33:
        p = D_00470934;
        v80.x=415.0f; v80.y=380.0f; v80.z=0.0f; v80.w=1.0f;
        FUN_002c0470(*(s32 *)(p+0x33C), &v80);
        FUN_002c0490(*(s32 *)(p+0x33C), table.data[arg0]);
        p = D_00470934;
        v70.x=445.0f; v70.y=390.0f; v70.z=0.0f; v70.w=1.0f;
        FUN_002c0470(*(s32 *)(p+0x340), &v70);
        FUN_002c0490(*(s32 *)(p+0x340), -1);
        break;
    case 20: case 21: case 22: case 23: case 30: case 31:
        p = D_00470934;
        v60.x=415.0f; v60.y=380.0f; v60.z=0.0f; v60.w=1.0f;
        FUN_002c0470(*(s32 *)(p+0x33C), &v60);
        FUN_002c0490(*(s32 *)(p+0x33C), -1);
        p = D_00470934;
        v50.x=445.0f; v50.y=390.0f; v50.z=0.0f; v50.w=1.0f;
        FUN_002c0470(*(s32 *)(p+0x340), &v50);
        FUN_002c0490(*(s32 *)(p+0x340), table.data[arg0]);
        break;
    default:
        p = D_00470934;
        v40.x=415.0f; v40.y=380.0f; v40.z=0.0f; v40.w=1.0f;
        FUN_002c0470(*(s32 *)(p+0x33C), &v40);
        FUN_002c0490(*(s32 *)(p+0x33C), -1);
        p = D_00470934;
        v30.x=445.0f; v30.y=390.0f; v30.z=0.0f; v30.w=1.0f;
        FUN_002c0470(*(s32 *)(p+0x340), &v30);
        FUN_002c0490(*(s32 *)(p+0x340), -1);
        break;
    }
}
