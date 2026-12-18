/**
 * @file Codewheel.h
 * @brief Déclaration de la classe Codewheel
 * SPDX-License-Identifier: AGPL-3.0
 * @author Awing
 * @date 2026-12-08
 */

#ifndef APP_CODEWHEEL_H
#define APP_CODEWHEEL_H
#include "zephyr/sensing/sensing.h"

struct device;
namespace motors {

    class Codewheel {
    public:
        /**
         * @brief Constructeur de la classe Codewheel
         * @param codewheelDevice Pointeur vers le périphérique Codewheel associé au moteur de roue
         */
        explicit Codewheel(const struct device *codewheelDevice);

        /**
         * @brief Obtient la valeur du codeur pour le moteur de roue
         * @return La valeur du codeur (nombre d'impulsions)
         */
        [[nodiscard]] int getValue() const;

        /**
         * @brief Définit la valeur du codeur pour le moteur de roue
         * @param val La valeur à définir pour le codeur (nombre d'impulsions)
         */
        void setValue(const int val){this->value=val;}

    private:
        const struct device* codewheelDevice; /// Pointeur vers le périphérique Codewheel associé au moteur de roue
        int value{0}; /// Valeur du codeur (nombre d'impulsions)
        sensing_sensor_handle_t codewheelSensor{};
        struct sensing_callback_list cb_list; /// Liste des callbacks pour le capteur Codewheel, celle-ci doit être statique, ce qui implique que toutes les instances soient statiques
    };
}

#endif //APP_CODEWHEEL_H
