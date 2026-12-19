#include "m2c_prelude.h"

void *memcpy_00125740(void *, const void *, u32);
void update_indexed_flag_mask(s32, s32, s32);
void store_render_scalar_scaled_by_255(f32);
void adjust_gs_display_origin(s32, s32);
void set_audio_route_gain(s32, f32);
void set_adpcm_decoder_variant(s32);
void call_sif_rpc_operation_0x1c(s32);
void begin_fade_increment_with_callbacks(s32, s32, s32);

typedef struct {
    s8 preset, alternate, buttons[8];
} SavedControlBank;

typedef struct {
    s16 initial_cursor[3];
    SavedControlBank bank[2];
    u8 pad1A[4];
    s16 display_x, display_y;
    u8 pad22[0x0A];
    s16 render_scale;
    u8 pad2E[2];
    s32 output_mode;
    f32 master_gain, secondary_gain, route_gain;
} SavedOptions;

extern SavedOptions D_004E05DC;
extern u8 D_004B4B40[];
extern const u8 D_00456B20[];
extern s16 D_004E0608[];

typedef void (*TaskCallback)(void *);

void FUN_002e1a40(TaskCallback callback)
{
    u8 *bank_dst;
    s32 bank_index;
    u8 *bank_src;
    const u8 *display;
    SavedOptions *options;
    s32 route;

    bank_dst = (u8 *)&D_004E05DC;
    bank_src = bank_dst;
    bank_dst = D_004B4B40;
    bank_index = 0;
    do {
        if (*(const s8 *)(bank_src + 6) != 2) {
            memcpy_00125740(bank_dst + 0x2BA88,
                            D_00456B20 + *(const s8 *)(bank_src + 6) * 8, 8);
        } else {
            memcpy_00125740(bank_dst + 0x2BA88, bank_src + 8, 8);
        }
        update_indexed_flag_mask(bank_index, 1, *(const s8 *)(bank_src + 7));
        ++bank_index;
        bank_src += sizeof(SavedControlBank);
        bank_dst += sizeof(SavedControlBank);
    } while (bank_index < 2);

    store_render_scalar_scaled_by_255((f32)D_004E0608[0]);
    display = (const u8 *)&D_004E05DC;
    adjust_gs_display_origin(*(const s16 *)(display + 0x1E),
                             *(const s16 *)(display + 0x20));

    set_audio_route_gain(0, (options = &D_004E05DC)->master_gain);
    route = 1;
    do {
        set_audio_route_gain(route, options->route_gain);
        ++route;
    } while (route < 4);

    if (options->output_mode == 0) {
        set_adpcm_decoder_variant(1);
        call_sif_rpc_operation_0x1c(0);
    } else {
        set_adpcm_decoder_variant(0);
        call_sif_rpc_operation_0x1c(1);
    }

    /* The existing fade entry point accepts the PS2 callback address as a word. */
    begin_fade_increment_with_callbacks(-1, (s32)callback, 0);
}
