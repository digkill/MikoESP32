/**
 * @file Config.h
 * @brief Конфигурация проекта - все константы, пины и настройки
 * 
 * Этот файл содержит все настройки проекта. Изменяйте значения здесь
 * для настройки под ваше оборудование и сеть.
 */

#ifndef CONFIG_H
#define CONFIG_H

// Подключаем файл с секретными данными
// Если файл не существует, будет ошибка компиляции
// Скопируйте ConfigSecrets.h.example в ConfigSecrets.h и заполните своими данными
#include "ConfigSecrets.h"

// Подключаем настройки пинов
#include "Settings.h"

/* ============================================================
 * OpenAI API настройки (публичные) - объявления
 * ============================================================ */
// Порт прокси-сервера
extern const int OPENAI_PORT;

// API endpoints
extern const char *OPENAI_CHAT_PATH;
extern const char *OPENAI_TTS_PATH;

// Модели и параметры
extern const char *OPENAI_MODEL;
extern const char *OPENAI_TTS_VOICE;

/* ============================================================
 * Параметры I2S Audio
 * ============================================================ */
#define I2S_SAMPLE_RATE 24000  // 24kHz - соответствует OpenAI TTS PCM формату
#define I2S_BITS_PER_SAMPLE I2S_BITS_PER_SAMPLE_16BIT

/* ============================================================
 * Параметры дисплея
 * ============================================================ */
#define DISPLAY_ROTATION 3
#define DISPLAY_WIDTH   240
#define DISPLAY_HEIGHT  240
#define DISPLAY_SPI_FREQ 80000000

/* ============================================================
 * Таймауты и задержки
 * ============================================================ */
#define WIFI_CONNECT_TIMEOUT_MS 10000  // 10 секунд
#define SERIAL_INPUT_TIMEOUT_MS 15000  // 15 секунд для ввода текста
#define HTTP_RESPONSE_TIMEOUT_MS 20000 // 20 секунд для HTTP ответа
#define TTS_AUDIO_TIMEOUT_MS 30000     // 30 секунд для TTS аудио

/* ============================================================
 * Аудио настройки
 * ============================================================ */
#define AUDIO_OUTPUT_VOLUME 100  // Громкость 0-100 (100 = максимум)

#endif // CONFIG_H

