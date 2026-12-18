#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/drivers/pwm.h>
#include <zephyr/logging/log.h>

#include <drivers/motors.h>
#include "motors/WheelMotor.h"
#include "sensors/Codewheel.h"
#include "device.h"
#include "threads.h"


LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);


/**
 * @brief Fait clignoter la led0 sur le pattern de la mort
 */
[[noreturn]] static inline void faultHandler() {
    while (true) {
        for (int i = 0; i < 8; i++) {
            gpio_pin_toggle_dt(&devices::led0);
            k_sleep(K_TIMEOUT_ABS_MS(100));
        }
        k_sleep(K_TIMEOUT_ABS_MS(1000));
    }
}

/**
 * Vérifie que tous les devices sont bien initialisé.
 *
 * @return -ENODEV si un device n'est pas bien initialisé
 *
 */
static int initDevices() {
    if (!gpio_is_ready_dt(&devices::led0)) {
        LOG_ERR("LED device not ready yet");
        return -ENODEV;
    }

    if (!device_is_ready(devices::leftEncoder)) {
        LOG_ERR("left encoder device not ready yet");
        return -ENODEV;
    } if (!device_is_ready(devices::rightEncoder)) {
        LOG_ERR("right encoder device not ready yet");
        return -ENODEV;
    } if (!device_is_ready(devices::leftMotorDriver)) {
        LOG_ERR("left motor driver device not ready yet");
        return -ENODEV;
    } if (!device_is_ready(devices::rightMotorDriver)) {
        LOG_ERR("right motor driver device not ready yet");
        return -ENODEV;
    }
    return 0;
}


int main()
{
    // Initialisation
    if (initDevices()) {
        LOG_ERR("failed to initialize devices");
        faultHandler();
    }


}
