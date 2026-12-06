#pragma once

#include <ESP8266HTTPUpdateServer.h>
#include <ESP8266WebServer.h>
#include <LittleFS.h>
#include <shSRControl.h>
#include <shWiFiConfig.h>

// ==== файловая система =============================

// как оказалось, LittleFS дает меньший размер прошивки, имея при этом 
// неоспоримое преимущество перед SPIFFS
#define FILESYSTEM LittleFS

// ==== кнопка =======================================
// т.к. в esp-01 мало пинов, для кнопки используется пин Rx, поэтому в setup() нужно не забыть заново установить ему режим INPUT_PULLUP
constexpr uint8_t BTN_PIN = 3;

// ==== WiFiConfig ===================================
shWiFiConfig wifi_config;
String wifi_config_page = "/wifi_config";
String apSsid = "WIFI_AP_LAMP";

// ==== SRControl ====================================
WiFiUDP udp;
// локальный порт для прослушивания udp-пакетов
const uint16_t UDP_PORT = 54321;
// Пин подключения сигнального контакта реле - GPIO0
const byte RELAY_PIN = 0;

shRelayControl relay_control;
String tasks_config_page = "/tasks_config";

// ==== сервера ======================================
ESP8266WebServer HTTP(80);
// сервер обновления по воздуху через web-интерфейс
ESP8266HTTPUpdateServer httpUpdater;

void server_init()
{
  // ==== HTTP =======================================
    HTTP.onNotFound([]()
                  { HTTP.send(404, "text/plan", F("404. File not found.")); });
  // настройка сервера обновлений
  httpUpdater.setup(&HTTP, "/firmware");
  HTTP.begin();
}
