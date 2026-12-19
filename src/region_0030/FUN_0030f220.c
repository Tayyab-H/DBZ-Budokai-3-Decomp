#include "m2c_prelude.h"
typedef struct tcb_record tcb_record;


typedef void (*Frame)(tcb_record *);
tcb_record *register_tcb(Frame, Frame, u32, u32, u32, const char *);
M2C_UNK set_global_flag_004705F8();
extern void FUN_0030eff0(tcb_record *);
extern const char D_0046FC10[];

void FUN_0030f220(void)
{
  *((s16 *) (((s8 *) register_tcb(&FUN_0030eff0, 0, 0x3000, 8, 2, D_0046FC10)) + 0x34)) = 0;
  set_global_flag_004705F8();
}
