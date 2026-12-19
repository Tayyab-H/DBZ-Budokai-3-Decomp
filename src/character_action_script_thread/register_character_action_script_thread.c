#include "m2c_prelude.h"

s16 claim_tcb_callback_slot();
void launch_script_thread_from_callback_slot();
void retire_tcb_records_by_masks();
void set_tcb_callback_slot_source();
void set_tcb_callback_slot_word_44();
void set_tcb_callback_slot_word_48();
void set_tcb_callback_slot_word_4c();
void set_tcb_callback_slot_word_50();
void set_tcb_callback_slot_word_54();
extern s32 D_0044A120[];
typedef struct { s32 pad[6]; s32 w18; s32 pad2[16]; } Tcb;
extern Tcb *D_004704D4;
extern u8 *D_00470570;

void register_character_action_script_thread(s32 *arg0)
{
  u8 *p;
  s32 slot;
  u8 *a;
  p = D_00470570;
  if (p != 0)
  {
    if (arg0 == 0)
    {
      retire_tcb_records_by_masks(1, 0x200030, 0);
      return;
    }
    if (*(s16 *) (p + 0x8944) == 0)
    {
      *(s16 *) (p + 0x8948) = claim_tcb_callback_slot(0x5200, 1, 0x200010);
      slot = *(s16 *) (p + 0x8948);
      if (slot >= 0)
      {
        if (slot != *(s16 *) (p + 0x8946))
        {
          D_004704D4[slot].w18 = 0x200020;
        }
        a = (u8 *) arg0[0];
        *(u8 **) (p + 0x8934) = a;
        *(s32 *) (p + 0x8938) = arg0[1];
        *(s16 *) (p + 0x8944) = 1;
        *(s16 *) (p + 0x894A) = *(s32 *) (a + 0x1350);
        set_tcb_callback_slot_source(*(s16 *) (p + 0x8948), arg0[2]);
        set_tcb_callback_slot_word_44(*(s16 *) (p + 0x8948), D_0044A120);
        set_tcb_callback_slot_word_48(*(s16 *) (p + 0x8948), arg0[4]);
        set_tcb_callback_slot_word_4c(*(s16 *) (p + 0x8948), arg0[5]);
        set_tcb_callback_slot_word_50(*(s16 *) (p + 0x8948), 0);
        set_tcb_callback_slot_word_54(*(s16 *) (p + 0x8948), 0);
        launch_script_thread_from_callback_slot(*(s16 *) (p + 0x8948), arg0[3]);
      }
    }
  }
}
