#include "DHT.h"

// ===========================
// Konfigurasi Pin & Sensor
// ===========================
#define DHTPIN 4
#define DHTTYPE DHT11
#define SOIL_PIN 34

DHT dht(DHTPIN, DHTTYPE);

void setup()
{
  Serial.begin(115200);
  dht.begin();
  Serial.println("=== Sensor DHT11 + Soil Moisture (GPIO 4 & 34) ===");
}

void loop()
{
  // Baca sensor DHT11
  float kelembapanUdara = dht.readHumidity();
  float suhu = dht.readTemperature();

  // Baca sensor tanah
  int soilRaw = analogRead(SOIL_PIN);
  int soilPercent = map(soilRaw, 4095, 0, 0, 100);
  soilPercent = constrain(soilPercent, 0, 100);

  // Tampilkan data DHT11
  if (isnan(kelembapanUdara) || isnan(suhu))
  {
    Serial.println("[ERROR] Gagal membaca DHT11!");
  }
  else
  {
    Serial.printf("[INFO] Suhu Udara       : %.1f °C\n", suhu);
    Serial.printf("[INFO] Kelembapan Udara : %.1f %%\n", kelembapanUdara);
  }

  // Tampilkan data soil sensor
  Serial.printf("[INFO] Kelembapan Tanah : %d %% (Raw: %d)\n", soilPercent, soilRaw);

  Serial.println("----------------------------------------");
  delay(2000);
}