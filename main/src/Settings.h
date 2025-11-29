/**
 * @file Settings.h
 * @brief Настройки пинов и аппаратной конфигурации
 * 
 * Этот файл содержит настройки пинов для всех периферийных устройств.
 * Изменяйте значения здесь для настройки под ваше оборудование.
 */

#ifndef SETTINGS_H
#define SETTINGS_H

/* ============================================================
 * Пины дисплея (GC9A01 240x240)
 * ============================================================ */
extern const int TFT_MOSI;
extern const int TFT_SCLK;
extern const int TFT_CS;
extern const int TFT_DC;
extern const int TFT_RST;
extern const int LCD_BL;

/* ============================================================
 * Пины I2S Audio для встроенного динамика
 * ============================================================ */
extern const int I2S_BCLK_PIN;
extern const int I2S_LRCLK_PIN;
extern const int I2S_DOUT_PIN;

/* ============================================================
 * Пины управления
 * ============================================================ */
extern const int WAKE_BUTTON_PIN;

#endif // SETTINGS_H

