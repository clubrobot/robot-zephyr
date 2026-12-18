#pragma once
/**
 * @file brain.h
 * @ingroup threads
 * @author Awing
 * SPDX-License-Identifier: AGPL-3.0
 * @date 2026-12-17
 * @brief Thread de réflexion du robot.
 */

/**
 * @brief Namespace contenant le thread de réflexion du robot ainsi que ses fonctions associées.
 */
namespace threads::brain {

    /**
     * @brief La fonction d'entrée du thread de réflexion du robot. Cette fonction est appelée lorsque le thread est démarré et ne retourne jamais.
     * Elle prend trois paramètres de type void* qui peuvent être utilisés pour passer des données au thread lors de sa création.
     * @param p1
     * @param p2
     * @param p3
     */
    [[noreturn]] void entrypoint(void * p1, void * p2, void * p3);
}