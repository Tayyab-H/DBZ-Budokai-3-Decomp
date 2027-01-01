#include "m2c_prelude.h"
#include <stddef.h>

typedef struct RenderRecordNode RenderRecordNode;
typedef struct SoundMenuTimelineBank {
    u8 prefix[0x1C];
    void **timelines;
} SoundMenuTimelineBank;
typedef void (*MenuCallback)(void);
typedef struct SoundMenuContext {
    u8 pad00[8];
    SoundMenuTimelineBank *bank;
    u8 pad0C[0x2FC];
    RenderRecordNode *preview;
    u8 pad30C[0x38];
    MenuCallback handler;
    u8 pad348[0x18];
    s32 state360;
    u8 pad364[4];
    s32 state368;
    u8 pad36C[0x10];
    s32 selection;
    u8 pad380[8];
    s32 state388;
    u8 pad38C[0x60];
    s32 *sound_index, *primary_volume, *preview_volume;
    s32 sound_count, primary_count, preview_count;
    s32 primary_level, preview_level;
} SoundMenuContext;
typedef char SoundMenuFieldsCheck[(offsetof(SoundMenuContext, handler) == 0x344 &&
                                    offsetof(SoundMenuContext, selection) == 0x37C &&
                                    offsetof(SoundMenuContext, sound_index) == 0x3EC &&
                                    offsetof(SoundMenuContext, preview_level) == 0x408)?1:-1];
typedef struct SoundMenuSettings {
    u8 prefix[0x30];
    s32 decoder;
    f32 primary_gain, preview_gain, preview_gain_mirror;
} SoundMenuSettings;
typedef union SoundMenuIDs {
    f32 stored;
    s8 tag[4];
} SoundMenuIDs;
typedef struct SoundMenuTemplate {
    s32 ids[2];
    f32 ratio;
} SoundMenuTemplate;
typedef struct MenuSoundCopy { u32 words[34]; } MenuSoundCopy;
typedef union MenuSoundData { u128 alignment; MenuSoundCopy payload; } MenuSoundData;
typedef struct SoundMenuScratchFields {
    MenuSoundCopy sound;
    SoundMenuIDs ids;
} SoundMenuScratchFields;
typedef union SoundMenuScratch { u128 alignment; SoundMenuScratchFields parts; } SoundMenuScratch;

extern SoundMenuContext *D_00470934;
extern SoundMenuSettings D_004E05DC;
extern const SoundMenuTemplate D_00456BB8;
extern const MenuSoundData D_00456C80;
extern SoundMenuIDs D_00470188;
extern f32 D_004E0614[], D_004E0618[];
extern u16 D_00492FCC[], D_00492FCE[], D_00492FD0[], D_00492FD2[];
extern u16 D_0049302C[], D_00493030[], D_00493032[];
extern u16 D_00493084[], D_00493086[], D_00493088[], D_0049308A[];
extern u16 D_004930E4[], D_004930E8[], D_004930EA[];

extern s32 FUN_00143d60(s32, s32, s32, s32 *);
extern s32 FUN_00143f20(s32, s32, f32);
extern void FUN_002b5fd0(u64, u8);
extern void FUN_002d3290(s32, s32 *, s32, s32);
extern void FUN_002d33b0(s32, s32 *, s32, s32, s32);
extern void FUN_002d2e50(u32);
extern void FUN_002ddf00(void);
extern RenderRecordNode *acquire_render_record_node(void *, f32);
extern void collect_render_node_graph(RenderRecordNode *, s32);
extern void set_adpcm_decoder_variant(s32);
extern s32 call_sif_rpc_operation_0x1c(s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, char);
extern s32 request_audio_resource_on_route(s32, u32, s32);

static inline u32 audio_menu_held(void)
{
    return (D_00492FCC[0] | D_0049302C[0]) |
           (D_00493084[0] | D_004930E4[0]);
}

static inline void update_audio_menu_volume(u32 held, s32 *volume, s32 count, s32 policy)
{
    s32 down[2] = {0, count - 1};
    s32 up[2] = {count - 1, 0};
    if (held & 0x80u) {
        *volume -= 5;
        if (*volume < 0)
            *volume = down[policy];
    } else if (held & 0x20u) {
        *volume += 5;
        if (*volume >= count)
            *volume = up[policy];
    }
}

void FUN_002da3c0(void)
{
    SoundMenuTemplate preview_default;
    MenuSoundCopy sound;
    float volume_scale_f32;
    float volume_full_scale;
    float primary_divisor;
    SoundMenuIDs selection, *selection_ptr;
    s32 index;
    struct { s32 previous; u32 buttons; } state;
    SoundMenuContext *menu;
    SoundMenuSettings *audio;
    u32 held_a;
    u32 held_b;
    u32 held;
    u32 repeat_a;
    u32 repeat_b;
    u32 repeat;
    u32 released_a;
    u32 released_b;
    u32 released;
    menu = D_00470934;
    state.previous = menu->selection;
    state.buttons = *D_00492FCE | *D_00493086;
    audio = &D_004E05DC;
    held_a = *D_00492FCC | *D_0049302C;
    held_b = *D_00493084 | *D_004930E4;
    held = held_a | held_b;
    repeat_a = *D_00492FD2 | *D_00493032;
    repeat_b = *D_0049308A | *D_004930EA;
    repeat = repeat_a | repeat_b;
    released_a = *D_00492FD0 | *D_00493030;
    released_b = *D_00493088 | *D_004930E8;
    released = released_a | released_b;
    preview_default = D_00456BB8;
    if (state.buttons & 1u) {
        FUN_002b5fd0((u64)0x40041u << 32, 3);
        return;
    }
    if ((repeat & 0xA0u) && state.previous == 0) {
        SoundMenuContext *live;
        RenderRecordNode **preview;
        s32 index;
        FUN_002d3290(repeat, menu->sound_index, menu->sound_count, 0);
        live = D_00470934;
        preview = &live->preview;
        index = 0x6A - *live->sound_index;
        if (*preview)
            collect_render_node_graph(*preview, 1);
        *preview = acquire_render_record_node(live->bank->timelines[index], 0.0f);
        if (audio->decoder == 0) {
            set_adpcm_decoder_variant(1);
            call_sif_rpc_operation_0x1c(0);
        } else {
            set_adpcm_decoder_variant(0);
            call_sif_rpc_operation_0x1c(1);
        }
    }
    if (held & 0xA0u) {
        if (state.previous == 1) {
            s32 *level;
            s32 count = menu->primary_count;
            f32 gain;
            level = menu->primary_volume;
            update_audio_menu_volume(audio_menu_held(), level, count, 0);
            gain = (f32)menu->primary_level;
            audio->primary_gain = gain;
            audio->primary_gain /= 255.0f;
        } else if (state.previous == 2) {
            s32 *level;
            s32 count = menu->preview_count;
            f32 gain;
            level = menu->preview_volume;
            update_audio_menu_volume(audio_menu_held(), level, count, 0);
            gain = (f32)menu->preview_level;
            audio->preview_gain = gain;
            audio->preview_gain /= 255.0f;
            audio->preview_gain_mirror = audio->preview_gain;
        }
    } else if ((state.buttons & 0x4000u) && state.previous == 3) {
        SoundMenuContext *live;
        f32 primary, preview, normalized;
        s32 *sound_index;
        s32 default_id;
        RenderRecordNode *old_preview;
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f))
            FUN_00143d60(0, 0, 3, 0);
        audio->decoder = 1;
        audio->primary_gain = 1.0f;
        audio->preview_gain = 1.0f;
        audio->preview_gain_mirror = 1.0f;
        menu->primary_level = 255;
        menu->preview_level = 255;
        primary = (f32)menu->primary_level;
        audio->primary_gain = primary;
        volume_full_scale = 255.f;
        volume_scale_f32 = (float) volume_full_scale;
        primary_divisor = volume_scale_f32;
        audio->primary_gain /= primary_divisor;
        preview = (f32)menu->preview_level;
        normalized = preview / 255.0f;
        audio->preview_gain = preview;
        audio->preview_gain = normalized;
        audio->preview_gain_mirror = normalized;
        set_audio_route_gain(0, audio->primary_gain);
        set_audio_route_gain(1, audio->preview_gain_mirror);
        set_audio_route_gain(1, D_004E0618[0]);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, 0x21113, 0);
        menu->primary_volume = &menu->primary_level;
        menu->preview_volume = &menu->preview_level;
        sound_index = menu->sound_index;
        default_id = preview_default.ids[0];
        old_preview = menu->preview;
        live = D_00470934;
        index = default_id - *sound_index;
        if (old_preview)
            collect_render_node_graph(menu->preview, 1);
        menu->preview = acquire_render_record_node(live->bank->timelines[index], 0.0f);
    }
    if (released & 0xA0u) {
        if (state.previous == 1) {
            set_audio_route_gain(0, audio->primary_gain);
        } else if (state.previous == 2) {
            s32 route = 1;
            do {
                set_audio_route_gain(route, audio->preview_gain);
                ++route;
            } while (route < 3);
            set_audio_route_gain(1, D_004E0618[0]);
            set_audio_route_state(1, 0);
            request_audio_resource_on_route(1, 0x21113, 0);
        }
    }
    FUN_002d33b0(repeat, &menu->selection, 0, 4, 1);
    selection_ptr = &selection;
    *selection_ptr = D_00470188;
    FUN_002d2e50(selection_ptr->tag[menu->selection]);
    if (state.previous != menu->selection) {
        s32 route;
        set_audio_route_gain(0, audio->primary_gain);
        route = 1;
        do {
            set_audio_route_gain(route, audio->preview_gain);
            ++route;
        } while (route < 3);
    }
    if (state.buttons & 0x1000u) {
        SoundMenuContext *live;
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f))
            FUN_00143d60(0, 0, 5, 0);
        sound = D_00456C80.payload;
        set_audio_route_gain(1, D_004E0618[0]);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, sound.words[7] | 0x20000, 0);
        live = D_00470934;
        live->state360 = 0;
        live->state368 = 0;
        live->state388 = 0;
        live->selection = 0;
        live->handler = FUN_002ddf00;
    }
}
