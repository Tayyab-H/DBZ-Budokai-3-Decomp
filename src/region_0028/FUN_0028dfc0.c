#include "common.h"
typedef struct S0 {
    u8 pad0[0x30];
    u8 f30;
    u8 f31;
    u8 f32;
    u8 f33;
    u8 f34;
    u8 f35;
    s16 f36;
    s32 f38;
    s32 f3C;
    u8 pad1[0x10];
    s32 f50;
} S0;  /* D_004708A0 */
typedef struct tcb_record tcb_record;
typedef void (*TcbCallback)(tcb_record *);
typedef void (*McCallback)();
struct tcb_record {
    char name[16];
    u32 match_mask, match_value, priority;
    TcbCallback frame_callback;
};
typedef struct {
    u8 status, second, minute, hour, reserved, day, month, year;
} Clock;
extern s32 FUN_001a2010(s32, s32, s32);
extern void FUN_001ef730(u8 *);
extern void FUN_001ef880(void *, void *);
extern void FUN_001efdb0(u8 *, u8 *);
extern void FUN_00288870(s32);
extern u32 advance_pseudorandom_state(s32);
extern void * allocate_pool_block(u32 size, int allocation_class, char *source_name, u32 source_tag);
extern void initialize_runtime_context(void *);
extern tcb_record *register_tcb(TcbCallback, TcbCallback, u32, u32, u32, const char *);
extern s32 sceCdReadClock_00119bf0(Clock *);
extern char D_0046B9F8[];
extern const char D_0046BA58[], D_0046BA68[], D_0046BA78[];
extern u32 D_00470048;
extern s32 D_00470830;
extern s32 D_00470838;
extern s32 D_0047083C;
extern Clock D_00470840;
extern u8 D_00470841;
extern u8 D_00470842;
extern u8 D_00470843;
extern u8 D_00470845;
extern u8 D_00470846;
extern u8 D_00470847;
extern s32 D_00470848;
extern s32 D_0047084C;
extern s32 D_00470854;
extern s32 D_0047085C;
extern s32 D_00470860;
extern s32 D_00470864;
extern s32 D_00470868;
extern u8 *D_00470870;
extern u8 *D_00470874;
extern s32 D_00470878;
extern s32 D_0047087C;
extern s32 D_00470880;
extern f32 D_00470884;
extern tcb_record *D_0047088C;
extern tcb_record *D_00470890;
extern McCallback D_00470894;
extern S0 *D_004708A0;
extern u8 D_004B4B40[];
extern s8 D_004B4B64[];
extern u128 D_004B4BC0[];
extern void FUN_00289210(u8 *);
extern void FUN_00289380(u8 *);
extern void FUN_00289df0(u8 *);
extern void FUN_0028a300(u8 *);
extern void FUN_0028a480(u8 *);
extern void FUN_0028b270(tcb_record *);
extern void FUN_0028b380(u8 *);
extern void FUN_0028d4d0(tcb_record *);
extern void FUN_0028ddf0(void *);
extern void FUN_0028df10(void);

s32 FUN_0028dfc0(s32 mode, s32 descriptor, s32 slot, u8 *buffer,
                  s32 page_a, s32 page_b, s32 page_c, void *profile_key, s32 options) {
    TcbCallback callback;
    tcb_record *task;

    if (D_00470048 != (u32)-1) {
        return 0;
    }
    switch (mode) {
    case 0:
        if ((u64)D_004B4BC0[0] != 0) {
            D_0047088C = (register_tcb((TcbCallback)FUN_0028ddf0, 0, 0xE000, 1, 0x10000, D_0046BA58));
            D_00470890 = register_tcb((TcbCallback)FUN_0028df10, 0, 0xDFFF, 1, 0x10000, D_0046BA68);
            FUN_00288870(0);
            D_00470894 = &FUN_0028b380;
            D_00470854 = 1;
            goto block_12;
        }
        if (FUN_001a2010(0, 0, 1) != 0) {
            return 0;
        }
        D_004708A0 = (S0 *) (allocate_pool_block(0xD680, 0, D_0046B9F8, 0x206));
        initialize_runtime_context(D_004B4B40);
        FUN_001efdb0((u8 *)D_004708A0, D_004B4B40);
        D_004708A0->f30 = (u8) D_00470847;
        D_004708A0->f31 = (u8) D_00470846;
        D_004708A0->f32 = (u8) D_00470845;
        D_004708A0->f33 = (u8) D_00470843;
        D_004708A0->f34 = (u8) D_00470842;
        D_004708A0->f35 = (u8) D_00470841;
        D_004708A0->f36 = advance_pseudorandom_state(D_00470841 & 0x1F);
        D_004708A0->f38 = advance_pseudorandom_state(D_00470842 & 0x1F);
        D_004708A0->f3C = advance_pseudorandom_state(D_00470845 & 0x1F);
        D_004708A0->f50 = 0;
        FUN_001ef880(D_004708A0, &D_00470840);
        FUN_001ef730((u8 *)D_004708A0);
        buffer = (u8 *)D_004708A0;
        D_00470864 = 0;
        D_00470868 = 0;
        D_0047088C = (register_tcb((TcbCallback)FUN_0028b270, 0, 0xE000, 1, 0x10000, D_0046BA58));
        D_00470890 = register_tcb((TcbCallback)FUN_0028df10, 0, 0xDFFF, 1, 0x10000, D_0046BA68);
        FUN_00288870(0x20);
block_12:
        D_00470860 = 0;
        D_00470830 = 0;
        D_0047084C = 0;
        break;
    case 3:
        sceCdReadClock_00119bf0(&D_00470840);
        /* fallthrough */
    case 1:
        if ((u64)D_004B4BC0[0] != 0) {
            D_0047088C = (register_tcb((TcbCallback)FUN_0028ddf0, 0, 0xE000, 1, 0x10000, D_0046BA58));
            D_00470890 = register_tcb((TcbCallback)FUN_0028df10, 0, 0xDFFF, 1, 0x10000, D_0046BA68);
            FUN_00288870(1);
            D_00470894 = &FUN_0028a480;
            D_00470854 = 1;
            goto block_20;
        }
        if (FUN_001a2010(0, 0, 1) != 0) {
            return 0;
        }
        D_0047088C = (register_tcb((TcbCallback)FUN_0028a300, 0, 0xE000, 1, 0x10000, D_0046BA58));
        D_00470890 = register_tcb((TcbCallback)FUN_0028df10, 0, 0xDFFF, 1, 0x10000, D_0046BA68);
        FUN_00288870(0x20);
block_20:
        D_00470830 = 0;
        D_0047084C = 0;
        break;
    case 7:
        D_0047083C = 0x8000;
        D_00470838 = 0;
        D_0047088C = (register_tcb((TcbCallback)FUN_00289380, 0, 0xE000, 1, 0x10000, D_0046BA78));
        D_00470890 = register_tcb((TcbCallback)FUN_0028df10, 0, 0xDFFF, 1, 0x10000, D_0046BA68);
        D_0047084C = 0;
        if (FUN_001a2010(0, 0, 1) == 0) {
            task = D_0047088C;
            if (FUN_00289210 == NULL) {
                callback = NULL;
            } else {
                callback = (TcbCallback)FUN_00289210;
            }
            task->frame_callback = callback;
        }
        break;
    case 6:
        D_00470838 = 0;
        D_0047083C = 0;
        D_0047088C = (register_tcb((TcbCallback)FUN_00289df0, 0, 0xE000, 1, 0x10000, D_0046BA78));
        D_0047084C = slot;
        break;
    case 4:
        if ((*D_004B4B64) == -1) {
            return -1;
        }
    case 2:
    case 5:
        if (FUN_001a2010(slot, 0, 1) != 0) {
            return 0;
        }
        D_0047088C = (register_tcb((TcbCallback)FUN_0028ddf0, 0, 0xE000, 1, 0x10000, D_0046BA58));
        D_00470890 = register_tcb((TcbCallback)FUN_0028df10, 0, 0xDFFF, 1, 0x10000, D_0046BA68);
        FUN_00288870(0x20);
        D_0047084C = slot;
        D_00470868 = 0;
        D_00470894 = &FUN_0028d4d0;
        D_00470864 = 0;
        D_00470830 = 0;
        break;
    case 9:
    case 10:
        D_00470884 = 1.0f;
        /* fallthrough */
    case 8:
        if (FUN_001a2010(slot, 0, 1) != 0) {
            return 0;
        }
        sceCdReadClock_00119bf0(&D_00470840);
        D_0047088C = (register_tcb((TcbCallback)FUN_0028d4d0, 0, 0xE000, 1, 0x10000, D_0046BA58));
        D_00470890 = register_tcb((TcbCallback)FUN_0028df10, 0, 0xDFFF, 1, 0x10000, D_0046BA68);
        D_0047084C = slot;
        D_00470830 = 0;
        if (mode == 8) {
            FUN_00288870(0x20);
        } else {
            FUN_00288870(0x1A);
        }
        break;
    }
    D_00470048 = (u32)mode;
    D_00470870 = buffer;
    D_00470874 = profile_key;
    D_00470848 = descriptor;
    D_00470878 = page_a;
    D_0047087C = page_b;
    D_00470880 = page_c;
    D_0047085C = options;
    return 1;
}
