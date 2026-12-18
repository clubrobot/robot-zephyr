//
// Created by awing on 2026-12-07
// SPDX-License-Identifier: AGPL-3.0
//


#include <zephyr/drivers/sensor.h>
#include "drivers/motors.h"
#include "motors/WheelMotor.h"

namespace motors {
    int WheelMotor::setSpeed(float speed) {
        constexpr float maxSpeed = CONFIG_WHEEL_MOTOR_MAX_SPEED / 100.0f;
        speed = fabs(speed) > maxSpeed ? maxSpeed * (speed/fabs(speed)) : speed;
        struct sensor_value val{};
        sensor_value_from_float(&val, 1.f);
        if (!enabled) {
            enabled = true;
            if (const int ret = motors_set(this->drv8844, MOTOR_ENABLE, this->channel, &val); ret < 0) {
                return ret;
            }
        }
        sensor_value_from_float(&val, speed);
        return motors_set(this->drv8844, MOTOR_SPEED, this->channel, &val);
    }

    int WheelMotor::disable() {
        struct sensor_value val{};
        sensor_value_from_float(&val, 0.f);
        if (const int ret = motors_set(this->drv8844, MOTOR_ENABLE, this->channel, &val); ret < 0) {
            return ret;
        }
        enabled = false;
        return 0;
    }
} // namespace motors