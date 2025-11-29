/**
 * @file ES8311Init.h
 * @brief Инициализация ES8311 Audio Codec через I2C
 * 
 * Упрощенная инициализация ES8311 для Arduino IDE
 */

#ifndef ES8311_INIT_H
#define ES8311_INIT_H

#include <Arduino.h>

/**
 * @brief Инициализирует I2C для ES8311
 * @param sda_pin Пин I2C SDA
 * @param scl_pin Пин I2C SCL
 * @return true если успешно, false при ошибке
 */
bool initES8311I2C(int sda_pin, int scl_pin);

/**
 * @brief Инициализирует ES8311 кодек через I2C
 * @param sample_rate Частота дискретизации (24000)
 * @return true если успешно, false при ошибке
 */
bool initES8311Codec(int sample_rate);

#endif // ES8311_INIT_H

