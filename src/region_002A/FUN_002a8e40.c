#include "m2c_prelude.h"

typedef struct {
    char pad0[0x10];
    f32 min;
    char pad14[0x20];
    s32 first;
    char pad38[4];
    s32 first_zero;
    char pad40[0x20];
    f32 max;
    char pad64[0x20];
    s32 second;
    char pad88[4];
    s32 second_zero;
} Bounds;

extern Bounds D_005AB490;
extern s16 D_005AB5F8[8];
void FUN_001b10d0(Bounds *, s32);
void FUN_001b1090(void);

void FUN_002a8e40(void)
{
    Bounds *p = &D_005AB490;
    switch (D_005AB5F8[0]) {
    case 1:
        p->first /= 2;
        p->second /= 2;
        break;
    case 4:
        p->first_zero = 0;
        p->second_zero = 0;
        break;
    }
    if (p->max < 15.0f) {
        p->max = 15.0f;
        p->min = -p->max;
    }
    FUN_001b10d0(p, 0);
    FUN_001b1090();
}
