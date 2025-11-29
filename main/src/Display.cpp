/**
 * @file Display.cpp
 * @brief Реализация управления дисплеем
 */

#include "Display.h"
#include "Logger.h"

// Глобальный объект дисплея
Arduino_DataBus *bus = new Arduino_ESP32SPI(
    TFT_DC,
    TFT_CS,
    TFT_SCLK,
    TFT_MOSI,
    GFX_NOT_DEFINED,
    FSPI
);

Arduino_GFX *gfx = new Arduino_GC9A01(
    bus,
    TFT_RST,
    DISPLAY_ROTATION,
    true,
    DISPLAY_WIDTH,
    DISPLAY_HEIGHT,
    0, 0, 0, 0
);

// Цвета
uint16_t COLOR_BG;
uint16_t COLOR_BODY;
uint16_t COLOR_SCREEN;
uint16_t COLOR_EYE_YELLOW;
uint16_t COLOR_EYE_GREEN;
uint16_t COLOR_EYE_ORANGE;

// Анимация глаз
uint16_t eyeColors[3];
uint8_t eyeColorIndex = 0;
unsigned long lastEyeChangeMs = 0;

bool initDisplay() {
  logMsg("DISPLAY", "Initializing display...");
  
  if (!gfx->begin(DISPLAY_SPI_FREQ)) {
    logMsg("DISPLAY", "Display init FAILED!");
    return false;
  }
  
  // Инициализация цветов
  COLOR_BG         = gfx->color565(10, 10, 18);
  COLOR_BODY       = gfx->color565(40, 48, 64);
  COLOR_SCREEN     = gfx->color565(0, 0, 0);
  COLOR_EYE_YELLOW = gfx->color565(255, 240, 90);
  COLOR_EYE_GREEN  = gfx->color565(140, 255, 140);
  COLOR_EYE_ORANGE = gfx->color565(255, 170, 70);
  
  eyeColors[0] = COLOR_EYE_YELLOW;
  eyeColors[1] = COLOR_EYE_GREEN;
  eyeColors[2] = COLOR_EYE_ORANGE;
  
  logMsg("DISPLAY", "Display initialized OK.");
  return true;
}

void drawRobotBase() {
  logMsg("DRAW", "drawRobotBase()");
  
  gfx->fillScreen(COLOR_BG);
  
  // Голова (тёмно-серый корпус)
  int headX = CX - HEAD_W / 2;
  int headY = CY - HEAD_H / 2;
 // gfx->fillRoundRect(headX, headY, HEAD_W, HEAD_H, HEAD_R, COLOR_BODY);
  
  // "Экран" лица (чёрный)
  int faceX = CX - FACE_W / 2;
  int faceY = CY - FACE_H / 2;
  gfx->fillRoundRect(faceX, faceY, FACE_W, FACE_H, FACE_R, COLOR_SCREEN);
  
  // Подбородок/утолщение снизу
  gfx->fillRoundRect(headX + 20,
                     headY + HEAD_H - 30,
                     HEAD_W - 40,
                     24,
                     10,
                     COLOR_BODY);
}

void drawEyes(uint16_t eyeColor) {
  logMsg("DRAW", "drawEyes(), color updated");
  
  int faceX = CX - FACE_W / 2;
  int faceY = CY - FACE_H / 2;
  int eyesCenterY = faceY + FACE_H / 2;
  
  int leftEyeX  = CX - EYE_W - EYE_SPACING / 2;
  int rightEyeX = CX + EYE_SPACING / 2;
  int eyeY     = eyesCenterY - EYE_H / 2;
  
  // Стираем старые глаза цветом экрана
  gfx->fillRoundRect(leftEyeX,  eyeY, EYE_W, EYE_H, EYE_R, COLOR_SCREEN);
  gfx->fillRoundRect(rightEyeX, eyeY, EYE_W, EYE_H, EYE_R, COLOR_SCREEN);
  
  // "Свечение" вокруг глаз
  gfx->fillRoundRect(leftEyeX  - 3,
                     eyeY      - 3,
                     EYE_W     + 6,
                     EYE_H     + 6,
                     EYE_R     + 4,
                     eyeColor);
  gfx->fillRoundRect(rightEyeX - 3,
                     eyeY      - 3,
                     EYE_W     + 6,
                     EYE_H     + 6,
                     EYE_R     + 4,
                     eyeColor);
  
  // Основные прямоугольники глаз
  gfx->fillRoundRect(leftEyeX,  eyeY, EYE_W, EYE_H, EYE_R, eyeColor);
  gfx->fillRoundRect(rightEyeX, eyeY, EYE_W, EYE_H, EYE_R, eyeColor);
}

void updateIdleEyes() {
  unsigned long now = millis();
  if (now - lastEyeChangeMs > 700) {
    lastEyeChangeMs = now;
    eyeColorIndex = (eyeColorIndex + 1) % 3;
    logMsg("STATE", "IDLE: blinking / cycling eye color");
    drawEyes(eyeColors[eyeColorIndex]);
  }
}

