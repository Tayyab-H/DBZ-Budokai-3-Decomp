#include "m2c_prelude.h"
typedef struct UnlinkRecycleAnimation UnlinkRecycleAnimation;

/* 0x20 bytes; used by 2 functions; e.g. arg:00219D80:arg0, g:0058A8E0, g:0058A918>0x0 */
struct UnlinkRecycleAnimation {
    u8 pad_0[0x8];
    u32 subscription_mask;
    u32 event_mask;
    u8 pad_10[0x8];
    UnlinkRecycleAnimation * unk_18; /* 0x18 */
    UnlinkRecycleAnimation * unk_1C; /* 0x1c */
};
typedef char dbz_size_check_UnlinkRecycleAnimation[1 - 2 * (sizeof(UnlinkRecycleAnimation) != 0x20)];


extern s32 D_00470678;
extern s32 D_0047067C;
extern s32 D_0058AB20[];

static void unlink_and_recycle_animation_event_subscription(UnlinkRecycleAnimation *arg0)
{
  UnlinkRecycleAnimation *temp_a1;
  UnlinkRecycleAnimation *temp_v1;
  if (D_0047067C != 0)
  {
    D_0047067C -= 1;
    if (arg0->unk_1C == 0 || arg0->unk_18 == 0)
      return;
    {

      {
        D_0058AB20[D_00470678] = (s32) arg0;
        D_00470678 = (D_00470678 + 1) & 0xF;
        temp_a1 = arg0->unk_18;
        temp_v1 = arg0->unk_1C;
        temp_a1->unk_1C = temp_v1;
        temp_v1->unk_18 = temp_a1;
        arg0->unk_1C = (void *) 0;
        arg0->unk_18 = (void *) 0;
      }
    }
  }
}

extern UnlinkRecycleAnimation *D_0058A8FC[];
extern UnlinkRecycleAnimation D_0058A900[];
static void unlink_and_recycle_animation_event_subscription(UnlinkRecycleAnimation *record);

void remove_animation_event_subscriptions_matching_masks(u32 subscriptions, u32 events, s32 relation)
{
    UnlinkRecycleAnimation *p = D_0058A8FC[0];
    if (p != D_0058A900) {
        if (subscriptions == 0)
            subscriptions = (u32)-1;
        switch (relation) {
        case 0:
            while (p != D_0058A900) {
                UnlinkRecycleAnimation *next = p->unk_1C;
                if ((p->subscription_mask & subscriptions) && (p->event_mask & events) != 0)
                    unlink_and_recycle_animation_event_subscription(p);
                p = next;
            }
            break;
        case 1:
            while (p != D_0058A900) {
                UnlinkRecycleAnimation *next = p->unk_1C;
                if ((p->subscription_mask & subscriptions) && (events & p->event_mask) == events)
                    unlink_and_recycle_animation_event_subscription(p);
                p = next;
            }
            break;
        case 2:
            while (p != D_0058A900) {
                UnlinkRecycleAnimation *next = p->unk_1C;
                if ((p->subscription_mask & subscriptions) && (p->event_mask & events) == 0)
                    unlink_and_recycle_animation_event_subscription(p);
                p = next;
            }
            break;
        case 3:
            while (p != D_0058A900) {
                UnlinkRecycleAnimation *next = p->unk_1C;
                if ((p->subscription_mask & subscriptions) && (events & p->event_mask) != events)
                    unlink_and_recycle_animation_event_subscription(p);
                p = next;
            }
            break;
        }
    }
}
