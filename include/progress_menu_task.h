#ifndef PROGRESS_MENU_TASK_H
#define PROGRESS_MENU_TASK_H

#include "m2c_prelude.h"

/* The scheduler's step slot is at +0x1C. Legacy steps take the raw task address. */
typedef struct MenuTask MenuTask;
typedef void (*MenuStep)(MenuTask *);
typedef void (*RawMenuStep)(u8 *);

struct MenuTask {
    u8 prefix[0x1C];
    union { MenuStep menu; RawMenuStep raw; } step;
};

#endif
