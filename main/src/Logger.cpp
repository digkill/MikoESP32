/**
 * @file Logger.cpp
 * @brief Реализация системы логирования
 */

#include "Logger.h"

void logMsg(const char *tag, const String &msg) {
  Serial.print('[');
  Serial.print(millis());
  Serial.print(" ms][");
  Serial.print(tag);
  Serial.print("] ");
  Serial.println(msg);
}

void logMsg(const char *tag, const char *msg) {
  Serial.print('[');
  Serial.print(millis());
  Serial.print(" ms][");
  Serial.print(tag);
  Serial.print("] ");
  Serial.println(msg);
}

