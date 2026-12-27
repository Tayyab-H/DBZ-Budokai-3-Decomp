#include "m2c_prelude.h"
typedef struct { const char *root; s32 mode; s32 seek; s32 device; } HostConfig;
typedef struct { const char *root; s32 mode; s32 seek; s32 device; s32 extra; } DiscConfig;
typedef struct { const char *list; s32 max_length; u8 *cache; s32 size; } CacheConfig;
typedef struct { u32 flags; void *buffer; u8 status; u8 pad09[0x39]; char path[0x39]; u8 tail; } FileCategory;
extern const char D_0046AFB0[],D_0046AFC8[],D_0046AFD0[],D_0046AFF0[];
extern CacheConfig D_0058D540[];
extern s32 D_0058D544[], D_0058D54C[];
extern u8 *D_0058D548[];
extern u8 D_0058D580[],D_0058EAF0[],D_0058EBF0[];
extern u32 D_00470760;
extern s32 D_00470764,D_0047077C,D_00470790,D_00470798;
extern void *D_00470768, *D_0047076C, *D_00470780, *D_00470784;
extern FileCategory *D_00470794;
extern s32 printf_00126b00(const char *,...);
extern void *memset_001258f8(void *,s32,u32);
extern void FUN_0015dae8(void *);
extern s32 ADXPS2_LoadFcacheHost_0015dc00(void *);
extern void configure_disc_file_backend(void *);
extern s32 load_file_cache_list(void *);
extern void *calloc_00124940(s32,s32);
extern void acquire_adxt_runtime(void);
extern void initialize_file_request_pools(s32);

void initialize_file_service(s32 unused0,s32 unused1,u32 flags,const char *list,s32 requests,s32 work,s32 categories,s32 *lengths)
{
    HostConfig host;
    DiscConfig disc;
    s32 i;
    D_00470760=flags;
    if (flags & 1) {
        printf_00126b00(D_0046AFB0);
        memset_001258f8(&host,0,0x10);
        host.root=D_0046AFC8;
        host.mode=0;
        FUN_0015dae8(&host);
        if (!(flags & 6)) {
            memset_001258f8(D_0058D540,0,0x10);
            D_0058D540[0].list=list;
            *D_0058D544=0x80;
            *D_0058D54C=0x6f5;
            *D_0058D548=D_0058D580;
            ADXPS2_LoadFcacheHost_0015dc00(D_0058D540);
        }
    }
    if (flags & 6) {
        if (flags & 4) printf_00126b00(D_0046AFD0);
        else printf_00126b00(D_0046AFF0);
        memset_001258f8(&disc,0,0x14);
        disc.root=D_0046AFC8;
        disc.mode=0;
        configure_disc_file_backend(&disc);
        memset_001258f8(D_0058D540,0,0x10);
        D_0058D540[0].list=list;
        *D_0058D544=0x80;
        *D_0058D54C=0x1568;
        *D_0058D548=D_0058D580;
        load_file_cache_list(D_0058D540);
    }
    if (requests<=0) requests=1;
    D_00470768=calloc_00124940(0x40,requests*0x64);
    D_0047076C=calloc_00124940(0x40,requests*4);
    D_00470764=requests;
    if (work<=0) work=1;
    D_00470780=calloc_00124940(0x40,work*0x5c);
    D_00470784=calloc_00124940(0x40,work*4);
    D_0047077C=work;
    if (categories<=0) categories=1;
    D_00470794=calloc_00124940(0x40,categories*0x7c);
    D_00470790=categories;
    i=0;
    goto lg0_0_test;
lg0_0_body:
    {
        D_00470794[(u32)i].flags=0;
        if (lengths[(u32)i]<=0) lengths[(u32)i]=1;
        D_00470794[(u32)i].buffer=calloc_00124940(0x40,((lengths[(u32)i]+1)*2+0x11a)&~3);
        D_00470794[(u32)i].status=0;
        D_00470794[(u32)i].path[0]=0;
    }
lg0_0_next:
    ++i;
lg0_0_test:
    if (i<categories) goto lg0_0_body;
lg0_0_end:;
    acquire_adxt_runtime();
    initialize_file_request_pools(0);
    D_00470798=0;
    memset_001258f8(D_0058EAF0,0,0x100);
    memset_001258f8(D_0058EBF0,0,0x100);
}

