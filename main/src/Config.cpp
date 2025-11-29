/**
 * @file Config.cpp
 * @brief Определения публичных констант конфигурации
 */

#include "Config.h"

// API endpoints
const char *OPENAI_CHAT_PATH = "/v1/chat/completions";
const char *OPENAI_TTS_PATH  = "/v1/audio/speech";

// Модели и параметры
const char *OPENAI_MODEL     = "gpt-4o-mini";
const char *OPENAI_TTS_VOICE = "alloy";  // Варианты: alloy, echo, fable, onyx, nova, shimmer

// Порт прокси-сервера
const int OPENAI_PORT = 443;

