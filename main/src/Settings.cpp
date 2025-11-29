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
 * Пины I2S Audio для встроенного динамика
 * ============================================================ */
// Вариант 1 (рекомендуется - не конфликтуют с дисплеем):
// const int I2S_BCLK_PIN   = 46;  // Bit Clock
// const int I2S_LRCLK_PIN  = 45;  // Left/Right Clock / Word Select  
// const int I2S_DOUT_PIN   = 21;  // Data Out

// Вариант 2 (стандартные ESP32-S3, раскомментируйте если вариант 1 не работает):
const int I2S_BCLK_PIN   = 17;
const int I2S_LRCLK_PIN  = 18;
const int I2S_DOUT_PIN   = 19;

// Вариант 3 (альтернативные):
// const int I2S_BCLK_PIN   = 4;
// const int I2S_LRCLK_PIN  = 5;
// const int I2S_DOUT_PIN   = 2;

/* ============================================================
 * Пины управления
 * ============================================================ */
const int WAKE_BUTTON_PIN = 0;  // BOOT-кнопка для wake-word

