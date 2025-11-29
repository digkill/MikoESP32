/**
 * @file Logger.h
 * @brief Система логирования с тегами и временными метками
 * 
 * Простая система логирования для отладки и мониторинга работы системы.
 * Выводит логи в формате: [время ms][TAG] сообщение
 */

#ifndef LOGGER_H
#define LOGGER_H

#include <Arduino.h>

/**
 * @brief Логирует сообщение с тегом
 * @param tag Тег модуля (например, "WIFI", "OPENAI", "AUDIO")
 * @param msg Текст сообщения
 */
void logMsg(const char *tag, const String &msg);

/**
 * @brief Логирует сообщение с тегом (перегрузка для const char*)
 * @param tag Тег модуля
 * @param msg Текст сообщения
 */
void logMsg(const char *tag, const char *msg);

#endif // LOGGER_H

