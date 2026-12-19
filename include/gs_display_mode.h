#ifndef SLUS_209_98_GS_DISPLAY_MODE_H
#define SLUS_209_98_GS_DISPLAY_MODE_H

#include <stdint.h>

/*
 * In/out record passed to the GS output setup path (0x001489F0).
 * Offsets are supported by its target loads/stores; most fields remain
 * deliberately unnamed until their callers or initializer are understood.
 */
typedef struct GsDisplayOutputConfiguration {
    int8_t standard_code;              /* +0x00 */
    int8_t option_01;                  /* +0x01 */
    uint8_t copied_bytes_02_to_05[4];  /* +0x02..+0x05 */
    int16_t halfword_06;               /* +0x06 */
    int16_t halfword_08;               /* +0x08 */
    int16_t halfword_0a;               /* +0x0A */
    int16_t halfword_0c;               /* +0x0C */
    int16_t allocation_record_count;    /* +0x0E */
    uint32_t auxiliary_word_10;        /* +0x10 */
    int16_t auxiliary_halfword_14;     /* +0x14 */
    int16_t auxiliary_halfword_16;     /* +0x16 */
    uint32_t auxiliary_word_18;        /* +0x18 */
    uint32_t auxiliary_word_1c;        /* +0x1C */
    int8_t auxiliary_byte_20;          /* +0x20 */
    int8_t auxiliary_byte_21;          /* +0x21 */
    uint8_t derived_flag_22;           /* +0x22, written by setup */
    uint8_t derived_flag_23;           /* +0x23, written by setup */
    uint8_t pixel_storage_format;      /* +0x24, GS PSM-like selector */
    uint8_t reserved_25;               /* +0x25 */
    int16_t configured_width;           /* +0x26, written by setup */
    int16_t configured_height;          /* +0x28, written by setup */
} GsDisplayOutputConfiguration;

/* Base template copied by the scene/video display-mode switch at 0x002E0050. */
extern const GsDisplayOutputConfiguration
    gs_display_configuration_template_00456B40;

/*
 * The fixed GS setup area contains two five-qword register records followed
 * by two 0x170-byte GIF packets. These extents come from the buffer selector
 * and the packet DMA call sites; individual packet qwords remain partly open.
 */
typedef struct GsDisplayEnvironmentRecord {
    uint64_t register_qword[5];
} GsDisplayEnvironmentRecord;

typedef struct GsDisplayGifPacket {
    uint64_t qword[46];
} GsDisplayGifPacket;

typedef struct GsDisplayBufferStorage {
    GsDisplayEnvironmentRecord environment[2]; /* +0x00, +0x28 */
    GsDisplayGifPacket packet[2];               /* +0x50, +0x1C0 */
} GsDisplayBufferStorage;

/*
 * Shared EE globals for display setup. The linker/build address map will bind
 * these symbols to the recorded target addresses; source uses names instead
 * of embedding process addresses in every access. The field meanings remain
 * hypotheses where noted in progress/gs-display-mode.md.
 */
extern volatile uint32_t gs_display_mode_flags;             /* 0x004703DC */
extern volatile int8_t gs_display_update_enabled;           /* 0x004704A8 */
extern volatile int8_t gs_display_double_height;            /* 0x004703F8 */
extern volatile int8_t gs_display_custom_dimensions;         /* 0x00470404 */
extern volatile uint8_t gs_display_output_option;            /* 0x0046FD70 */

extern volatile uint32_t gs_display_csr_field;              /* 0x004703AC */
extern volatile int16_t gs_display_csr_field_halfword;      /* alias: 0x004703AC */
extern volatile uint32_t gs_display_field_toggle;           /* 0x004703B0 */
extern volatile float gs_display_startup_float_004703d0;     /* 0x004703D0 */
extern volatile uint32_t gs_display_startup_word_004703d4;  /* 0x004703D4 */
extern volatile int8_t gs_display_state_byte_004703e0;       /* 0x004703E0 */
extern volatile int32_t gs_display_frame_interval_004703b4; /* 0x004703B4 */
extern volatile int32_t gs_display_frame_countdown_004703b8; /* 0x004703B8 */
extern volatile uint32_t gs_display_wakeup_mode_004703c8;    /* 0x004703C8 */
extern volatile int32_t gs_display_thread_id_004703cc;       /* 0x004703CC */
extern volatile uint32_t gs_display_field_ready_mask_004703d8; /* 0x004703D8 */
extern volatile int8_t gs_display_frame_active_004703e4;     /* 0x004703E4 */
extern volatile int8_t gs_display_update_pending_004703e8;   /* 0x004703E8 */
extern volatile int8_t gs_display_update_deferred_004703ec; /* 0x004703EC */
extern volatile int32_t gs_display_frame_counter_004703f0;  /* 0x004703F0 */
extern volatile float gs_display_frame_time_scale_004703bc; /* 0x004703BC */
extern volatile float gs_display_frame_time_004703c0;       /* 0x004703C0 */
extern volatile int8_t gs_display_overlay_update_flag_004703fc; /* 0x004703FC */
extern volatile int8_t gs_display_overlay_update_flag_00470400; /* 0x00470400 */
extern volatile int8_t gs_display_packet_dma_blocked_00470408; /* 0x00470408 */
extern volatile uint32_t gs_display_aligned_width_00470424;  /* 0x00470424 */
extern volatile int32_t gs_display_gif_queue_state_004704b0; /* 0x004704B0 */
extern volatile int32_t gs_display_gif_queue_state_004704b4; /* 0x004704B4 */
extern volatile int16_t gs_display_busy_probe_0047e084;     /* 0x0047E084 */
extern volatile int16_t gs_display_busy_probe_0047e090;     /* 0x0047E090 */

extern volatile float gs_display_width_scale_input;          /* 0x0047040C */
extern volatile float gs_display_height_scale_input;         /* 0x00470410 */
extern volatile int32_t gs_display_pixel_width;               /* 0x00470414 */
extern volatile int32_t gs_display_pixel_height;              /* 0x00470418 */
extern volatile float gs_display_view_width;                  /* 0x0047042C */
extern volatile float gs_display_view_height;                 /* 0x00470430 */

extern volatile float gs_display_x_ratio;                     /* 0x00470434 */
extern volatile float gs_display_y_ratio;                     /* 0x00470438 */
extern volatile float gs_display_view_width_adjusted;         /* 0x0047043C */
extern volatile float gs_display_view_height_adjusted;        /* 0x00470440 */
extern volatile float gs_display_x_shift;                     /* 0x00470444 */
extern volatile float gs_display_y_shift;                     /* 0x00470448 */
extern volatile int32_t gs_display_x_offset;                   /* 0x00470498 */
extern volatile int32_t gs_display_y_offset;                   /* 0x0047049C */
extern volatile float gs_display_x_scale;                      /* 0x004704A0 */
extern volatile float gs_display_y_scale;                      /* 0x004704A4 */

extern volatile float gs_display_vu_scale_z;                  /* 0x0047CA80 */
extern volatile float gs_display_vu_scale_w;                  /* 0x0047CA68 */
extern volatile float gs_display_vu_offset_z;                 /* 0x0047CA84 */
extern volatile float gs_display_vu_offset_w;                 /* 0x0047CA6C */

/* The linker map will bind this reconstructed data symbol to the target base. */
extern volatile GsDisplayBufferStorage gs_display_buffer_storage; /* 0x2047E540 */
#define GS_DISPLAY_BUFFER_STORAGE (&gs_display_buffer_storage)

/* GS/DMAC MMIO registers used by display startup. */
#define GS_CSR (*(volatile uint64_t *)(uintptr_t)0x12001000u)
#define GS_PMODE (*(volatile uint64_t *)(uintptr_t)0x12000000u)
#define GS_DISPFB1 (*(volatile uint64_t *)(uintptr_t)0x12000070u)
#define GS_DISPLAY1 (*(volatile uint64_t *)(uintptr_t)0x12000080u)
#define DMAC_GIF_CHCR (*(volatile uint32_t *)(uintptr_t)0x1000A000u)
#define DMAC_GIF_MADR (*(volatile uint32_t *)(uintptr_t)0x1000A010u)
#define DMAC_GIF_QWC (*(volatile uint32_t *)(uintptr_t)0x1000A020u)
#define DMAC_GIF_TADR (*(volatile uint32_t *)(uintptr_t)0x1000A030u)
#define DMAC_STAT (*(volatile uint32_t *)(uintptr_t)0x1000E010u)
#define DMAC_PCR (*(volatile uint32_t *)(uintptr_t)0x1000E020u)
#define RCNT0_COUNT (*(volatile uint32_t *)(uintptr_t)0x10000000u)
#define RCNT0_MODE (*(volatile uint32_t *)(uintptr_t)0x10000010u)

uint32_t update_gs_display_mode(uint32_t mode_flags);
void initialize_gs_output_configuration(
    GsDisplayOutputConfiguration *configuration);
void initialize_gs_display_output(GsDisplayOutputConfiguration *configuration);
void apply_gs_display_configuration(GsDisplayOutputConfiguration *configuration);
void set_gs_display_output_option(uint32_t option);
void configure_gs_display_buffer(const volatile GsDisplayBufferStorage *display_configuration,
                                 uint32_t buffer_index);
void update_gs_display_frame(void);
void initialize_gs_display_frame_state(void);
void gs_display_frame_write_sync(void);

#endif
