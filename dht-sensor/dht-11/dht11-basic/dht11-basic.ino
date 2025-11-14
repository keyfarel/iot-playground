#include "DHT.h"

// ===========================
// Konfigurasi Pin & Sensor
// ===========================
#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

void setup()
{
  Serial.begin(115200);
  dht.begin();
  Serial.println("=== Sensor DHT11 (GPIO 4) ===");
}

void loop()
{
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature))
  {
    Serial.println("[ERROR] Gagal membaca DHT11!");
  }
  else
  {
    Serial.printf("[INFO] Suhu: %.1f °C | Kelembapan: %.1f %%\n",
                  temperature, humidity);
  }

  delay(2000);
}