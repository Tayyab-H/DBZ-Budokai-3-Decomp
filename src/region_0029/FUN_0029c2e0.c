#include "m2c_prelude.h"
typedef struct { u8 id, flags; s16 track; s32 param; } Item;
typedef struct { Item x[3]; } Block;
typedef struct { Item x[2]; } Pair;
typedef struct tcb_record Tcb;
typedef void (*FrameFn)(Tcb *);
typedef struct {
    u8 prefix[0x5c];
    Tcb *child;
} ChildSlot;
extern s32 FUN_00143f20(s32, s32, f32);
extern void FUN_00143d60(s32, s32, s32, s32);
extern void FUN_001f0810(s32, s32);
extern void FUN_001f0830(s32, s32);
extern void FUN_0028ec80(void*,void*,void*,void*,void*,s32,s32,s32);
extern void FUN_0028ee90(void*,void*,void*,void*,void*,s32,s32,s32);
extern void FUN_0028ebb0(void*,s32,void*,s32);
extern Tcb *register_tcb(FrameFn,FrameFn,u32,u32,u32,const char *);
extern Block D_00454160, D_00454260;
extern Pair D_00454180;
extern u8 *D_004708BC;
extern u8 D_00492FCE[], D_00492FD2[], D_00493032[];
extern char D_0046E9E8[];
extern s8 D_004B4B63[];
extern float D_004E0614[];
extern void FUN_0028eae0(void);
extern void FUN_0029c110(u8 *);
extern void FUN_0029c290(void *);
void FUN_0029c2e0(u8 *task)
{
    Block initial;
    Pair select;
    Block enter;
    s32 old, next, combined;
    u16 buttons;
    initial = D_00454160;
    old = *(s32 *)(D_004708BC + 0xb0);
    buttons = *(u16 *)(D_00492FCE + (*D_004B4B63 * 184));
    combined = *(u16 *)(D_00492FD2 + (*D_004B4B63 * 184)) |
               *(u16 *)(D_00493032 + (*D_004B4B63 * 184));
    if (buttons & 0x1000) {
        FUN_00143f20(0,0,*D_004E0614);
        if (!(*D_004E0614 <= 0.0f)) FUN_00143d60(0,0,5,0);
        FUN_001f0830(5,0);
        FUN_001f0810(-1,0);
        *(u32 *)(task+0x1c) = 0;
    } else {
      if (buttons & 0x4000) {
        select=D_00454180;
        select.x[0].id=old+5;
        select.x[0].track=old+3;
        FUN_0028ec80(D_004708BC+0x10,D_004708BC+0x64,D_004708BC+0x68,D_004708BC+0x6c,&select,0x8000,0x10000,0x200000);
        FUN_00143f20(0,0,*D_004E0614);
        if (!(*D_004E0614 <= 0.0f)) FUN_00143d60(0,0,3,0);
        switch (old) {
        case 0:
        case 1:
        case 2:
            FUN_001f0830(7,old);
            *(u32 *)(task+0x1c)=(u32)(FUN_0029c290==0 ? 0 : FUN_0029c290);
            break;
        case 3: {
            Tcb *child;
            enter=D_00454260;
            FUN_0028ee90(D_004708BC+0x10,D_004708BC+0x64,D_004708BC+0x68,D_004708BC+0x6c,&enter,0x8000,0x10000,0x200000);
            child=register_tcb((FrameFn)FUN_0028eae0,0,0x8013,2,0x10000,D_0046E9E8);
            ((ChildSlot *)D_004708BC)->child=child;
            *(u32 *)(task+0x1c)=(u32)(FUN_0029c110==0 ? 0 : FUN_0029c110);
            break;
        }
        }
        return;
      } else {
        switch (combined & 0x50) {
        case 0x10: next=(old-1 + *(s32 *)(D_004708BC+0xac)) % *(s32 *)(D_004708BC+0xac);break;
        case 0x40: next=(old+1) % *(s32 *)(D_004708BC+0xac);break;
        default:return;
        }
        FUN_00143f20(0,0,*D_004E0614);
        if (!(*D_004E0614<=0.0f)) FUN_00143d60(0,0,2,0);
        initial.x[0].id=old+5;initial.x[0].track=old+3;
        initial.x[1].id=next+5;initial.x[1].track=next+3;
        FUN_0028ec80(D_004708BC+0x10,D_004708BC+0x64,D_004708BC+0x68,D_004708BC+0x6c,&initial,0x8000,0x10000,0x200000);
        FUN_0028ebb0(*(void **)(D_004708BC+0x34),0,*(void **)(D_004708BC+0x64),next+15);
        *(s32 *)(D_004708BC+0xb0)=next;
      }
    }
}
