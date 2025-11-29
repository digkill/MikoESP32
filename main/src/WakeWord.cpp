/**
 * @file WakeWord.cpp
 * @brief Реализация обработки wake-word
 */

#include "WakeWord.h"
#include "Config.h"
#include "Logger.h"

bool wakeWordDetected() {
  // Проверяем нажатие кнопки BOOT (GPIO 0)
  // LOW = нажата (так как используется INPUT_PULLUP)
  if (digitalRead(WAKE_BUTTON_PIN) == LOW) {
    delay(30);  // Дебаунс
    if (digitalRead(WAKE_BUTTON_PIN) == LOW) {
      logMsg("WAKE", "Wake triggered by BOOT button");
      return true;
    }
  }
  return false;
}

String captureUserSpeechAsText() {
  logMsg("LISTEN", "Waiting for text from Serial (15s timeout)");
  Serial.println();
  Serial.println(F(">>> Say something (type text into Serial and press Enter):"));
  
  String line;
  unsigned long start = millis();
  while (millis() - start < SERIAL_INPUT_TIMEOUT_MS) {
    if (Serial.available()) {
      line = Serial.readStringUntil('\n');
      line.trim();
      if (line.length() > 0) {
        logMsg("LISTEN", String("Captured text: \"") + line + "\"");
        return line;
      }
    }
    delay(10);
  }
  
  logMsg("LISTEN", "Timeout, no text received");
  return "";
}

