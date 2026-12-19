#include "m2c_prelude.h"
#include <stddef.h>
#include <stdint.h>

typedef struct {
    void *player;
    u8 pad04[0x14];
    s32 packed_frame_setting;
    s32 frame_countdown;
    u8 pad20[0x64];
    char movie_path[0x84];
} SofdecPathSlot;

typedef char SofdecPathSlotLayout[(sizeof(SofdecPathSlot) == 0x108 &&
                                   offsetof(SofdecPathSlot, movie_path) == 0x84) ? 1 : -1];

extern volatile SofdecPathSlot sofdec_playback_slots[];
typedef void (*SofdecSetPath)(void *, const char *);

typedef struct {
    void *prior_methods[6];
    SofdecSetPath set_path;
} SofdecPathVtable;

typedef struct {
    const SofdecPathVtable *vtable;
} SofdecPathPlayer;

extern char *strcpy_00127a88(char *, const char *);

s32 set_sofdec_playback_path(s32 slot_index, const char *path,
                                 s32 frame_count)
{
    const uintptr_t slot_address = (uintptr_t)sofdec_playback_slots + (u32)slot_index * 0x108u;
    volatile SofdecPathSlot *slot = (volatile SofdecPathSlot *)slot_address;

    if (slot->player == 0) {
        return -1;
    }
    ((SofdecPathPlayer *)slot->player)->vtable->set_path(slot->player, path);
    strcpy_00127a88((char *)slot->movie_path, path);
    slot->packed_frame_setting = -1;
    if (!(frame_count == -1)) {
        slot->frame_countdown = (s32)((u32)frame_count - 1u);
    } else {
        slot->frame_countdown = -1;
    }
    return 0;
}
