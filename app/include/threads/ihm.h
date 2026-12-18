#pragma once
/**
 * @file ihm.h
 * @ingroup threads
 * @author Awing
 * SPDX-License-Identifier: AGPL-3.0
 * @date 2026-12-17
 * @brief Thread d'interface homme-machine du robot.
 */

/**
 * @brief Namespace contenant le thread d'interface homme-machine du robot ainsi que ses fonctions associées.
 */
namespace threads::ihm {
    /**
     * @brief La fonction d'entrée du thread d'interface homme-machine du robot. Cette fonction est appelée lorsque le thread est démarré et ne retourne jamais.
     * Elle prend trois paramètres de type void* qui peuvent être utilisés pour passer des données au thread lors de sa création.
     * @param p1
     * @param p2
     * @param p3
     */
    [[noreturn]] void entrypoint(void * p1, void * p2, void * p3);
}