/**
 * @file Settings.cpp
 * @brief Определения настроек пинов
 * 
 * ИЗМЕНЯЙТЕ ЗНАЧЕНИЯ ЗДЕСЬ для настройки под ваше оборудование
 */

#include "Settings.h"

/* ============================================================
 * Пины дисплея (GC9A01 240x240)
 * ============================================================ */
const int TFT_MOSI = 2;
const int TFT_SCLK = 4;
const int TFT_CS   = 5;
const int TFT_DC   = 47;
const int TFT_RST  = 38;
const int LCD_BL   = 42;

/* ============================================================
 * Пины I2S Audio для встроенного динамика (ES8311 Codec)
 * ============================================================ */
// Официальные пины из xiaozhi-esp32 config.h для ESP32-S3 1.28" DeepSeek XiaoZhi AI:
// Схема показывает ES8311 кодек с I2C управлением (SCL=GPIO14, SDA=GPIO15)
// I2S пины для аудио выхода:
const int I2S_BCLK_PIN   = 9;   // Bit Clock (BCLK/SCLK) - GPIO_NUM_9
const int I2S_LRCLK_PIN  = 45;  // Left/Right Clock / Word Select (LRCLK/WS) - GPIO_NUM_45
const int I2S_DOUT_PIN   = 8;   // Data Out (DOUT) - GPIO_NUM_8
const int I2S_PA_PIN     = 46;  // Power Amplifier (усилитель) - GPIO_NUM_46 - ВАЖНО для включения динамика!
const int I2S_MCLK_PIN   = 16;  // Master Clock (MCLK) - GPIO_NUM_16 (опционально, но рекомендуется для ES8311)

/* ============================================================
 * Настройки ES8311 Audio Codec
 * ============================================================ */
// Флаг использования инициализации ES8311 через I2C
// true = инициализировать ES8311 кодек через I2C (рекомендуется)
// false = использовать прямой I2S без инициализации кодек (для отладки)
const bool USE_ES8311_INIT = true;  // Измените на true для использования ES8311 инициализации

// Пины I2C для управления ES8311 (из схемы и конфигурации)
const int ES8311_I2C_SDA_PIN = 15;  // I2C SDA - GPIO15 (из схемы)
const int ES8311_I2C_SCL_PIN = 14;  // I2C SCL - GPIO14 (из схемы)

// Альтернативные варианты (раскомментируйте если основной не работает):
// Вариант 2 (из ESPHome конфигурации):
// const int I2S_BCLK_PIN   = 15;  // GPIO15
// const int I2S_LRCLK_PIN  = 16;  // GPIO16
// const int I2S_DOUT_PIN   = 7;   // GPIO7

// Вариант 3 (старые настройки):
// const int I2S_BCLK_PIN   = 46;
// const int I2S_LRCLK_PIN  = 45;
// const int I2S_DOUT_PIN   = 21;

/* ============================================================
 * Пины управления
 * ============================================================ */
const int WAKE_BUTTON_PIN = 0;  // BOOT-кнопка для wake-word

/* ============================================================
 * Пины SD карты (SDMMC)
 * ============================================================ */
const int SDMMC_CLK = 17;  // SDMMC_CLK - GPIO 17
const int SDMMC_CMD = 18;  // SDMMC_CMD - GPIO 18
const int SDMMC_D0  = 21;  // SDMMC_D0  - GPIO 21
const int SDMMC_D3  = 13;  // SDMMC_D3  - GPIO 13

