#include "m2c_prelude.h"
typedef struct Resource { s32 pad[3]; s32 offset; } Resource;
typedef struct Bank { s32 pad[3]; s32 index; s32 pad2[2]; Resource *items[16]; } Bank;
typedef struct State { u8 pad[0x24]; u8 *data; u8 pad2[0x30]; float value; s32 pad3; s32 zero; } State;
typedef struct Player { u8 pad[0x2c]; s32 flags; u8 pad2[4]; s16 a; s16 b; s8 pad3; s8 mode[5]; } Player;
extern Player *D_0046FE44;
extern u8 *D_0046FE48;
State *FUN_00240f40(s32, s32);
s8 *FUN_00240f10(s16,s16);
void FUN_00243600(s32 arg0) {
 Player *p; State *s2; State *s1; State *s0; s8 *v; s32 player; s32 off; Bank *b; Resource *r; s32 off2; Bank *b2; Resource *r2;
 player=arg0; p=(Player *)((u8 *)D_0046FE44+(arg0<<7));
 s2=FUN_00240f40(player,0); s1=FUN_00240f40(player,1); s0=FUN_00240f40(player,2);
 v=FUN_00240f10(p->b,p->a);
 p->mode[0]=v[0]; p->mode[1]=v[1]; p->mode[2]=v[2]; p->mode[3]=v[3]; p->mode[4]=v[4];
 if(p->flags & 0x80) { if(player==0) player=1; else player=0; }
 switch(p->mode[0]) {
case 2: player=player*0x1a4; off2=player;
b2=(Bank *)(D_0046FE48+off2); r2=b2->items[b2->index+0]; s2->data=(u8 *)r2+r2->offset;
b2=(Bank *)(D_0046FE48+off2); r2=b2->items[b2->index+1]; s1->data=(u8 *)r2+r2->offset;
break;
case 3: off=player*0x1a4;
b=(Bank *)(D_0046FE48+off); r=b->items[b->index+2]; s2->data=(u8 *)r+r->offset;
b=(Bank *)(D_0046FE48+off); r=b->items[b->index+3]; s1->data=(u8 *)r+r->offset;
break;
case 4: off=player*0x1a4;
b=(Bank *)(D_0046FE48+off); r=b->items[b->index+4]; s2->data=(u8 *)r+r->offset;
b=(Bank *)(D_0046FE48+off); r=b->items[b->index+5]; s1->data=(u8 *)r+r->offset;
break;
case 5: off=player*0x1a4;
b=(Bank *)(D_0046FE48+off); r=b->items[b->index+6]; s2->data=(u8 *)r+r->offset;
b=(Bank *)(D_0046FE48+off); r=b->items[b->index+7]; s1->data=(u8 *)r+r->offset;
b=(Bank *)(D_0046FE48+off); r=b->items[b->index+8]; s0->data=(u8 *)r+r->offset;
break;
case 6: off=player*0x1a4;
b=(Bank *)(D_0046FE48+off); r=b->items[b->index+10]; s2->data=(u8 *)r+r->offset;
b=(Bank *)(D_0046FE48+off); r=b->items[b->index+11]; s1->data=(u8 *)r+r->offset;
b=(Bank *)(D_0046FE48+off); r=b->items[b->index+8]; s0->data=(u8 *)r+r->offset;
break;
case 7: off=player*0x1a4;
b=(Bank *)(D_0046FE48+off); r=b->items[b->index+12]; s2->data=(u8 *)r+r->offset;
b=(Bank *)(D_0046FE48+off); r=b->items[b->index+13]; s1->data=(u8 *)r+r->offset;
b=(Bank *)(D_0046FE48+off); r=b->items[b->index+14]; s0->data=(u8 *)r+r->offset;
break;
} s2->zero=0; s1->zero=0; s0->zero=0;
if(p->b==0x28) s2->value=6.0f; else s2->value=4.0f;
}
