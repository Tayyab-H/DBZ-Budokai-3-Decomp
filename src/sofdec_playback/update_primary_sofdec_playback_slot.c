typedef signed char s8;
typedef unsigned short u16;
typedef int s32;

typedef struct Player Player;
typedef struct PlayerVtable {
    void *entry[9];
} PlayerVtable;
struct Player { const PlayerVtable *vtable; };

typedef struct PlaybackSlot {
    Player *player;
    int field_04;
    void *image_buffer;
    char pad_0c[8];
    s8 flags_14;
    char pad_15[3];
    s32 packed_frame_setting;
    s32 frame_countdown;
    s32 image_width;
    s32 image_height;
    char pad_28[16];
    void *decoded_frame;
    char pad_3c[0x48];
    char movie_path[0x84];
} PlaybackSlot;

extern PlaybackSlot D_0047E0A0[];
extern void FUN_00180ec0(void *, void **);
extern void FUN_0012f040(void *, void *, s32);
extern void FUN_001817c8(void *);
extern void FUN_00182ed0(void *, s32, unsigned int);

void update_primary_sofdec_playback_slot(void)
{
    int i;
    volatile PlaybackSlot *slot;
    for (i = 0, slot = D_0047E0A0; i <= 0; i++, slot++) {
        if (slot->player != 0) {
            if (slot->image_buffer != 0) {
                FUN_00180ec0(slot->player, (void **)&slot->decoded_frame);
                if (slot->decoded_frame != 0) {
                    s32 qword_count = (slot->image_width * slot->image_height << 2) >> 4;
                    FUN_0012f040(slot->image_buffer, slot->decoded_frame, qword_count);
                    FUN_001817c8(slot->player);
                    slot->flags_14 |= 2;
                }
            }
            if (((int (*)(void *))slot->player->vtable->entry[8])(slot->player) == 3 &&
                slot->frame_countdown != 0) {
                if (slot->packed_frame_setting == -1) {
                    ((void (*)(void *, const char *))slot->player->vtable->entry[6])
                        (slot->player, (const char *)slot->movie_path);
                } else {
                    s32 horizontal = slot->packed_frame_setting >> 16;
                    unsigned int vertical = *(volatile u16 *)&slot->packed_frame_setting;
                    FUN_00182ed0(slot->player, horizontal, vertical);
                }
                if (slot->frame_countdown != -1) {
                    slot->frame_countdown -= 1;
                }
            }
        }
    }
}
