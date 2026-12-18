/**
 * @file device.h
 * @brief Déclaration des divers périphériques
 * SPDX-License-Identifier: AGPL-3.0
 * @author Awing
 * @date 2026-12-08
 */

#ifndef APP_DEVICE_H
#define APP_DEVICE_H

/**
 * @brief Espace de noms pour les périphériques
 *
 * Ce namespace contient les déclarations des périphériques utilisés dans le projet.
 * Il permet d'accéder facilement aux périphériques tels que les moteurs de roue.
 */
namespace devices {
    /**
     * @defgroup ihm
     * @brief Périphériques liés à l'interface homme-machine (IHM)
     * @{
     */

    static constexpr gpio_dt_spec led0 = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

    ///@}


    /**
     * @addtogroup motors
     * @{
     */
    static const struct device * const leftEncoder = DEVICE_DT_GET(DT_ALIAS(left_encoder));
    static const struct device * const rightEncoder = DEVICE_DT_GET(DT_ALIAS(right_encoder));
    static const struct device * const leftMotorDriver = DEVICE_DT_GET(DT_ALIAS(left_motor));
    static const struct device * const rightMotorDriver = DEVICE_DT_GET(DT_ALIAS(right_motor));

    static constexpr int leftMotorChannelId = DT_PROP(DT_ALIAS(left_motor_channel), reg); 
    static constexpr int rightMotorChannelId = DT_PROP(DT_ALIAS(right_motor_channel), reg);

    static motors::WheelMotor leftMotor(leftMotorDriver, leftMotorChannelId);
    static motors::WheelMotor rightMotor(rightMotorDriver, rightMotorChannelId);

    static motors::Codewheel leftCodewheel(leftEncoder);
    static motors::Codewheel rightCodewheel(rightEncoder);
    ///@}
}

#endif //APP_DEVICE_H
