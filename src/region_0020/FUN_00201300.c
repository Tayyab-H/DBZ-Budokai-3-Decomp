#include "m2c_prelude.h"
u32 advance_pseudorandom_state(s32);
void scale_vector4(f32 *, f32 *, f32);
extern M2C_UNK D_003F0830[];
extern u8 D_0044B860[];
extern s32 D_00470668;
extern f32 D_0051D9A8[];
extern u8 *D_00526440[];
#define AT(p,t,o) (*(t *)((u8 *)(p)+(o)))
typedef struct Config { u8 pad[0x24]; u8 *state; u8 gap[8]; f32 limit, rate, y, unused, xrange, xbase, zrange, zbase; } Config;
typedef struct Node { struct Node *next; u8 pad[0x10]; u8 *data; u8 gap[0xc]; f32 fraction; u8 gap2[0x20]; u8 *head; s32 count; } Node;
typedef struct Owner { u8 pad[0x10]; void *owner; Config *config; u8 pad2[8]; u8 *state; u32 pad3; Node *first; u32 pad4; Node sentinel; } Owner;
typedef struct Context {
 void *owner;
 u8 *node;
 u8 *data;
 u8 *item;
 f32 *velocity;
 f32 *position;
 void *a;
 void *b;
} Context;
s32 FUN_00201300(Owner *arg0) {
 Context ctx;
 f32 vel[4];
 f32 pos[4];
 Config *config;
 Node *node;
 Node *end;
 u8 *state;
 u8 *item;
 Node *head;
 u32 r;
 end = &arg0->sentinel;
 state = arg0->state;
 config = arg0->config;
 AT(state,f32,8) += *D_0051D9A8;
 node = arg0->first;
 ctx.a = D_003F0830;
 ctx.b = D_003F0830;
 if (node != end) {
 do {
 if ((f32)node->count < config->limit) {
 node->fraction += config->rate * *D_0051D9A8;
 if (!(node->fraction < 1.0f)) {
 do {
 node->fraction -= 1.0f;
 state = config->state;
 r = advance_pseudorandom_state(32);
 vel[0] = (f32)r / 4294967296.0f - 0.5f;
 r = advance_pseudorandom_state(32);
 vel[1] = (f32)r / 4294967296.0f - 0.5f;
 r = advance_pseudorandom_state(32);
 vel[2] = (f32)r / 4294967296.0f - 0.5f;
 vel[3] = 1.0f;
 scale_vector4(vel,vel,AT(state,f32,0x50));
 r = advance_pseudorandom_state(32);
 pos[0] = config->xbase + config->xrange*((f32)r/4294967296.0f);
 r = advance_pseudorandom_state(32);
 pos[2] = config->zbase + config->zrange*((f32)r/4294967296.0f);
 pos[1] = config->y;
 pos[3] = 1.0f;
 ctx.owner = arg0->owner;
 ctx.node = node;
 ctx.data = node->data;
 ctx.velocity = vel;
 ctx.position = pos;
 item = D_00526440[D_00470668];
 D_00470668++;
 if (D_00470668 >= 0x800) D_00470668=0;
 head = (Node *)ctx.node;
 AT(item,u8 *,4) = head->head;
 AT(item,u8 *,0) = AT(head->head,u8 *,0);
 AT(head->head,u8 *,0) = item;
 head->head = item;
 head->count++;
 ctx.item = item;
 ((void (*)(Context *))AT(D_0044B860,void *,AT(ctx.data,u16,4)*16))(&ctx);
 } while (node->fraction >= 1.0f);
 }
 }
 node=node->next;
 } while(node!=end);
 }
 return 0;
}
