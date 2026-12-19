#ifndef SLUS_209_98_SOFDEC_PLAYBACK_H
#define SLUS_209_98_SOFDEC_PLAYBACK_H

#include <stdint.h>

/*
 * Dimps' amSofdec playback record. The 0x108-byte stride and accessed
 * offsets are established by 0x00142670 and neighboring slot routines;
 * unnamed regions remain opaque.
 */
typedef struct SofdecPlaybackSlot {
    void *player;                       /* +0x00, MWPly object */
    void *player_work_buffer;           /* +0x04 */
    void *image_buffer;                 /* +0x08 */
    uint32_t setup_word_0c;             /* +0x0C */
    uint32_t image_format_10;           /* +0x10; initialized from a halfword */
    uint8_t flags_14;                   /* +0x14 */
    uint8_t owns_image_buffer_15;       /* +0x15 */
    uint8_t padding_16[2];
    int32_t packed_frame_setting;       /* +0x18 */
    int32_t frame_countdown;            /* +0x1C */
    int32_t image_width;                /* +0x20 */
    int32_t image_height;               /* +0x24 */
    float texture_scale_x;               /* +0x28 */
    float texture_scale_y;               /* +0x2C */
    uint64_t gs_transfer_descriptor;    /* +0x30 */
    void *decoded_frame;                /* +0x38, filled by the MWPly helper */
    uint32_t decoded_image_width;        /* +0x40, output from MWPly */
    uint32_t decoded_image_height;       /* +0x44 */
    uint32_t tile_columns;               /* +0x48 */
    uint32_t tile_rows;                  /* +0x4C */
    uint8_t unknown_50_7f[0x30];
    uint32_t frame_output_word_80;      /* +0x80 */
    char movie_path[0x84];              /* +0x84, copied by mw_strcpy */
} SofdecPlaybackSlot;

typedef struct SofdecPlayerCreateOptions {
    uint32_t player_words_00_10[5];
    uint32_t mode_word_14;
    uint8_t padding_18[4];
    uint32_t required_work_bytes_1c;
    uint32_t setup_word_20;
    uint8_t padding_24_2f[0x0C];
} SofdecPlayerCreateOptions;

/* Input shape observed at 0x001427D0; unclassified words keep offset names. */
typedef struct SofdecPlaybackCreateInput {
    uint32_t setup_word_00;
    uint32_t player_word_04;
    uint32_t player_word_08;
    uint32_t image_width_0c;
    uint32_t image_height_10;
    uint32_t player_word_14;
    void *image_buffer_18;
    uint32_t setup_word_1c;
    uint16_t image_format_20;
} SofdecPlaybackCreateInput;

/* First slot is at 0x0047E0A0; linker/build configuration binds the symbol. */
extern volatile SofdecPlaybackSlot sofdec_playback_slots[];
extern volatile int8_t sofdec_free_slot_indices[];       /* 0x00470318 */
extern volatile int32_t sofdec_free_slot_count;          /* 0x0047031C */
extern volatile int8_t sofdec_option_byte_00470208;      /* copied into create options */
extern volatile int8_t sofdec_video_mode_selector_004703f4;
extern volatile uint32_t * volatile sofdec_packet_cursor; /* 0x00470228 */

void initialize_sofdec_playback_system(void);
void shutdown_sofdec_playback_system(void);
int32_t create_sofdec_playback_slot(const SofdecPlaybackCreateInput *input);
int32_t set_sofdec_playback_path(int32_t slot_index, const char *path,
                                 int32_t frame_count);
int32_t set_sofdec_playback_frame_parameters(int32_t slot_index,
                                             int32_t packed_parameters,
                                             int32_t frame_count);
void reset_sofdec_playback_slots(void);
void destroy_sofdec_playback_slot(int32_t slot_index);
int32_t query_sofdec_playback_state(int32_t slot_index);
void stop_sofdec_playback_slot(int32_t slot_index);
int32_t is_sofdec_playback_inactive_or_complete(int32_t slot_index);
void update_primary_sofdec_playback_slot(void);
int32_t build_sofdec_frame_transfer_packet(int32_t slot_index);

#endif
