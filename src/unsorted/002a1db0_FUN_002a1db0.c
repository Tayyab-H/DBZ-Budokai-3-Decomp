#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef struct TaskRecord TaskRecord;
typedef void (*TaskCallback)();
typedef struct FadeTask { u8 prefix[0x1C]; TaskCallback callback; } FadeTask;
extern void FUN_00283bd0(s32);
extern void FUN_00283d00(s32, s32, s32, s32);
extern void FUN_002e3f80(unsigned long, s32);
extern void *queue_file_read_by_id(u32 file_id, void *destination, int work_option);
extern tcb_record *register_tcb(void (*)(tcb_record *), void (*)(tcb_record *), u32, u32, u32, const char *);
extern void retire_tcb_record(TaskRecord *);
extern u8 *D_004708D0;
extern void FUN_002a1c20(void);
extern void FUN_002a7f70(u8 *);
extern const char D_0046EA78[];

void FUN_002a1db0(FadeTask *task)
{
    u8 *state = D_004708D0;
    u8 *temp_s0_2;
    s32 item;
    u16 temp_a0;
    if (*(s32 *)(state + 0xC) == 1) {
        item = ((s32 *)(state + 0x100))[*(s32 *)(state + 0xFC)];
        if (item > 0) {
            FUN_00283d00(0x9500, item, 1, 0x11403000);
            FUN_00283bd0(((s32 *)(state + 0x110))[*(s32 *)(state + 0xFC)]);
            ++*(s32 *)(state + 0xFC);
            task->callback = FUN_002a1c20 == 0 ? (TaskCallback)0 : FUN_002a1c20;
            return;
        }
        if (*(tcb_record **)(state + 8) != 0) {
            retire_tcb_record((TaskRecord *)*(tcb_record **)(state + 8));
            *(tcb_record **)(state + 8) = 0;
        }
        temp_s0_2 = D_004708D0;
        *(s32 *)(temp_s0_2 + 0x14) = 0x40000002;
        temp_a0 = (u16)*(s32 *)(temp_s0_2 + 0x14);
        switch (temp_a0) {
        case 0:
        case 2:
        case 4:
            FUN_002e3f80(0x3000, 0);
        case 1:
        case 5:
            *(void **)(temp_s0_2 + 0x6C) = queue_file_read_by_id(0x107D5, 0, 0);
            *(void **)(temp_s0_2 + 0x70) = queue_file_read_by_id(0x107D6, 0, 0);
            *(tcb_record **)(temp_s0_2 + 8) = register_tcb((void (*)(tcb_record *))FUN_002a7f70, 0, 0xB000, 0x4000, 0, D_0046EA78);
            break;
        }
        *(s32 *)(temp_s0_2 + 0x98) = 0;
    }
}
