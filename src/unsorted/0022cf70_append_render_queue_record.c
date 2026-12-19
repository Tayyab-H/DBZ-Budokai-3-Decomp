#include "m2c_prelude.h"
typedef struct QueueEntry { u8 *record; f32 key; } QueueEntry;
extern s32 D_004706BC;
extern QueueEntry *D_004706C0;
void append_render_queue_record(u8 *record)
{
    D_004706C0[D_004706BC].record = record;
    D_004706C0[D_004706BC].key = *(f32 *)(record + 0x28) * 100.0f;
    D_004706BC++;
}
