# XiaoZhi AI Assistant - Framework Documentation

## 📁 Структура проекта

Проект организован в модульную структуру для удобства обслуживания и расширения:

```
main/
├── main.ino                    # Главный файл (только setup и loop)
├── src/                        # Исходные модули
│   ├── Config.h                # Публичная конфигурация (таймауты, параметры)
│   ├── Config.cpp              # Определения констант конфигурации
│   ├── ConfigSecrets.h         # Секретные данные (НЕ в git!)
│   ├── ConfigSecrets.cpp       # Определения секретов (НЕ в git!)
│   ├── ConfigSecrets.h.example # Шаблон для ConfigSecrets.h
│   ├── ConfigSecrets.cpp.example # Шаблон для ConfigSecrets.cpp
│   ├── Settings.h              # Объявления настроек пинов
│   ├── Settings.cpp            # Настройки пинов (ИЗМЕНЯЙТЕ ЗДЕСЬ!)
│   ├── Logger.h/cpp            # Система логирования
│   ├── Display.h/cpp           # Управление дисплеем и графика
│   ├── WiFiManager.h/cpp      # Управление WiFi подключением
│   ├── OpenAIClient.h/cpp     # Клиент OpenAI API (Chat + TTS)
│   ├── AudioManager.h/cpp     # Управление I2S аудио
│   ├── StateMachine.h/cpp      # Машина состояний ассистента
│   └── WakeWord.h/cpp          # Обработка wake-word и ввода
└── README.md                   # Эта документация
```

## 🏗️ Архитектура

### Модульная структура

Каждый модуль отвечает за свою область функциональности:

- **Config.h/Config.cpp** - Публичные настройки (таймауты, параметры)
- **Settings.h/Settings.cpp** - Настройки пинов (ИЗМЕНЯЙТЕ ЗДЕСЬ!)
- **ConfigSecrets.h/ConfigSecrets.cpp** - Секретные данные (WiFi, API ключи) - не в git
- **Logger** - Единая система логирования с тегами
- **Display** - Инициализация дисплея, отрисовка робота, анимация глаз
- **WiFiManager** - Подключение и мониторинг WiFi
- **OpenAIClient** - Работа с OpenAI API (чат и TTS)
- **AudioManager** - Инициализация I2S и воспроизведение аудио
- **StateMachine** - Логика состояний ассистента
- **WakeWord** - Обнаружение wake-word и захват ввода

### Машина состояний

Ассистент работает в 4 состояниях:

1. **IDLE** - Ожидание, анимация глаз
2. **LISTENING** - Захват пользовательского ввода
3. **THINKING** - Отправка запроса к OpenAI
4. **SPEAKING** - Генерация и воспроизведение речи

## 🔧 Настройка

### Конфигурация

#### Настройки пинов (Settings.cpp)

**ВАЖНО:** Все пины находятся в `src/Settings.cpp` - изменяйте их там!

```cpp
// Пины дисплея
const int TFT_MOSI = 2;
const int TFT_SCLK = 4;
// и т.д.

// Пины I2S Audio
const int I2S_BCLK_PIN = 46;
const int I2S_LRCLK_PIN = 45;
const int I2S_DOUT_PIN = 21;
```

#### Публичные настройки (Config.h)

Таймауты, параметры дисплея и другие публичные настройки находятся в `src/Config.h`.

#### Секретные данные (ConfigSecrets.h/ConfigSecrets.cpp)

**ВАЖНО:** Чувствительные данные (WiFi пароли, API ключи) вынесены в отдельный файл.

1. Скопируйте шаблон:
   ```bash
   cp src/ConfigSecrets.h.example src/ConfigSecrets.h
   ```

2. Откройте `src/ConfigSecrets.h` и заполните своими данными:
   ```cpp
   const char *WIFI_SSID     = "your-wifi-ssid";
   const char *WIFI_PASSWORD = "your-wifi-password";
   const char *OPENAI_API_KEY = "your-openai-api-key";
   const char *OPENAI_HOST    = "your-proxy-host.com";
   ```

3. Файл `ConfigSecrets.h` автоматически игнорируется git (через .gitignore)

**НЕ КОММИТЬТЕ ConfigSecrets.h в репозиторий!**

### Пины I2S

Если звук не работает, попробуйте изменить пины в `src/Settings.cpp`:

```cpp
// Вариант 1 (по умолчанию)
const int I2S_BCLK_PIN   = 46;
const int I2S_LRCLK_PIN  = 45;
const int I2S_DOUT_PIN   = 21;

// Вариант 2 (альтернативный - раскомментируйте)
// const int I2S_BCLK_PIN   = 17;
// const int I2S_LRCLK_PIN  = 18;
// const int I2S_DOUT_PIN   = 19;
```

## 📝 Добавление нового функционала

### Пример: Добавление нового модуля

1. Создайте файлы `src/NewModule.h` и `src/NewModule.cpp`
2. Добавьте заголовочный файл в `main.ino`:
   ```cpp
   #include "src/NewModule.h"
   ```
3. Инициализируйте в `setup()`:
   ```cpp
   initNewModule();
   ```

### Пример: Добавление нового состояния

1. Добавьте состояние в `StateMachine.h`:
   ```cpp
   enum AssistantState {
     // ... существующие состояния
     STATE_NEW_STATE
   };
   ```
2. Обработайте в `StateMachine.cpp`:
   ```cpp
   case STATE_NEW_STATE:
     // Ваша логика
     break;
   ```

## 🐛 Отладка

### Логирование

Все модули используют единую систему логирования:

```cpp
logMsg("TAG", "Сообщение");
```

Теги модулей:
- `SETUP` - Инициализация
- `WIFI` - WiFi подключение
- `OPENAI` - OpenAI API
- `TTS` - Text-to-Speech
- `AUDIO` - I2S аудио
- `DISPLAY` - Дисплей
- `STATE` - Машина состояний
- `WAKE` - Wake-word
- `LISTEN` - Захват ввода

### Проверка работы модулей

1. **WiFi**: Проверьте логи `[WIFI]`
2. **Display**: Должны появиться глаза на экране
3. **Audio**: Проверьте логи `[AUDIO]` при инициализации
4. **OpenAI**: Проверьте логи `[OPENAI]` при запросе

## 📚 Зависимости

Проект использует следующие библиотеки:

- `WiFi` - Встроенная библиотека ESP32
- `WiFiClientSecure` - Встроенная библиотека ESP32
- `ArduinoJson` - Для работы с JSON
- `Arduino_GFX_Library` - Для работы с дисплеем
- `driver/i2s.h` - Встроенный драйвер I2S ESP32

## 🚀 Расширение функционала

### Идеи для расширения:

1. **Голосовой ввод** - Замена Serial на реальный микрофон
2. **Локальное распознавание** - Wake-word через ML
3. **Дополнительные состояния** - Например, STATE_PROCESSING
4. **Настройки через веб-интерфейс** - WiFi Manager + Web Server
5. **Сохранение истории** - EEPROM или файловая система
6. **Поддержка других AI** - Абстракция для разных провайдеров

## 📄 Лицензия

Проект создан для образовательных целей.

## 👤 Автор

Refactored for modularity and maintainability.

