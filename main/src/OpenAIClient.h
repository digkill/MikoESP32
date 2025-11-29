/**
 * @file OpenAIClient.h
 * @brief Клиент для работы с OpenAI API (Chat и TTS)
 * 
 * Модуль предоставляет функции для:
 * - Отправки запросов к OpenAI Chat API
 * - Генерации речи через OpenAI TTS API
 * - Работы через прокси-сервер
 */

#ifndef OPENAI_CLIENT_H
#define OPENAI_CLIENT_H

#include <Arduino.h>

/**
 * @brief Отправляет запрос к OpenAI Chat API
 * @param userText Текст пользователя
 * @return Ответ ассистента или сообщение об ошибке
 */
String openaiChat(const String &userText);

/**
 * @brief Генерирует речь через OpenAI TTS API
 * @param text Текст для озвучки
 * @return true если успешно, false при ошибке
 */
bool openaiTTS(const String &text);

/**
 * @brief Озвучивает текст (TTS + вывод в Serial)
 * @param text Текст для озвучки
 */
void speakText(const String &text);

#endif // OPENAI_CLIENT_H

