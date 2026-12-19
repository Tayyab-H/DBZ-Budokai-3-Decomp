#include "m2c_prelude.h"
typedef void (*Callback)();
extern void dispatch_character_state_action(void *,s32);
extern void (*D_004573F0[])(s32,void *);
extern void (*D_004573F4[])(s32,void *);
extern Callback D_004573F8[];
extern u8 *D_00470570;
typedef struct Context { s32 pad[3]; s32 mode; s32 pad10; u8 *table; u8 *old; u8 *cur; s32 index; s32 flag; u8 pad28[32]; s32 selected; u8 *data; u8 pad50[8]; u8 *base; } Context;
extern Context *D_00470958;
#define F(p,t,o) (*(t *)((u8 *)(p)+(o)))
void FUN_002eac30(void) {
 Context *ctx=D_00470958;
 u8 *old; u8 *cur; s32 rel; s32 off; s32 mode; s32 id; s32 index; u8 *base; u8 *actor; Callback cb;
 off=ctx->index*8;
 ctx->cur=F(ctx->table,u8 *,4)+off;
 old=ctx->old; cur=ctx->cur; ctx->flag=0;
 cb=F(cur,Callback,4); if(cb) cb(off);
 if(F(cur,s8,0)&4) {
 mode=ctx->mode;
 if(mode==1) D_004573F8[0](mode); else ctx->mode=-1;
 ctx->old=cur; ctx->cur=0; return;
 }
 if(F(cur,s8,0)&1) {
 if(old) {
 if(F(old,s8,1)!=F(cur,s8,1) && (F(old,s8,2)==0 || F(old,s8,2)==2)) {
 D_004573F8[0](F(cur,s8,0)); ctx->old=cur; ctx->cur=0;
 } else {
 ctx->old=cur; ctx->cur=0;
 base=ctx->base; index=ctx->selected;
 rel=(index-F(base,s32,0x18))*4;
 ctx->data=base+F((u8 *)(F(base,s32,0x14)+(s32)base),s32,rel);
 D_004573F4[0](index,base);
 }
 } else {
 ctx->old=cur; ctx->cur=0;
 base=ctx->base; index=ctx->selected;
 rel=(index-F(base,s32,0x18))*4;
 ctx->data=base+F((u8 *)(F(base,s32,0x14)+(s32)base),s32,rel);
 D_004573F0[0](index,base);
 }
 } else {
 mode=ctx->mode; if(mode==1) D_004573F8[0](mode);
 ctx->old=cur; ctx->cur=0;
 }
 if(F(cur,s8,0)&2) {
 mode=ctx->index!=0; id=F(cur,s8,3); id = id < 0 ? -id : id;
 index=F(cur,s8,1); id+=0x2d8;
 base=D_00470570+index*0x2020; actor=base+0x830;
 if(F(base,s32,0x13a0)!=id) {
 F(actor,s16,0xcb4)=1; F(actor,s32,0xb70)=id; F(actor,s16,0xcb6)=1;
 dispatch_character_state_action(actor,15);
 if(mode) { F(actor,s32,0xca4)=0x3dcccccd; F(actor,s32,0xca8)=0x3d4ccccd; return; }
 else { F(actor,s32,0xca4)=0x3f800000; F(actor,s32,0xca8)=0; }
 }
 }
}
