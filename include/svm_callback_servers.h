#ifndef SLUS_209_98_SVM_CALLBACK_SERVERS_H
#define SLUS_209_98_SVM_CALLBACK_SERVERS_H

#include <stdint.h>

typedef uint32_t (*SvmServerCallback)(void *user_data);

int svm_set_callback_server(int group,
                            SvmServerCallback callback,
                            void *user_data);
void svm_set_callback_server_id(int64_t group,
                                uint64_t id,
                                SvmServerCallback callback,
                                void *user_data);
void svm_delete_callback_server(int64_t group, uint64_t id);

#endif
