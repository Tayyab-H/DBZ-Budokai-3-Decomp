#ifndef DBZ3_AUDIO_ROUTES_H
#define DBZ3_AUDIO_ROUTES_H

#include <stdint.h>

typedef struct AudioRouteRecord {
    uint32_t audio_object;          /* +0x00 */
    int32_t last_reported_state;    /* +0x04 */
    float requested_gain;           /* +0x08 */
    int32_t last_applied_level;     /* +0x0c, 0.1 dB-style units */
} AudioRouteRecord;

#define AUDIO_ROUTE_COUNT (*(volatile int8_t *)(uintptr_t)0x00470204u)
#define AUDIO_ROUTE_GLOBAL_GAIN (*(volatile float *)(uintptr_t)0x00470200u)
#define AUDIO_ROUTE_TABLE (*(AudioRouteRecord **)(uintptr_t)0x0047020cu)
#define AUDIO_ROUTE_BUFFER_TABLE (*(void ***)(uintptr_t)0x00470210u)
#define AUDIO_ROUTE_ORDER_LENGTH (*(volatile int32_t *)(uintptr_t)0x0047021cu)
#define AUDIO_ROUTE_ORDER (*(int8_t **)(uintptr_t)0x00470214u)
#define AUDIO_ROUTE_ENABLED (*(uint8_t **)(uintptr_t)0x00470218u)

/* Symbolic data references for sources intended to emit GP-relative access. */
extern AudioRouteRecord *g_audio_route_table_0047020c;
extern volatile int8_t g_audio_route_count_00470204;

void set_audio_route_gain(float gain, int route_index);
void set_audio_route_state(int route_index, char state);
void initialize_audio_routes(int count, int mode, const void *setup_entries);
void reset_audio_routes(void);
void set_audio_route_enabled(int route_index, char enabled);
void cleanup_audio_routes(int route_index);
int get_audio_route_state(int route_index);
int audio_routes_all_report_state_3(int route_index);
int audio_routes_all_report_state_0_or_5(int route_index);
int find_enabled_audio_route_in_state_0_or_5(void);
void move_audio_route_to_order_tail(int route_index);
int request_audio_resource_on_route(int route_index, uint32_t resource_key,
                                    int32_t fallback_route);
int start_audio_file_name_on_route(int route_index, const char *file_name,
                                   int32_t fallback_route);

#endif
