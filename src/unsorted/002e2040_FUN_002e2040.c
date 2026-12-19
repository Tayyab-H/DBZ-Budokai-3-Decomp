#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
struct tcb_record {
    char name[16];
    u32 match_mask, match_value;
    volatile u32 priority;
    void (*frame_callback)(tcb_record *);
    void (*retire_callback)(tcb_record *);
    tcb_record *previous, *next;
    u32 rest[5];
    char payload[1];
};

typedef struct {
    u32 setup[7];
    u32 setup_override;
    u16 image_format;
    u16 preserved_layout_word;
} PlaybackCreateWords;
typedef union {
    PlaybackCreateWords words;
    s128 align;
} AlignedPlaybackCreateWords;

typedef struct Player Player;
typedef struct {
    u8 preceding_entries[0x2C];
    void (*set_volume)(void *player, s32 volume);
} PlayerVTable;
struct Player {
    PlayerVTable *vtable;
};

typedef void (*TaskUpdate)(tcb_record *);

extern PlaybackCreateWords D_00456D60;
extern volatile u32 D_0046FD5C;
extern void *D_0047093C;
extern u8 D_0047E0A0[];
extern f32 D_004E0610[];
extern const char D_0046F3F0[];
extern void FUN_002e1f90(tcb_record *);
extern void FUN_001f0820(void);
extern void FUN_001f0830(s32, s32);
extern void begin_fade_decrement(s32, s32);
extern s32 create_sofdec_playback_slot(u8 *);
extern s32 set_sofdec_playback_path(s32, const char *, s32);
extern f32 MEM_CopySq4_0011f698(f32);

void FUN_002e2040(tcb_record *task)
{
    AlignedPlaybackCreateWords config;
    s32 *countdown;
    s32 created;
    f32 gain;
    s32 volume;
    Player *player;

    config.words = D_00456D60;
    config.words.setup_override = D_0046FD5C;
    countdown = (s32 *)((u8 *)D_0047093C + 4);
    if (*countdown > 0) {
        --*countdown;
        return;
    }
    begin_fade_decrement(-1, 0);
    if ((created = create_sofdec_playback_slot((u8 *)&config.words)) < 0) {
        FUN_001f0830(4, 0);
        FUN_001f0820();
        return;
    }
    {
        register s32 slot = created;
        gain = D_004E0610[0];
        if (gain <= 0.0001f)
            volume = -999;
        else
            volume = (s32)(200.0f * MEM_CopySq4_0011f698(gain));
        player = (Player *)(u32)*(s32 *)(D_0047E0A0 + slot * 0x108);
        player->vtable->set_volume(player, volume);
        set_sofdec_playback_path(slot, D_0046F3F0, 1);
        *(s32 *)((u8 *)D_0047093C + 0xC) = slot;
        task->frame_callback = FUN_002e1f90 == (TaskUpdate)0 ? 0 : FUN_002e1f90;
        FUN_001f0830(4, 0);
    }
}
