/**
 * @file StateMachine.h
 * @brief Машина состояний ассистента
 * 
 * Управляет состояниями ассистента:
 * - IDLE: ожидание, анимация глаз
 * - LISTENING: захват пользовательского ввода
 * - THINKING: отправка запроса к OpenAI
 * - SPEAKING: генерация и воспроизведение речи
 */

#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H

#include <Arduino.h>

/**
 * @brief Состояния ассистента
 */
enum AssistantState {
  STATE_IDLE,      // Ожидание, анимация глаз
  STATE_LISTENING, // Захват пользовательского ввода
  STATE_THINKING,  // Обработка запроса
  STATE_SPEAKING   // Воспроизведение ответа
};

/**
 * @brief Инициализирует машину состояний
 */
void initStateMachine();

/**
 * @brief Обновляет машину состояний (вызывать в loop())
 */
void updateStateMachine();

/**
 * @brief Получает текущее состояние
 * @return Текущее состояние
 */
AssistantState getCurrentState();

#endif // STATE_MACHINE_H

