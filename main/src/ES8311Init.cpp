/**
 * @file ES8311Init.cpp
 * @brief Реализация инициализации ES8311 Audio Codec
 * 
 * Упрощенная версия для Arduino IDE
 * ES8311 требует инициализации через I2C для работы
 */

#include "ES8311Init.h"
#include "Logger.h"
#include <Arduino.h>
#include <Wire.h>

// Адрес ES8311 по умолчанию
#define ES8311_I2C_ADDR 0x18

// Базовые регистры ES8311 для включения выхода
#define ES8311_REG_00_CLK_MANAGER 0x00
#define ES8311_REG_01_CLK_MANAGER 0x01
#define ES8311_REG_0D_ADC_MANAGER 0x0D
#define ES8311_REG_0F_DAC_MANAGER 0x0F
#define ES8311_REG_37_DAC_MANAGER 0x37
#define ES8311_REG_38_DAC_MANAGER 0x38
#define ES8311_REG_3A_DAC_MANAGER 0x3A
#define ES8311_REG_3B_DAC_MANAGER 0x3B
#define ES8311_REG_3C_DAC_MANAGER 0x3C
#define ES8311_REG_3D_DAC_MANAGER 0x3D
#define ES8311_REG_43_ANALOG_SYS 0x43
#define ES8311_REG_44_ANALOG_SYS 0x44
#define ES8311_REG_45_ANALOG_SYS 0x45
#define ES8311_REG_46_ANALOG_SYS 0x46
#define ES8311_REG_47_ANALOG_SYS 0x47
#define ES8311_REG_48_ANALOG_SYS 0x48
#define ES8311_REG_49_ANALOG_SYS 0x49
#define ES8311_REG_4A_ANALOG_SYS 0x4A
#define ES8311_REG_4B_ANALOG_SYS 0x4B
#define ES8311_REG_4C_ANALOG_SYS 0x4C
#define ES8311_REG_4D_ANALOG_SYS 0x4D
#define ES8311_REG_4E_ANALOG_SYS 0x4E
#define ES8311_REG_4F_ANALOG_SYS 0x4F
#define ES8311_REG_50_ANALOG_SYS 0x50
#define ES8311_REG_51_ANALOG_SYS 0x51
#define ES8311_REG_52_ANALOG_SYS 0x52
#define ES8311_REG_53_ANALOG_SYS 0x53

static bool i2c_initialized = false;

bool initES8311I2C(int sda_pin, int scl_pin) {
  if (i2c_initialized) {
    return true;
  }
  
  logMsg("ES8311", String("Initializing I2C for ES8311: SDA=") + String(sda_pin) + ", SCL=" + String(scl_pin));
  
  Wire.begin(sda_pin, scl_pin);
  Wire.setClock(100000);  // 100kHz для надежности
  
  // Проверяем наличие устройства
  Wire.beginTransmission(ES8311_I2C_ADDR);
  uint8_t error = Wire.endTransmission();
  
  if (error != 0) {
    logMsg("ES8311", String("I2C device not found at address 0x") + String(ES8311_I2C_ADDR, HEX) + String(" (error: ") + String(error) + ")");
    return false;
  }
  
  logMsg("ES8311", "I2C initialized OK, device found");
  i2c_initialized = true;
  return true;
}

bool writeES8311Register(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(ES8311_I2C_ADDR);
  Wire.write(reg);
  Wire.write(value);
  uint8_t error = Wire.endTransmission();
  
  if (error != 0) {
    logMsg("ES8311", String("Failed to write register 0x") + String(reg, HEX) + String(" (error: ") + String(error) + ")");
    return false;
  }
  
  return true;
}

bool initES8311Codec(int sample_rate) {
  if (!i2c_initialized) {
    logMsg("ES8311", "I2C not initialized!");
    return false;
  }
  
  logMsg("ES8311", String("Initializing ES8311 codec (sample rate: ") + String(sample_rate) + " Hz)...");
  
  delay(50);  // Задержка после I2C инициализации
  
  // Сброс кодека
  logMsg("ES8311", "Resetting ES8311...");
  if (!writeES8311Register(0x00, 0x80)) {
    logMsg("ES8311", "Failed to reset codec!");
    return false;
  }
  delay(20);
  if (!writeES8311Register(0x00, 0x00)) {
    logMsg("ES8311", "Failed to release reset!");
    return false;
  }
  delay(20);
  
  // Настройка тактирования для 24kHz
  logMsg("ES8311", "Configuring clock...");
  if (!writeES8311Register(ES8311_REG_00_CLK_MANAGER, 0x30)) return false;  // MCLK from MCLKIN, PLL enable
  if (!writeES8311Register(ES8311_REG_01_CLK_MANAGER, 0x00)) return false;  // BCLK and LRCK from MCLK
  
  // Включение DAC
  logMsg("ES8311", "Configuring DAC registers...");
  if (!writeES8311Register(ES8311_REG_0F_DAC_MANAGER, 0x00)) return false;  // DAC disable first
  if (!writeES8311Register(ES8311_REG_37_DAC_MANAGER, 0x08)) return false;  // DAC mute off
  if (!writeES8311Register(ES8311_REG_38_DAC_MANAGER, 0x00)) return false;  // DAC volume L (0dB)
  if (!writeES8311Register(0x39, 0x00)) return false;  // DAC volume R (0dB) - добавлен регистр 0x39
  if (!writeES8311Register(ES8311_REG_3A_DAC_MANAGER, 0x00)) return false;  // DAC volume control
  if (!writeES8311Register(ES8311_REG_3B_DAC_MANAGER, 0x00)) return false;  // DAC volume control
  if (!writeES8311Register(ES8311_REG_3C_DAC_MANAGER, 0x00)) return false;  // DAC volume control
  if (!writeES8311Register(ES8311_REG_3D_DAC_MANAGER, 0x00)) return false;  // DAC volume control
  
  // Настройка аналоговой части для включения выхода
  logMsg("ES8311", "Configuring analog system...");
  if (!writeES8311Register(ES8311_REG_43_ANALOG_SYS, 0x00)) return false;  // Analog system control
  if (!writeES8311Register(ES8311_REG_44_ANALOG_SYS, 0x08)) return false;  // Enable DAC output
  if (!writeES8311Register(ES8311_REG_45_ANALOG_SYS, 0x00)) return false;  // Analog system
  if (!writeES8311Register(ES8311_REG_46_ANALOG_SYS, 0x00)) return false;  // Analog system
  if (!writeES8311Register(ES8311_REG_47_ANALOG_SYS, 0x00)) return false;  // Analog system
  if (!writeES8311Register(ES8311_REG_48_ANALOG_SYS, 0x00)) return false;  // Analog system
  if (!writeES8311Register(ES8311_REG_49_ANALOG_SYS, 0x00)) return false;  // Analog system
  if (!writeES8311Register(ES8311_REG_4A_ANALOG_SYS, 0x00)) return false;  // Analog system
  if (!writeES8311Register(ES8311_REG_4B_ANALOG_SYS, 0x00)) return false;  // Analog system
  if (!writeES8311Register(ES8311_REG_4C_ANALOG_SYS, 0x00)) return false;  // Analog system
  if (!writeES8311Register(ES8311_REG_4D_ANALOG_SYS, 0x00)) return false;  // Analog system
  if (!writeES8311Register(ES8311_REG_4E_ANALOG_SYS, 0x00)) return false;  // Analog system
  if (!writeES8311Register(ES8311_REG_4F_ANALOG_SYS, 0x00)) return false;  // Analog system
  if (!writeES8311Register(ES8311_REG_50_ANALOG_SYS, 0x00)) return false;  // Analog system
  if (!writeES8311Register(ES8311_REG_51_ANALOG_SYS, 0x00)) return false;  // Analog system
  if (!writeES8311Register(ES8311_REG_52_ANALOG_SYS, 0x00)) return false;  // Analog system
  if (!writeES8311Register(ES8311_REG_53_ANALOG_SYS, 0x00)) return false;  // Analog system
  
  // Включение DAC и снятие mute
  logMsg("ES8311", "Enabling DAC output...");
  if (!writeES8311Register(ES8311_REG_0F_DAC_MANAGER, 0x03)) {
    logMsg("ES8311", "Failed to enable DAC!");
    return false;
  }
  
  delay(10);
  
  logMsg("ES8311", "ES8311 codec initialized successfully!");
  return true;
}

