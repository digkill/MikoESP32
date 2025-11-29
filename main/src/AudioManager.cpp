/**
 * @file AudioManager.cpp
 * @brief Реализация управления I2S аудио
 * 
 * Использует старый I2S API с конвертацией в int32_t, как в примерах XiaoZhi
 * для совместимости с Arduino IDE
 */

#include "AudioManager.h"
#include "Config.h"
#include "Logger.h"
#include "Settings.h"
#include "ES8311Init.h"
#include "driver/i2s.h"
#include "driver/gpio.h"
#include <cmath>

// Флаг инициализации
static bool i2s_initialized_ = false;

// Громкость (0-100, 100 = максимум)
static int output_volume_ = AUDIO_OUTPUT_VOLUME;

bool initI2S() {
  logMsg("AUDIO", "========================================");
  logMsg("AUDIO", "Initializing I2S for built-in speaker...");
  logMsg("AUDIO", String("Configuring pins: BCLK=") + String(I2S_BCLK_PIN) + 
         ", LRCLK=" + String(I2S_LRCLK_PIN) + ", DOUT=" + String(I2S_DOUT_PIN) +
         ", MCLK=" + String(I2S_MCLK_PIN) + ", PA=" + String(I2S_PA_PIN));
  
  if (USE_ES8311_INIT) {
    logMsg("AUDIO", "ES8311 initialization enabled (via I2C)");
    logMsg("AUDIO", String("ES8311 I2C pins: SDA=") + String(ES8311_I2C_SDA_PIN) + 
           ", SCL=" + String(ES8311_I2C_SCL_PIN));
    
    // Инициализация I2C для ES8311
    if (!initES8311I2C(ES8311_I2C_SDA_PIN, ES8311_I2C_SCL_PIN)) {
      logMsg("AUDIO", "ES8311 I2C initialization FAILED! Continuing without codec init...");
    } else {
      // Инициализация ES8311 кодек
      if (!initES8311Codec(I2S_SAMPLE_RATE)) {
        logMsg("AUDIO", "ES8311 codec initialization FAILED! Continuing without codec init...");
      } else {
        logMsg("AUDIO", "ES8311 codec initialized successfully!");
      }
    }
  } else {
    logMsg("AUDIO", "ES8311 initialization disabled - using direct I2S");
  }
  
  // Инициализация PA пина (Power Amplifier - усилитель динамика)
  logMsg("AUDIO", "Initializing PA pin (Power Amplifier)...");
  gpio_set_direction((gpio_num_t)I2S_PA_PIN, GPIO_MODE_OUTPUT);
  gpio_set_level((gpio_num_t)I2S_PA_PIN, 1);  // Включаем усилитель
  logMsg("AUDIO", "PA pin enabled (speaker amplifier ON)");
  
  // Удаляем драйвер, если уже установлен
  if (i2s_initialized_) {
    logMsg("AUDIO", "Uninstalling existing I2S driver...");
    i2s_driver_uninstall(I2S_NUM_0);
    i2s_initialized_ = false;
    delay(50);
  }
  
  // Конфигурация для ES8311 Audio Codec
  // Пробуем стерео формат - ES8311 может требовать стерео даже для моно выхода
  i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
    .sample_rate = I2S_SAMPLE_RATE,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,  // 16-bit PCM
    .channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT,  // Стерео формат (ES8311 может требовать стерео)
    .communication_format = I2S_COMM_FORMAT_STAND_I2S,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 6,   // Как в примерах (AUDIO_CODEC_DMA_DESC_NUM)
    .dma_buf_len = 240,   // Как в примерах (AUDIO_CODEC_DMA_FRAME_NUM)
    .use_apll = false,    // Не используем APLL (может зависать)
    .tx_desc_auto_clear = true,
    .fixed_mclk = 0
  };
  
  logMsg("AUDIO", String("I2S config: sample_rate=") + String(I2S_SAMPLE_RATE) + 
         ", bits=16, channels=STEREO, format=STAND_I2S");
  
  logMsg("AUDIO", "Installing I2S driver...");
  esp_err_t err = i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
  if (err != ESP_OK) {
    logMsg("AUDIO", String("I2S driver install FAILED, error: ") + String(err));
    return false;
  }
  logMsg("AUDIO", "I2S driver installed OK.");
  
  // Настройка пинов
  // ВАЖНО: порядок полей должен соответствовать объявлению структуры!
  i2s_pin_config_t pin_config = {
    .mck_io_num = I2S_MCLK_PIN,  // MCLK важен для ES8311! (должен быть первым)
    .bck_io_num = I2S_BCLK_PIN,
    .ws_io_num = I2S_LRCLK_PIN,
    .data_out_num = I2S_DOUT_PIN,
    .data_in_num = I2S_PIN_NO_CHANGE
  };
  
  logMsg("AUDIO", String("Setting I2S pins (including MCLK=") + String(I2S_MCLK_PIN) + ")...");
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
  logMsg("AUDIO", "========================================");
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
  // output_volume_: 0-100
  // Используем квадратичную кривую для лучшего восприятия громкости
  double volume_ratio = double(output_volume_) / 100.0;
  double volume_gain = volume_ratio * volume_ratio;  // Квадратичная кривая
  
  // Конвертируем моно в стерео (дублируем канал)
  // ES8311 требует стерео формат, даже если мы воспроизводим моно
  size_t stereo_samples = samples * 2;  // Стерео = 2 канала
  
  // Выделяем буфер для стерео данных
  static int16_t* stereo_buffer = nullptr;
  static size_t stereo_buffer_size = 0;
  
  if (stereo_buffer_size < stereo_samples) {
    if (stereo_buffer) {
      free(stereo_buffer);
    }
    stereo_buffer = (int16_t*)malloc(stereo_samples * sizeof(int16_t));
    if (!stereo_buffer) {
      logMsg("AUDIO", "Failed to allocate stereo buffer!");
      return false;
    }
    stereo_buffer_size = stereo_samples;
  }
  
  // Конвертируем моно в стерео и применяем громкость
  for (size_t i = 0; i < samples; i++) {
    double amplified = double(data[i]) * volume_gain;
    
    // Ограничиваем диапазон int16_t
    int16_t sample_value;
    if (amplified > INT16_MAX) {
      sample_value = INT16_MAX;
    } else if (amplified < INT16_MIN) {
      sample_value = INT16_MIN;
    } else {
      sample_value = static_cast<int16_t>(amplified);
    }
    
    // Дублируем моно сэмпл в оба канала стерео
    stereo_buffer[i * 2] = sample_value;      // Левый канал
    stereo_buffer[i * 2 + 1] = sample_value;   // Правый канал
  }
  
  size_t bytes_written = 0;
  size_t bytes_to_write = stereo_samples * sizeof(int16_t);
  
  // Используем i2s_write для записи PCM данных (16-bit стерео)
  // portMAX_DELAY означает ждать бесконечно, пока данные не запишутся
  esp_err_t err = i2s_write(I2S_NUM_0, stereo_buffer, bytes_to_write, &bytes_written, portMAX_DELAY);
  
  if (err != ESP_OK) {
    logMsg("AUDIO", String("I2S write error: ") + String(err) + String(" (code: ") + String((int)err) + ")");
    return false;
  }
  
  if (bytes_written != bytes_to_write) {
    logMsg("AUDIO", String("I2S write incomplete: ") + String(bytes_written) + "/" + String(bytes_to_write) + " bytes");
    return false;
  }
  
  // Периодическое логирование для диагностики (каждые 10000 сэмплов)
  static size_t total_samples_written = 0;
  total_samples_written += samples;
  if (total_samples_written % 10000 < samples) {
    logMsg("AUDIO", String("Written ") + String(total_samples_written) + " samples total");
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
