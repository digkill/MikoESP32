/**
 * @file OpenAIClient.cpp
 * @brief Реализация клиента OpenAI API
 */

#include "OpenAIClient.h"
#include "Config.h"
#include "Logger.h"
#include "WiFiManager.h"
#include "AudioManager.h"
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include "esp_heap_caps.h"

String openaiChat(const String &userText) {
  logMsg("OPENAI", "Starting chat request...");
  
  if (!isWiFiConnected()) {
    logMsg("OPENAI", "WiFi not connected, aborting.");
    return "Сейчас у меня нет подключения к интернету.";
  }
  
  WiFiClientSecure client;
  client.setInsecure();
  client.setTimeout(15000);
  
  logMsg("OPENAI", String("Connecting to proxy: ") + OPENAI_HOST + ":" + OPENAI_PORT);
  if (!client.connect(OPENAI_HOST, OPENAI_PORT)) {
    logMsg("OPENAI", "Connection FAILED");
    return "Server connection failed.";
  }
  logMsg("OPENAI", "Connected OK.");
  
  // Формирование JSON
  logMsg("OPENAI", "Building JSON payload...");
  StaticJsonDocument<1024> doc;
  doc["model"] = OPENAI_MODEL;
  
  JsonArray messages = doc.createNestedArray("messages");
  
  JsonObject sys = messages.createNestedObject();
  sys["role"] = "system";
  sys["content"] = "You are a friendly AI assistant living inside a tiny robot with glowing eyes. "
                   "Answer briefly and clearly. If the user speaks Russian, answer in Russian.";
  
  JsonObject usr = messages.createNestedObject();
  usr["role"] = "user";
  usr["content"] = userText;
  
  String payload;
  if (serializeJson(doc, payload) == 0) {
    logMsg("OPENAI", "serializeJson failed!");
    return "Failed to build request JSON.";
  }
  
  logMsg("OPENAI", "Payload built, length: " + String(payload.length()));
  
  // HTTP запрос
  String request =
      String("POST ") + OPENAI_CHAT_PATH + " HTTP/1.1\r\n" +
      "Host: " + OPENAI_HTTP_HOST + "\r\n" +
      "Authorization: Bearer " + OPENAI_API_KEY + "\r\n" +
      "Content-Type: application/json\r\n" +
      "Content-Length: " + payload.length() + "\r\n" +
      "Connection: close\r\n\r\n" +
      payload;
  
  logMsg("OPENAI", "Sending HTTP request...");
  client.print(request);
  logMsg("OPENAI", "Request sent OK.");
  logMsg("OPENAI", "Waiting for HTTP response...");
  
  // Читаем ответ
  String response;
  unsigned long start = millis();
  
  while (client.connected() || client.available()) {
    if (client.available()) {
      while (client.available()) {
        char c = client.read();
        response += c;
      }
    }
    if (millis() - start > HTTP_RESPONSE_TIMEOUT_MS) {
      logMsg("OPENAI", "Timeout while reading response");
      break;
    }
    delay(1);
  }
  
  delay(100);
  while (client.available()) {
    char c = client.read();
    response += c;
  }
  
  client.stop();
  
  if (response.length() == 0) {
    logMsg("OPENAI", "Empty response or timeout.");
    return "No response from server.";
  }
  
  logMsg("OPENAI", "Response received, length: " + String(response.length()));
  
  int statusEnd = response.indexOf("\r\n");
  if (statusEnd > 0) {
    String statusLine = response.substring(0, statusEnd);
    logMsg("OPENAI", String("HTTP status: ") + statusLine);
  }
  
  int bodyIndex = response.indexOf("\r\n\r\n");
  if (bodyIndex < 0) {
    logMsg("OPENAI", "Bad HTTP header (no CRLFCRLF)");
    return "Bad HTTP response.";
  }
  
  String body = response.substring(bodyIndex + 4);
  body.trim();
  
  // Извлекаем JSON
  if (body.startsWith("{")) {
    // Это уже JSON
  } else {
    int jsonStart = body.indexOf("{");
    if (jsonStart >= 0) {
      body = body.substring(jsonStart);
      int jsonEnd = body.lastIndexOf("}");
      if (jsonEnd >= 0) {
        body = body.substring(0, jsonEnd + 1);
      }
    }
  }
  
  logMsg("OPENAI", "Body length: " + String(body.length()));
  logMsg("OPENAI", "Parsing JSON body...");
  
  StaticJsonDocument<8192> respDoc;
  DeserializationError err = deserializeJson(respDoc, body);
  
  if (err) {
    logMsg("OPENAI", String("JSON parse error: ") + err.c_str());
    int previewLen = min(300, (int)body.length());
    String debugBody = body.substring(0, previewLen);
    logMsg("OPENAI", "Body preview: " + debugBody);
    return "Unable to parse server response.";
  }
  
  logMsg("OPENAI", "JSON parsed OK.");
  
  const char *answer = respDoc["choices"][0]["message"]["content"] | "No answer.";
  logMsg("OPENAI", String("Assistant answer: ") + answer);
  
  return String(answer);
}

bool openaiTTS(const String &text) {
  logMsg("TTS", "Starting TTS request...");
  
  if (!isWiFiConnected()) {
    logMsg("TTS", "WiFi not connected, aborting.");
    return false;
  }
  
  WiFiClientSecure client;
  client.setInsecure();
  client.setTimeout(TTS_AUDIO_TIMEOUT_MS);
  
  logMsg("TTS", String("Connecting to proxy: ") + OPENAI_HOST + ":" + OPENAI_PORT);
  if (!client.connect(OPENAI_HOST, OPENAI_PORT)) {
    logMsg("TTS", "Connection FAILED");
    return false;
  }
  logMsg("TTS", "Connected OK.");
  
  // Формирование JSON для TTS
  logMsg("TTS", "Building JSON payload...");
  StaticJsonDocument<512> doc;
  doc["model"] = "tts-1";
  doc["input"] = text;
  doc["voice"] = OPENAI_TTS_VOICE;
  doc["response_format"] = "pcm";
  doc["speed"] = 1.0;
  
  String payload;
  if (serializeJson(doc, payload) == 0) {
    logMsg("TTS", "serializeJson failed!");
    return false;
  }
  
  logMsg("TTS", "Payload built, length: " + String(payload.length()));
  
  // HTTP запрос
  String request =
      String("POST ") + OPENAI_TTS_PATH + " HTTP/1.1\r\n" +
      "Host: " + OPENAI_HTTP_HOST + "\r\n" +
      "Authorization: Bearer " + OPENAI_API_KEY + "\r\n" +
      "Content-Type: application/json\r\n" +
      "Content-Length: " + payload.length() + "\r\n" +
      "Connection: close\r\n\r\n" +
      payload;
  
  logMsg("TTS", "Sending HTTP request...");
  client.print(request);
  logMsg("TTS", "Request sent OK.");
  logMsg("TTS", "Waiting for HTTP response...");
  
  // Читаем заголовки
  String statusLine = "";
  unsigned long start = millis();
  bool headersComplete = false;
  
  while (client.connected() && millis() - start < 10000 && !headersComplete) {
    if (client.available()) {
      String line = client.readStringUntil('\n');
      line.trim();
      
      if (statusLine.length() == 0) {
        statusLine = line;
        logMsg("TTS", String("HTTP status: ") + statusLine);
      }
      
      if (line.length() == 0) {
        headersComplete = true;
        break;
      }
    }
    delay(1);
  }
  
  if (statusLine.indexOf("200 OK") < 0) {
    logMsg("TTS", "Bad HTTP status: " + statusLine);
    client.stop();
    return false;
  }
  
  logMsg("TTS", "Reading audio data (PCM)...");
  
  // Читаем и воспроизводим аудио
  size_t totalBytesRead = 0;
  uint8_t *audioBuffer = (uint8_t *)heap_caps_malloc(4096, MALLOC_CAP_DMA);
  if (!audioBuffer) {
    logMsg("TTS", "Failed to allocate audio buffer!");
    client.stop();
    return false;
  }
  
  start = millis();
  while (client.connected() || client.available()) {
    if (client.available()) {
      size_t available = client.available();
      size_t toRead = min((size_t)4096, available);
      size_t read = client.readBytes(audioBuffer, toRead);
      
      if (read > 0) {
        // Воспроизводим через AudioManager
        if (playAudioData(audioBuffer, read)) {
          totalBytesRead += read;
        }
        
        // Логируем прогресс каждые 10KB
        if (totalBytesRead % 10240 < read) {
          logMsg("TTS", String("Playing... ") + String(totalBytesRead) + " bytes");
        }
      }
    }
    
    if (millis() - start > TTS_AUDIO_TIMEOUT_MS) {
      logMsg("TTS", "Timeout while reading audio");
      break;
    }
    delay(1);
  }
  
  // Дожидаемся завершения воспроизведения из DMA буфера
  // Примерное время: размер буфера / частота дискретизации
  // DMA буфер: 6 * 240 * 2 байта = 2880 байт = 1440 сэмплов
  // При 24kHz это примерно 60ms
  delay(100);
  
  heap_caps_free(audioBuffer);
  client.stop();
  
  logMsg("TTS", String("Audio playback complete, total bytes: ") + String(totalBytesRead));
  return totalBytesRead > 0;
}

void speakText(const String &text) {
  logMsg("SPEAK", String("Assistant says: ") + text);
  Serial.println("Assistant: " + text);
  
  if (!openaiTTS(text)) {
    logMsg("SPEAK", "TTS failed, text only");
  }
}

