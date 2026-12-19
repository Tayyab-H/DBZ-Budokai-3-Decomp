#include "m2c_prelude.h"
typedef struct { s32 a; s16 b; s16 c; s32 d; s16 e; s16 f; s32 g; s32 h; } S24;
s32 FUN_0022bf80(s32);
void FUN_0028ee90(void *, void *, void *, void *, S24 *, s32, s32, s32);
s32 acquire_render_record_node(s32, float);
void collect_render_node_graph(s32, s32);
s32 register_tcb(void *, s32, s32, s32, s32, void *);
void retire_tcb_record(s32);
extern S24 D_00456000;
extern u8 *D_00470910;
extern u8 D_0046EE00[];
extern void FUN_002bafa0();
extern void FUN_002bc250();
void FUN_002bc7e0(u8 *arg0)
{
 S24 c;
 s32 n;
 void *f;
 if (FUN_0022bf80(*(s32 *)(D_00470910+0x1C0)) == 0xFF) {
 if (*(s32 *)(D_00470910+0x1C0)) {
 collect_render_node_graph(*(s32 *)(D_00470910+0x1C0),1);
 *(s32 *)(D_00470910+0x1C0)=0;
 }
 if (*(s32 *)(D_00470910+0xA8)) {
 retire_tcb_record(*(s32 *)(D_00470910+0xA8));
 *(s32 *)(D_00470910+0xA8)=0;
 }
 *(s32 *)(D_00470910+0x408)=0;
 n=*(s32 *)(D_00470910+0x408);
 c=D_00456000;
 c.b=n+0x25;
 c.e=(n+8)|0x8000;
 FUN_0028ee90(D_00470910+0x38,D_00470910+0x14C,D_00470910+0x158,D_00470910+0x168,&c,*(s32 *)(D_00470910+0x274),*(s32 *)(D_00470910+0x278),0x600000);
 *(s32 *)(D_00470910+0x1BC)=acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)(D_00470910+0x14C)+0x1C)+0x100),0.0f);
 *(s32 *)(D_00470910+0x9C)=register_tcb(FUN_002bafa0,0,*(s32 *)(D_00470910+0x274)+0x19,2,*(s32 *)(D_00470910+0x278),D_0046EE00);
 if (FUN_002bc250 == 0) f=0; else f=(void *)FUN_002bc250;
 *(void **)(arg0+0x1C)=f;
 }
}
