#include "threads/actions.h"

#include "zephyr/kernel.h"
#include "zephyr/sleep.h"

namespace threads::actions {
    void entrypoint(void *p1, void *p2, void *p3) {
        while (true) {
            k_sleep(K_MSEC(1000));
        }
    }
}
