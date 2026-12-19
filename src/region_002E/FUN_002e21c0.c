#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
extern tcb_record *register_tcb(void (*frame_callback)(tcb_record *),
    void (*retire_callback)(tcb_record *), u32 priority, u32 match_mask,
    u32 match_value, const char *name);
extern void set_global_flag_004705F8(void);
extern void *D_0047093C;
extern const char D_0046F408[];
extern void FUN_002e2040(tcb_record *task);

void FUN_002e21c0(void)
{
    set_global_flag_004705F8();
    register_tcb(FUN_002e2040, 0, 0x8000, 2, 0x10000, D_0046F408);
    M2C_FIELD(D_0047093C, s32 *, 4) = 1;
}
