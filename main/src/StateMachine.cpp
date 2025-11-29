/**
 * @file StateMachine.cpp
 * @brief Реализация машины состояний
 */

#include "StateMachine.h"
#include "Logger.h"
#include "WakeWord.h"
#include "Display.h"
#include "OpenAIClient.h"

// Текущее и предыдущее состояние
static AssistantState state = STATE_IDLE;
static AssistantState prevState = STATE_IDLE;

// Глобальный текст пользователя
static String g_lastUserText;

void initStateMachine() {
  state = STATE_IDLE;
  prevState = STATE_IDLE;
  g_lastUserText = "";
  logMsg("STATE", "State machine initialized");
}

void updateStateMachine() {
  // Логируем переходы состояний
  if (state != prevState) {
    const char* prevStateStr = 
      (prevState == STATE_IDLE ? "IDLE" :
       prevState == STATE_LISTENING ? "LISTENING" :
       prevState == STATE_THINKING ? "THINKING" : "SPEAKING");
    
    const char* currStateStr = 
      (state == STATE_IDLE ? "IDLE" :
       state == STATE_LISTENING ? "LISTENING" :
       state == STATE_THINKING ? "THINKING" : "SPEAKING");
    
    logMsg("STATE", String("Transition: ") + prevStateStr + " -> " + currStateStr);
    prevState = state;
  }
  
  // Обработка состояний
  switch (state) {
    case STATE_IDLE:
      updateIdleEyes();
      
      if (wakeWordDetected()) {
        state = STATE_LISTENING;
        drawEyes(COLOR_EYE_GREEN); // показываем "слушаю"
      }
      break;
      
    case STATE_LISTENING: {
      logMsg("STATE", "LISTENING: capturing user text...");
      String userText = captureUserSpeechAsText();
      
      if (userText.length() == 0) {
        logMsg("STATE", "LISTENING: empty text, back to IDLE");
        state = STATE_IDLE;
        drawEyes(eyeColors[eyeColorIndex]);
        break;
      }
      
      g_lastUserText = userText;
      logMsg("STATE", "LISTENING: got text, switching to THINKING");
      logMsg("USER", String("User said: ") + g_lastUserText);
      
      state = STATE_THINKING;
      break;
    }
    
    case STATE_THINKING: {
      logMsg("STATE", "THINKING: sending to OpenAI...");
      drawEyes(COLOR_EYE_ORANGE); // "думаю"
      
      String reply = openaiChat(g_lastUserText);
      
      logMsg("STATE", "THINKING: got reply, switching to SPEAKING");
      speakText(reply);
      drawEyes(COLOR_EYE_YELLOW); // "говорю"
      
      state = STATE_SPEAKING;
      break;
    }
    
    case STATE_SPEAKING: {
      logMsg("STATE", "SPEAKING: generating and playing audio...");
      // speakText() уже вызван в THINKING и является блокирующей
      // Она ждёт завершения TTS запроса и воспроизведения аудио
      delay(500); // Небольшая задержка для завершения операций
      
      logMsg("STATE", "SPEAKING: audio playback complete, back to IDLE");
      state = STATE_IDLE;
      drawEyes(eyeColors[eyeColorIndex]);
      break;
    }
  }
}

AssistantState getCurrentState() {
  return state;
}

