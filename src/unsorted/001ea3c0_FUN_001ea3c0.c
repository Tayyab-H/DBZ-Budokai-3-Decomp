#include "m2c_prelude.h"

extern u32 strlen_00127ba0(const char *);
extern void FUN_0012ec10(s32, s32, const char *, ...);
extern void begin_fade_increment_with_callbacks(s32, void (*)(void), void (*)(float));
extern void FUN_001f0820(void);
extern void FUN_001ea380(void);
extern const char D_004696A8[];
extern u16 D_00492FCE[], D_00493086[];
extern s32 D_00470600, D_00470604, D_00470608;

void FUN_001ea3c0(u8 *task)
{
    FUN_0012ec10((s32)((64u - strlen_00127ba0(D_004696A8)) >> 1), 0xA, D_004696A8);
    if ((D_00492FCE[0] | D_00493086[0]) & 0x4000u) {
        void *callback;
        if (D_00470600 == -1) {
            D_00470600 = 6;
        } else {
            D_00470604 = 6;
        }
        D_00470608 = 0;
        begin_fade_increment_with_callbacks(-1, FUN_001f0820, 0);
        callback = (&FUN_001ea380 == (void *)0) ? (void *)0 : (void *)&FUN_001ea380;
        *(void **)(task + 0x1C) = callback;
        return;
    }
}
