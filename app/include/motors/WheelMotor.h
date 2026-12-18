/**
 * @file WheelMotor.h
 * @ingroup motors
 * @authors awing
 * @date 2026-12-07
 * @brief Définition de la classe WheelMotor pour contrôler un moteur de roue
 * SPDX-License-Identifier: AGPL-3.0
 */

#ifndef APP_WHEELMOTOR_H
#define APP_WHEELMOTOR_H

struct device;

/// @addtogroup motors
/// @{
/**
 * @brief Espace de noms pour les fonctionnalités liées aux moteurs
 */
namespace motors {
    /**
     * @brief Classe représentant un moteur de roue
     *
     * Cette classe encapsule les fonctionnalités nécessaires pour contrôler un moteur de roue
     * en utilisant le driver DRV8844. Elle permet de définir la vitesse du moteur et d'activer
     * ou désactiver le moteur selon les besoins.
     */
    class WheelMotor{
    public:
        /**
         * @brief Constructeur de la classe WheelMotor
         * @param drv8844 Pointeur vers le périphérique DRV8844 associé au moteur de roue
         * @param channel Canal du DRV8844 utilisé pour le moteur de roue
         */
        explicit WheelMotor(const struct device *drv8844, const int channel = 0) : drv8844(drv8844), channel(channel) {}

        /**
         * @brief Définit la vitesse du moteur de roue
         * @param speed Vitesse souhaitée (valeur flottante entre -1.0 et 1.0)
         * @return 0 si la vitesse a été définie avec succès, sinon un code d'erreur
         */
        int setSpeed(float speed); // NOLINT(*-use-nodiscard)

        /**
         * @brief Vérifie si le moteur de roue est activé
         * @return true si le moteur est activé, false sinon
         */
        [[nodiscard]] bool isEnabled() const { return enabled; }

        /**
         * @brief Désactive le moteur de roue
         * @return 0 si le moteur a été désactivé avec succès, sinon un code d'erreur
         */
        int disable();

    private:
        const struct device *drv8844; /// Pointeur vers le périphérique DRV8844 associé au moteur de roue
        const uint8_t channel{0};     /// Canal du DRV8844 utilisé pour le moteur de roue
        bool enabled = false;
    };
} // namespace motors
///@}
#endif //APP_WHEELMOTOR_H
