#include "m2c_prelude.h"

typedef struct Entry { u8 pad[8]; s32 kind; } Entry;
typedef struct Header { u8 pad[0x10]; s32 count; } Header;
typedef struct Request { u8 pad[0x40]; struct Request *next; u8 pad44[0xC]; Header *header; } Request;
typedef struct State { u8 *resources[48]; s32 descriptors[48]; Request *request; Header *header; } State;
Entry *FUN_001a5130(Header *, s32);
u8 *get_resource_header_entry(Header *, s32);
M2C_UNK FUN_0020a100(u8 *);
M2C_UNK dispatch_registered_resource_format(void *);
s32 initialize_resource_descriptor(u8 *, s32);
M2C_UNK release_file_request(Request *, s32);
s32 strncmp_00127e88(void *, void *, s32);
extern M2C_UNK D_00469CD0[];
extern State *D_0046FDD0;

void FUN_00216270(void)
{
    Header *header;
    Request *request;
    s32 i;
    Entry *entry;
    u8 *resource;
    request = D_0046FDD0->request;
    if (request != 0) {
        D_0046FDD0->request = request->next;
        D_0046FDD0->header = request->next->header;
        dispatch_registered_resource_format(D_0046FDD0->header);
        request->next = 0;
        release_file_request(request, 0);
        header = D_0046FDD0->header;
        for (i = 0; i < header->count; i++) {
            entry = FUN_001a5130(header, i);
            resource = get_resource_header_entry(header, i);
            if (entry->kind >= 0) {
                dispatch_registered_resource_format(resource);
            } else {
                if (strncmp_00127e88(resource, D_00469CD0, 4) == 0) {
                    FUN_0020a100(resource);
                }
            }
            D_0046FDD0->resources[i] = resource;
            if (entry->kind == 1) {
                D_0046FDD0->descriptors[i] = initialize_resource_descriptor(D_0046FDD0->resources[i], 0);
            }
        }
    }
}
