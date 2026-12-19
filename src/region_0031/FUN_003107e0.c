#include "m2c_prelude.h"

void set_global_flag_004705F8(void);
extern void FUN_00310640(void);
extern u8 D_0046FC70[];
extern s16 D_0046FC50[];
extern u8 D_004E066D[];
extern u8 D_004B4B40[];
extern u8 D_004DFB19[];
extern u8 D_005C4596[];
void *register_tcb(void (*)(void), s32, s32, s32, s32, void *);
void FUN_00283d00(s32, s32, s32, s32);
void FUN_0026daf0(void *, s32);
void FUN_002e3f80(unsigned long, s32);
void begin_fade_decrement(s32, s32);

void FUN_003107e0(s64 arg0)
{
    s16 index;
    s32 limit;
    u8 *count;
    void *tcb;
    set_global_flag_004705F8();
    tcb = register_tcb(FUN_00310640, 0, 0x2000, 8, 2, D_0046FC70);
    *(s16 *)((u8 *)tcb + 0x30) = arg0;
    *(s16 *)((u8 *)tcb + 0x32) = 0;
    if ((s16)arg0 >= 0) {
        index = D_0046FC50[(s16)arg0];
        limit = D_004E066D[index * 0x28];
        FUN_00283d00(0x3000, index, 1, 0x11403000);
        FUN_0026daf0(D_004B4B40, index);
        count = &D_004DFB19[index];
        if (*count < limit) {
            *count = *count + 1;
        }
        D_005C4596[index] = *count;
    }
    FUN_002e3f80(0x3000, 0);
    begin_fade_decrement(-1, 0);
}
