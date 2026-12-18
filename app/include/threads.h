#pragma once
/**
 * @file threads.h
 * @author Awing
 * SPDX-License-Identifier: AGPL-3.0
 * @date 2026-12-18
 * @brief Déclaration des threads du robot.
 */

#include "threads/actions.h"
#include "threads/brain.h"
#include "threads/ihm.h"
#include "threads/motor.h"

/**
 * @brief Namespace contenant les threads du robot ainsi que les fonctions et objets partagés.
 */
namespace threads {

    // Déclaration des threads
    K_THREAD_DEFINE(actions_thread_id, CONFIG_ACTIONS_STACK_SIZE, threads::actions::entrypoint, nullptr, nullptr, nullptr, CONFIG_ACTIONS_PRIORITY, 0, 0);
    K_THREAD_DEFINE(brain_thread_id, CONFIG_BRAIN_STACK_SIZE, threads::brain::entrypoint, nullptr, nullptr, nullptr, CONFIG_BRAIN_PRIORITY, 0, 0);
    K_THREAD_DEFINE(ihm_thread_id, CONFIG_IHM_STACK_SIZE, threads::ihm::entrypoint, nullptr, nullptr, nullptr, CONFIG_IHM_PRIORITY, 0, 0);
    K_THREAD_DEFINE(motor_thread_id, CONFIG_MOTOR_STACK_SIZE, threads::motor::entrypoint, nullptr, nullptr, nullptr, CONFIG_MOTOR_PRIORITY, 0, 0);

}