/**
 * @file Display.h
 * @brief Управление дисплеем и графикой робота
 * 
 * Модуль отвечает за:
 * - Инициализацию дисплея GC9A01
 * - Отрисовку робота и анимацию глаз
 * - Управление цветами и состояниями глаз
 */

#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino_GFX_Library.h>
#include "Config.h"

// Внешние переменные для доступа к дисплею
extern Arduino_GFX *gfx;

// Цвета
extern uint16_t COLOR_BG;
extern uint16_t COLOR_BODY;
extern uint16_t COLOR_SCREEN;
extern uint16_t COLOR_EYE_YELLOW;
extern uint16_t COLOR_EYE_GREEN;
extern uint16_t COLOR_EYE_ORANGE;

// Массив цветов глаз для анимации
extern uint16_t eyeColors[3];
extern uint8_t eyeColorIndex;

// Геометрия робота
const int CX = 120;  // Центр X
const int CY = 120;  // Центр Y

const int HEAD_W = 170;
const int HEAD_H = 150;
const int HEAD_R = 40;

const int FACE_W = 130;
const int FACE_H = 100;
const int FACE_R = 30;

const int EYE_W = 32;
const int EYE_H = 40;
const int EYE_R = 12;
const int EYE_SPACING = 18;

/**
 * @brief Инициализирует дисплей и создаёт объект gfx
 * @return true если инициализация успешна, false иначе
 */
bool initDisplay();

/**
 * @brief Рисует базовую структуру робота (голова, лицо, подбородок)
 */
void drawRobotBase();

/**
 * @brief Рисует только глаза с указанным цветом
 * @param eyeColor Цвет глаз (16-bit RGB565)
 */
void drawEyes(uint16_t eyeColor);

/**
 * @brief Обновляет анимацию глаз в режиме IDLE
 * Меняет цвет глаз каждые 700ms
 */
void updateIdleEyes();

#endif // DISPLAY_H

