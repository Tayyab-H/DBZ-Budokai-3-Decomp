#include "callback_record_registry.h"

#include <stdint.h>

typedef struct Rec {
  char pad0[0x10];
  int32_t word_10;
  char pad14[0x10];
  struct Rec *next;
  struct Rec *prev;
} Rec;

extern int32_t D_0047062C;
extern Rec *D_0051C770[];
extern Rec D_0051CB70;
extern Rec D_0051CC20;

void unregister_callback_record_by_word_10(uint32_t word_10)
{
  Rec *r;
  int i;
  for (r = &D_0051CB70; r != &D_0051CC20; r = r->next) {
    if (r->word_10 == (int32_t)word_10) {
      for (i = 0; i < 0x100; i++) {
        if (D_0051C770[i] == r) {
          r->prev->next = r->next;
          r->next->prev = r->prev;
          D_0051C770[i] = 0;
          D_0047062C--;
          break;
        }
      }
      return;
    }
  }
}
