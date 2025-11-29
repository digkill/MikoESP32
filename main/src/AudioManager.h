/**
 * @file AudioManager.h
 * @brief Управление I2S аудио выходом
 * 
 * Модуль отвечает за:
 * - Инициализацию I2S драйвера
 * - Воспроизведение PCM аудио данных
 * - Управление встроенным динамиком
 */

#ifndef AUDIO_MANAGER_H
#define AUDIO_MANAGER_H

#include <Arduino.h>

/**
 * @brief Инициализирует I2S драйвер для встроенного динамика
 * @return true если успешно, false при ошибке
 */
bool initI2S();

/**
 * @brief Воспроизводит PCM аудио данные через I2S
 * @param data Буфер с PCM данными (int16_t, моно, 24kHz)
 * @param samples Количество сэмплов (не байтов!)
 * @return true если успешно, false при ошибке
 */
bool playAudioData(const int16_t* data, size_t samples);

/**
 * @brief Воспроизводит PCM аудио данные через I2S (версия для uint8_t буфера)
 * @param data Буфер с PCM данными (байты)
 * @param len Размер данных в байтах
 * @return true если успешно, false при ошибке
 */
bool playAudioData(uint8_t *data, size_t len);

/**
 * @brief Устанавливает громкость воспроизведения
 * @param volume Громкость от 0 до 100 (100 = максимум)
 */
void setAudioVolume(int volume);

/**
 * @brief Получает текущую громкость
 * @return Громкость от 0 до 100
 */
int getAudioVolume();

#endif // AUDIO_MANAGER_H
