#include "m2c_prelude.h"
typedef struct Tcb Tcb;
typedef void (*Callback)(Tcb *);
typedef union {s32 packed;u16 word[2];} AssetCode;
typedef struct {s32 slot;u8 pad04[4];Tcb *task;s32 status,mode;AssetCode code;void *file;u8 pad1c[0x50];void *first_file,*second_file;u8 pad74[0x24];s32 state98;} State;
extern u8 D_004E6560[];
extern u8 D_005AB380[];
extern s32 D_005AB390[],D_00511768[];
extern State *D_004708D0;
extern const char D_0046EA68[],D_0046EA78[];
extern const u8 D_00454680[];
extern void FUN_0029ac30(void),FUN_002a80d0(void);
extern void FUN_002a81b0(s32),FUN_00298b70(s32,s32);
extern s32 FUN_002a8330(s32);
extern void *queue_file_read_by_id(u32,void *,s32);
extern Tcb *register_tcb(Callback,Callback,u32,u32,u32,const char *);
extern void FUN_002a6e40(Tcb *),FUN_002a7f70(Tcb *);
extern void FUN_002a2340(void),FUN_002a2310(void);
extern s32 claim_tcb_callback_slot(s32,s32,s32);
extern void set_tcb_callback_slot_word_44(s32,u32),set_tcb_callback_slot_word_48(s32,u32),set_tcb_callback_slot_word_4c(s32,u32),set_tcb_callback_slot_word_50(s32,u32),set_tcb_callback_slot_word_54(s32,u32);
extern void FUN_002a92b0(s32),FUN_002e3f80(u32,s32);
void FUN_002a94b0(s32 code)
{
  u8 *base = D_004E6560;
  u8 *profile = (base + ((*((s8 *) (base + 0x2AEF0))) * 0x1210)) + 0x80;
  u8 *out = D_005AB380;
  u8 *in = profile + 0x11C0;
  s32 asset;
  State *state;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(in)
sqc2 vf1, 0(out)
}
  ;
  D_005AB390[0] = *((s32 *) (profile + 0x11D0));
  D_00511768[0] = 0;
  if (((code >> 16) & 0xFFFF) != 0x4000)
  {
    s32 file_id;
    if (((code >> 16) & 0xFFFF) < 0x7D0)
    {
      FUN_0029ac30();
      FUN_002a81b0(code);
      if (code == 0x660007)
      {
        u8 *base2 = D_004E6560;
        *((s8 *) ((base2 + ((*((s8 *) (base2 + 0x2AEF0))) * 0x1210)) + 0x1266)) = 0;
      }
    }
    asset = (code >> 16) & 0xFFFF;
    file_id = FUN_002a8330(asset);
    if (asset != 0xBB8)
    {
      FUN_00298b70(code, code | 0x8000);
    }
    FUN_002a80d0();
    state = D_004708D0;
    state->file = queue_file_read_by_id(file_id, 0, 1);
    state->code.packed = code;
    state->status = 0;
    state->task = register_tcb(FUN_002a6e40, 0, 0x2000, 0x4000, 0, D_0046EA68);
  }
  else
  {
    FUN_002a80d0();
    state = D_004708D0;
    state->code.packed = code;
    switch (state->code.word[0])
    {
      case 0:

      case 2:

      case 4:
        FUN_002e3f80(0x3000, 0);

      case 1:

      case 5:
        state->first_file = queue_file_read_by_id(0x107D5, 0, 0);
        state->second_file = queue_file_read_by_id(0x107D6, 0, 0);
        state->task = register_tcb(FUN_002a7f70, 0, 0xB000, 0x4000, 0, D_0046EA78);
        break;

    }

    state->state98 = 0;
    return;
  }
  state = D_004708D0;
  state->slot = claim_tcb_callback_slot(0x1500, 1, 1);
  if (state->slot != (-1))
  {
    set_tcb_callback_slot_word_44(state->slot, (u32) D_00454680);
    set_tcb_callback_slot_word_48(state->slot, (u32) FUN_002a2340);
    set_tcb_callback_slot_word_4c(state->slot, (u32) FUN_002a2310);
    set_tcb_callback_slot_word_50(state->slot, 0);
    set_tcb_callback_slot_word_54(state->slot, 0);
  }
  state = D_004708D0;
  FUN_002a92b0(state->slot);
  state->mode = 0;
}



