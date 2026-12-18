//
// Created by awing on 12/17/26.
//
#include "threads/ihm.h"

#include "zephyr/kernel.h"
#include "zephyr/sleep.h"

namespace threads::ihm {
    void entrypoint(void *p1, void *p2, void *p3) {
        while (true) {
            k_sleep(K_MSEC(1000));
        }
    }
}