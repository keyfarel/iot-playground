#include "DHT.h"

// ===========================
// Konfigurasi Pin & Sensor
// ===========================
#define DHTPIN 4
#define DHTTYPE DHT11
#define SOIL_PIN 34
#define BUZZER_PIN 25

DHT dht(DHTPIN, DHTTYPE);

void setup()
{
  Serial.begin(115200);
  dht.begin();

  pinMode(BUZZER_PIN, OUTPUT);

  Serial.println("=== Sensor DHT11 + Soil Moisture + Buzzer (GPIO 4, 34, 25) ===");
}

void loop()
{
  // Baca sensor DHT11
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  // Baca sensor tanah
  int soilRaw = analogRead(SOIL_PIN);
  int soilPercent = map(soilRaw, 4095, 0, 0, 100);
  soilPercent = constrain(soilPercent, 0, 100);

  // Tampilkan data DHT11
  if (isnan(humidity) || isnan(temperature))
  {
    Serial.println("[ERROR] Gagal membaca DHT11!");
  }
  else
  {
    Serial.printf("[INFO] Suhu Udara       : %.1f °C\n", temperature);
    Serial.printf("[INFO] Kelembapan Udara : %.1f %%\n", humidity);
  }

  // Tampilkan data tanah
  Serial.printf("[INFO] Kelembapan Tanah : %d %% (Raw: %d)\n", soilPercent, soilRaw);

  // Logika buzzer
  if (soilPercent == 0)
  {
    digitalWrite(BUZZER_PIN, HIGH);
    Serial.println("[ALERT] Tanah kering! Buzzer ON.");
  }
  else
  {
    digitalWrite(BUZZER_PIN, LOW);
    Serial.println("[INFO] Tanah lembap. Buzzer OFF.");
  }

  Serial.println("----------------------------------------");
  delay(2000);
}