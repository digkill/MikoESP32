/**
 * @file main.ino
 * @brief Главный файл проекта XiaoZhi AI Assistant
 * 
 * XiaoZhi AI Assistant - голосовой ассистент на ESP32-S3
 * с дисплеем, встроенным динамиком и интеграцией с OpenAI.
 * 
 * Архитектура:
 * - Модульная структура с разделением по функциональности
 * - Машина состояний для управления поведением
 * - Framework-подобная организация кода
 * 
 * @author Refactored for modularity
 * @date 2024
 */

// Подключаем все модули
#include "src/Config.h"
#include "src/Logger.h"
#include "src/Display.h"
#include "src/WiFiManager.h"
#include "src/AudioManager.h"
#include "src/OpenAIClient.h"
#include "src/WakeWord.h"
#include "src/StateMachine.h"

/**
 * @brief Инициализация системы
 * 
 * Выполняет инициализацию всех модулей в правильном порядке:
 * 1. Serial для логирования
 * 2. Дисплей и графика
 * 3. WiFi подключение
 * 4. I2S аудио
 * 5. Машина состояний
 */
void setup() {
  Serial.begin(115200);
  delay(200);
  
  logMsg("SETUP", "Booting XiaoZhi AI Assistant...");
  
  // Инициализация пинов
  pinMode(WAKE_BUTTON_PIN, INPUT_PULLUP);
  pinMode(LCD_BL, OUTPUT);
  digitalWrite(LCD_BL, LOW);
  
  // Выводим инструкцию для пользователя
  Serial.println();
  Serial.println(F("========================================"));
  Serial.println(F("XiaoZhi AI Assistant Ready!"));
  Serial.println(F("Press BOOT button to activate assistant"));
  Serial.println(F("========================================"));
  Serial.println();
  
  // Инициализация дисплея
  if (!initDisplay()) {
    logMsg("SETUP", "Display init failed! Stopping.");
    while (1) delay(1000);
  }
  
  // Рисуем начальный экран
  logMsg("SETUP", "Drawing robot base and eyes...");
  drawRobotBase();
  drawEyes(eyeColors[eyeColorIndex]);
  
  // Подключение к WiFi
  connectWiFi();
  
  // Инициализация аудио
  initI2S();
  
  // Инициализация машины состояний
  initStateMachine();
  
  logMsg("SETUP", "Setup complete. Entering IDLE state.");
}

/**
 * @brief Главный цикл программы
 * 
 * Обновляет машину состояний, которая управляет всем поведением ассистента.
 * Все логика обработки состояний находится в StateMachine.
 */
void loop() {
  // Обновляем машину состояний
  updateStateMachine();
  
  // Небольшая задержка для стабильности
  delay(10);
}
