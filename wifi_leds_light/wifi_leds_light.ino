#include "header_file.h"

void setup()
{
  Serial.begin(115200);
  Serial.println();

  pinMode(LEDS_PWM_PIN, OUTPUT);

  // ==== работаем с двумя виртуальными реле =========
  relay_control.init(2);
  relay_control.addRelay("leds_light_01", leds_start_stop_01);
  relay_control.addRelay("leds_light_02", leds_start_stop_02, BTN1_PIN);

  // ==== добавляем глобальную задачу ================
  // глобальная задача будет отвечать за плавный пуск/стоп ленты
  relay_control.addGlobalTask(LEDS_FADE_MS, leds_fade_tick, false);

  // ==== прочие настройки модуля ====================
  relay_control.setUdpPort(UDP_PORT);
  wifi_config.setUseLed(true, LED_PIN);
  wifi_config.setApSsid(apSsid);        // пароль оставляем по умолчанию - 12345678
  wifi_config.setNoWiFiSleepMode(true); // отключаем режим сна WiFi-модуля для лучшей реакции

  // ==== инициализируем файловую систему ============
  if (esp_fs.init())
  {
    // ==== инициализируем веб-интерфейс и загружаем настройки
    wifi_config.begin(&HTTP, &ESP_FILESYSTEM, wifi_config_page);
    relay_control.attachWebInterface(&HTTP,
                                     &ESP_FILESYSTEM,
                                     tasks_config_page,
                                     wifi_config_page);
  }

  // ==== подключаем WiFi ============================
  if (!wifi_config.startWiFi())
  {
    ESP.restart();
  }

  // ==== запускаем UDP ==============================
  if (!relay_control.startUdpInteraction(&udp))
  {
    Serial.println(F("failed, restart"));
    ESP.restart();
  }

  // ==== запускаем HTTP-сервер ======================
  server_init();

  // ==== инициализируем выход для работы ШИМ ========
  leds_init();
}

void loop()
{
  wifi_config.tick();
  relay_control.tick();
}
