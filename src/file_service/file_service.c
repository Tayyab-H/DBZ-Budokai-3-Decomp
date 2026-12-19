/*
 * Behavior reconstructions for the file service initialized at 0x0025BEE0.
 *
 * The entry point chooses host/CD/DVD setup paths, allocates three fixed-size
 * pools and per-category buffers, initializes ADXT, and clears the request
 * queues. The request APIs, free-list operations, and request/work cleanup
 * paths are also reconstructed below. Several request fields remain unnamed.
 * CRI ADX/ADXRT version strings identify linked middleware in the call chain,
 * but the source ownership of this wrapper is not established. This file has
 * been compiled as a complete MWCCPS2 source unit; matching remains unresolved.
 */
#include <stdint.h>
#include <string.h>

#define AT(type, address) (*(type volatile *)(uintptr_t)(address))
#define ADDRESS(type, value) ((type)(uintptr_t)(value))

typedef struct {
    uint8_t bytes[0x64];
} FileRequestSlot;

typedef struct {
    uint8_t bytes[0x5c];
} FileWorkSlot;

typedef struct {
    uint8_t bytes[0x7c];
} FileCategorySlot;

typedef struct {
    uint32_t path_address;
    uint32_t max_path_bytes;
    uint32_t output_buffer_address;
    uint32_t output_buffer_bytes;
} FileCacheListConfig;

typedef struct {
    uint32_t root_path_address;
    uint32_t option_flags;
    uint32_t option_byte_0;
    uint32_t option_byte_1;
    uint32_t option_byte_2;
} DiscFileBackendConfig;
typedef uint32_t (*FilesystemBackendProvider)(void);

typedef char FileRequestSlot_size_check[(sizeof(FileRequestSlot) == 0x64) ? 1 : -1];
typedef char FileWorkSlot_size_check[(sizeof(FileWorkSlot) == 0x5c) ? 1 : -1];
typedef char FileCategorySlot_size_check[(sizeof(FileCategorySlot) == 0x7c) ? 1 : -1];
typedef char FileCacheListConfig_size_check[(sizeof(FileCacheListConfig) == 0x10) ? 1 : -1];
typedef char DiscFileBackendConfig_size_check[(sizeof(DiscFileBackendConfig) == 0x14) ? 1 : -1];

extern void FUN_00126b00(const char *format, ...);
extern void FUN_001256a8(const char *format, ...);
extern void FUN_0010cf48(const char *format, ...);
extern void *FUN_00124940(int alignment, int size);
extern void FUN_0015dae8(void *host_configuration);
extern void set_cvfs_error_callback(uint32_t callback_address,
                                    uint32_t callback_user_value);
extern void prepare_filesystem_backend_callback(
    char *name, FilesystemBackendProvider provider);
extern void FUN_00162250(uint32_t key);
extern void FUN_00167ad8(const char *root_path);
extern int build_device_file_cache_index(const char *path, void *output_buffer,
                                         uint32_t output_buffer_bytes,
                                         uint32_t max_path_bytes);
extern int build_host_file_cache_index(const char *path, void *output_buffer,
                                       uint32_t output_buffer_bytes,
                                       uint32_t max_path_bytes);
extern void release_pool_block(void *allocation);
extern void FUN_00155920(uint32_t file_handle);
extern int FUN_00155ff8(uint32_t file_handle);
/* The middleware handle here is a pointer to a 0x44-byte file record. */
extern void close_and_reset_file_handle_record(uint32_t file_record_address);
extern int query_device_service_status_rpc(void);
extern int FUN_00118c08(int mode);
extern int query_device_command_status_rpc(uint32_t command);
extern int FUN_00127e88(const void *left, const void *right, int length);
extern void *allocate_pool_block(int size, int allocation_class,
                                 const char *source_name, uint32_t source_tag);
extern void FUN_00154710(int category_index, const char *path, int offset,
                         void *category_buffer);
extern uint32_t FUN_00155118(const char *path, int mode);
extern uint32_t FUN_00155290(int category_index, uint16_t entry_index);
extern int FUN_00155c58(uint32_t file_handle);
extern uint16_t FUN_00154b68(int category_index);
extern int FUN_00155d70(uint32_t file_handle);
extern void FUN_001557f0(uint32_t file_handle, int sector_count,
                         void *destination);
extern void FUN_00157ff0(void);
extern void FUN_00156210(void);
extern void process_next_file_request(void);
extern void initialize_file_request_pools(int reset_categories);
void release_file_work_reference(FileWorkSlot *work_item);

/* 0x00164D68: select the SRD object's seek path. */
void set_srd_object_seek_mode(int mode);


/* 0x00167BC8: forward the configured seek mode unchanged. */
void set_srd_object_seek_mode_from_config(int mode);


/* 0x00164DB8: store the signed low byte as device and callback state. */
void set_srd_object_device_flag(int value);


/* 0x00167BF8: forward the configured device flag unchanged. */
void set_srd_object_device_flag_from_config(int value);


/* 0x00167AB8: update the three option bytes and the adjacent option word. */
void set_device_file_backend_options(uint32_t option_0, uint32_t option_1,
                                     uint32_t option_2,
                                     uint32_t option_flags);


/* 0x0015D720: install device handlers and apply the disc path/options. */
void configure_disc_file_backend(const DiscFileBackendConfig *configuration);


/* 0x0015D850: load and expand the configured file cache list. */
int load_file_cache_list(const FileCacheListConfig *configuration);


/* 0x0015DC00: forward the host cache-list descriptor and discard its result. */
void load_host_file_cache_list(const FileCacheListConfig *configuration);


/* 0x0025BEE0: configure storage backends and allocate file request pools. */
void *initialize_file_service(uint32_t arg0, uint32_t arg1, int flags,
                              char *cache_list, int request_capacity,
                              int work_capacity, int category_count,
                              int *category_entry_sizes);


/* 0x0025C2A0: rebuild the free lists and clear the file request counters. */
void initialize_file_request_pools(int reset_categories);


/* 0x0025D400: pop a request record from the preallocated free-list stack. */
FileRequestSlot *take_free_file_request(void);


/*
 * Queue links at +0x58 and +0x5c connect newest-to-oldest in both directions.
 * Ordinary submissions become newest. Category refresh can be inserted as the
 * oldest item while the media-change path is rebuilding category state.
 */
extern void enqueue_file_request(FileRequestSlot *request, int at_oldest_end);


/* 0x0025C410: queue a path update for one file-service category. */
void *queue_file_category_path(int category_index, const char *path,
                               uint32_t option);


/* 0x0025C570: queue a read addressed by a direct path string. */
void *queue_file_read_path(const char *path, void *destination,
                           int work_option);


/* 0x0025C670: queue a read addressed by a category and entry identifier. */
void *queue_file_read_by_id(uint32_t file_id, void *destination,
                            int work_option);


/* 0x0025D450: release an inactive request slot back to its free-list stack. */
void return_file_request_to_pool(FileRequestSlot *request);


/* 0x0025D4E0: unlink a request from the doubly linked pending queue. */
void unlink_file_request(FileRequestSlot *request);


/* 0x0025C800: finish or cancel a request, preserving eligible open handles. */
void release_file_request(FileRequestSlot *request, int release_option);


/* 0x0025D540: pop a work record from the preallocated free-list stack. */
FileWorkSlot *take_free_file_work_item(void);


/* 0x0025D590: release a work item and return it to its free-list stack. */
void return_file_work_item_to_pool(FileWorkSlot *work_item);


/* 0x0025C9D0: drop a work item's reference count and recycle it at zero. */
void release_file_work_reference(FileWorkSlot *work_item)
{
    uint8_t *record = work_item->bytes;

    --*(int32_t *)(record + 0x3c);
    if (*(int32_t *)(record + 0x3c) < 1) {
        return_file_work_item_to_pool(work_item);
    }
}

/* 0x0025D610: find a work item with the same entry key and path. */
FileWorkSlot *find_matching_file_work_item(const FileRequestSlot *request);


/* 0x0025D6C0: compare the category's configured path with its active path. */
int query_file_category_path_state(int category_index, const char *path);


/* 0x0025CA10: start the oldest eligible request when the backend is ready. */
void process_next_file_request(void);


/* 0x0025CDE0: poll retained handles, media state, and the active request. */
void poll_file_service(void);


/* 0x0025D3D0: update the file runtime, then poll request/media state. */
void update_file_service(void)
{
    FUN_00157ff0();
    poll_file_service();
}

#undef ADDRESS
#undef AT
