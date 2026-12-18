/**
 * @file motors.h
 * @author Awing
 *
 * SPDX-License-Identifier: AGPL-3.0
 *
 * @brief API pour implémenter un driver moteur
 * @ingroup motors
 */

#ifndef APP_MOTORS_H
#define APP_MOTORS_H

#include <zephyr/device.h>
#include <zephyr/toolchain.h>

#ifdef __cplusplus
extern "C" {
#endif

/// Les types de requêtes possibles pour les moteurs
enum query {
    MOTOR_SPEED,
    MOTOR_ENABLE,
};

/**
 * @brief Structure représentant l'API d'un driver moteur
 *
 * API qui doit être implémentée par tous les drivers moteurs utilisés par le club. Si vous avez besoin d'une
 * fonctionnalité spécifique, ajoutez une nouvelle entrée à l'enum query et implémentez-la dans votre driver.
 */
__subsystem struct motors_driver_api {
    /**
     * @brief Défini une valeur pour un moteur
     *
     * @param dev Pointeur vers le périphérique moteur
     * @param q Type de \ref query "requête" (vitesse, enable...)
     * @param channel Canal du moteur
     * @param val Valeur à définir
     *
     * @return int 0 si succès, code d'erreur sinon
     */
    int (*set)(const struct device *dev, enum query q, uint8_t channel, struct sensor_value* val);
    /**
     * @brief Obtenir une valeur pour un moteur
     *
     * @param dev Pointeur vers le périphérique moteur
     * @param q Type de \ref query "requête" (vitesse, enable...)
     * @param channel Canal du moteur
     * @param val Pointeur vers la valeur à remplir
     *
     * @return int 0 si succès, code d'erreur sinon
     */
    int (*get)(const struct device *dev, enum query q, uint8_t channel, struct sensor_value* val);
};

/**
 * @brief Syscall qui définit une valeur pour un moteur
 *
 * @param dev pointeur vers le périphérique moteur
 * @param q type de \ref query "requête" (vitesse, enable...)
 * @param channel le canal du moteur
 * @param val la valeur à définir
 * @return 0 si succès, code d'erreur sinon
 */
__syscall int motors_set(const struct device *dev, enum query q, uint8_t channel, struct sensor_value* val);

/**
 * @brief Syscall qui obtient une valeur pour un moteur
 *
 * @param dev pointeur vers le périphérique moteur
 * @param q le type de \ref query "requête" (vitesse, enable...)
 * @param channel le canal du moteur
 * @param val pointeur vers la valeur à remplir
 * @return 0 si succès, code d'erreur sinon
 */
__syscall int motors_get(const struct device *dev, enum query q, uint8_t channel, struct sensor_value* val);

static inline int z_impl_motors_set(const struct device *dev, enum query q, uint8_t channel, struct sensor_value* val) {
    __ASSERT_NO_MSG(DEVICE_API_IS(motors, dev));
    return DEVICE_API_GET(motors, dev)->set(dev, q, channel, val);
}
static inline int z_impl_motors_get(const struct device *dev, enum query q, uint8_t channel, struct sensor_value* val) {
    __ASSERT_NO_MSG(DEVICE_API_IS(motors, dev));
    return DEVICE_API_GET(motors, dev)->get(dev, q, channel, val);
}

#ifdef __cplusplus
}
#endif

#include <zephyr/syscalls/motors.h>
#endif //APP_MOTORS_H
