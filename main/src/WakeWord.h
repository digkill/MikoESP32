/**
 * @file WakeWord.h
 * @brief Обработка wake-word (пробуждение ассистента)
 * 
 * Модуль отвечает за:
 * - Обнаружение wake-word (сейчас через кнопку BOOT)
 * - Захват пользовательского ввода (через Serial)
 */

#ifndef WAKE_WORD_H
#define WAKE_WORD_H

#include <Arduino.h>

/**
 * @brief Проверяет, обнаружен ли wake-word
 * @return true если wake-word обнаружен, false иначе
 */
bool wakeWordDetected();

/**
 * @brief Захватывает текст пользователя из Serial
 * @return Текст пользователя или пустая строка при таймауте
 */
String captureUserSpeechAsText();

#endif // WAKE_WORD_H

