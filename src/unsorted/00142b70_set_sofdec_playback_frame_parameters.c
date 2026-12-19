#include "sofdec_playback.h"
#include "mwsfd_runtime.h"
#include <string.h>

typedef struct SofdecPlayerVtable {
    void *entry[9];
} SofdecPlayerVtable;

typedef int (*SofdecPlayerStateQuery)(void *player);
typedef void (*SofdecPlayerSetPath)(void *player, const char *path);
typedef void (*SofdecPlayerAction)(void *player);

extern void FUN_00180ec0(void *player, void **decoded_frame);
extern void FUN_0012f040(void *destination, void *source, int32_t qword_count);
extern void FUN_001817c8(void *player);
extern void FUN_00182ed0(void *player, int32_t horizontal, uint32_t vertical);
extern void FUN_0012fbb0(void);
extern int enqueue_dma_transfer(uint32_t queue_id, uint32_t channel,
                                uint32_t direction, uint32_t mode,
                                uint32_t tadr, uint32_t madr,
                                uint32_t qwc, uint32_t channel_register_0x80);
extern uint32_t FUN_0017f358(const SofdecPlayerCreateOptions *options);
extern void *FUN_00180290(const SofdecPlayerCreateOptions *options);
extern void *allocate_pool_block(uint32_t bytes, uint32_t flags,
                                const char *source_file, uint32_t line);
extern void release_pool_block(void *block);
extern char *mw_strcpy(char *destination, const char *source);

extern int32_t signed_word_from_bits(uint32_t bits);


/* 0x00142490: initialize the MWSFD runtime and the one-entry free list. */
void initialize_sofdec_playback_system(void);


/* 0x00142560: release active movie slots before the MWSFD runtime shutdown. */
void shutdown_sofdec_playback_system(void);


/* 0x001427D0: allocate and initialize one amSofdec playback slot. */
int32_t create_sofdec_playback_slot(const SofdecPlaybackCreateInput *input);


/* 0x00142AA0: select a movie path and frame-count policy for one slot. */
int32_t set_sofdec_playback_path(int32_t slot_index, const char *path,
                                 int32_t frame_count);


/* 0x00142B70: set packed player parameters and frame-count policy. */
int32_t set_sofdec_playback_frame_parameters(int32_t slot_index, int32_t packed_parameters, int32_t frame_count)
{
  int32_t horizontal;
  uint32_t vertical;
  volatile SofdecPlaybackSlot *slot = &sofdec_playback_slots[slot_index];
  if (slot->player == 0)
  {
    return -1;
  }
  horizontal = packed_parameters >> 16;
  vertical = (uint16_t)packed_parameters;
  FUN_00182ed0(slot->player, horizontal, vertical);
  slot->movie_path[4] = '\0';
  slot->packed_frame_setting = packed_parameters;
  if (!(frame_count == (-1)))
  {
    slot->frame_countdown = frame_count - 1;
  }
  else
  {
    slot->frame_countdown = -1;
  }
  return 0;
}





/* 0x00142590: destroy the primary player and restore its one-entry free list. */
void reset_sofdec_playback_slots(void);


/* 0x001429B0: destroy one player slot, or delegate the all-slot sentinel. */
void destroy_sofdec_playback_slot(int32_t slot_index);


/* 0x00142D00: query the player's state, preserving the no-player sentinel. */
int32_t query_sofdec_playback_state(int32_t slot_index);


/* 0x00142C30: stop one player; the -1 sentinel addresses the primary slot. */
void stop_sofdec_playback_slot(int32_t slot_index);


/* 0x00142D60: report whether the selected playback state is idle or ended. */
int32_t is_sofdec_playback_inactive_or_complete(int32_t slot_index);


/* 0x00142670: advance the primary amSofdec playback slot once per frame. */
void update_primary_sofdec_playback_slot(void);


extern uint32_t sofdec_packet_address(const volatile void *pointer);


extern uint32_t sofdec_texture_scale_exponent(int32_t extent);


/* 0x00142E80: build the GIF and DMA packets for one decoded Sofdec frame. */
int32_t build_sofdec_frame_transfer_packet(int32_t slot_index);

