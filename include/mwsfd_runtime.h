#ifndef SLUS_209_98_MWSFD_RUNTIME_H
#define SLUS_209_98_MWSFD_RUNTIME_H

#include <stdint.h>
#include "svm_callback_servers.h"

typedef void (*MwsfdContextCallback)(uint32_t argument);
typedef uint32_t (*MwsfdContextResultCallback)(uint32_t argument);

typedef struct MwsfdRecordInterface MwsfdRecordInterface;
typedef struct {
    uint32_t preceding_slots[5];
    void (*method_0x14)(MwsfdRecordInterface *self);
} MwsfdRecordInterfaceVtable;

struct MwsfdRecordInterface {
    const MwsfdRecordInterfaceVtable *vtable;
};

/* Observed fields of the 0x2B8-stride MWSFD context record. */
typedef struct {
    uint8_t opaque_0x00[0x04];
    uint32_t word_0x04;
    uint32_t word_0x08;
    uint8_t opaque_0x0c[0x34];
    uint32_t word_0x40;
    uint32_t word_0x44;
    uint32_t word_0x48;
    uint32_t word_0x4c;
    uint8_t opaque_0x50[0x14];
    uint32_t word_0x64;
    uint32_t word_0x68;
    uint32_t word_0x6c;
    uint8_t opaque_0x70[0x05];
    uint8_t byte_0x75;
    uint8_t opaque_0x76[0x142];
    uint32_t word_0x1b8;
    uint8_t opaque_0x1bc[0x04];
    uint32_t word_0x1c0;
    uint32_t word_0x1c4;
    uint32_t word_0x1c8;
    uint32_t word_0x1cc;
    MwsfdRecordInterface *interface_0x1d0;
} MwsfdContextRecordPrefix;

/* Address-backed symbols; the linker/build map assigns their EE locations. */
extern volatile uint32_t g_mwsfd_runtime_reference_count; /* 0x00425260 */
extern volatile uint32_t g_mwsfd_state_00425264;         /* set after setup */
extern volatile uint32_t g_mwsfd_state_004268b0;         /* incremented on callback transition */
extern volatile uint32_t g_mwsfd_state_004268b4;         /* cleared at setup; incremented on transition */
extern volatile MwsfdContextRecordPrefix *g_mwsfd_active_context_record; /* 0x004268B8 */
extern volatile uint32_t g_mwsfd_state_0048cfc0;
extern volatile uint32_t g_mwsfd_state_0048cfc4;
extern volatile uint32_t g_mwsfd_state_0048cfc8;
extern volatile uint32_t g_mwsfd_state_0048cfcc;
extern const char mwsfd_version_3_13_build_apr_15_2004[]; /* 0x00465C38 */
extern const char mwsfd_error_null_init_parameter[];     /* 0x00465CD8 */
extern const char mwsfd_error_gsc_init[];                /* 0x00465D00 */
extern const char mwsfd_error_00465d28[];
extern const char mwsfd_error_00467188[];
extern const char mwsfd_error_00467140[];
extern const char mwsfd_error_00467110[];
extern const char * volatile g_mwsfd_version_pointer;    /* 0x00484DB8 */

/* The eight-word input record has unresolved fields beyond observed offsets. */
void initialize_mwsfd_runtime(void *configuration);
void initialize_mwsfd_callback_servers(void);
uint32_t mwsfd_callback_group_2(void *user_data);
uint32_t mwsfd_callback_group_5(void *user_data);
uint32_t mwsfd_callback_group_6(void *user_data);
uint32_t get_mwsfd_context_word_0x10(void);
uint32_t run_mwsfd_callback_runtime_transition(void);
uint32_t process_mwsfd_shared_callback_state(void *user_data);
void advance_mwsfd_callback_transition_state(void);
void set_mwsfd_context_callback_pair_0x40_0x48(
    MwsfdContextCallback callback_0x40,
    uint32_t argument_0x44,
    MwsfdContextResultCallback callback_0x48,
    uint32_t argument_0x4c);
void invoke_mwsfd_context_callback_0x40(void);
uint32_t invoke_mwsfd_context_callback_0x48(void);
void set_mwsfd_context_callback_pair_0x50(
    MwsfdContextCallback callback_0x50,
    uint32_t argument_0x54);
void invoke_mwsfd_context_callback_0x50(void);
uint32_t run_mwsfd_callback_transition_and_return_zero(void);
uint32_t process_mwsfd_record_if_ready(MwsfdContextRecordPrefix *record);
uint32_t run_mwsfd_record_callback(MwsfdContextRecordPrefix *record);
uint32_t dispatch_mwsfd_record_state(MwsfdContextRecordPrefix *record);
void update_mwsfd_record_status(MwsfdContextRecordPrefix *record);
uint32_t stream_record_status_is_3(void *record);
uint32_t mwsfd_record_signed_byte_at_0x01_is_4(uint32_t record_field);
void process_mwsfd_record_state_1(MwsfdContextRecordPrefix *record);
void process_mwsfd_record_state_2(MwsfdContextRecordPrefix *record);
int32_t process_mwsfd_record_operation(MwsfdContextRecordPrefix *record);
void set_mwsfd_record_word_0x64(MwsfdContextRecordPrefix *record,
                               uint32_t value);
uint32_t get_mwsfd_record_word_0x64(MwsfdContextRecordPrefix *record);
void set_mwsfd_record_word_0x68(MwsfdContextRecordPrefix *record,
                               uint32_t value);
uint32_t get_mwsfd_context_word_0x24(void);
void prepare_mwsfd_runtime_state(void);
void register_mwsfd_callback_server_id_2(uint64_t id,
                                         SvmServerCallback callback,
                                         void *user_data);
void delete_mwsfd_callback_server_id_0(void);
int register_mwsfd_callback_server_group_6(SvmServerCallback callback,
                                           void *user_data);
void delete_mwsfd_callback_server_id_2(void);
void delete_mwsfd_callback_server_group_6(void);
int register_mwsfd_callback_server_group_5(SvmServerCallback callback,
                                           void *user_data);
void delete_mwsfd_callback_server_group_5(void);
void *release_mwsfd_callback_counter_state(void);
void reinitialize_mwsfd_runtime_if_active(void *configuration);
void finish_mwsfd_runtime(void);

#endif
