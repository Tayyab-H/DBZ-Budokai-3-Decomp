#include "m2c_prelude.h"

typedef struct TaskRecord TaskRecord;
typedef void (*TaskCallback)(TaskRecord *);
extern TaskRecord *register_tcb(TaskCallback, TaskCallback, u32, u32, u32, const char *);
extern void set_global_flag_004705F8(void);
extern void FUN_00306f70(TaskRecord *);
extern TaskRecord **D_0047097C;
extern const char D_0046F9E8[];

void FUN_00307170(void)
{
    TaskRecord **slot;
    set_global_flag_004705F8();
    slot = D_0047097C;
    *slot = register_tcb(FUN_00306f70, 0, 0x3100, 0x4000, 2, D_0046F9E8);
}
