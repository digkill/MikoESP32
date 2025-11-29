/**
 * @file AudioManager.cpp
 * @brief Реализация управления I2S аудио
 * 
 * Использует старый I2S API (driver/i2s.h) с настройками из примеров XiaoZhi
 * для совместимости с Arduino IDE
 */

#include "AudioManager.h"
#include "Config.h"
#include "Logger.h"
#include "driver/i2s.h"
#include <cmath>

// Флаг инициализации
static bool i2s_initialized_ = false;

// Громкость (0-100, 100 = максимум)
static int output_volume_ = AUDIO_OUTPUT_VOLUME;

bool initI2S() {
  logMsg("AUDIO", "Initializing I2S for built-in speaker...");
  logMsg("AUDIO", String("Configuring pins: BCLK=") + String(I2S_BCLK_PIN) + 
         ", LRCLK=" + String(I2S_LRCLK_PIN) + ", DOUT=" + String(I2S_DOUT_PIN));
  
  // Удаляем драйвер, если уже установлен
  if (i2s_initialized_) {
    logMsg("AUDIO", "Uninstalling existing I2S driver...");
    i2s_driver_uninstall(I2S_NUM_0);
    i2s_initialized_ = false;
    delay(50);
  }
  
  // Конфигурация на основе примеров XiaoZhi (no_audio_codec)
  // Используем настройки для моно 16-bit PCM
  i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
    .sample_rate = I2S_SAMPLE_RATE,
    .bits_per_sample = I2S_BITS_PER_SAMPLE,
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,  // Моно, только левый канал
    .communication_format = I2S_COMM_FORMAT_STAND_I2S,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 6,   // Как в примерах (AUDIO_CODEC_DMA_DESC_NUM)
    .dma_buf_len = 240,   // Как в примерах (AUDIO_CODEC_DMA_FRAME_NUM)
    .use_apll = false,    // Не используем APLL (может зависать)
    .tx_desc_auto_clear = true,
    .fixed_mclk = 0
  };
  
  logMsg("AUDIO", "Installing I2S driver...");
  esp_err_t err = i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
  if (err != ESP_OK) {
    logMsg("AUDIO", String("I2S driver install FAILED, error: ") + String(err));
    return false;
  }
  logMsg("AUDIO", "I2S driver installed OK.");
  
  // Настройка пинов
  i2s_pin_config_t pin_config = {
    .bck_io_num = I2S_BCLK_PIN,
    .ws_io_num = I2S_LRCLK_PIN,
    .data_out_num = I2S_DOUT_PIN,
    .data_in_num = I2S_PIN_NO_CHANGE
  };
  
  err = i2s_set_pin(I2S_NUM_0, &pin_config);
  if (err != ESP_OK) {
    logMsg("AUDIO", String("I2S pin config FAILED, error: ") + String(err));
    i2s_driver_uninstall(I2S_NUM_0);
    return false;
  }
  logMsg("AUDIO", "I2S pins configured OK.");
  
  i2s_initialized_ = true;
  
  // Устанавливаем максимальную громкость
  output_volume_ = AUDIO_OUTPUT_VOLUME;
  logMsg("AUDIO", String("I2S initialization complete! Volume: ") + String(output_volume_) + "%");
  return true;
}

bool playAudioData(const int16_t* data, size_t samples) {
  if (!i2s_initialized_) {
    logMsg("AUDIO", "I2S not initialized!");
    return false;
  }
  
  if (data == nullptr || samples == 0) {
    return false;
  }
  
  // Применяем громкость (как в примерах XiaoZhi)
  // output_volume_: 0-100, 100 = максимум
  // Для максимальной громкости используем прямое усиление
  // Используем квадратичную кривую для лучшего восприятия громкости
  double volume_ratio = double(output_volume_) / 100.0;
  double volume_gain = volume_ratio * volume_ratio;  // Квадратичная кривая
  
  // Выделяем буфер для усиленных данных
  // Используем статический буфер для избежания частых аллокаций
  static int16_t* volume_buffer = nullptr;
  static size_t volume_buffer_size = 0;
  
  if (volume_buffer_size < samples) {
    if (volume_buffer) {
      free(volume_buffer);
    }
    volume_buffer = (int16_t*)malloc(samples * sizeof(int16_t));
    if (!volume_buffer) {
      logMsg("AUDIO", "Failed to allocate volume buffer!");
      return false;
    }
    volume_buffer_size = samples;
  }
  
  // Применяем усиление к каждому сэмплу
  for (size_t i = 0; i < samples; i++) {
    double amplified = double(data[i]) * volume_gain;
    
    // Ограничиваем диапазон int16_t
    if (amplified > INT16_MAX) {
      volume_buffer[i] = INT16_MAX;
    } else if (amplified < INT16_MIN) {
      volume_buffer[i] = INT16_MIN;
    } else {
      volume_buffer[i] = static_cast<int16_t>(amplified);
    }
  }
  
  size_t bytes_written = 0;
  size_t bytes_to_write = samples * sizeof(int16_t);
  
  // Используем i2s_write для записи PCM данных
  // portMAX_DELAY означает ждать бесконечно, пока данные не запишутся
  esp_err_t err = i2s_write(I2S_NUM_0, volume_buffer, bytes_to_write, &bytes_written, portMAX_DELAY);
  
  if (err != ESP_OK) {
    logMsg("AUDIO", String("I2S write error: ") + String(err));
    return false;
  }
  
  if (bytes_written != bytes_to_write) {
    logMsg("AUDIO", String("I2S write incomplete: ") + String(bytes_written) + "/" + String(bytes_to_write));
    return false;
  }
  
  return true;
}

bool playAudioData(uint8_t *data, size_t len) {
  if (data == nullptr || len == 0) {
    return false;
  }
  
  // Конвертируем байты в сэмплы (PCM 16-bit = 2 байта на сэмпл)
  size_t samples = len / sizeof(int16_t);
  const int16_t* samples_data = reinterpret_cast<const int16_t*>(data);
  
  return playAudioData(samples_data, samples);
}

void setAudioVolume(int volume) {
  if (volume < 0) volume = 0;
  if (volume > 100) volume = 100;
  output_volume_ = volume;
  logMsg("AUDIO", String("Audio volume set to: ") + String(output_volume_) + "%");
}

int getAudioVolume() {
  return output_volume_;
}

