#include "m2c_prelude.h"

typedef struct { u8 *p; s32 pad[3]; } Ent;
typedef struct {
    u8 pad[0x10];
    s32 count;
    s32 ents;
    s32 b;
    s32 c;
} Hdr;

void relocate_resource_header_contents(u8 *h0) {
    Hdr *h = (Hdr *)h0;
    Ent *e;
    s32 i;

    h->ents = (s32)(h0 + h->ents);
    h->b = (s32)(h0 + h->b);
    if (h->c != 0) {
        h->c = (s32)(h0 + h->c);
    }
    e = (Ent *)h->ents;
    i = 0;
    if (i < h->count) {
        do {
            if (e->p != 0) {
                e->p = h0 + (s32)e->p;
            }
            i++;
            e++;
        } while (i < h->count);
    }
}
