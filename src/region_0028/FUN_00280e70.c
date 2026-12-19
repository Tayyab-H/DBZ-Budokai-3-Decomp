#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
struct tcb_record {
    char name[16];
    u32 match_mask, match_value;
    volatile u32 priority;
    void (*frame_callback)(tcb_record *);
    void (*retire_callback)(tcb_record *);
    tcb_record *previous, *next;
    u32 rest[5];
    char payload[1];
};


tcb_record *register_tcb(void (*)(tcb_record *), void (*)(tcb_record *), u32, u32, u32, const char *);
s32 acquire_render_record_buffer(s32 a, f32 b);
extern void FUN_00280c70(tcb_record *);
extern void FUN_00280d20(tcb_record *);
extern const char D_0046B740[];

void *FUN_00280e70(s16 arg0, s16 arg1)
{
  u8 *temp_v0;
  u8 *temp_s0;
  temp_v0 = (u8 *) register_tcb(FUN_00280c70, FUN_00280d20, 0x2900, 8, 2, D_0046B740);
  *(s32 *)(temp_v0 + 0x30) = 0;
  *(s32 *)(temp_v0 + 0x34) = 0;
  temp_s0 = temp_v0 + 0x30;
  *(s32 *)(temp_s0 + 8) = acquire_render_record_buffer(0, 0.0f);
  *(s8 *)(temp_s0 + 0xC) = 0;
  *(s16 *)(temp_s0 + 0xE) = arg0;
  *(s16 *)(temp_s0 + 0x10) = arg1;
  *(s32 *)(temp_s0 + 0x14) = 0;
  *(s32 *)(temp_s0 + 0x18) = 0;
  *(s32 *)(temp_s0 + 0x1C) = 0x3F800000;
  *(s32 *)(temp_s0 + 0x20) = 0x3F800000;
  *(s32 *)(temp_s0 + 0x24) = 0;
  return temp_v0;
}
