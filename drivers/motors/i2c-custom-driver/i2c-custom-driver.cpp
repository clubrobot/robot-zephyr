/**
 * @file i2c-custom-driver.cpp
 * @ingroup motors
 * @author Awing
 * SPDX-License-Identifier: AGPL-3.0
 * @date 2026-12-17
 * @brief Driver pour le contrôleur de moteur custom du club
 */


#define DT_DRV_COMPAT i2c_custom_driver

#include "zephyr/drivers/i2c.h"
#include "zephyr/logging/log.h"

#include "drivers/motors.h"
#include "zephyr/drivers/sensor.h"

#define WRITE_SPEED_ADDR 0
#define WRITE_SPEED_REQUEST_ADDR 1
#define WRITE_ENABLE_ADDR 2

LOG_MODULE_REGISTER(i2c_custom_driver, CONFIG_SENSOR_LOG_LEVEL);

/**
 * @brief structure représentant le driver custom en i2c de contrôle moteur
 */
struct i2c_custom_driver_config {
    struct i2c_dt_spec i2c; /// L'i2c correspondant
    int leftId;             /// L'identifiant attaché au moteur gauche
    int rightId;            /// L'identifiant attaché au moteur droit
};

static int get(const struct device* dev, enum query q, uint8_t channel, struct sensor_value* val) {

    switch (q) {
        case MOTOR_SPEED:
            // Not yet implemented, waiting for use case
        default:
            return -ENOTSUP;
    }

    return 0;
}

static inline uint8_t getAddr(const struct i2c_custom_driver_config*dev, uint8_t channel, uint8_t reg) {
    return reg + (channel == 0 ? dev->leftId : dev->rightId) + reg;
}

static inline int setMotorSpeed(const struct i2c_custom_driver_config *dev, enum query q, uint8_t channel, struct sensor_value* val) {
    const uint8_t config[2] = {getAddr(dev, channel, WRITE_SPEED_ADDR), static_cast<uint8_t>(val->val1)};
    return i2c_write_dt(&dev->i2c, config, sizeof(config));
}

static inline int enableMotor(const struct i2c_custom_driver_config *dev, enum query q, uint8_t channel, bool enable) {
    const uint8_t config[2] = {getAddr(dev, channel, WRITE_ENABLE_ADDR), enable};
    return i2c_write_dt(&dev->i2c, config, sizeof(config));
}

static int set(const struct device* dev, enum query q, uint8_t channel, struct sensor_value* val) {
    bool v = val->val1 ? true : false;
    switch (q) {
        case MOTOR_SPEED:
            return setMotorSpeed(static_cast<const struct i2c_custom_driver_config *>(dev->config), q, channel, val);
        case MOTOR_ENABLE:
            return enableMotor(static_cast<const struct i2c_custom_driver_config *>(dev->config), q, channel, v);
        default:
            return -ENOTSUP;
    }
}

static const struct motors_driver_api i2c_custom_driver_api = {
    .set = set,
    .get = get
};

static int i2c_custom_driver_init(const struct device *dev) {
    const auto cfg = static_cast<const struct i2c_custom_driver_config* const>(dev->config);

    if (!i2c_is_ready_dt(&cfg->i2c)) {
        LOG_ERR("I2C bus not ready");
        return -ENODEV;
    }

    return 0;
}

#define I2C_CUSTOM_DRIVER_INST(n)                                                       \
    static const struct i2c_custom_driver_config i2c_custom_driver_config##inst = {     \
        .i2c = I2C_DT_SPEC_INST_GET(n),                                                 \
        .leftId = DT_INST_PROP(n, left_id),                                             \
        .rightId = DT_INST_PROP(n, right_id),                                           \
    };                                                                                  \
    DEVICE_DT_INST_DEFINE(n, i2c_custom_driver_init, NULL,                              \
        NULL, &i2c_custom_driver_config##inst, POST_KERNEL, CONFIG_SENSOR_INIT_PRIORITY,\
        &i2c_custom_driver_api);

DT_INST_FOREACH_STATUS_OKAY(I2C_CUSTOM_DRIVER_INST)