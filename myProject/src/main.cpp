#include <Arduino.h>

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <time.h>      // Стандартная библиотека времени C/C++
#include <TZ.h>        // Встроенная база часовых поясов для ESP8266

const char* ssid = "air";
const char* password = "hhPFqwLbk7JNhj7";

// Часовой пояс (TZ_Europe_Moscow = "MSK-3")
#define MY_TZ TZ_Europe_Moscow

// Серверы точного времени
#define NTP_SERVER_1 "ru.pool.ntp.org"
#define NTP_SERVER_2 "pool.ntp.org"

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);

  Serial.print("Подключение к Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi подключен!");

  // Запуск SNTP с учетом часового пояса
  configTime(MY_TZ, NTP_SERVER_1, NTP_SERVER_2);
}

void loop() {
  time_t now = time(nullptr); // Получаем текущее время (Unix timestamp)
  
  // Пока время не синхронизировано, оно равно ~0 (1970 год)
  if (now < 100000) {
    Serial.println("Ожидание синхронизации времени по SNTP...");
    delay(1000);
    return;
  }

  // Преобразуем timestamp в читаемую структуру даты и времени
  struct tm* timeinfo = localtime(&now);

  char buffer[30];
  strftime(buffer, sizeof(buffer), "%d.%m.%Y %H:%M:%S", timeinfo);
  
  Serial.print("Текущее время: ");
  Serial.println(buffer);

  delay(5000);
}
