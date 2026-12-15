//
// Created by awing on 12/8/26.
// SPDX-License-Identifier: AGPL-3.0
//

#include "sensors/Codewheel.h"
#include <zephyr/logging/log.h>
#include <zephyr/sensing/sensing.h>

LOG_MODULE_REGISTER(codewheel, CONFIG_SENSOR_LOG_LEVEL);

namespace motors {

    namespace internal {
        /**
         * @brief Callback interne pour le capteur Codewheel
         *
         * Zephyr appelle périodiquement cette fonction pour mettre à jour la valeur du codeur.
         *
         * @param sensor le sensor Codewheel
         * @param buff un buffer contenant la valeur du codeur
         * @param context un pointeur vers l'objet Codewheel associé au capteur
         */
        static void cb_sensor(sensing_sensor_handle_t sensor, const void *buff, void* context) {
            const struct sensing_sensor_value_q31 value = *static_cast<const struct sensing_sensor_value_q31 *>(buff);
            static_cast<Codewheel*>(context)->setValue(value.readings[0].v);
        }

        static struct sensing_callback_list cb_list = {
            .on_data_event = cb_sensor,
        };
    }

    Codewheel::Codewheel(const struct device *codewheelDevice) : codewheelDevice(codewheelDevice) {
        if (auto ret = sensing_open_sensor_by_dt(codewheelDevice, &internal::cb_list, &codewheelSensor))
            LOG_ERR("Failed to open codewheel sensor: %d", ret);
        cb_list = {
            .on_data_event = internal::cb_sensor,
            .context = this,
        };
    }

    int Codewheel::getValue() const {
        return this->value;
    }
}