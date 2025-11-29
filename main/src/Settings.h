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
extern const int I2S_MCLK_PIN;  // Master Clock (MCLK) - важен для ES8311!
extern const int I2S_PA_PIN;  // Power Amplifier (усилитель) - включает динамик

/* ============================================================
 * Настройки ES8311 Audio Codec
 * ============================================================ */
extern const bool USE_ES8311_INIT;  // true = инициализировать ES8311 через I2C, false = прямой I2S
extern const int ES8311_I2C_SDA_PIN;  // I2C SDA для управления ES8311 (GPIO15)
extern const int ES8311_I2C_SCL_PIN;  // I2C SCL для управления ES8311 (GPIO14)

/* ============================================================
 * Пины управления
 * ============================================================ */
extern const int WAKE_BUTTON_PIN;

/* ============================================================
 * Пины SD карты (SDMMC)
 * ============================================================ */
extern const int SDMMC_CLK;
extern const int SDMMC_CMD;
extern const int SDMMC_D0;
extern const int SDMMC_D3;

#endif // SETTINGS_H

