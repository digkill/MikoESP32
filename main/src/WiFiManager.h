/**
 * @file WiFiManager.h
 * @brief Управление WiFi подключением
 * 
 * Модуль отвечает за подключение к WiFi сети и мониторинг состояния соединения.
 */

#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <WiFi.h>

/**
 * @brief Подключается к WiFi сети
 * Использует настройки из Config.h (WIFI_SSID, WIFI_PASSWORD)
 * @return true если подключение успешно, false иначе
 */
bool connectWiFi();

/**
 * @brief Проверяет состояние WiFi подключения
 * @return true если подключен, false иначе
 */
bool isWiFiConnected();

#endif // WIFI_MANAGER_H

