#ifndef DBZ3_SCENE_RUNTIME_MODE_STATE_H
#define DBZ3_SCENE_RUNTIME_MODE_STATE_H

#include <stdint.h>
#include <stddef.h>

typedef struct SceneRuntimeModeFileRequest {
    uint8_t unknown_00_03[0x04];
    int16_t state_04;
    uint8_t unknown_06_53[0x4e];
    void *resource_block_54;
} SceneRuntimeModeFileRequest;

typedef struct SceneRuntimeModeTask {
    uint8_t unknown_00_1b[0x1c];
    void (*callback_1c)(struct SceneRuntimeModeTask *task);
    uint8_t unknown_20_2f[0x10];
    SceneRuntimeModeFileRequest *file_request_by_slot_30[3];
    void *animation_state_3c;
    void *primary_resource_header_40;
    void *secondary_resource_header_44;
    uint32_t translation_base_48;
    int32_t mode_4c;
    int32_t frame_50;
    int32_t selection_54;
} SceneRuntimeModeTask;

typedef struct SceneRuntimeAnimationState {
    uint8_t unknown_00_1b[0x1c];
    void **animation_by_mode_1c;
} SceneRuntimeAnimationState;

typedef struct SceneRuntimeResourceHeader {
    uint8_t unknown_00_13[0x14];
    uint32_t selection_offset_table_14;
    int32_t first_selection_18;
} SceneRuntimeResourceHeader;

typedef struct SceneRuntimeOverlayRecord {
    uint8_t unknown_00_17[0x18];
    int16_t selection_18;
    uint8_t unknown_1a_2f[0x16];
    float bounds_30_3f[4];
    float scale_40_47[2];
    float extent_48_4f[2];
    uint8_t unknown_50_5b[0x0c];
    float alpha_5c;
} SceneRuntimeOverlayRecord;

typedef char SceneRuntimeModeTask_size_is_0x58[
    (sizeof(SceneRuntimeModeTask) == 0x58) ? 1 : -1];
typedef char SceneRuntimeModeFileRequest_size_is_0x58[
    (sizeof(SceneRuntimeModeFileRequest) == 0x58) ? 1 : -1];
typedef char SceneRuntimeOverlayRecord_size_is_0x60[
    (sizeof(SceneRuntimeOverlayRecord) == 0x60) ? 1 : -1];
typedef char SceneRuntimeModeTask_callback_at_0x1c[
    (offsetof(SceneRuntimeModeTask, callback_1c) == 0x1c) ? 1 : -1];
typedef char SceneRuntimeModeTask_file_requests_at_0x30[
    (offsetof(SceneRuntimeModeTask, file_request_by_slot_30) == 0x30) ? 1 : -1];
typedef char SceneRuntimeModeFileRequest_state_at_0x04[
    (offsetof(SceneRuntimeModeFileRequest, state_04) == 0x04) ? 1 : -1];
typedef char SceneRuntimeModeFileRequest_resource_at_0x54[
    (offsetof(SceneRuntimeModeFileRequest, resource_block_54) == 0x54) ? 1 : -1];
typedef char SceneRuntimeModeTask_animation_state_at_0x3c[
    (offsetof(SceneRuntimeModeTask, animation_state_3c) == 0x3c) ? 1 : -1];
typedef char SceneRuntimeModeTask_primary_header_at_0x40[
    (offsetof(SceneRuntimeModeTask, primary_resource_header_40) == 0x40) ? 1 : -1];
typedef char SceneRuntimeModeTask_secondary_header_at_0x44[
    (offsetof(SceneRuntimeModeTask, secondary_resource_header_44) == 0x44) ? 1 : -1];
typedef char SceneRuntimeModeTask_translation_base_at_0x48[
    (offsetof(SceneRuntimeModeTask, translation_base_48) == 0x48) ? 1 : -1];
typedef char SceneRuntimeModeTask_mode_at_0x4c[
    (offsetof(SceneRuntimeModeTask, mode_4c) == 0x4c) ? 1 : -1];
typedef char SceneRuntimeModeTask_frame_at_0x50[
    (offsetof(SceneRuntimeModeTask, frame_50) == 0x50) ? 1 : -1];
typedef char SceneRuntimeModeTask_selection_at_0x54[
    (offsetof(SceneRuntimeModeTask, selection_54) == 0x54) ? 1 : -1];
typedef char SceneRuntimeOverlayRecord_selection_at_0x18[
    (offsetof(SceneRuntimeOverlayRecord, selection_18) == 0x18) ? 1 : -1];
typedef char SceneRuntimeOverlayRecord_alpha_at_0x5c[
    (offsetof(SceneRuntimeOverlayRecord, alpha_5c) == 0x5c) ? 1 : -1];

extern SceneRuntimeModeTask * volatile
    g_scene_runtime_mode_task_00470930;
extern const char g_scene_runtime_mode_task_name_0046f2b0[];
extern volatile uint16_t g_scene_runtime_input_mask_00492FCE;
extern volatile uint16_t g_scene_runtime_input_mask_00493086;
extern volatile uint16_t g_scene_runtime_input_mask_00492FCC;
extern volatile uint16_t g_scene_runtime_input_mask_00493084;
extern volatile uint16_t g_scene_runtime_input_mask_00492FD2;
extern volatile uint16_t g_scene_runtime_input_mask_0049308A;
extern volatile float g_scene_runtime_frame_scale_004703BC;
extern volatile float g_scene_runtime_audio_gain_004E0614;

#endif
