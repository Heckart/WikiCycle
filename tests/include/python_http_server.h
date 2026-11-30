#include <sched.h>
#include <stdint.h>

pid_t start_http_server(void);

int_least32_t wait_for_server(void);

void stop_http_server(pid_t pid);
