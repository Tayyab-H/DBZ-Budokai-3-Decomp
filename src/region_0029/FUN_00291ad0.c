#include "m2c_prelude.h"

typedef struct {
    s32 a;
    s16 b;
    s16 c;
    s8 d;
    u8 pad[15];
} Params;
extern Params D_00453E80;
extern M2C_UNK D_005AA5A0[], D_005AA5CC[], D_005AA5D8[], D_005AA5E4[];
extern u8 *D_005AA5A4[];
extern u8 *D_005AA604[];
extern M2C_UNK D_0046BAF8[];
void FUN_0028ee90(void *, void *, void *, void *, Params *, s32, s32, s32);
void FUN_002bf310(void);
void advance_hyper_control_overlay_fade_in(void);
u8 *register_tcb(void (*)(void), s32, s32, s32, s32, void *);

void FUN_00291ad0(void)
{
#define D_005AA5A4 (D_005AA5A4[0])
#define D_005AA604 (D_005AA604[0])
    Params params = D_00453E80;
    s32 *p;
    if (*(s8 *)(D_005AA604 + 0x11E6)) {
        params.b = -0x7FFF;
        params.d = -1;
    }
    FUN_0028ee90(D_005AA5A0, D_005AA5CC, D_005AA5D8, D_005AA5E4,
                &params, 0x9200, 0x20000, 0x300000);
    FUN_002bf310();
    D_005AA5A4 = register_tcb(advance_hyper_control_overlay_fade_in, 0, 0x9001, 2, 0x20000, D_0046BAF8);
    *(s32 *)(D_005AA5A4 + 0x40) = 0x41800000;
    p = (s32 *)(D_005AA5A4 + 0x30);
    if (*(s8 *)(D_005AA604 + 0x11E6)) {
        p[0] = 0;
        p[1] = 0x3DCCCCCD;
        p[2] = 0;
        p[3] = 0;
    } else {
        p[0] = 0;
        p[1] = 0x3E19999A;
        p[2] = 0x3E99999A;
        p[3] = 0;
    }
}
