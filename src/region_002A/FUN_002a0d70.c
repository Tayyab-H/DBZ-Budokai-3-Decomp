#include "m2c_prelude.h"
typedef struct Entry { s32 word; u8 rest[0xDC]; } Entry;
typedef struct Small { u8 bytes[0x2C]; } Small;
typedef struct Pair { s32 word; s32 other; } Pair;
typedef struct Item { u8 bytes[0x30]; } Item;
typedef struct State {
 s32 unk0, count, count8, countC, count10;
 u8 pad14[8]; s32 selected;
 u8 pad20[0x10]; s32 bank;
 u8 pad34[4]; float scale;
 u8 pad3C[8]; Entry **entries;
 u8 pad48[4]; Small **small;
 Pair *pairs; u8 pad54[4]; Item *items;
} State;
s32 FUN_0029edc0(void);
void FUN_0029f070(void *, float);
void FUN_0029f180(void *, void *);
void FUN_0029f350(void *, void *);
void FUN_0029f470(State *);
void FUN_0029f730(void *, float);
void FUN_0029fa90(void *, void *);
void flush_render_queue_records(void);
void pop_render_state_record(void);
void push_render_state_record(s32);
void set_render_runtime_word_00470714(s32);
extern State *D_004708CC;
s32 FUN_002a0d70(void)
{
 s32 bank, i;
 State *s;
 s = D_004708CC;
 if (s == 0) return 0;
 bank = s->bank;
 for (i = 0; i < s->count - s->count10; i++) {
   if (s->pairs[i].word) {
     FUN_0029f730(&s->entries[bank][i].rest, s->scale);
     FUN_0029fa90(&s->entries[bank][i], &s->pairs[i]);
   }
 }
 if (s->countC) {
   set_render_runtime_word_00470714(*(s32 *)((u8 *)D_004708CC + 0x2C));
   push_render_state_record(0);
   for (i = 0; i < s->countC; i++) {
     FUN_0029f070(&s->small[bank][i], s->scale);
     if (s->selected != -1 && s->selected == i)
       FUN_0029f180(&s->small[bank][i], &s->items[i]);
     else
       FUN_0029f350(&s->small[bank][i], &s->items[i]);
   }
   pop_render_state_record();
   flush_render_queue_records();
 }
 if (s->count > 0) {
   for (i = s->count - s->count10; i < s->count; i++) {
     if (s->pairs[i].word) {
       FUN_0029f730(&s->entries[bank][i].rest, s->scale);
       FUN_0029fa90(&s->entries[bank][i], &s->pairs[i]);
     }
   }
 }
 for (i = 0; i < s->count8; i++) FUN_0029f470(s);
 return FUN_0029edc0();
}
